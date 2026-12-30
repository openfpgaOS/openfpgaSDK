# openfpgaOS SDK for Analogue Pocket v1.2.0

This release brings a new os30 core with a bilinear texture filter, and an OS
that starts programs sooner. It ships OS 1.2.0 and openfpgaOS core 1.2.0.

Extract `openfpgaOS-SDK-v1.2.0.zip` to the SD-card root and merge the folders.
Existing game ELFs run without a rebuild.

## Changes

- **Smoother textures on os30:** the GPU's texture filter is now bilinear and blends four neighbouring texels. Colours of shaded surfaces are dithered, so gradients show fewer steps. Programs that already turn the filter on use it without a rebuild.
- **One os30 image** for Quake II, Half-Life and Super Mario 64. It includes the faster see-through surfaces that only the Quake II image had.
- **Programs start sooner:** 0.8 to 1.4 seconds in simulation, depending on the program.
- **Keyboard and mouse in the dock** work in any USB port. One known problem: an Apple keyboard and a Razer mouse did not work together.
- **Analogizer, os30 only:** VGA video, and one PlayStation controller or a PS/2 keyboard and mouse. The settings are in the core's menu.
- **The os20 and os25 images are the files of 1.1.2.** Clocks are the same for all
  three images.
- **Version 1.2.0.** `of_get_version()` and `of_get_caps()->os_version`
  report 1.2.0. Apart from the version, the API headers are those of 1.1.2.
- **MiSTer is unchanged.** The MiSTer core and its `os.bin` are the SDK
  0.9.10 files.

## Please note

The memory settings were measured on only one Analogue Pocket, at 158.3 MHz; at 160 MHz they have not been measured separately. All paths inside the FPGA pass timing, but the memory connections miss the calculated worst-case timing, as they already did in 1.1.2, so some units may not run reliably at this speed. If you see crashes, picture errors or a program that doesn't start, go back to
[SDK 1.1.0](https://github.com/openfpgaOS/openfpgaSDK/releases/tag/sdk-v1.1.0),
which uses slower memory: extract its whole ZIP over this one, and please open
an issue.

The os30 image and this OS, apart from its version number, have been played on one
Pocket with Quake II, Half-Life and Super Mario 64. os20 and os25 with the new OS
have only been tested in a simulator.

## Timing

| Image | CPU and GPU / SDRAM | Seed | Setup | Worst hold |
| --- | --- | ---: | ---: | ---: |
| os20 | 95 / 158.3 MHz | 67 | +0.045 ns | +0.022 ns |
| os25 | 100 / 160 MHz | 37 | +0.008 ns | +0.092 ns |
| os30 | 95 / 158.3 MHz | 1 | +0.174 ns | +0.018 ns |

These figures cover every path inside the FPGA. The SDRAM pins cannot be
signed off on paper at these speeds, so the timing report shows them as failed.
Clock phase and read point come from a 61 minute memory test on one Pocket at
158.3 MHz, where 33 of 48 clock phases had no errors.

## Runtime identity

| Artifact | SHA-256 |
| --- | --- |
| `os.bin` | `bfda69a6642678c21a99244e2a42e93977ff8f747dc1a34e4df2b4da2633fefe` |
| `os20.rbf_r` | `ac0d2d9401d67b447bda17fa462b1b60b39233844f30ee56cd9d3b591c07e073` |
| `os25.rbf_r` | `f938192cb5bff728291a0ea25d53f0f60f278447fe6e5b6ce7169fce7e53acf0` |
| `os30.rbf_r` | `ad986f8df48e4d2cd066e87296e7baa04a462a4e1021e318549363e858934072` |
| `loader.bin` | `fc1f8d37eb0fb322006b4428f0b59d2801c9b74978bd3f24103f5f9bbfca3c99` |
| `ap_core.sof` | `5c694384192d5caceae58fc61a2714fba2d4de9d87a251897478cc855db6f4c5` |
