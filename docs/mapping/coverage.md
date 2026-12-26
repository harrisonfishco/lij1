# What the sibling games already match

LIJ1 shares its engine with *LEGO Star Wars: The Complete Saga* and *LEGO Batman*, built with the same
compiler. A one-time comparison of the three executables paired LIJ1's functions with theirs.

Against LEGO Batman's executable:

| class | functions | share | bytes | share |
|---|---|---|---|---|
| exact (byte-identical) | 10,108 | 72.2% | 1,350,435 | 45.9% |
| offsets (identical but for offsets) | 1,736 | 12.4% | 324,917 | 11.0% |
| similar | 889 | 6.3% | 460,689 | 15.7% |
| related | 411 | 2.9% | 289,873 | 9.9% |
| none | 860 | 6.1% | 515,873 | 17.5% |

With *The Complete Saga* added, 74.2% of LIJ1's functions (46.9% of the code by size) are byte-identical
to one in a sibling game.

## Using it

`config/lb1-map.tsv` has one row per LIJ1 function: address, class, ratio, and the address, file and name
of its twin in [lb1](https://github.com/wasdhjklxyz/lb1), the LEGO Batman decompilation. saga-pc's
twins are in `config/sagapc-names.csv`, which `make next` and `make new` use by themselves.

- `exact` or `offsets`: the twin's body, where that project has matched it, is the answer. Adjust the
  names and types and let `make match` judge.
- `similar` or `related`: a reference for shape and names. Expect real differences.
- `none`: start from strings, RTTI and the disassembly.

The comparison masks what calls and globals point at, so a small function can pair with the wrong twin.
Check a name against the bytes before using it.
