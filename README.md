# Names that retail's class tables prove

`vtable-names.tsv` lists 1,424 names for 574 rows of `config/map.json` (Open-BFME/BFME2-Rebuild, main baf23d164). It holds names,
addresses and sizes only, no code from the game.

**How a name gets on the list.** A constructor or destructor whose bytes match installs its class tables, so the address of each `??_7` table is
known. The compiled table and retail's are then compared slot by slot: the function our class has in slot N is the function at the address in
retail's slot N. A name is listed when the ledger does not accept it for that address yet. When the constructor still reads WRONG_REFERENCE, its
table counts only if every slot the ledger can already name agrees.

**Checks**
- The stack bytes the retail function pops agree with the parameters of the name. 24 names failed this and are left out.
- If the compiler emits the function anywhere in the tree, its bytes were compared with retail's (relocations masked). 28 names failed and are left out.
- A name that two tables want at different addresses is left out (10), and so are 49 names where these checks gave no answer.
- Two names for 0x005CB260 and one for 0x003FE57D are left out because adding them changed how another row is judged.

**Columns**

| Column | Meaning |
|---|---|
| `rva`, `size`, `role`, `name in the ledger` | the row today |
| `name to accept` | the missing name; `??_G` stands for both deleting destructor spellings |
| `proof` | A: the table of the name's own class, and the compiled body is identical (867). B: the same table, with no compiled body to compare (476). C: tables of derived classes, which all agree, and the compiled body is identical (81) |
| `note` | `placeholder` when the method or class has no real name yet (176) |
| `table`, `table rva`, `slot`, `table installed by` | where to look in game.dat |

`signature-differences.tsv` has 47 more. There the ledger already knows the method, but with other types or another access, so either side
can be wrong.
