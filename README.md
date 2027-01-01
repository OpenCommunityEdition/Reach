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
| **tag_debug_jul11** | `halo3_tag_debug.exe`, Jul 11 2011 (whole exe) | `███████░░░░░░░░░░░░░` **35.3%** | 71,045 / 168,924 | 1,924 / 3,807 |

- **Committed progress (`1,924` TUs + `22` upstream baseline TUs):**
  - **Game code (`source/`):** `11,708,076 / 25,052,184` exact `symbols.txt` sized bytes (**46.7%**, `11.17 MiB`) · `64,798 / 124,842` functions (**51.9%**: `51,793` sized + `13,005` leaf) · `1,526 / 2,063` TUs (**74.0%**).
  - **Havok (`havok/`):** `802,440` exact `symbols.txt` sized bytes · `6,247` functions (`4,857` sized + `1,390` leaf) · `398 / 812` TUs.
  - **Whole executable (incl. Havok, XDK, CRT, third-party):** `12,510,516 / 35,429,960` exact `symbols.txt` sized bytes (**35.3%**, `11.93 MiB`) · `71,045 / 168,924` functions (**42.1%**) · `1,924 / 3,807` TUs (**50.5%**).
- **Local `cluster-status.json` snapshot:** `1,322` full `BYTE_MATCH` TUs + `user_image_widget` (`36/37`) = `50,363` functions / `9,092,392` exact `.text` bytes (`8,768,932` sized = **35.0%** game `source/`, **24.8%** whole exe, `21,324` unique bodies). `601` TUs from Mega-Batches 42–73 and waves 46–56 (`20,681` manifest funcs) are committed on `main` without refreshed `cluster-status.json` snapshots in this checkout yet.
- **Remaining:** `537` game `source/` TUs (`12.73 MiB` sized `.text` / `60,044` functions) plus `1,346` Havok/XDK/CRT/third-party TUs (`9.13 MiB` sized `.text`).
- **Verification:** Compiler-oracle `BYTE_MATCH` verified with XDK 9328 (`cl.exe` v15.00.8153 `/Od`) against `halo3_tag_debug.exe` at commit `56f845ab` (zero padding/alignment bytes counted in sized totals; `symbols.txt` sizes used directly for uncommitted-status manifests).
<!-- /progress -->

## License

Code owned by the project is licensed under the [GNU Affero General Public License, version 3 only](LICENSE) (`AGPL-3.0-only`).

Third-party material retains its original terms. The project uses [Jeff Template](https://github.com/rjkiv/jeff-template), originally released under [CC0 1.0](https://github.com/rjkiv/jeff-template/blob/b18cafdda14018bded39bf1d9ad6246f6b491fd3/LICENSE). This license does not grant rights to game assets or proprietary SDKs.
