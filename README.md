# Sega CD BIOS

> [!WARNING]
> **Early preview — playtesters wanted**
>
> This boots and appears to run well, but hasn’t been fully tested.
>
> Build from source or [join RAID](https://discord.gg/Ad9BwSzctP) to request a playtest build.

Run the Sega CD's own start-up system on PC: the boot screen, the CD player
control panel and the backup-memory manager, natively compiled from your
original BIOS. No disc is needed.

<table>
  <tr>
    <td width="33%" align="center">
      <img src="docs/screenshots/boot-screen.png" width="300" alt="The Sega CD boot screen with the SEGA logo over the Earth">
      <br><strong>Boot screen</strong><br>The original start-up animation.
    </td>
    <td width="33%" align="center">
      <img src="docs/screenshots/cd-player.png" width="300" alt="The Sega CD control panel with track, time and transport buttons">
      <br><strong>CD player</strong><br>The built-in control panel.
    </td>
    <td width="33%" align="center">
      <img src="docs/screenshots/memory-manager.png" width="300" alt="The backup memory manager menu">
      <br><strong>Memory manager</strong><br>Format, erase and copy backup saves.
    </td>
  </tr>
</table>

## Features

| Available | Feature | What it adds |
|:---------:|---------|--------------|
| &#9745; | **Native BIOS** | The BIOS menus are compiled to run natively on your PC. |
| &#9745; | **Backup memory** | The console's built-in save memory is kept between sessions, so formatting and copying persist. |
| &#9745; | **Launcher** | Choose your BIOS once; the launcher remembers it. Controls, audio and display settings are in the launcher. |
| &#9745; | **Controllers** | Keyboard or game controller, with remappable buttons. |

## Getting started

Build from source. You need your own
Sega CD BIOS (see [Which BIOS?](#which-bios)); it is never included here.

1. Install Git, Python 3.10 or later, CMake 3.24 or later and Ninja. On Windows,
   use the MSYS2 MinGW-w64 toolchain (GCC/G++) and make sure it is on `PATH`.
2. Clone with submodules:

   ```sh
   git clone --recurse-submodules https://github.com/mstan/SegaCDBIOSRecomp.git
   cd SegaCDBIOSRecomp
   ```

3. Build, pointing at your BIOS file and a build folder of your choice:

   ```sh
   python external/segacdrecomp/external/segagenesisrecomp/tools/build_title.py \
     --title . --rom /path/to/your-bios.bin --build-dir /path/to/build/game \
     --profile release --jobs 4
   ```

4. Run `runtime/SegaCDBIOS` (`SegaCDBIOS.exe` on Windows) from the build folder.
   Select your BIOS in the launcher if asked, then choose **Play**.

## Which BIOS?

The supported BIOS is the US Model 1 Sega CD, version 1.10 (128 KiB). The
launcher checks the file and tells you if it is a different one.

| BIOS | SHA-256 | SHA-1 | CRC32 |
|---|---|---|---|
| Sega CD, US Model 1, v1.10 | `807384678ef259494d943eddb6954dfc7069693d0dde0c424e2028488d88e81a` | `f4f315adcef9b8feb0364c21ab7f0eaf5457f3ed` | `C6D10268` |

Other models and regions are not supported yet.

## Controls

| Sega CD pad | Keyboard |
|---|---|
| D-pad | Arrow keys |
| A / B / C | Z / X / C |
| Start | Enter |

Esc (or F1) opens the in-game menu. Controllers work out of the box, and every
button can be remapped in the launcher's **Controls** screen.

## Reporting problems

[Open an issue](https://github.com/mstan/SegaCDBIOSRecomp/issues) describing
what you did and what went wrong, with your operating system and the build
command you used. Do not attach your BIOS file.

<details>
<summary>Building and technical details</summary>

### Build profiles

`--profile release` builds the optimized app. `--profile quick` (the default)
builds faster and is meant for development. Builds are incremental; reuse the
same build folder. The compiler cache goes next to the build folder by default
(`--cache-dir` chooses another location).

### How it works

The BIOS's 68000 code is translated to C in your build folder and compiled into
the app. The shared [Sega CD engine](https://github.com/mstan/segacdrecomp)
supplies the console hardware (both CPUs, the CD drive, sound and graphics), and
[recomp-ui](https://github.com/RetroPortingToolKit/recomp-ui) supplies the
launcher.

This repository holds only the title description (`title.json`), a small spec
file and the launcher artwork. The BIOS, the generated code and the built app
stay in your build folder and are never committed.

### Repository layout

| Path | Purpose |
|------|---------|
| `title.json` | Title description: supported BIOS, artwork and app name. |
| `game/` | The BIOS program description used by the build. |
| `boxart.png` | Launcher artwork (see [docs/ARTWORK.md](docs/ARTWORK.md)). |
| `external/segacdrecomp` | The shared Sega CD engine (submodule). |
| `external/recomp-ui` | The shared launcher (submodule). |

</details>

## License

This repository contains title data and artwork. The Sega CD engine, its
dependencies and the launcher keep their own licenses; see the
[segacdrecomp](https://github.com/mstan/segacdrecomp) and
[recomp-ui](https://github.com/RetroPortingToolKit/recomp-ui) repositories.
Artwork credits are in [docs/ARTWORK.md](docs/ARTWORK.md).

The Sega CD BIOS is not included and is not licensed for redistribution.
Sega CD and SEGA are trademarks of SEGA.

---

<p align="center">
  <sub><b>R.A.I.D. — Retro AI Development</b> · a Discord for AI-assisted retro reverse-engineering, decomp &amp; recomp</sub>
</p>

<p align="center">
  <a href="https://discord.gg/Ad9BwSzctP"><img src=".github/raid-discord.png" alt="Join the Retro AI Development (R.A.I.D.) Discord" width="200"></a>
</p>
