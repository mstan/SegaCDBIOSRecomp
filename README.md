# Sega CD BIOS

This title runs an original Sega CD BIOS through the shared Sega CD machine and
recomp-ui launcher. It contains identities, artwork and hook data; no firmware,
generated C, launcher program or build/package script is included.

The current qualified input is US Model 1 v1.10, 128 KiB, SHA-256
`807384678ef259494d943eddb6954dfc7069693d0dde0c424e2028488d88e81a`.
Other models/regions require their own qualified title data. Select the original
BIOS in the launcher; its path is reused from the shared per-user Sega CD library.
No disc is required. Native backup RAM and settings are preserved under userdata.

Build a recursive clone with Python, CMake 3.24+, Ninja and MinGW on Windows:

```sh
python external/segacdrecomp/external/segagenesisrecomp/tools/build_title.py \
  --title . --rom /path/to/original-bios.bin --build-dir /path/to/build/game \
  --profile quick --jobs 4
```

The common provider generates the BIOS catalog in the build tree. Native-first
execution and counted fallback use the same defaults as disc titles. This source
stand-up does not establish owner acceptance or a published release.
