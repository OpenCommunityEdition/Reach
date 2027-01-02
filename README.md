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

<!-- progress: updated from clusters/*/cluster.json + symbols.txt + reach.json -->
### In progress

| Version | Program | Code matched | Functions | TUs complete |
|---|---|---|--:|--:|
| **tag_debug_jul11** | `halo3_tag_debug.exe`, Jul 11 2011 (game `source/`) | `█████████░░░░░░░░░░░` **46.7%** | 64,798 / 124,842 | 1,526 / 2,063 |
| **tag_debug_jul11** | `halo3_tag_debug.exe`, Jul 11 2011 (whole exe) | `████████░░░░░░░░░░░░` **40.2%** | 80,650 / 168,924 | 2,166 / 3,807 |

- **Committed progress (`2,166` TUs + `22` upstream baseline TUs):**
  - **Game code (`source/`):** `11,708,076 / 25,052,184` exact `symbols.txt` sized bytes (**46.7%**, `11.17 MiB`) · `64,798 / 124,842` functions (**51.9%**: `51,793` sized + `13,005` leaf) · `1,526 / 2,063` TUs (**74.0%**).
  - **Havok (`havok/`):** `2,530,708` exact `symbols.txt` sized bytes · `15,852` functions (`12,306` sized + `3,546` leaf) · `640 / 812` TUs.
  - **Whole executable (incl. Havok, XDK, CRT, third-party):** `14,238,784 / 35,429,960` exact `symbols.txt` sized bytes (**40.2%**, `13.58 MiB`) · `80,650 / 168,924` functions (**47.7%**) · `2,166 / 3,807` TUs (**56.9%**).
- **Local `cluster-status.json` snapshot:** `1,322` full `BYTE_MATCH` TUs + `user_image_widget` (`36/37`) = `50,363` functions / `9,092,392` exact `.text` bytes (`8,768,932` sized = **35.0%** game `source/`, **24.8%** whole exe, `21,324` unique bodies). `843` TUs from Mega-Batches 42–73 and waves 46–62 (`30,286` manifest funcs) are committed on `main` without refreshed `cluster-status.json` snapshots in this checkout yet.
- **Remaining:** `537` game `source/` TUs (`12.73 MiB` sized `.text` / `60,044` functions) plus `1,104` Havok/XDK/CRT/third-party TUs (`7.48 MiB` sized `.text`).
- **Verification:** Compiler-oracle `BYTE_MATCH` verified with XDK 9328 (`cl.exe` v15.00.8153 `/Od`) against `halo3_tag_debug.exe` at commit `81bf8280` (zero padding/alignment bytes counted in sized totals; `symbols.txt` sizes used directly for uncommitted-status manifests).
<!-- /progress -->

## License

Code owned by the project is licensed under the [GNU Affero General Public License, version 3 only](LICENSE) (`AGPL-3.0-only`).

Third-party material retains its original terms. The project uses [Jeff Template](https://github.com/rjkiv/jeff-template), originally released under [CC0 1.0](https://github.com/rjkiv/jeff-template/blob/b18cafdda14018bded39bf1d9ad6246f6b491fd3/LICENSE). This license does not grant rights to game assets or proprietary SDKs.
