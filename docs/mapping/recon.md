# recon

Static facts about the Steam build of LEGO Indiana Jones: The Original
Adventures (PC), gathered from the files with `pefile`, `objdump`,
`strings`, Ghidra and Steamless.

## tl;dr

- **Target: `orig/LEGOIndy.exe`** - the unpacked image (sha1
  `47e907333c77040a2e4d498c136bfed4b40b7857`, 7,495,680 B). What Steam
  ships is **wrapped in SteamStub Variant 2.1** (sha1
  `cb7124998a2b3d7f811a69f6d3fc3338a3e0959e`, 7,847,936 B): entry inside a
  `.bind` section, `.text` and `.rsrc` encrypted (entropy ~8.0), an embedded
  Crypto++-based `SteamDRMP.dll` (export `start`), a PKCS#7 blob in
  `.extra`.
- **Unpacking**: `Steamless.CLI.exe <exe>` (Steamless v3.1.0.5) recognizes
  Variant 2.1, dumps SteamDRMP.dll, decrypts `.text`, removes `.bind` and
  rebuilds the original. Verified: `.text` entropy 5.656, VC8 `int3`
  padding + `jmp`-thunk chains at the section start, game imports intact
  (`d3d9`, `d3dx9_35`, `binkw32`, `XINPUT1_3`, `DSOUND`, `DINPUT8`, ...).
  Keep the wrapped original as `orig/LEGOIndy.steam.exe` for reference;
  never match against it.
- **Cross-check**: the binder's payload header names the game entry
  (VA `0x7132AC` = RVA `0x3132AC`) and the `.text` size; the unpacked exe's
  entry is exactly that RVA - two independent unpacking paths agree.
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
| `.text`  | 0x401000 | 0x41C000 | 0x41C000 | 4.3 MB of code; was encrypted, now clean |
| `.rdata` | 0x81D000 | 0x0E7000 | 0x0E7000 | was plaintext (entropy ~4.4) |
| `.data`  | 0x904000 | 0x21120D0 | 0x08A000 | **33.9 MB virtual**: big static pools |
| `.idata` | 0x2A17000 | 0x3000 | | imports |
| `.shr`   | 0x2A1A000 | 0x1000 | | shared section |
| `.rsrc`  | 0x2A1B000 | 0x192000 | | was entropy ~7.9; check what Steamless left (TODO) |
| `.extra` | 0x2BAD000 | 0x2000 | 0x1528 | PKCS#7 signature blob of the DRM; inert |

The wrapped original additionally has `.bind` (VA 0x2BAF000, 0x56000): the
loader stub, an XOR'd 868 B parameter blob (API names, error strings, app
id 32330), the TEA ciphertext of SteamDRMP.dll and a 4 KB payload header
(magic 0x92072992, sizes, entry, key).

## shared-tree leftovers

The exe carries content of TT's other games - level names
(`gothamstreets`, ...), `batman_credits`, `__FILE__` strings naming
`pcbatman.cpp`. It is the right binary: they come with the shared code tree,
beside the game's own strings. That is why
[linkmap.md](linkmap.md) has a `pcbatman.cpp`.

## TODO

- Rich header: confirm VC8 SP1 against RTM.
- `.rsrc` state after unpacking (Steamless decrypted `.text` only?).

## .text split

Measured from the first Ghidra pass: game code
`0x401000..0x7126AA`; CRT block `0x7126AB..0x7518F2` (681 FID-named
functions plus ~166 unnamed CRT helpers); a padding gap; then game code
`0x7518F2..0x81D000`, which holds ~512 KB of int3 padding at
`0x780000..0x810000` and a run of small stubs at `0x816710..0x81D000`.
`GAME` in `tools/progress.py` holds the two game ranges; the incremental-link
table is `0x401005..0x402707` (1178 five-byte thunks, `reloccheck.ILT_*`).
