# openfpgaOS SDK for Analogue Pocket v0.9.9

This release runs all three Pocket FPGA images at 95 MHz, brings the os30
image back, and ships a new kernel. Applications built with 0.9.8 run
unchanged. Rebuild GPU applications to pick up the `of_gpu_init()` change
below.

Extract `openfpgaOS-SDK-v0.9.9.zip` to the SD-card root and merge the
folders. Install the whole ZIP: the kernel, the cores and the demo ELFs
belong together. Each image carries the boot code from the same firmware
build as `os.bin`, so don't mix them with files from an older SDK.

## Changes

- **95 MHz.** The os20, os25 and os30 images run the CPU, GPU and SDRAM at
  95 MHz instead of 100 MHz. os25 and os30 now close timing; at 100 MHz no
  image did. The kernel reads the clock from the image and derives its
  timers from it. Applications get it from `of_get_caps()->cpu_freq_hz`
  (95,000,000) and must not assume 100 MHz. CPU, GPU and memory throughput
  is up to 5% lower than 0.9.8's 100 MHz images.
- **os30 is back.** `runtime/pocket/os30.rbf_r` is built for this kernel,
  so `make package CORE=sdk` bundles the `openfpgaOS3D` demo core and the
  `triangles` demo again. `scripts/customize.sh --variant os30` works for
  custom cores.
- **Picture position.** The first two columns of every line are no longer
  black, and the last two source columns are no longer cut off. All three
  images have the fix.
- **Kernel.** `of_gpu_init()` and the boot code wait (bounded) for the GPU
  to go idle before resetting it; resetting a busy GPU could hang it or
  block the CPU's memory access. Saves and background file reads no longer
  take the same memory chip at the same time, which could lose the rest of
  a read in flight.
- `src/sdk/include/of_gpu.h` carries the `of_gpu_init()` change.
- `runtime/pocket/ap_core.sof` (used by `make debug`) is the new os25 fit.

## Timing

| Image | Seed | Setup at 95 MHz | Worst hold |
| --- | ---: | ---: | ---: |
| os20 | 33 | -0.024 ns | +0.023 ns |
| os25 | 9 | +0.065 ns | +0.061 ns |
| os30 | 7 | +0.180 ns | +0.095 ns |

os20 misses by 24 ps on one path inside its dual-issue CPU, at the slow
85 °C corner only (+0.123 ns at the slow 0 °C corner). None of 96 seeds
closes it at 95 MHz.

## Release validation

- All three images are built from openfpgaOS 2b1934e with the kernel in
  this SDK. Clean rebuilds of os25 and os30 reproduce the selected images
  bit for bit; the os20 rebuild reproduces seed 33's timing.
- The os30 GPU acceptance suite passes 169/169 with the timing-only GPU
  options this image uses. The scanout tests pass, including a new test of
  the picture's horizontal position.
- **Not yet run on a Pocket.** Neither the images nor the kernel have been
  played on hardware for this release.
- Every runtime manifest checksum matches, and the release-packaging
  regression checks pass.

If 0.9.9 is less stable than 0.9.8 on your Pocket, reinstall 0.9.8 and
report it.

## Runtime identity

| Artifact | SHA-256 |
| --- | --- |
| `os.bin` | `56ba596b877cc28a249e41cacb3f5ee01a637217ea8a0c6e1fc3394916c94dd7` |
| `os20.rbf_r` | `05c9daceea2c9ae586d6fdfdb90ce6dc8c2fca777a546158458f27ff95366a7f` |
| `os25.rbf_r` | `880bcb64b88e99123be07565e0cda9a1bec8c8ccb66e0658770591a92a393c80` |
| `os30.rbf_r` | `80c1a845218bb531f2d8aed583761944c6f93373e3319c7cc667dc90d231d762` |
| `loader.bin` | `fc1f8d37eb0fb322006b4428f0b59d2801c9b74978bd3f24103f5f9bbfca3c99` |
