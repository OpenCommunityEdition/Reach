Halo Reach
[![Build Status]][actions] [![Code Progress]][progress] [![Data Progress]][progress] [![Discord Badge]][discord]
=============

[Build Status]: https://github.com/ChimpsAtSea/Reach/actions/workflows/build.yml/badge.svg
[actions]: https://github.com/ChimpsAtSea/Reach/actions/workflows/build.yml
[Code Progress]: https://decomp.dev/ChimpsAtSea/Reach.svg?mode=shield&measure=code&label=Code
[Data Progress]: https://decomp.dev/ChimpsAtSea/Reach.svg?mode=shield&measure=data&label=Data
[progress]: https://decomp.dev/ChimpsAtSea/Reach
[Discord Badge]: https://img.shields.io/badge/Discord-PC/Xbox%20Decompilation-blue?color=%237289DA&logo=discord&logoColor=%23FFFFFF
[discord]: https://discord.gg/v3xcYgHvNZ

A work-in-progress decompilation of Halo Reach.

This repository does **not** contain any game assets or assembly whatsoever. An existing copy of the game is required.

Supported versions:

- `tag_debug_untracked_jul_11_2011`: `reach halo3 tag debug xenon untracked Jul 11 2011 16:43:16`

## Progress

<!-- progress: updated from build/verification-ledger.json -->
### In progress

| Version | Program | Code matched | Functions | TUs complete |
|---|---|---|--:|--:|
| **tag_debug_jul11** | `halo3_tag_debug.exe`, Jul 11 2011 (game `source/`) | `█████░░░░░░░░░░░░░░░` **24.5%** | 31,726 / 124,842 | 937 / 2,063 |
| **tag_debug_jul11** | `halo3_tag_debug.exe`, Jul 11 2011 (whole exe) | `███░░░░░░░░░░░░░░░░░` **17.3%** | 31,726 / 168,924 | 937 / 3,807 |

- **Exact `.text` bytes matched:** `6,365,920 B` (`6.07 MiB`) — `6,134,288 B` across `25,002` sized functions + `231,632 B` across `6,724` verified leaf functions (`15,009` unique bodies).
  - **Game code (`source/`):** `6,134,288 / 25,052,184` sized bytes (**24.5%**) · `6,365,920 / 26,249,288` split bytes (**24.3%**) · `31,726 / 124,842` functions (**25.4%**).
  - **Whole executable (incl. XDK, Havok, CRT, third-party):** `6,134,288 / 35,429,960` sized bytes (**17.3%**) · `31,726 / 168,924` functions (**18.8%**).
- **Breakdown:** `937` verified 100%-complete `source/` TUs (`31,501` functions, `6,336,452 B` net-new) + `22` active upstream baseline TUs (`225` functions, `29,468 B` from `ChimpsAtSea/Reach@6da8988`).
- **Remaining:** `1,126` game `source/` TUs (`18.04 MiB` sized `.text` / `93,116` functions) plus `1,744` XDK/Havok/third-party TUs (`9.90 MiB` sized `.text`).
- **Verification:** Compiler-oracle `BYTE_MATCH` verified with XDK 9328 (`cl.exe` v15.00.8153 `/Od`) against `halo3_tag_debug.exe` at commit `ddf0035e` (zero padding/alignment bytes counted).
<!-- /progress -->
