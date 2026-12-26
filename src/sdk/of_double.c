//------------------------------------------------------------------------------
// SPDX-License-Identifier: Apache-2.0
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: (c) 2026, ThinkElastic <Think@Elastic.com>
//------------------------------------------------------------------------------

/*
 * of_double.c -- double precision arithmetic for a CPU whose FPU is single precision.
 *
 * The compiler calls these functions for every operation on a double. They take the place of the ones in
 * libgcc, which unpack, classify and pack in general code, save ten registers and read and write the control
 * register of the FPU.
 *
 * The results are the same, bit for bit: round to nearest, ties to even, with subnormal numbers, infinities,
 * signed zeros and NaN. Not here (libgcc has them): other rounding modes and the exception flags of <fenv.h>.
 *
 * Linked in front of libgcc, so the linker takes these; --gc-sections drops the ones an app does not use.
 * Compile it without LTO: the compiler adds the calls after LTO has decided which functions are needed.
 */
#include <stdint.h>

#ifndef OF_DBL
#define OF_DBL(name) name
#endif

typedef uint32_t u32;
typedef uint64_t u64;

#define HI(x)      ((u32) ((x) >> 32))
#define LO(x)      ((u32) (x))
#define PACK(h, l) (((u64) (h) << 32) | (l))
#define SIGN       0x80000000u
#define ONE        0x00100000u                      /* the leading one of a mantissa, in the upper word */
#define INF_HI     0x7ff00000u
#define INF2       ((u64) INF_HI << 33)             /* infinity without its sign, shifted left by one */
#define NAN_DBL    0x7ff8000000000000ull
#define RARE(x)    __builtin_expect (!!(x), 0)

static inline u32 mulhu (u32 a, u32 b) { return (u32) (((u64) a * b) >> 32); }

/* number of leading zeros, x not 0. The FPU converts to float without rounding up, its exponent is the answer. */
static inline int clz32 (u32 x)
{
#ifdef __riscv_flen
    u32 r; float f;
    __asm__ ("fcvt.s.wu %1, %2, rtz\n\tfmv.x.w %0, %1" : "=r" (r), "=&f" (f) : "r" (x));
    return 158 - (int) (r >> 23);
#else
    return __builtin_clz (x);
#endif
}

static inline int clz64 (u64 m) { return HI (m) ? clz32 (HI (m)) : 32 + clz32 (LO (m)); }

/* m has bit 63 set, bits below the last place of the result are in it or or-ed into its bit 0; e is the biased
 * exponent. Rounds and packs in the whole range. */
static __attribute__ ((noinline)) u64 round_pack (u32 sign, int e, u64 m)
{
    if (e >= 2047) return PACK (sign | INF_HI, 0);
    if (e <= 0) {                                   /* subnormal result */
        int s = 1 - e;
        m = s > 63 ? 1 : (m >> s) | ((m << (64 - s)) != 0);
        e = 0;
    } else {
        m = m << 1 >> 1;                            /* the leading one is not stored */
    }
    u32 r = LO (m) & 0x7ff;
    m >>= 11;
    m += (r > 0x400) | ((r == 0x400) & LO (m));
    m += (u64) (u32) e << 52;                       /* a carry of the rounding ends up in the exponent */
    return PACK (HI (m) | sign, LO (m));
}

/* mantissa with the leading one at bit 63, and biased exponent; x finite and not 0 */
static u64 unpack (u64 x, int *e)
{
    int q = HI (x) << 1 >> 21, z;
    u64 m = x << 12 >> 1;
    if (q) { *e = q; return m | (1ull << 63); }
    z = clz64 (m);
    *e = 1 - z;
    return m << z;
}

/* ------------------------------------------------------------------ product */

static __attribute__ ((noinline)) u64 mul_rare (u64 a, u64 b)
{
    u32 sign = (HI (a) ^ HI (b)) & SIGN;
    u64 x = a << 1, y = b << 1, ma, mb, ll, lh, hl, hh, mid, top, low;
    int ea, eb, e;
    if (x > INF2 || y > INF2) return NAN_DBL;
    if (x == INF2 || y == INF2) return x && y ? PACK (sign | INF_HI, 0) : NAN_DBL;
    if (!x || !y) return PACK (sign, 0);
    ma = unpack (a, &ea); mb = unpack (b, &eb);
    ll = (u64) LO (ma) * LO (mb); lh = (u64) LO (ma) * HI (mb);
    hl = (u64) HI (ma) * LO (mb); hh = (u64) HI (ma) * HI (mb);
    mid = (ll >> 32) + LO (lh) + LO (hl);
    top = hh + (lh >> 32) + (hl >> 32) + (mid >> 32);
    low = (mid << 32) | LO (ll);
    e = ea + eb - 1022;
    if (!(HI (top) & SIGN)) { top = (top << 1) | (low >> 63); low <<= 1; e--; }
    return round_pack (sign, e, top | (low != 0));
}

u64 OF_DBL (__muldf3) (u64 a, u64 b)
{
    u32 ah = HI (a), al = LO (a), bh = HI (b), bl = LO (b);
    u32 ea = ah << 1 >> 21, eb = bh << 1 >> 21, e, mh, ml, nh, nl, t, c, p1, p2, p3;
    if (RARE (ea - 1 >= 0x7fe) || RARE (eb - 1 >= 0x7fe)) return mul_rare (a, b);
    e = ea + eb - 1024;                             /* one too small: the leading one of the mantissa adds the rest */
    /* mantissas shifted left by 11 and by 1: the product has its 53 bits at the bottom of the upper two words */
    mh = SIGN | (ah << 11) | (al >> 21); ml = al << 11;
    nh = (ONE | (bh << 12 >> 12)) << 1 | (bl >> 31); nl = bl << 1;
    p1 = mulhu (ml, nl);
    t = ml * nh;         p1 += t; c = p1 < t;
    t = mh * nl;         p1 += t; c += p1 < t;
    p2 = mulhu (ml, nh) + c;                        /* no carry: nh is below 2^22 */
    t = mulhu (mh, nl);  p2 += t; c = p2 < t;
    t = mh * nh;         p2 += t; c += p2 < t;
    p3 = mulhu (mh, nh) + c;
    if (p3 & (ONE << 1)) {                          /* the product of the mantissas is 2 or more */
        p1 = (p2 << 31) | (p1 >> 1) | (p1 & 1);
        p2 = (p3 << 31) | (p2 >> 1);
        p3 >>= 1;
        e++;
    }
    if (RARE (e >= 2046)) return mul_rare (a, b);   /* overflow or a subnormal result */
    p3 += (e << 20) + ((ah ^ bh) & SIGN);
    if (p1 & SIGN) {
        if (RARE (!(p1 << 1)) && ml * nl == 0) {    /* exactly half: to even */
            t = p2 & 1; p2 += t; p3 += p2 < t;
        } else {
            p2++; p3 += !p2;
        }
    }
    return PACK (p3, p2);
}

/* ------------------------------------------------------------------ sum */

/* the magnitude of x is not below that of y */
static __attribute__ ((noinline)) u64 add_rare (u64 x, u64 y)
{
    u32 sign = HI (x) & SIGN;
    u64 mx, my, m;
    int ex, ey, d, z;
    if (x << 1 > INF2) return NAN_DBL;              /* a NaN is larger than everything else */
    if (x << 1 == INF2) return y << 1 == INF2 && x != y ? NAN_DBL : x;
    if (!(y << 1)) return x << 1 ? x : x & y;       /* -0 only for -0 and -0 */
    mx = unpack (x, &ex); my = unpack (y, &ey);
    d = ex - ey;
    if (d) my = d > 63 ? 1 : (my >> d) | ((my << (64 - d)) != 0);
    if ((HI (x) ^ HI (y)) & SIGN) {
        m = mx - my;
        if (!m) return 0;
        z = clz64 (m);
        return round_pack (sign, ex - z, m << z);
    }
    m = mx + my;
    if (m < mx) { m = (m >> 1) | (m & 1) | (1ull << 63); ex++; }
    return round_pack (sign, ex, m);
}

static inline __attribute__ ((always_inline)) u64 add (u32 ah, u32 al, u32 bh, u32 bl)
{
    u32 xa = ah << 1, xb = bh << 1, d, e, h, l, r, t, yh, yl;
    if (xa < xb || (RARE (xa == xb) && al < bl)) {  /* larger magnitude first */
        t = ah; ah = bh; bh = t;
        t = al; al = bl; bl = t;
        t = xa; xa = xb; xb = t;
    }
    e = xa >> 21; d = xb >> 21;
    if (RARE (e == 0x7ff) || RARE (!d)) return add_rare (PACK (ah, al), PACK (bh, bl));
    d = e - d;
    /* mantissas as they are, 21 bits in the upper word; r holds what falls out of the lower word */
    h = ONE | (ah << 12 >> 12); yh = ONE | (bh << 12 >> 12); yl = bl; r = 0;
    if (d) {
        if (d < 32) {
            r = yl << (32 - d);
            yl = (yl >> d) | (yh << (32 - d));
            yh >>= d;
        } else {
            if (d > 54) return PACK (ah, al);       /* less than half of the last place, also below a power of 2 */
            d -= 32;
            if (d) { r = (yl >> d) | (yh << (32 - d)) | ((yl << (32 - d)) != 0); yl = yh >> d; }
            else { r = yl; yl = yh; }
            yh = 0;
        }
    }
    if ((ah ^ bh) & SIGN) {
        t = r != 0; r = -r;
        l = al - yl; h -= yh + (al < yl);
        h -= l < t; l -= t;
        if (!(h & ONE)) {
            h = (h << 1) | (l >> 31); l = (l << 1) | (r >> 31); r <<= 1; e--;
            if (!(h & ONE)) {                       /* close operands (d is 0 or 1): the result is exact, r is 0 */
                if (!(h | l)) return 0;
                t = h ? clz32 (h) - 11 : 21 + clz32 (l);
                if (t < 32) { h = (h << t) | (l >> 1 >> (31 - t)); l <<= t; }
                else { h = l << (t - 32); l = 0; }
                e -= t;
            }
            if (RARE ((int) e <= 0)) return add_rare (PACK (ah, al), PACK (bh, bl));   /* subnormal result */
        }
    } else {
        l = al + yl; h += yh + (l < yl);
        if (h & (ONE << 1)) {
            r = (l << 31) | (r >> 1) | (r & 1);
            l = (h << 31) | (l >> 1);
            h >>= 1;
            if (RARE (++e == 0x7ff)) return PACK ((ah & SIGN) | INF_HI, 0);
        }
    }
    h += ((e - 1) << 20) + (ah & SIGN);
    if (r & SIGN) {
        if (RARE (!(r << 1))) { t = l & 1; l += t; h += l < t; }    /* exactly half: to even */
        else { l++; h += !l; }
    }
    return PACK (h, l);
}

u64 OF_DBL (__adddf3) (u64 a, u64 b) { return add (HI (a), LO (a), HI (b), LO (b)); }
u64 OF_DBL (__subdf3) (u64 a, u64 b) { return add (HI (a), LO (a), HI (b) ^ SIGN, LO (b)); }

/* ------------------------------------------------------------------ conversions */

typedef union { float f; u32 u; } fbits;

u64 OF_DBL (__extendsfdf2) (float f)
{
    fbits v = { f };
    u32 x = v.u, m = x << 1, s = x & SIGN;
    int z;
    if (RARE (m - 0x01000000u >= 0xfe000000u)) {
        if (!m) return PACK (x, 0);
        if (m >= 0xff000000u) return PACK (s | INF_HI | (m << 8 ? 0x80000 | (x << 9 >> 12) : 0), x << 29);
        z = clz32 (m);                              /* subnormal: value = m * 2^-150 */
        m <<= z;
        return PACK (s + ((u32) (903 - z) << 20) + (m >> 11), m << 21);
    }
    return PACK (s | ((m >> 4) + (896u << 20)), x << 29);
}

float OF_DBL (__truncdfsf2) (u64 x)
{
    u32 h = HI (x), l = LO (x), s = h & SIGN, a = h ^ s, m, r;
    fbits v;
    int n;
    if (RARE (a - (897u << 20) >= (254u << 20))) {
        if (a > INF_HI || (a == INF_HI && l)) { v.u = 0x7fc00000u; return v.f; }     /* NaN: the standard one, as libgcc */
        if (a >= (1151u << 20)) { v.u = s | 0x7f800000u; return v.f; }
        n = 897 - (int) (a >> 20);                  /* subnormal result: shift the mantissa to the right */
        v.u = s;
        if (n > 24) return v.f;
        m = ((ONE | (a << 12 >> 12)) << 3) | (l >> 29);
        r = (m << (32 - n)) | ((l << 3) != 0);
        m >>= n;
        v.u += m + (r > SIGN || (r == SIGN && (m & 1)));
        return v.f;
    }
    m = ((a - (896u << 20)) << 3) | (l >> 29);
    r = l << 3;
    if (r & SIGN) m += (r << 1) ? 1 : (m & 1);
    v.u = s | m;
    return v.f;
}

static inline u64 from_u32 (u32 s, u32 u)
{
    int z = clz32 (u);
    u <<= z;
    return PACK (s + ((u32) (1053 - z) << 20) + (u >> 11), u << 21);
}

u64 OF_DBL (__floatsidf) (int32_t x)
{
    u32 s = (u32) x & SIGN;
    return x ? from_u32 (s, s ? -(u32) x : (u32) x) : 0;
}

u64 OF_DBL (__floatunsidf) (u32 x) { return x ? from_u32 (0, x) : 0; }

int32_t OF_DBL (__fixdfsi) (u64 x)
{
    u32 h = HI (x), e = h << 1 >> 21, m;
    if (e < 1023) return 0;
    if (RARE (e > 1053)) return h & SIGN ? INT32_MIN : INT32_MAX;
    m = (SIGN | (h << 11) | (LO (x) >> 21)) >> (1054 - e);
    return (int32_t) (h & SIGN ? -m : m);
}

u32 OF_DBL (__fixunsdfsi) (u64 x)
{
    u32 h = HI (x), e = h << 1 >> 21;
    if (e < 1023) return 0;
    if (RARE (h & SIGN)) return 0;
    if (RARE (e > 1054)) return 0xffffffffu;
    return (SIGN | (h << 11) | (LO (x) >> 21)) >> (1054 - e);
}

/* ------------------------------------------------------------------ comparisons */

static inline int is_nan (u32 h, u32 l) { return (h << 1) + (l != 0) > INF_HI << 1; }

/* -1, 0, 1, or un if one operand is a NaN */
static inline __attribute__ ((always_inline)) int cmp (u64 a, u64 b, int un)
{
    int32_t ah = (int32_t) HI (a), bh = (int32_t) HI (b);
    u32 al = LO (a), bl = LO (b);
    if (RARE (is_nan (ah, al)) || RARE (is_nan (bh, bl))) return un;
    if ((ah ^ bh) < 0) {                            /* different signs: only two zeros are equal */
        if (!((u32) (ah | bh) << 1 | al | bl)) return 0;
        return ah < 0 ? -1 : 1;
    }
    if (ah != bh) return (ah < bh) ^ (ah < 0) ? -1 : 1;
    if (al != bl) return (al < bl) ^ (ah < 0) ? -1 : 1;
    return 0;
}

int OF_DBL (__ledf2) (u64 a, u64 b) { return cmp (a, b, 2); }
int OF_DBL (__gedf2) (u64 a, u64 b) { return cmp (a, b, -2); }
int OF_DBL (__eqdf2) (u64 a, u64 b) { return cmp (a, b, 1) != 0; }
int OF_DBL (__unorddf2) (u64 a, u64 b) { return is_nan (HI (a), LO (a)) || is_nan (HI (b), LO (b)); }
#ifndef OF_DBL_TEST
int __ltdf2 (u64 a, u64 b) __attribute__ ((alias ("__ledf2")));
int __gtdf2 (u64 a, u64 b) __attribute__ ((alias ("__gedf2")));
int __nedf2 (u64 a, u64 b) __attribute__ ((alias ("__eqdf2")));
#endif
