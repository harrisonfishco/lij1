# recon

Static facts about the Steam build of LEGO Indiana Jones: The Original
Adventures (PC), gathered from the files with `pefile`, `objdump`,
`strings` and Ghidra.

## tl;dr

- **Target: `orig/LEGOIndy.exe`** - the unpacked image (sha1
  `47e907333c77040a2e4d498c136bfed4b40b7857`, 7,495,680 B).
- **Steam: app 32330.** The shipped exe is what Steam installs; nothing
  else in the install dir is needed.
- **Toolchain: Visual C++ 2005 SP1 (VC8), static CRT.** Every match in `src/`
  is compiled with it; the Rich header has not been read yet (TODO below).
- The engine is TT's in-house **NuCore / "nu2api"** plus a **`gameapi`**
  layer, the same tree as in The Complete Saga and LEGO Batman
  ([coverage.md](coverage.md)).

## PE facts (unpacked target)

```
timestamp        1210173655 (2008-05-06)    FileVersion 1.0.0.0
linker           8.0                        image base 0x00400000
entry            0x003132AC                 subsystem GUI, Machine 0x14C
SizeOfImage      0x27AF000
```

| section | VA | vsize | raw | notes |
|---|---|---|---|---|
| `.text`  | 0x401000 | 0x41C000 | 0x41C000 | 4.3 MB of code |
| `.rdata` | 0x81D000 | 0x0E7000 | 0x0E7000 | |
| `.data`  | 0x904000 | 0x21120D0 | 0x08A000 | **33.9 MB virtual**: big static pools |
| `.idata` | 0x2A17000 | 0x3000 | | imports |
| `.shr`   | 0x2A1A000 | 0x1000 | | shared section |
| `.rsrc`  | 0x2A1B000 | 0x192000 | | resources |
| `.extra` | 0x2BAD000 | 0x2000 | 0x1528 | not game code or data |

## shared-tree leftovers

The exe carries content of TT's other games - level names
(`gothamstreets`, ...), `batman_credits`, `__FILE__` strings naming
`pcbatman.cpp`. It is the right binary: they come with the shared code tree,
beside the game's own strings. That is why
[linkmap.md](linkmap.md) has a `pcbatman.cpp`.

## TODO

- Rich header: confirm VC8 SP1 against RTM.

## .text split

Measured from the first Ghidra pass: game code
`0x401000..0x7126AA`; CRT block `0x7126AB..0x7518F2` (681 FID-named
functions plus ~166 unnamed CRT helpers); a padding gap; then game code
`0x7518F2..0x81D000`, which holds ~512 KB of int3 padding at
`0x780000..0x810000` and a run of small stubs at `0x816710..0x81D000`.
`GAME` in `tools/progress.py` holds the two game ranges; the incremental-link
table is `0x401005..0x402707` (1178 five-byte thunks, `reloccheck.ILT_*`).
