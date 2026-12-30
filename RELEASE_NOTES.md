# openfpgaOS SDK for Analogue Pocket v1.1.2

This release fixes a memory problem in the OS that stopped Quake II when a new
level loaded. It ships OS 1.1.2 and openfpgaOS core 1.1.2. Clocks and speed are
those of 1.1.1.

Extract `openfpgaOS-SDK-v1.1.2.zip` to the SD-card root and merge the
folders. Install the whole ZIP: the kernel and the images belong together, and
`os.bin` 1.1.2 does not run with the images of 1.1.1. Existing game ELFs run
without a rebuild.

**The memory settings were measured on only one Analogue Pocket.** The memory
connections miss the calculated worst-case timing, as they already did in 1.1.1,
so some units may not run reliably at this speed. If you see crashes, picture
errors or a program that doesn't start, go back to
[SDK 1.1.0](https://github.com/openfpgaOS/openfpgaSDK/releases/tag/sdk-v1.1.0),
which uses slower memory: extract its whole ZIP over this one, and please open
an issue.

## Changes

- **Memory allocation:** the OS keeps large blocks (2 MB and more) apart from
  small ones, so the space of a level that was freed stays in one piece. Before, a
  program could fail to get a large block although enough memory was free.
- **Core images and `os.bin` are checked against each other.** A pair that does
  not belong together now shows "OS AND CORE DO NOT MATCH" instead of crashing.
  The boot code in the images no longer depends on where things are in the OS,
  so later OS updates can come without new images.
- **Faster copies** when source or target is not aligned to four bytes, which
  shortens loading.
- **`OF_SVC_HAS(field)`** in `of_services.h` tells whether the running OS has a
  service entry. Use it before calling an entry that older versions lack.
- **Version 1.1.2.** `of_get_version()` and `of_get_caps()->os_version`
  report 1.1.2.
- **MiSTer is unchanged.** The MiSTer core and its `os.bin` are the SDK
  0.9.10 files.

## Timing

The images are the layouts of 1.1.1 with new boot code, so the figures are the
same.

| Image | CPU and GPU / SDRAM | Seed | Setup | Worst hold |
| --- | --- | ---: | ---: | ---: |
| os20 | 95 / 158.3 MHz | 67 | +0.045 ns | +0.022 ns |
| os25 | 100 / 160 MHz | 37 | +0.008 ns | +0.092 ns |
| os30 | 95 / 158.3 MHz | 6 | +0.085 ns | +0.045 ns |

These figures cover every path inside the FPGA. The SDRAM pins cannot be
signed off on paper at these speeds, so the timing report shows them as failed.
Clock phase and read point come from a 61 minute memory test on one Pocket at
158.3 MHz, where 33 of 48 clock phases had no errors. At 160 MHz the same
settings are used; they were not measured separately.

## Runtime identity

| Artifact | SHA-256 |
| --- | --- |
| `os.bin` | `0d2e01714597a0ce8e2ce85a0b98249277436ae37e11f1372e784389ecd12a52` |
| `os20.rbf_r` | `ac0d2d9401d67b447bda17fa462b1b60b39233844f30ee56cd9d3b591c07e073` |
| `os25.rbf_r` | `f938192cb5bff728291a0ea25d53f0f60f278447fe6e5b6ce7169fce7e53acf0` |
| `os30.rbf_r` | `6262f23e23c1b167261fe56f9652a720e94af48b1435a6f3a9e6f2275ef6f00a` |
| `loader.bin` | `fc1f8d37eb0fb322006b4428f0b59d2801c9b74978bd3f24103f5f9bbfca3c99` |
| `ap_core.sof` | `5c694384192d5caceae58fc61a2714fba2d4de9d87a251897478cc855db6f4c5` |
