# SplatModTemplate

Minimal C++20 mod template for **SplatPC (Splatoon Native PC Port)**.
By default, CMake fetches the `SplatPortModSdk` headers from the official repository:
`https://github.com/PC-PORTERS/SplatPC-Splatoon-Native-PC-Port.git`.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

The compiled mod binary is placed in `build/mods/SplatModTemplate.so` (or `.dll` on Windows).

### Optional CMake variables

- `-DSPLATMOD_OUTPUT_DIR=/path/to/Splatoon/mods`: write the binary directly to your game's `mods/` folder.
- `-DSPLATMOD_LOCAL_SDK_DIR=/path/to/SplatPortEngine`: build against a local SDK checkout instead of fetching from GitHub.
- `-DSPLATMOD_REPO_TAG=<branch-or-tag>`: select a specific branch/tag when fetching from GitHub (default: `main`).
