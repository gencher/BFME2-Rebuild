# Names that complete functions already on main

`names.tsv` lists 116 names that rows of `config/map.json` (Open-BFME/BFME2-Rebuild, main deb3d696b) don't accept yet. Names, addresses and sizes
only, no code from the game.

Each name passed these checks:

- The body our source compiles under that name equals the bytes at the address (relocations masked).
- There is a second proof, in the column `proof`: the row itself then matches with all its calls, or a function with matching bytes calls that
  address by this name, or the class table of retail has the address in the slot where our compiled table has this method.
- The ledger doesn't have the name at another address.

All 116 together were added to a local copy of the ledger. Judging the 85 units before and after gives 1,150 and 1,286 matches. No row got worse.
