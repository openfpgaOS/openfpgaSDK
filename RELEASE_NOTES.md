# openfpgaOS SDK for Analogue Pocket v0.9.8

This release replaces the os25 FPGA image. The kernel, the os20 image, the
headers, the SDK sources and the demo programs are unchanged from 0.9.7, so
applications do not need to be rebuilt.

Extract `openfpgaOS-SDK-v0.9.8.zip` to the SD-card root and merge the
folders. Install the whole ZIP: the kernel, the core and the demo ELFs
belong together.

## Changes

- New os25 core (openfpgaOS 9413095). The CPU goes first at the SDRAM while
  the GPU's command queue is short, but never twice in a row while something
  else waits. In a simulated os25 system running Doom II with the released
  Doom 1.2.3 executable, demo1 takes 2.7% and demo3 4.1% fewer cycles per
  frame, with identical pictures.
- `runtime/pocket/ap_core.sof` (used by `make debug`) is the new os25 fit.

## Known timing limitation

Both images are configured at 100 MHz and do not close main-clock setup
timing; they are overclocked builds.

| Image | Seed | Setup at 100 MHz | Worst hold |
| --- | ---: | ---: | ---: |
| os20 | 18 | -0.734 ns | +0.071 ns |
| os25 | 15 | -0.381 ns | +0.024 ns |

## Release validation

- The os25 image is built from openfpgaOS 9413095. A clean build reproduces
  it bit for bit.
- The image and kernel were played on a Pocket with the demo bundle and with
  Doom, Duke3D, Quake, Wolfenstein, Heretic and Hexen. Frame rate was not
  measured and no long-session soak was made.
- Every runtime manifest checksum matches, and the release-packaging
  regression checks pass.

If 0.9.8 is less stable than 0.9.7 on your Pocket, reinstall 0.9.7 and
report it.

## Runtime identity

| Artifact | SHA-256 |
| --- | --- |
| `os.bin` | `103c8c0ac122c8b9a21b1c4f6da3075ed3ec0f1fb20ee30948e0bce65a5d8b57` |
| `os25.rbf_r` | `0c08952d49284f0a123c13223f50372ff7f8f5b627110724ca6c3c79d7a420ae` |
| `os20.rbf_r` | `71ae8aaf9308fb8296b963086c2a891f3b19bfffbe143075cea08eb65de6cb7f` |
| `loader.bin` | `fc1f8d37eb0fb322006b4428f0b59d2801c9b74978bd3f24103f5f9bbfca3c99` |
