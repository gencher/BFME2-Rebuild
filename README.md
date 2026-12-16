# Names that retail's class tables prove

`vtable-names.tsv` lists 1,130 names for 399 rows of `config/map.json` (Open-BFME/BFME2-Rebuild, main baf23d164). It holds names, addresses and
sizes only, no code from the game.

**How a name gets on the list.** A constructor or destructor whose bytes match installs its class tables, so the address of each `??_7` table is
known. The compiled table and retail's are then compared slot by slot: the function our class has in slot N is the function at the address in
retail's slot N. A name is listed when the ledger does not accept it for that address yet.

**Checks**
- The stack bytes the retail function pops agree with the parameters of the name. 16 names failed this and are left out.
- If the compiler emits the function anywhere in the tree, its bytes were compared with retail's (relocations masked). 24 names failed and are left out.
- A name that two tables want at different addresses is left out (10), and so are 30 names where these checks gave no answer.
- Three more names are left out because adding them changed how another row is judged (0x005CB260 twice, 0x003FE57D).

**Columns**

| Column | Meaning |
|---|---|
| `rva`, `size`, `role`, `name in the ledger` | the row today |
| `name to accept` | the missing name; `??_G` stands for both deleting destructor spellings |
| `proof` | A: the table of the name's own class, and the compiled body is identical (671). B: the same table, but the body is only declared or not written yet (366). C: tables of derived classes, which all agree, and the compiled body is identical (93) |
| `note` | `placeholder` when the method or class has no real name yet (113) |
| `table`, `table rva`, `slot`, `table installed by` | where to look in game.dat |
