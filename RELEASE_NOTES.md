# openfpgaOS SDK for Analogue Pocket v1.1.0

This release makes the memory of every Pocket image faster: the SDRAM runs at
142.5 MHz instead of 95 MHz, the CPUs wait less for it, and the os30 GPU
draws faster. CPU and GPU stay at 95 MHz. It ships OS 1.1.0 and openfpgaOS
core 1.1.0.

Extract `openfpgaOS-SDK-v1.1.0.zip` to the SD-card root and merge the
folders. Install the whole ZIP: the kernel and the images belong together.
Each image carries the boot code from the same firmware build as `os.bin`, so
don't mix them with files from an older SDK. Existing game ELFs run without a
rebuild, with one exception: a program that sets the fog bit of the fragment
state (see below).

**The new memory speed has only been tested on one Analogue Pocket.** The
memory connections miss the calculated worst-case timing at 142.5 MHz, so some
units may not run reliably at it. If you see crashes, picture errors or a
program that doesn't start, go back to
[SDK 1.0.0](https://github.com/openfpgaOS/openfpgaSDK/releases/tag/sdk-v1.0.0):
extract its whole ZIP over this one, and please open an issue.

## Changes

- **SDRAM at 142.5 MHz** on os20, os25 and os30.
- **Faster CPUs.** Cache misses deliver the word the program waits for first,
  stores no longer read the line before they write it, and branch prediction
  and division are quicker.
- **Faster os30 GPU.** It waits less for SDRAM and texture memory.
  `of_gpu_clear_rect_flags()` can mark a depth clear as used by the GPU only,
  which then costs one bit per line. The feature set is unchanged: gate on
  `of_has_feature()` as before.
- **Fog bit of the os30 fragment state.** The os30 image has no distance fog
  and used to ignore control bit 6 of command `0x60`. With GPU status bit 22
  set, that bit now mixes a constant colour over every pixel. Programs must
  not set it for fog on such an image. Half-Life before 0.6.0 does, so it needs
  0.6.0 with this image.
- **Clocks on the boot screen.** The Clock line shows CPU and memory, for
  example `95/142.5 MHz`.
- **Faster double arithmetic.** Programs get it when they are built again.
  The results are the same bit for bit.
- **Placed functions and data.** The make variables `FUNC_ORDER` and
  `DATA_PLACES` name a file with the functions or arrays that should not push
  each other out of the caches. Without them nothing changes.
- **GPU work queued ahead.** `of_gpu_queue_frame_async()`,
  `of_gpu_queue_mark()` and `of_gpu_queue_drain_to()` let a program start the
  next frame while the GPU still draws the last one.
- **Version 1.1.0.** `of_get_version()` and `of_get_caps()->os_version`
  report 1.1.0.
- **MiSTer is unchanged.** The MiSTer core and its `os.bin` are the SDK
  0.9.10 files.

## Timing

| Image | Seed | Setup | Worst hold |
| --- | ---: | ---: | ---: |
| os20 | 31 | +0.017 ns | +0.038 ns |
| os25 | 31 | +0.173 ns | +0.015 ns |
| os30 | 1 | +0.135 ns | +0.094 ns |

These figures cover every path inside the FPGA. The SDRAM pins cannot be
signed off on paper at 142.5 MHz, so the timing report shows them as failed.
Clock phase and read point come from a 30 minute memory test on one Pocket,
where 29 of 48 clock phases had no errors.

## Runtime identity

| Artifact | SHA-256 |
| --- | --- |
| `os.bin` | `1eb00b5ba253c25411d335ca85e8970635032f865d7f92ac1f2816c4eac914c6` |
| `os20.rbf_r` | `c4c59ea75842b3c2a6bb3e949eb3aba2bbd21ff6f1289415197d8a562538e160` |
| `os25.rbf_r` | `0faed65d6120723f5a6e5dd956c80ede0c6c1df67d9cf9276b193beb588ebd1f` |
| `os30.rbf_r` | `ace53fa3e6c93e3265ae5ddfb5b82cea79cc4f79dd436407596c33a42dcc3b0e` |
| `loader.bin` | `fc1f8d37eb0fb322006b4428f0b59d2801c9b74978bd3f24103f5f9bbfca3c99` |
| `ap_core.sof` | `dba2bad4ab84d300e46b27e92cb1373c3819c5a1cfd8452302eb982d0b041c74` |
