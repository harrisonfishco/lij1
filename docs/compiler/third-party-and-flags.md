# third-party libs and per-TU flags

saga-pc's notes on the same compiler: [`README.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/README.md) (local copy under `ref/saga-pc/docs/compiler/`).

Vendored libraries, per-TU compiler flags, and code that cannot be matched from C.

- [confirmed] **Third-party libs** (libvorbis 1.2.0, libogg 1.1.3): match them from the
  real source ([DEPENDENCIES.md](../../DEPENDENCIES.md)), in file order, so their own
  custom-convention statics come out right.
- [confirmed] **Per-TU flags** (`NO_GS` in `tools/match.py`): the libvorbis 1.2.0 core
  was built with `/GS-`; vorbisfile.c (libvorbisfile upstream) and libogg
  1.1.3 match with the game's `/GS`. Third-party code goes under `src/lib/`.
