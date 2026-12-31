//------------------------------------------------------------------------------
// SPDX-License-Identifier: Apache-2.0
// SPDX-FileType: SOURCE
// SPDX-FileCopyrightText: (c) 2026, ThinkElastic <Think@Elastic.com>
//------------------------------------------------------------------------------

/*
 * of_mem.h -- the state of the app's memory, and discardable blocks
 *
 * malloc() and free() are musl's and need nothing from this file.  musl takes
 * its memory from the OS in regions (mmap), and the OS places them: large
 * ones apart from small ones, and in memory borrowed from the OS file cache
 * once the app's own is used up.  That works for every app as it is.
 *
 * What the OS cannot know is which of an app's data is no longer needed.
 * Two things here let the app help:
 *
 *   of_mem_info()      how much is free, the largest free piece, the peak,
 *                      the last refused request: for a readable "out of
 *                      memory" message and for watching a game's appetite.
 *
 *   of_mem_cache_*()   blocks the OS may take away.  Data that can be loaded
 *                      again (a sound, a model, a texture of an earlier level)
 *                      is kept in such a block and unpinned while not in use.
 *                      When memory runs out the OS discards unpinned blocks,
 *                      the one unpinned longest ago first, instead of failing
 *                      the request.  The pattern is Quake's Cache_Alloc /
 *                      Cache_Check:
 *
 *        static of_mem_cache_t snd;                 // one handle per asset
 *
 *        void *p = of_mem_cache_pin(&snd);          // still there?
 *        if (!p) {
 *            p = of_mem_cache_alloc(&snd, size);    // no: allocate ...
 *            if (!p) fail();
 *            load_sound(p);                         // ... and load again
 *        }
 *        use(p);
 *        of_mem_cache_unpin(&snd);                  // may be discarded now
 *
 * Rules:
 *   - A block is only discarded inside one of the app's own memory requests
 *     (malloc, calloc, realloc, of_mem_cache_alloc), never at another time.
 *   - Do not keep the address of an unpinned block across such a request:
 *     pin it again and use what pin returns.
 *   - The handle must stay at its address while it holds a block (the OS
 *     writes NULL into it when it discards the block).  Keep handles in
 *     static data or in memory that outlives the block.
 *   - Blocks are whole pages, so use them for data of tens of KB and more.
 *     At most 512 exist at a time.
 *   - On an OS without these calls of_mem_cache_alloc() falls back to
 *     calloc() and nothing is ever discarded, so the same binary runs.
 *
 * All calls are for the main program, not for interrupt callbacks.
 */

#ifndef OF_MEM_H
#define OF_MEM_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>

/* Filled by of_mem_info().  Sizes in bytes.  New fields are added at the
 * end only; `size` says how much the OS wrote. */
struct of_mem_info {
    uint32_t size;              /* bytes of this struct that are valid       */
    uint32_t heap_base;         /* first byte after the program image        */
    uint32_t heap_top;          /* end of the app's own memory (below stack) */
    uint32_t brk;               /* program break                             */
    uint32_t mapped_bytes;      /* in regions the app holds now              */
    uint32_t mapped_peak;       /* highest mapped_bytes since the app began  */
    uint32_t free_bytes;        /* free in the app's own memory, all pieces  */
    uint32_t free_largest;      /* largest single free piece of it           */
    uint32_t loan_bytes;        /* borrowed from the OS file cache now       */
    uint32_t loan_avail;        /* what the file cache can still lend        */
    uint32_t loan_peak;         /* most ever borrowed                        */
    uint32_t discardable_bytes; /* in unpinned discardable blocks            */
    uint32_t discard_count;     /* blocks the OS has discarded               */
    uint32_t fail_count;        /* memory requests the OS refused            */
    uint32_t fail_last;         /* size of the last refused request          */
    uint32_t regions_used;      /* entries of the OS region table in use     */
    uint32_t regions_max;       /* its capacity                              */
};

/* A discardable block.  Zero-initialize it (static storage does). */
typedef struct of_mem_cache {
    void *data;                 /* the block, or NULL: none or discarded */
} of_mem_cache_t;

#if !defined(OF_PC) && !defined(OF_MEM_TYPES_ONLY)

#include <stdlib.h>
#include "of_error.h"
#include "of_syscall.h"
#include "of_syscall_numbers.h"

/* Returns 0 and fills *info, or a negative of_error.h code
 * (OF_ERR_NOT_SUPPORTED on an OS before these calls). */
static inline int of_mem_info(struct of_mem_info *info) {
    return of_sbi_ret_int(of_ecall2(OF_EID_MEMORY, OF_MEMORY_FID_INFO,
                                    (long)info, (long)sizeof(*info)));
}

/* Allocate `size` bytes for the handle, zeroed and pinned.  A block the
 * handle still holds is freed first.  Returns the block, or NULL. */
static inline void *of_mem_cache_alloc(of_mem_cache_t *c, size_t size) {
    struct of_sbiret r = of_ecall2(OF_EID_MEMORY, OF_MEMORY_FID_CACHE_ALLOC,
                                   (long)c, (long)size);
    if (r.error == OF_ERR_NOT_SUPPORTED) {
        /* Older OS: an ordinary block that is never discarded. */
        free(c->data);
        c->data = calloc(1, size);
        return c->data;
    }
    return r.error ? NULL : (void *)r.value;
}

/* Pin the handle's block.  Returns it, or NULL when the handle has none or
 * the OS discarded it; then allocate and load again. */
static inline void *of_mem_cache_pin(of_mem_cache_t *c) {
    struct of_sbiret r = of_ecall1(OF_EID_MEMORY, OF_MEMORY_FID_CACHE_PIN, (long)c);
    if (r.error == OF_ERR_NOT_SUPPORTED)
        return c->data;
    return r.error ? NULL : (void *)r.value;
}

/* The block is not in use for now: the OS may discard it. */
static inline void of_mem_cache_unpin(of_mem_cache_t *c) {
    (void)of_ecall1(OF_EID_MEMORY, OF_MEMORY_FID_CACHE_UNPIN, (long)c);
}

/* Free the handle's block, if it still has one. */
static inline void of_mem_cache_free(of_mem_cache_t *c) {
    struct of_sbiret r = of_ecall1(OF_EID_MEMORY, OF_MEMORY_FID_CACHE_FREE, (long)c);
    if (r.error == OF_ERR_NOT_SUPPORTED) {
        free(c->data);
        c->data = NULL;
    }
}

#elif defined(OF_PC)

#include <stdlib.h>

static inline int of_mem_info(struct of_mem_info *info) { (void)info; return -2; }
static inline void *of_mem_cache_alloc(of_mem_cache_t *c, size_t size) {
    free(c->data);
    c->data = calloc(1, size);
    return c->data;
}
static inline void *of_mem_cache_pin(of_mem_cache_t *c) { return c->data; }
static inline void of_mem_cache_unpin(of_mem_cache_t *c) { (void)c; }
static inline void of_mem_cache_free(of_mem_cache_t *c) { free(c->data); c->data = NULL; }

#endif

#ifdef __cplusplus
}
#endif

#endif /* OF_MEM_H */
