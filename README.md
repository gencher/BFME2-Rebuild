# WorldBuilder to game.dat map (BFME II)

Links functions in retail `Worldbuilder.exe` (linked 2006-01-28) to BFME2-Rebuild ledger rows (game.dat 1.06). Addresses: `wb_va` is a VA, `game_rva` an RVA.

| File | Rows | Content |
|---|---|---|
| `wb_functions.tsv` | 51,796 | 11,275 named; 20,073 with a source file only; 20,448 with neither (listed because linked, or the assert is ambiguous). 72,847 more functions have no evidence and are not listed |
| `wb_to_game.tsv` | 38,158 | links: 29,878 high, 3,289 medium, 4,991 low. Placeholder rows: 11,639 high, 1,486 medium, 2,591 low |
| `placeholder_names.tsv` | 1,200 | 961 new names (731 high, 230 medium); 239 confirm the ledger's name where only the types are stand-ins |
| `inline_helpers.tsv` | 2,006 | callees of 86 linked WW3D2/WWMath functions over 1,000 B |
| `unit_names.tsv` | 309 | ledger units with an invented file name whose asserts all name one real file |
| `unit_splits.tsv` | 83 | 37 units whose asserts name several files, or another file than the ledger: one line per address run |
| `file_ranges.tsv` | 903 | every source file with an asserted row: first and last address in game.dat and the ledger units there |

The files hold names, addresses, sizes and counts only, no code from either program. Built with Claude Code on 2026-12-15 against the ledger at BFME2-Rebuild 61db8891d.

**Using it:** names are what the original asserts print (`Class::Method`, no parameter types), so they are evidence for a ledger name, not a decorated name. Check the row's bytes and parameter list in game.dat before adopting one.

## Method
1. **WorldBuilder names** come from exports and from debug asserts (function, file, line). An assert is taken as the function's own only if it sits in a `.cpp`, or is a header assert seen in one function. Otherwise the name is empty. `file-only (between)` means the neighbours on both sides are from that file. `zh-position` names come from Zero Hour source order, not from WorldBuilder.
2. **Links** are scored on shared strings, constants, member offsets, imports, virtual-call offsets, linked callers/callees, linked globals and linked vtable slots, and must be mutual best with a margin. Seeds: exports, unique names, unique strings, identical masked bytes, data tables.
3. The **evidence class** is what carries the link; classes after `+` agree with it.

## Measured link precision
Five-fold test on the 5,020 rows named in both programs: hide the name, predict the link, compare. 4,144 were linked.

| Class | High links in table | Blind test at high |
|---|---|---|
| name (unique in both) | 4,965 | not hidden here; blind prediction agrees with the name on 4,089 / 4,144 (98.7%) |
| string | 2,043 | 554 / 554 |
| strings+constants | 1,758 | 194 / 194 |
| vtable-slot | 5,016 | 680 / 682 (99.7%) |
| combined | 5,626 | 851 / 855 (99.5%) |
| call-graph | 10,470 | 1,339 / 1,351 (99.1%) |
| **all high** | 29,878 | **3,618 / 3,636 (99.5%)** |
| medium | 3,289 | 211 / 214 (98.6%) |
| low | 4,991 | 260 / 294 (88.4%) |

Data-table (5 samples) and masked-bytes (3) links are never high: under 100 samples.

- **True counterpart removed:** of 5,020 functions whose real match was deleted, 43 (0.9%) were linked to something else, 20 of them (0.4%) at high.
- **Placeholder rows whose ledger name already looks real:** high links agree on 222 / 234. I read 5 of the 12 others; each link was right and the ledger name was generic (e.g. `walkChild` for `executeGroups`).
- **These figures cover links, not name attribution.** Assert names match export names on 140 / 140 functions that have both. That test missed a real fault: four math-header asserts sat in the caller of an expanded helper (e.g. `Vector2i::operator!=` on a 585 B function). I found them by review, cleared them and added a rule. Others may remain.
- **Separate check of names:** another reviewer (Codex) read both disassemblies for 40 random high-confidence new names, 24 of them 200 B or larger, and judged link and name separately. All 40 were right on both.
- `zh-position` names agree with WorldBuilder's own names 91% of the time, so all 110 are medium.

## Spot checks (both disassemblies read)
Random draw of 10 high and 5 medium new names, limited to short functions (70 game / 200 WorldBuilder instructions). All 15 agree in control flow, members and callees.

| Game RVA | Name | Seen |
|---|---|---|
| 0x002A9365 | SkirmishAIManager::Register | same callees, order and members |
| 0x000B9AFF | iniParseShadow | same allocation size and members; now medium (label rule) |
| 0x005D206B | StrategicInGameUI::HeroArmySelectionHandler ctor | same stores and observer call |
| 0x005E5424 | StrategicInGameUI::ArmyDetailsPanel::Impl::Update | same loop, flags and callees |
| 0x005FC02A | StrategicHUD::DynamicAutoResolveMovieClip::Impl::FadeOut | state member differs from the sibling FadeOuts |
| 0x002B212A | Player::addUpgradeDiscount | same; one member is 4 bytes lower in 1.06 |
| 0x005F1999 | StrategicHUD::RegionDetailsTerritoryMovieClip::Impl::SetBonus | same format string |
| 0x003306B0 | CameraAnimationList::deleteAnimation | same find, notify, erase, notify |
| 0x003ECE09 | ThreatFinder::Register | same member and manager call |
| 0x002E7482 | Pathfinder::GetWallLayerHeight | same indexing |
| 0x002783F6 | Drawable::startAmbientSound (zh-position) | same flags and callees; members shifted by 8 |
| 0x00118660 | WW3D::Render | builds the render info, calls the other overload |
| 0x0041F32D | ArmyDefinition::parseWallNodeDefinition | same INI key in both parse tables |
| 0x00523438 | AptStrategicPlayerStatus::Externs | same three cases |
| 0x0028B8A6 | Object::onDisabledEdge (zh-position) | same radar and energy logic |

## inline_helpers.tsv
`in_game` is `called` (407 rows), `expanded` (647), `likely expanded` (131), `unclear` (611) or `assert only` (181); imports are `called` or `not called`.
- `expanded` means game.dat does not call it: its linked copy is not called there (208), or no unlinked callee could be it by argument bytes and size (439). Code dropped in 1.06 would look the same.
- Test on the 407 called helpers with the link hidden: 0 came out `expanded`, 16 (4%) `likely expanded`.
- `SegLineRendererClass::Render` against the finished hand table: no contradiction in 81 callees, 4 `unclear`. Not independent: that table was used while building this one.
- 377 of 992 callees have a name; the rest have only an address. `name_source` `manual` means I named it from its code.

## Source files (unit_names, unit_splits, file_ranges)
`file_placement.py path/to/config/map.json` writes these three tables. They compare the `.cpp` named in a WorldBuilder assert with the unit the ledger puts the game row in. Only a function's own `.cpp` assert on a high-confidence link counts: 4,763 rows, 902 file names. Made from `config/map.json` at BFME2-Rebuild 436d1da9a.

- **Against names game.dat states itself** (path evidence `F`): 888 of 905 rows agree. The other 17 form five runs, each at an edge of its unit, so the unit's boundary is too wide there.
- **Contiguity:** for 896 of the 902 names, all asserted rows form one run in game.dat with no other file between them.
- `unit_names.tsv` covers 2,922 owned functions (362,125 B). 86 of the 309 units are pieces of a file the ledger already has under another unit (`ledger_objects_with_that_name`).
- 247 of the 903 files have no ledger unit of that name.

Limits: the name is proven for the asserted rows only. The rest of a unit relies on the ledger's own boundaries, and 182 of the 309 units rest on one asserted row. `first_rva` and `end_rva` span asserted rows, so the true file can start earlier and end later. `(between)` rows are not used.

## Known gaps
- 10,524 high links to placeholder rows give no name: WorldBuilder has no assert or export there.
- game.dat folds identical functions, so one row can stand for several. Visible twins are in `note`, but not all can be seen.
- The blind test uses rows with names in both programs; unnamed rows may be harder.
- Versions differ: 17 high links pop a different number of argument bytes, and some bodies changed (`LivingWorldScoreKeeper::OnPlayerDefeated` does extra work in 1.06). Take parameter lists from game.dat.
- 367 non-placeholder rows have another name in WorldBuilder at high confidence. In a sample of 60 most were renames (`xfer`/`DoXfer`) or scope differences; some may be wrong links.
- About 57 KB of WorldBuilder code was not analysed.
