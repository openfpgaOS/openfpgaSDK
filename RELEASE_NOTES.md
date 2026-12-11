# openfpgaOS SDK for Analogue Pocket v0.9.10

This release changes the os30 image and fixes the HUD of the `triangles`
demo. The standard os30 is now the Half-Life profile at 95 MHz, the image the
Half-Life port is built and tested on. The kernel, os20, os25, the loader and
`ap_core.sof` are the same files as in 0.9.9.

Extract `openfpgaOS-SDK-v0.9.10.zip` to the SD-card root and merge the
folders. Install the whole ZIP: the kernel and the images belong together.
Each image carries the boot code from the same firmware build as `os.bin`, so
don't mix them with files from an older SDK.

## Changes

- **os30 is the Half-Life profile.** `runtime/pocket/os30.rbf_r` adds the
  Half-Life GPU extensions: alpha test and blending, fog, polygon offset,
  wide geometry, indexed vertex fetch and the extended fragment pipeline, plus
  faster file loading (CRAM0 burst reads). It keeps hardware vertex
  triangles (`OF_HW_GPU_VERT_TRI`), truecolor spans, perspective span groups
  in truecolor, the clip-space vertex cache and the hardware mixer.
- **What os30 no longer has.** The texel*C+D colour combiner
  (`OF_HW_GPU_COMBINE`), the N64-style VI output filter, depth prefetch and
  early-Z capture, spans that write 8-bit pixels (every span writes RGB565),
  the 0x4B colour-index triangle and texture mirroring. Gate on
  `of_has_feature()` as always; code that assumed these on os30 needs an
  update.
- **Affected titles.** Quake2 and SM64 (os30 only) and Quake's os30 menu
  entry relied on parts of the previous os30; they are being updated for this
  image. Until then, keep their 0.9.9 runtime.
- **The `openfpgaOS3D` demo core needs no change.** Its `triangles` demo
  uses only features this image keeps: the 0x4A surface state with the 0x4E
  RGB565 vertex triangle (`OF_HW_GPU_VERT_TRI` and `OF_HW_GPU_VCOLOR`),
  perspective, the z-buffer and fast texture memory. In a simulator model of
  this image it renders the same pixels as on a model of the previous os30.
  Without the VI filter its picture on the LCD is sharper.
- **`triangles` HUD fix.** The HUD text now updates. The demo re-uploaded the
  HUD texture without flushing the GPU texture cache, so on cores with fast
  texture memory (every os30 so far) the HUD kept the text of its first frame.
  The B, R and T glyphs are also fixed.
- The previous os30 can still be built from openfpgaOS with
  `make build VARIANT=os30 OS30_CLASSIC=1`; it is not shipped.

## Timing

| Image | Seed | Setup at 95 MHz | Worst hold |
| --- | ---: | ---: | ---: |
| os20 | 33 | -0.024 ns | +0.023 ns |
| os25 | 9 | +0.065 ns | +0.061 ns |
| os30 | 36 | +0.007 ns | +0.098 ns |

os20 misses by 24 ps on one path inside its dual-issue CPU, at the slow
85 °C corner only. os30 uses 17,955 of 18,480 ALMs and 299 of 308 RAM blocks;
1 of 40 seeds closes at 95 MHz.

## Release validation

- os30 is built from openfpgaOS 0d04f03 (core 0.9.7). Its boot code comes
  from a firmware rebuild that reproduces this `os.bin` byte for byte; the
  same seed with the Half-Life port's older boot code gives identical timing.
- The os30 GPU acceptance suite with this image's options: 110 pass, and the
  58 failures are exactly the listed cases that use the features above.
- The Half-Life port qualifies on this profile: RTL pixel tests (1,203
  triangle cases, 7.86 million fragment-math cases) and a 103-map simulated
  campaign.
- **Not yet run on a Pocket** with this kernel; the Half-Life image with the
  0.9.7 kernel has been played on hardware.
- Every runtime manifest checksum matches.

## Runtime identity

| Artifact | SHA-256 |
| --- | --- |
| `os.bin` | `56ba596b877cc28a249e41cacb3f5ee01a637217ea8a0c6e1fc3394916c94dd7` |
| `os20.rbf_r` | `05c9daceea2c9ae586d6fdfdb90ce6dc8c2fca777a546158458f27ff95366a7f` |
| `os25.rbf_r` | `880bcb64b88e99123be07565e0cda9a1bec8c8ccb66e0658770591a92a393c80` |
| `os30.rbf_r` | `97e8560c619dcf3c8800841b61f8d032ea022a10d8c6b315519d112fcb933523` |
| `loader.bin` | `fc1f8d37eb0fb322006b4428f0b59d2801c9b74978bd3f24103f5f9bbfca3c99` |
