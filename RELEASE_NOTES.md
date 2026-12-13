# openfpgaOS SDK for Analogue Pocket v1.0.0

This release makes every Pocket image faster and timing-clean at 95 MHz.
It ships OS 1.0.0 and openfpgaOS core 1.0.0. All three images (os20, os25
and os30) now carry the optimized CPU/GPU profile and a cached audio mixer,
and all three pass every timing check. The kernel counts displayed frames
correctly and lets apps mark sound effects for the mixer's read-ahead cache.

Extract `openfpgaOS-SDK-v1.0.0.zip` to the SD-card root and merge the
folders. Install the whole ZIP: the kernel and the images belong together.
Each image carries the boot code from the same firmware build as `os.bin`, so
don't mix them with files from an older SDK. Rebuild or reinstall each game
with its 1.0 release; older game ELFs still run on this kernel.

## Changes

- **Optimized CPU and GPU on every image.** os20 and os25 use per-CPU timing
  changes to the VexiiRiscv core plus GPU write-queue and texture timing
  work; os30 adds two-word blend reads, M10K texture queues, masked GPU
  bursts and the depth sampling changes. The feature set of each image is
  unchanged: gate on `of_has_feature()` as before.
- **Cached audio mixer.** Each voice keeps one 32-byte line of PCM for
  samples marked immutable, so many simultaneous notes or effects read SDRAM
  far less often. The boot SoundFont (`bank.ofsf`) is marked automatically,
  so MIDI uses the cache with no app changes. All 32 voices, interpolation,
  ramps, loops and groups are unchanged.
- **New mixer calls.** `of_mixer_publish_immutable_pcm()` and
  `of_mixer_alloc_immutable_for_group_h()` let a game put its own long-lived
  sound effects in the cache. On older kernels both fall back to the plain
  path. Streams and live-updated PCM must keep using the ordinary allocator.
  See the Audio Mixer section of the README.
- **Faster stereo streams.** The stream producer copies aligned sample pairs
  directly: 5 instructions per aligned pair and 8 per halfword-aligned pair,
  down from 12.
- **Frame accounting.** The video HAL now counts a displayed buffer when its
  successor is already queued, credits a poll before a delayed interrupt
  once and publishes CPU flip metadata atomically. An FPS counter that reads
  the OS presentation count can show a higher number with no change in the
  frames actually drawn.
- **Version 1.0.0.** `of_get_version()` and `of_get_caps()->os_version`
  report 1.0.0. Checks such as `of_get_version() >= OF_VERSION(0,9,1)` keep
  working.
- **MiSTer is unchanged.** The MiSTer core and its `os.bin` are the SDK
  0.9.10 files.

## Timing

| Image | Seed | Setup at 95 MHz | Worst hold |
| --- | ---: | ---: | ---: |
| os20 | 77 | +0.028 ns | +0.025 ns |
| os25 | 14 | +0.115 ns | +0.025 ns |
| os30 | 46 | +0.070 ns | +0.021 ns |

Every setup, hold, recovery, removal and minimum pulse width check passes at
every corner (128 checks for os20 and os25, 144 for os30). The seeds came
from sweeps of 77 os20, 2 os25 and 22 os30 placements with this profile.

## Release validation

- The images are built from openfpgaOS 07c39cc (core 1.0.0) with
  `make build VARIANT=<v> <V>_OPTIMIZED=1 AUDIO_BANK=1 QPROCS=4`. The
  generated projects match the fits assignment for assignment.
- The OS 1.0.0 link keeps the boot code of the build before the version
  change byte for byte (`firmware.mif` 6d770f95), and that build reproduces
  the tested kernel exactly.
- Mixer, stream, presentation and memory-contention host and RTL tests pass;
  simulated audio output matches the uncached mixer frame for frame.
- **Not yet run on a Pocket** with this exact kernel and these seeds. A test
  card runs the kernel built just before the version change with os25 seed
  14 and earlier os20 and os30 seeds of this profile.
- Every runtime manifest checksum matches.

## Runtime identity

| Artifact | SHA-256 |
| --- | --- |
| `os.bin` | `519242ad52fdfd696f4dfc962d204dceea579a077f426ae3dbca7d55abfb8e59` |
| `os20.rbf_r` | `687b3765ecb3e080c69f5a28b8ded272d7a9a4f41bc8e608e30424d09fab95e9` |
| `os25.rbf_r` | `e311f5501df325c598926ce07fd13fbefeb18fb77f1599f2520b2afb0c9e4c28` |
| `os30.rbf_r` | `4c55f9c3fe5076ea813d864a899356ff1fc9f8da19bfebb17f20b545a1dffb18` |
| `loader.bin` | `fc1f8d37eb0fb322006b4428f0b59d2801c9b74978bd3f24103f5f9bbfca3c99` |
| `ap_core.sof` | `6ee31bd8c9c6c406c06652f4940cfb60ba1e4fc20abd5c3b12a2f5a2385a3364` |
