# Whole-tree run of the vendored STLport

Every unit of BFME2-Rebuild whose includes reach an STL header, compiled two ways: as on main (30fb0f502), and against
`vendor/stlport-4.6/stlport` alone. 1,393 units, judged with the repository's judge on a local VC 7.1 (13.10.3052).

The second build changes only the STL lines (`switch.py`):
- `// stlport46` and `// bfmealloc_alloconly` are removed.
- `/D_STLP*`, `/D_BFME_RETAIL_TREE_INSERT_LAYOUT` and the `-I` of the allocator shim are removed from `// cl:`.
- `// msvcstl` and an include path to a copy of the vendored tree are added, because no marker selects it yet.
- `/EH*` and `/D_CRTIMP=` stay as they are. The library units under `src/stlport-4.6/` are not part of the run.

Files:
- `units.tsv`: one line per unit, with its matches before and after and its group.
  - `clean`: no match lost and no new unexpected code.
  - `new-code`: no match lost, but the unit emits at least one unexpected symbol it did not emit before.
  - `loses`: at least one match lost.
- `rows.tsv`: every row whose match is gained or lost.
- `new_code.tsv`: the new unexpected symbols.
