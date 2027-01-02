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

<!-- progress: updated from clusters/*/cluster.json + symbols.txt + reach.json + profiles/*.json -->
### In progress

| Profile | Build / Scope | Code matched | Functions / RVAs | TUs complete | Exact bytes |
|---|---|---|--:|--:|--:|
| **tag_debug** (default) | `halo3_tag_debug.exe`, Jul 11 2011 (game `source/`) | `█████████░░░░░░░░░░░` **46.6%** | 64,607 / 124,842 | 1,530 / 2,063 | 11,686,800 |
| **tag_debug** (default) | `halo3_tag_debug.exe`, Jul 11 2011 (whole exe) | `█████████░░░░░░░░░░░` **42.8%** | 84,473 / 168,728 | 2,297 / 3,807 | 15,141,024 |
| **cache_debug** | Cache Debug (Jun 24 2010) (`Od_DEBUG`) | `██░░░░░░░░░░░░░░░░░░` **10.8%** | 18,961 / 140,473 | 472 / 811 TUs | 3,126,912 |
| **cache_play** | Cache Play (Oct 25 2010) (`O2_NDEBUG`) | `░░░░░░░░░░░░░░░░░░░░` **0.8%** | 2,360 / 72,501 | 43 / 793 TUs | 128,352 |
| **cache_profile** | Cache Profile (Oct 25 2010) (`O2_NDEBUG`) | `░░░░░░░░░░░░░░░░░░░░` **0.5%** | 908 / 60,016 | 15 / 392 TUs | 52,268 |
| **cache_release** | Cache Release (Jun 24 2010) (`O2_NDEBUG`) | `░░░░░░░░░░░░░░░░░░░░` **0.6%** | 862 / 43,547 | 11 / 365 TUs | 50,752 |
| **cache_test** | Cache Test (Oct 25 2010) (`O2_NDEBUG`) | `░░░░░░░░░░░░░░░░░░░░` **0.8%** | 2,500 / 73,650 | 49 / 805 TUs | 141,660 |
| **tag_play** | Tag Play (Jul 07 2011) (`O2_NDEBUG`) | `░░░░░░░░░░░░░░░░░░░░` **1.2%** | 7,365 / 153,662 | 43 / 806 TUs | 254,812 |
| **tag_test** | Tag Test (Oct 25 2010) (`O2_NDEBUG`) | `░░░░░░░░░░░░░░░░░░░░` **1.2%** | 7,725 / 154,968 | 47 / 816 TUs | 280,432 |

- **Committed `tag_debug` progress (`2,297` clusters = `1,530` `source/` + `722` `havok/` + `45` other, plus `22` upstream baseline TUs):**
  - **Manifest vs measured bytes:** `15,809,156` manifest bytes / `15,778,676` measured bytes (inherited `-30,480 B` legacy offset; zero new manifest inflation).
  - **Game code (`source/`):** `11,686,800 / 25,052,184` exact `symbols.txt` sized bytes (**46.6%**, `11.15 MiB`) · `64,607 / 124,842` RVAs · `1,530 / 2,063` TUs.
  - **Havok (`havok/`):** `3,330,176` exact `symbols.txt` sized bytes (`3,488,272` manifest B) · `19,532` RVAs · `722` TUs.
  - **Whole executable (`tag_debug`):** `15,141,024 / 35,359,380` exact `symbols.txt` sized bytes (**42.8%**, `14.44 MiB`) · `84,473 / 168,728` RVAs · `2,297 / 3,807` TUs.
- **Multi-profile verification:**
  - Default (`tag_debug`): `py tools/verify_all.py` (or `--profile tag_debug`)
  - Specific profile: `py tools/verify_all.py --profile tag_play` (`tag_play`, `tag_test`, `cache_debug`, `cache_play`, `cache_profile`, `cache_test`, `cache_release`)
  - All profiles: `py tools/verify_all.py --profiles all` (non-default profiles write strictly isolated outputs under `build/profiles/<profile>/` and never touch `tag_debug` status files)
- **Verification:** Compiler-oracle `BYTE_MATCH` verified with XDK 9328 (`cl.exe` v15.00.8153 `/Od` on debug, calibrated `/O2 /Ob2` on play/test/profile/release) at commit `3ec372cd` (zero padding/alignment bytes counted). Per-cluster `cluster-status.json` files are generated locally rather than tracked in git.
<!-- /progress -->

## License

Code owned by the project is licensed under the [GNU Affero General Public License, version 3 only](LICENSE) (`AGPL-3.0-only`).

Third-party material retains its original terms. The project uses [Jeff Template](https://github.com/rjkiv/jeff-template), originally released under [CC0 1.0](https://github.com/rjkiv/jeff-template/blob/b18cafdda14018bded39bf1d9ad6246f6b491fd3/LICENSE). This license does not grant rights to game assets or proprietary SDKs.
