# openfpgaOS SDK for Analogue Pocket v1.1.1

This release makes every Pocket image faster. The SDRAM runs at 158.3 MHz on
os20 and os30 and at 160 MHz on os25, instead of 142.5 MHz, and os25 runs its
CPU and GPU at 100 MHz instead of 95 MHz. It ships OS 1.1.1 and openfpgaOS core
1.1.1.

Extract `openfpgaOS-SDK-v1.1.1.zip` to the SD-card root and merge the
folders. Install the whole ZIP: the kernel and the images belong together.
Each image carries the boot code from the same firmware build as `os.bin`, so
don't mix them with files from an older SDK. Existing game ELFs run without a
rebuild.

**The memory settings were measured on only one Analogue Pocket.** The memory
connections miss the calculated worst-case timing, as they already did in 1.1.0,
so some units may not run reliably at this speed. If you see crashes, picture
errors or a program that doesn't start, go back to
[SDK 1.1.0](https://github.com/openfpgaOS/openfpgaSDK/releases/tag/sdk-v1.1.0):
extract its whole ZIP over this one, and please open an issue.

## Changes

- **Faster SDRAM** on all three images, with fewer waiting clocks between
  accesses.
- **os25 at 100 MHz.** Programs that read `of_get_caps()->cpu_freq_hz` need no
  change.
- **Faster branches** on os25 and os30: a branch that needs loaded data no
  longer waits for the load.
- **Faster os30 GPU.** Rows and small triangles overlap, and vertices are read
  ahead. The pictures are the same.
- **Texture filter for os30.** A dithered filter for 3D rows, off until a program
  turns it on with bit 1 of GPU register `0x38`. `of_gpu.h` keeps the bit when
  the texture route changes; other cores ignore it.
- **Version 1.1.1.** `of_get_version()` and `of_get_caps()->os_version`
  report 1.1.1.
- **MiSTer is unchanged.** The MiSTer core and its `os.bin` are the SDK
  0.9.10 files.

## Timing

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
| `os.bin` | `1f75fdffeb977e6a37077c50bfc80428f60c1ad389d3c98e609ff1fb820f4a14` |
| `os20.rbf_r` | `e6d9749a030c8d464da464f36be7125514f6aa26882f65a1b968f880ce0c9ff4` |
| `os25.rbf_r` | `3c64d9dea52a7fe4e5ca6f1a058133811c750adaa81464b2e7d139bb9886abe2` |
| `os30.rbf_r` | `afb3be0d82c2b27d99543e3ec52b4c96ecb8e9d1d4956c40b3a9a64e52397c6d` |
| `loader.bin` | `fc1f8d37eb0fb322006b4428f0b59d2801c9b74978bd3f24103f5f9bbfca3c99` |
| `ap_core.sof` | `9502832735b5ca1ca324b9f14bbed4c212a2a1bfdb914ce56e8c182bc1dce876` |
