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

<!-- progress: updated from clusters/*/cluster-status.json + reach.json -->
### In progress

| Version | Program | Code matched | Functions | TUs complete |
|---|---|---|--:|--:|
| **tag_debug_jul11** | `halo3_tag_debug.exe`, Jul 11 2011 (game `source/`) | `██████░░░░░░░░░░░░░░` **30.0%** | 40,399 / 124,842 | 1,125 / 2,063 |
| **tag_debug_jul11** | `halo3_tag_debug.exe`, Jul 11 2011 (whole exe) | `████░░░░░░░░░░░░░░░░` **21.2%** | 40,399 / 168,924 | 1,125 / 3,807 |

- **Exact `.text` bytes matched:** `7,788,900 B` (`7.43 MiB`) — `7,509,560 B` across `32,164` sized functions + `279,340 B` across `8,235` verified leaf functions (`18,105` unique bodies).
  - **Game code (`source/`):** `7,509,560 / 25,052,184` sized bytes (**30.0%**) · `7,788,900 / 26,249,288` split bytes (**29.7%**) · `40,399 / 124,842` functions (**32.4%**).
  - **Whole executable (incl. XDK, Havok, CRT, third-party):** `7,509,560 / 35,429,960` sized bytes (**21.2%**) · `40,399 / 168,924` functions (**23.9%**).
- **Breakdown:** `1,125` verified 100%-complete `source/` TUs (`40,174` functions, `7,759,432 B` net-new) + `22` active upstream baseline TUs (`225` functions, `29,468 B` from `ChimpsAtSea/Reach@6da8988`).
- **Remaining:** `938` game `source/` TUs (`16.73 MiB` sized `.text` / `84,443` functions) plus `1,744` XDK/Havok/third-party TUs (`9.90 MiB` sized `.text`).
- **Verification:** Compiler-oracle `BYTE_MATCH` verified with XDK 9328 (`cl.exe` v15.00.8153 `/Od`) against `halo3_tag_debug.exe` at commit `c36375fc` (zero padding/alignment bytes counted).
<!-- /progress -->

## License

Code owned by the project is licensed under the [GNU Affero General Public License, version 3 only](LICENSE) (`AGPL-3.0-only`).

Third-party material retains its original terms. The project uses [Jeff Template](https://github.com/rjkiv/jeff-template), originally released under [CC0 1.0](https://github.com/rjkiv/jeff-template/blob/b18cafdda14018bded39bf1d9ad6246f6b491fd3/LICENSE). This license does not grant rights to game assets or proprietary SDKs.
