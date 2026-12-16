#!/usr/bin/env python3
"""Compare the source files WorldBuilder's asserts name with the object each game.dat row is assigned to.

usage: file_placement.py path/to/config/map.json     (run in this folder; writes the file_*.tsv and unit_*.tsv tables)
"""
import csv, json, sys
from collections import Counter, OrderedDict, defaultdict

def table(name):
    return csv.DictReader(open(name, encoding="utf-8"), delimiter="\t")

def base(path):
    return path.replace("\\", "/").split("/")[-1].lower()

def hx(value):
    return "0x%08X" % value

def write(name, header, rows):
    with open(name, "w", newline="", encoding="utf-8") as out:
        w = csv.writer(out, delimiter="\t", lineterminator="\n")
        w.writerow(header)
        w.writerows(rows)
    print("%-28s %5d rows" % (name, len(rows)))

ledger = json.load(open(sys.argv[1], encoding="utf-8"))
objects = {o["object_id"]: o for o in ledger["objects"]}
functions = {r["wb_va"]: r for r in table("wb_functions.tsv")}
links = {int(r["game_rva"], 16): r for r in table("wb_to_game.tsv")}

# Only a function's own assert in a .cpp counts, and only on a high-confidence link.
asserted = []
for row in sorted(ledger["rows"], key=lambda r: int(r["rva"], 16)):
    link = links.get(int(row["rva"], 16))
    if row["role"] != "owned" or not link or link["confidence"] != "high":
        continue
    wb = functions.get(link["wb_va"])
    if wb and wb["evidence"] == "assert-cpp":
        asserted.append((int(row["rva"], 16), int(row["size"]), row, objects.get(row["object"], {}), wb))

named = defaultdict(set)
for o in ledger["objects"]:
    if not o["path"].startswith(("invented", "import")):
        named[base(o["path"])].add(o["object_id"])
same_name = lambda path: ",".join(sorted(named[base(path)]))

units, files = OrderedDict(), OrderedDict()
for a in asserted:
    units.setdefault(a[2]["object"], []).append(a)
    files.setdefault(a[4]["source_file"], []).append(a)

unnamed, mixed = [], []
for unit, members in units.items():
    o = members[0][3]
    if not o:
        continue
    invented = o["path"].startswith("invented")
    sources = {a[4]["source_file"] for a in members}
    if invented and len(sources) == 1:
        first = members[0]
        unnamed.append([unit, o.get("tu") or "", first[4]["source_file"], len(members), o["owned_functions"], o["owned_bytes"],
                        o["text_ranges"], same_name(first[4]["source_file"]), hx(first[0]), first[4]["wb_va"], first[4]["name"]])
    elif len(sources) > 1 or any(base(s) != base(o["path"]) for s in sources):
        runs = []
        for a in members:
            if runs and runs[-1][0] == a[4]["source_file"]:
                runs[-1][1].append(a)
            else:
                runs.append((a[4]["source_file"], [a]))
        for source, run in runs:
            mixed.append([unit, o["path"], o["path_evidence"], source, len(run), hx(run[0][0]), hx(run[-1][0] + run[-1][1]), same_name(source)])

write("unit_names.tsv", ["object_id", "src_file", "source_file", "asserted_rows", "owned_functions", "owned_bytes", "text_ranges",
                         "ledger_objects_with_that_name", "example_rva", "example_wb_va", "example_wb_name"], unnamed)
write("unit_splits.tsv", ["object_id", "ledger_path", "path_evidence", "source_file", "asserted_rows", "first_rva", "end_rva",
                          "ledger_objects_with_that_name"], mixed)
write("file_ranges.tsv", ["source_file", "asserted_rows", "first_rva", "end_rva", "ledger_objects_holding_them", "ledger_objects_with_that_name"],
      [[f, len(m), hx(m[0][0]), hx(m[-1][0] + m[-1][1]), ",".join(dict.fromkeys(a[2]["object"] for a in m)), same_name(f)] for f, m in files.items()])

runs = Counter()
last = None
for a in asserted:
    if base(a[4]["source_file"]) != last:
        last = base(a[4]["source_file"]); runs[last] += 1
print("\nasserted rows %d, file names %d, names whose rows form one run %d" % (len(asserted), len(runs), sum(n == 1 for n in runs.values())))
for grade in "FLWZ":
    g = [a for a in asserted if a[3].get("path_evidence") == grade]
    print("path evidence %s: %d of %d rows agree" % (grade, sum(base(a[3]["path"]) == base(a[4]["source_file"]) for a in g), len(g)))
print("unnamed units with one file: %d, owned functions %d, bytes %d, of them a piece of a file the ledger already has: %d" % (
    len(unnamed), sum(int(u[4]) for u in unnamed), sum(int(u[5]) for u in unnamed), sum(bool(u[7]) for u in unnamed)))
print("units holding several files or the wrong one: %d" % len({m[0] for m in mixed}))
print("source files with no ledger object of that name: %d" % sum(not same_name(f) for f in files))
