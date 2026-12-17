# What each map script command calls

`ScriptActions::executeAction` (0x003CA4BE) and `ScriptConditions::evaluateConditionHelper` (0x003EA9AF) jump through one table each, indexed by the command's number. `ScriptEngine::initActionTemplates` (0x003D46DB) and `initConditionTemplates` (0x003CF6B7) give every number its internal name and the text the map editor shows. Together they say what every function behind a script command does.

- `names.tsv`: 47 functions of `ScriptActions` whose Zero Hour name follows from the command that calls them. `group` says what the ledger has today.
- `actions.tsv`: all 599 actions with their name, editor text, case and called function.
- `conditions.tsv`: the same for the 197 conditions the helper handles.

All addresses are RVAs of the retail 1.06 game.dat. A row without a function is handled inside the dispatcher or has no case. A number without a name gets none from the initialiser.
