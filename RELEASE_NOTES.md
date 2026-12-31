# openfpgaOS SDK for Analogue Pocket v1.3.0

This release brings wireless controllers through a ChisLink, and playing together
over Wi-Fi, a link cable or GBA wireless adapters. It ships OS 1.3.0 and openfpgaOS core 1.3.0.

Extract `openfpgaOS-SDK-v1.3.0.zip` to the SD-card root and merge the folders.
Existing game ELFs run without a rebuild.

## Changes

- **Wireless controller through a ChisLink:** with a ChisLink in the link port, one Xbox Wireless Controller works as player 1, without the dock. Programs that read player 1 need no change.
- **Playing together through the link port, three ways:** over Wi-Fi with a ChisLink, over a Game Boy Advance link cable (two Pockets), or with a Game Boy Advance Wireless Adapter on every Pocket (two to four). Programs send and receive UDP packets with the new `of_udp.h`, and it is the same for all three. Diablo, Quake and Quake II use it and let you choose in their menus.
- **The link port at the start:** the OS shows what it found there, WIFI for a ChisLink and LINK for a cable or an adapter. LINK? means a cable without an answer.
- **Our own firmware for the ChisLink**, optional: it keeps Wi-Fi and controller connected at the same time, and the OS talks to it faster. It is in the [core release](https://github.com/openfpgaOS/openfpgaCore/releases/tag/openfpgaos-pocket-v1.3.0).
- **More memory for programs:** a program that runs out of memory gets part of the OS's file cache. Programs can also mark data the OS may throw away, with the new `of_mem.h`.
- **New headers:** `of_udp.h` and `of_mem.h`. `of_get_version()` and
  `of_get_caps()->os_version` report 1.3.0.
- Clocks and speed of the three images are those of 1.2.0.
- **MiSTer is unchanged.** The MiSTer core and its `os.bin` are the SDK
  0.9.10 files.

## Please note

- **Tested on a Pocket so far:** this OS, with Diablo, Quake and Quake II and their images, was played on real Pockets and worked, including online Quake through a ChisLink with the wireless controller. Only three Pockets were at hand, so four players over wireless adapters have only run in a simulator. The other games, the os20 image of ScummVM and the os25 image have not been tried on a Pocket with this OS yet; they have only run in a simulator.
- Only Xbox Wireless Controllers with Bluetooth, one at a time, and no rumble. After the start it can take 30 seconds until the controller connects. The controller needs the ChisLink, so it does not work together with a cable or an adapter.
- Link cable and wireless adapter work in the os30 image and in the os20 image of Diablo. The os25 image and the os20 image of ScummVM only have the ChisLink.
- The memory settings were measured on only one Analogue Pocket, at 158.3 MHz; at 160 MHz they have not been measured separately. All paths inside the FPGA pass timing, but the memory connections miss the calculated worst-case timing, as they already did in 1.2.0, so some units may not run reliably at this speed. If you see crashes, picture errors or a program that doesn't start, go back to [SDK 1.1.0](https://github.com/openfpgaOS/openfpgaSDK/releases/tag/sdk-v1.1.0), which uses slower memory: extract its whole ZIP over this one, and please open an issue.

## Timing

| Image | CPU and GPU / SDRAM | Seed | Setup | Worst hold |
| --- | --- | ---: | ---: | ---: |
| os20 | 95 / 158.3 MHz | 67 | +0.307 ns | +0.049 ns |
| os25 | 100 / 160 MHz | 3 | +0.072 ns | +0.065 ns |
| os30 | 95 / 158.3 MHz | 4 | +0.162 ns | +0.082 ns |

These figures cover every path inside the FPGA. The SDRAM pins cannot be
signed off on paper at these speeds, so the timing report shows them as failed.
Clock phase and read point come from a 61 minute memory test on one Pocket at
158.3 MHz, where 33 of 48 clock phases had no errors.

## Runtime identity

| Artifact | SHA-256 |
| --- | --- |
| `os.bin` | `7638b2cc816420bd527aea4e8a13fd0052d8b5276a3e3fc544b0dc29c4a9d7af` |
| `os20.rbf_r` | `ca75072e3922637749c0d19e2324798370e0608114ffa34a6f899399684fd118` |
| `os25.rbf_r` | `c10c7cb53e8ceab1d2d73e5103c698960eb62379e4757af9d53b760061037e20` |
| `os30.rbf_r` | `24cd35b7aa0e9c88f77348fbe7d60587f60917361ca8864420be4d547ce94cb3` |
| `loader.bin` | `fc1f8d37eb0fb322006b4428f0b59d2801c9b74978bd3f24103f5f9bbfca3c99` |
| `ap_core.sof` | `b7d355640d61e5b77c95a962a3b98d48996ee78cbcdf9420934f5f0af972246b` |
