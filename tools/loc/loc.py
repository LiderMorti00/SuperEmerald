#!/usr/bin/env python3
"""Build-time translation catalogs for Super Emerald.

    loc.py extract [--prune]          sync localization/text/**.csv with build/loc/dump
    loc.py generate --lang LANG       validate CSVs and write preproc tables (build/loc/LANG)
    loc.py stats                      coverage per language and per area

The English text is the code itself. 'make loc-dump' runs preproc over every
source and records each string with its file, a key and a hash of its English
text; preproc swaps in the translation whose table entry has the same hash.
See docs/localization.md.
"""

import argparse
import csv
import glob
import io
import os
import re
import sys
from collections import OrderedDict, defaultdict

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
TEXT_DIR = os.path.join("localization", "text")
DUMP_DIR = os.path.join("build", "loc", "dump")
LANGUAGES = ["es"]
FIELDS = ["key", "en"] + LANGUAGES + ["status", "notes"]

# Files whose strings are not shown to players, or not translated by design.
EXCLUDE = [
    re.compile(r"^src/debug\.c$"),
    re.compile(r"^src/data/debug_"),
    re.compile(r"^data/scripts/debug\.inc$"),
    re.compile(r"^test/"),
    re.compile(r"^include/config/"),
]

_CJK = re.compile(r"[぀-ヿ一-鿿＀-￯]")
_CODES = re.compile(r"\{[^}]*\}|\\.")


def p(*parts):
    return os.path.join(ROOT, *parts)


def fnv1a(text):
    h = 0xcbf29ce484222325
    for b in text.encode("utf-8"):
        h = ((h ^ b) * 0x00000100000001b3) & 0xFFFFFFFFFFFFFFFF
    return "%016x" % h


def translatable(text):
    if _CJK.search(text):
        return False
    return any(c.isalpha() for c in _CODES.sub("", text))


def unescape_dump(s):
    return s.replace("\\t", "\t") if "\\t" in s else s


# ---------------------------------------------------------------------------
# Keys

_LINEMARK = re.compile(r'# \d+ "[^"]*"( \d+)*')


def c_key(context, file):
    ctx = _LINEMARK.sub(" ", context)
    ctx = re.sub(r"\s+", " ", ctx).strip()
    # [ITEM_POTION] = { ... .description = <string>
    m = re.search(r"\[\s*(\w+)\s*\]\s*=\s*\{(?:(?!\[\s*\w+\s*\]\s*=).)*?\.(\w+)\s*=\s*[^=]*$", ctx)
    if m:
        return "[%s].%s" % (m.group(1), m.group(2))
    m = re.search(r"\[\s*(\w+)\s*\]\s*=\s*[^=\[\]]*$", ctx)
    if m:
        return "[%s]" % m.group(1)
    m = re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*=\s*(?:\{[^=]*)?$", ctx)
    if m and not re.search(r"\b(if|while|return|case)\b", ctx[m.start():]):
        return m.group(1)
    calls = re.findall(r"(\w+)\s*\(", ctx)
    return (calls[-1] if calls else "text")


def load_dump():
    """Returns {file: OrderedDict(hash -> unit)} from build/loc/dump."""
    files = defaultdict(OrderedDict)
    units_by_tu = defaultdict(set)
    paths = sorted(glob.glob(p(DUMP_DIR, "*.tsv")))
    if not paths:
        sys.exit("loc: no dump found; run 'make loc-dump' after an English build")
    for path in paths:
        with open(path, "rb") as f:
            for bline in f:
                parts = bline.rstrip(b"\n").split(b"\t")
                if len(parts) != 7:
                    continue
                kind, file, lineno, tu, h = (parts[i].decode("utf-8") for i in (0, 1, 2, 3, 5))
                context = parts[4].decode("utf-8", errors="replace")
                raw = unescape_dump(parts[6].decode("utf-8"))
                if any(r.search(file) for r in EXCLUDE) or not translatable(raw):
                    continue
                units_by_tu[tu].add(file)
                if h in files[file]:
                    continue
                files[file][h] = dict(kind=kind, line=int(lineno), context=unescape_dump(context), hash=h, raw=raw)
    return files, units_by_tu


def assign_keys(file, units):
    """Gives each unit of a file a key: the label (asm) or a key derived from
    the code around it (C). Keys repeated in a file get '@<hash>'."""
    keyed = []
    seen = defaultdict(int)
    for u in sorted(units.values(), key=lambda u: u["line"]):
        base = u["context"] if u["kind"] == "asm" else c_key(u["context"], file)
        if not base:
            base = "line"
        seen[base] += 1
        keyed.append([base, u])
    counts = defaultdict(int)
    for item in keyed:
        if seen[item[0]] > 1:
            item[0] = "%s@%s" % (item[0], item[1]["hash"][:8])
            counts[item[0]] += 1
    return [(k if counts[k] <= 1 else "%s~%d" % (k, i), u) for i, (k, u) in enumerate(keyed)]


# ---------------------------------------------------------------------------
# CSV

def csv_path(source):
    return p(TEXT_DIR, source + ".csv")


def read_csv(path):
    rows = OrderedDict()
    if not os.path.exists(path):
        return rows
    with open(path, encoding="utf-8", newline="") as f:
        for r in csv.DictReader(f):
            row = {k: (r.get(k) or "") for k in FIELDS}
            rows[row["key"]] = row
    return rows


def write_csv(path, rows):
    buf = io.StringIO()
    w = csv.DictWriter(buf, fieldnames=FIELDS, lineterminator="\n")
    w.writeheader()
    for r in rows.values():
        w.writerow({k: r.get(k, "") for k in FIELDS})
    data = buf.getvalue()
    if os.path.exists(path) and open(path, encoding="utf-8", newline="").read() == data:
        return False
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="") as f:
        f.write(data)
    return True


def set_status(row, lang, stale):
    flags = [s for s in row["status"].split(",") if s]
    stale_langs = set()
    rest = []
    for fl in flags:
        if fl.startswith("stale:"):
            stale_langs |= set(x for x in fl[6:].split("+") if x)
        else:
            rest.append(fl)
    if stale:
        stale_langs.add(lang)
    else:
        stale_langs.discard(lang)
    if stale_langs:
        rest.append("stale:" + "+".join(sorted(stale_langs)))
    row["status"] = ",".join(rest)


def is_stale(row, lang):
    return any(fl.startswith("stale:") and lang in fl[6:].split("+") for fl in row["status"].split(","))


def cmd_extract(args):
    files, _ = load_dump()
    stats = defaultdict(int)
    present = set()
    for file, units in sorted(files.items()):
        path = csv_path(file)
        present.add(os.path.normpath(path))
        old = read_csv(path)
        new = OrderedDict()
        leftovers = OrderedDict((k, r) for k, r in old.items())
        for key, u in assign_keys(file, units):
            row = leftovers.pop(key, None)
            if row is None:
                # A renamed key with the same English text keeps its translation.
                for k, r in list(leftovers.items()):
                    if r["en"] == u["raw"] and "obsolete" not in r["status"]:
                        row = leftovers.pop(k)
                        stats["carried"] += 1
                        break
            if row is None:
                row = {k: "" for k in FIELDS}
                row["en"] = u["raw"]
                stats["added"] += 1
            elif row["en"] != u["raw"]:
                for lang in LANGUAGES:
                    if row.get(lang):
                        set_status(row, lang, True)
                row["en"] = u["raw"]
                stats["changed"] += 1
            row["key"] = key
            row["status"] = ",".join(s for s in row["status"].split(",") if s and s != "obsolete")
            new[key] = row
        for k, r in leftovers.items():
            if args.prune or not any(r.get(l) for l in LANGUAGES):
                stats["removed"] += 1
                continue
            if "obsolete" not in r["status"]:
                r["status"] = ",".join([s for s in r["status"].split(",") if s] + ["obsolete"])
                stats["obsolete"] += 1
            new[k] = r
        if write_csv(path, new):
            stats["files"] += 1
    for path in glob.glob(p(TEXT_DIR, "**", "*.csv"), recursive=True):
        if os.path.normpath(path) not in present:
            rows = read_csv(path)
            if args.prune or not any(r.get(l) for r in rows.values() for l in LANGUAGES):
                os.remove(path)
                stats["orphans"] += 1
    print("loc extract: %(added)d added, %(changed)d changed, %(carried)d carried over, "
          "%(obsolete)d obsolete, %(removed)d removed, %(files)d CSV files written, %(orphans)d removed files"
          % defaultdict(int, stats))


# ---------------------------------------------------------------------------
# Validation

class Charset:
    def __init__(self):
        self.chars = {}
        self.consts = set()
        for line in open(p("charmap.txt"), encoding="utf-8"):
            line = line.split("@")[0].strip()
            m = re.match(r"'(.+)'\s*=\s*([0-9A-Fa-f]{2})", line)
            if m:
                ch = m.group(1).replace("\\'", "'")
                self.chars.setdefault(ch, int(m.group(2), 16))
                continue
            m = re.match(r"([A-Z_0-9]+)\s*=", line)
            if m:
                self.consts.add(m.group(1))
        src = open(p("src", "fonts.c"), encoding="utf-8").read()
        m = re.search(r"gFontNormalLatinGlyphWidths\[\]\s*=\s*\{(.*?)\};", src, re.S)
        self.widths = [int(x) for x in re.findall(r"\d+", re.sub(r"//.*", "", m.group(1)))] if m else []

    def width(self, line):
        line = re.sub(r"^\{TEXT_COLORS [A-Z_ ]+\}[^{]*\{TEXT_COLORS [A-Z_ ]+\} ?", "", line)
        line = re.sub(r"\{(PLAYER|RIVAL)\}", "MMMMMMM", line)
        line = line.replace("{OA}", "o")
        line = re.sub(r"\{STR_VAR_\d\}", "MMMMMMMMMM", line)
        line = re.sub(r"\{[^}]*\}", "", line).replace("\\\"", "\"").replace("$", "")
        w = 0
        for ch in line:
            code = self.chars.get(ch)
            w += self.widths[code] if code is not None and code < len(self.widths) else 6
        return w

    def bad_chars(self, text):
        bare = re.sub(r"\{[^}]*\}|\\.", "", text)
        return sorted(set(c for c in bare if c not in self.chars))


_PH = re.compile(r"\{(?:PLAYER|RIVAL|KUN|STR_VAR_\d|B_[A-Z_0-9]+|DYNAMIC \w+|[A-Z_]*NAME[A-Z_]*)\}")


def check_row(cs, file, row, lang, field_text):
    errs, warns = [], []
    en, tr = row["en"], row[lang]
    if "\n" in tr or "\t" in tr:
        errs.append("contains a literal line break or tab")
    if en.endswith("$") != tr.endswith("$"):
        errs.append("must %s with '$' like the English text" % ("end" if en.endswith("$") else "not end"))
    if re.search(r'(?<!\\)"', tr):
        errs.append('unescaped " (write \\")')
    if "{OA}" in tr and not field_text:
        errs.append("{OA} only works in message box text (data/maps, data/scripts, data/text)")
    known = set(re.findall(r"\{[^}]*\}", en)) | {"{OA}"}
    for code in sorted(set(re.findall(r"\{[^}]*\}", tr)) - known):
        words = code[1:-1].split()
        if not words or "\\" in code or not (words[0] in cs.consts or re.fullmatch(r"0x[0-9A-Fa-f]+", words[0])):
            errs.append("unknown control code " + code)
    if tr.count("{") != tr.count("}"):
        errs.append("unbalanced { }")
    bad = cs.bad_chars(tr)
    if bad:
        errs.append("characters not in charmap.txt: " + " ".join(bad))
    fam = lambda t: set(re.sub(r"(TEAM)[12]|(PREFIX)2", r"\1\2", x) for x in _PH.findall(t))
    extra = fam(tr) - fam(en)
    missing = fam(en) - fam(tr)
    if extra:
        errs.append("placeholders not in the English text: " + " ".join(sorted(extra)))
    if missing:
        warns.append("placeholders not used: " + " ".join(sorted(missing)))
    if field_text:
        en_max = max(pg.count("\\n") for pg in en.split("\\p"))
        if any(pg.count("\\n") > max(1, en_max) for pg in tr.split("\\p")):
            errs.append("a page has more than two lines; use \\l to scroll or \\p for a new page")
        limit = max(208, max((cs.width(s) for s in re.split(r"\\[nlp]", en)), default=0))
        for seg in re.split(r"\\[nlp]", tr):
            w = cs.width(seg)
            if w > limit:
                errs.append("line is %dpx wide, limit %dpx: %s" % (w, limit, seg))
    for pattern, width, lines in BOXES.get(file, ()):
        if not re.search(pattern, row["key"]):
            continue
        segs = tr.split("\\n")
        if len(segs) > lines:
            errs.append("text has %d lines, the box holds %d" % (len(segs), lines))
        for seg in segs:
            if cs.width(seg) > width:
                errs.append("line is %dpx wide, the box holds %dpx: %s" % (cs.width(seg), width, seg))
    return errs, warns


# Fixed-size boxes: (pixel width, lines). Bag description window is 14 tiles
# printed at x=3; move descriptions are shown in the summary/battle info boxes;
# ability descriptions are one line in the 160 px summary window.
BOXES = {
    "src/data/items.h": [(r"\.description$", 109, 3)],
    "src/data/moves_info.h": [(r"\.description$", 154, 2)],
    "src/data/abilities.h": [(r"\.description$", 158, 1)],
    # PokéNav journal card: 28-tile window, text printed at x=4 from y=40.
    "src/se_journal_data.c": [(r"^text@", 212, 5), (r"^place@", 212, 1)],
    "src/se_journal_side.c": [(r"^text@", 212, 5), (r"^place@", 212, 1)],
}


def is_field_text(file, row):
    return file.startswith("data/maps/") or file.startswith("data/text/") or file.startswith("data/scripts/")


def cmd_generate(args):
    lang = args.lang
    cs = Charset()
    out_dir = p("build", "loc", lang)
    tbl_dir = os.path.join(out_dir, "strings")
    report = []
    totals = defaultdict(int)
    tables = {}
    for path in sorted(glob.glob(p(TEXT_DIR, "**", "*.csv"), recursive=True)):
        file = os.path.relpath(path, p(TEXT_DIR))[:-4].replace(os.sep, "/")
        rel = os.path.relpath(path, ROOT)
        lines = {}
        with open(path, encoding="utf-8", newline="") as f:
            for i, r in enumerate(csv.DictReader(f), 2):
                lines[r["key"]] = i
        entries = []
        for key, row in read_csv(path).items():
            if "obsolete" in row["status"]:
                continue
            totals["units"] += 1
            if not row.get(lang):
                totals["missing"] += 1
                report.append("%s:%d: missing: %s: %s" % (rel, lines.get(key, 0), key, row["en"][:80]))
                continue
            errs, warns = check_row(cs, file, row, lang, is_field_text(file, row))
            if is_stale(row, lang):
                totals["stale"] += 1
                warns.append("stale: the English text changed after it was translated")
            for e in errs:
                report.append("%s:%d: error: %s [%s]: %s" % (rel, lines.get(key, 0), key, lang, e))
            for w in warns:
                report.append("%s:%d: warning: %s [%s]: %s" % (rel, lines.get(key, 0), key, lang, w))
            if errs:
                totals["errors"] += 1
                continue
            totals["translated"] += 1
            entries.append("%s\t%s\n" % (fnv1a(row["en"]), row[lang]))
        if entries:
            tables[file] = "".join(sorted(entries))
    if not args.report_only:
        os.makedirs(tbl_dir, exist_ok=True)
        wanted = set()
        for file, data in tables.items():
            tp = os.path.join(tbl_dir, file + ".tbl")
            wanted.add(os.path.normpath(tp))
            if not (os.path.exists(tp) and open(tp, encoding="utf-8").read() == data):
                os.makedirs(os.path.dirname(tp), exist_ok=True)
                with open(tp, "w", encoding="utf-8") as f:
                    f.write(data)
        for tp in glob.glob(os.path.join(tbl_dir, "**", "*.tbl"), recursive=True):
            if os.path.normpath(tp) not in wanted:
                os.remove(tp)
        write_deps(lang, out_dir, tbl_dir, wanted)
    with open(os.path.join(out_dir, "report.txt") if not args.report_only else os.devnull, "w", encoding="utf-8") as f:
        f.write("\n".join(report) + "\n")
    summary = ("loc %s: %d strings, %d translated, %d missing, %d stale, %d with errors"
               % (lang, totals["units"], totals["translated"], totals["missing"], totals["stale"], totals["errors"]))
    shown = [r for r in report if args.verbose or ": error:" in r]
    for r in shown[: (None if args.verbose else 40)]:
        print(r)
    print(summary)
    if totals["errors"] or (args.strict and (totals["missing"] or totals["stale"])):
        return 1
    return 0


def write_deps(lang, out_dir, tbl_dir, tables):
    """Objects depend on the tables of the files their strings come from."""
    _, by_tu = load_dump()
    obj_dir = "build/emerald-%s" % lang
    lines = []
    for tu, files in sorted(by_tu.items()):
        deps = [os.path.relpath(os.path.join(tbl_dir, f + ".tbl"), ROOT) for f in sorted(files)
                if os.path.normpath(os.path.join(tbl_dir, f + ".tbl")) in tables]
        if not deps:
            continue
        obj = "%s/%s.o" % (obj_dir, os.path.splitext(tu)[0])
        lines.append("%s: %s\n" % (obj, " ".join(deps)))
    data = "".join(lines)
    dp = os.path.join(out_dir, "deps.mk")
    if not (os.path.exists(dp) and open(dp).read() == data):
        with open(dp, "w") as f:
            f.write(data)


# ---------------------------------------------------------------------------

def area(file):
    if file.startswith("data/maps/"):
        return "maps"
    if file.startswith("data/"):
        return file.split("/")[1] if "/" in file[5:] else "data"
    if file.startswith("src/data/"):
        return "src/data"
    return "src"


def cmd_stats(args):
    per = defaultdict(lambda: defaultdict(int))
    for path in glob.glob(p(TEXT_DIR, "**", "*.csv"), recursive=True):
        file = os.path.relpath(path, p(TEXT_DIR))[:-4]
        for row in read_csv(path).values():
            if "obsolete" in row["status"]:
                continue
            a = area(file)
            per[a]["units"] += 1
            for lang in LANGUAGES:
                if row.get(lang):
                    per[a][lang] += 1
                    if is_stale(row, lang):
                        per[a][lang + "_stale"] += 1
    tot = defaultdict(int)
    print("%-12s %7s " % ("area", "strings") + " ".join("%14s" % l for l in LANGUAGES))
    for a in sorted(per):
        d = per[a]
        for k, v in d.items():
            tot[k] += v
        print("%-12s %7d " % (a, d["units"]) + " ".join(
            "%7d %5.1f%%" % (d[l], 100.0 * d[l] / max(1, d["units"])) for l in LANGUAGES))
    print("%-12s %7d " % ("total", tot["units"]) + " ".join(
        "%7d %5.1f%%" % (tot[l], 100.0 * tot[l] / max(1, tot["units"])) for l in LANGUAGES))


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    e = sub.add_parser("extract")
    e.add_argument("--prune", action="store_true")
    g = sub.add_parser("generate")
    g.add_argument("--lang", required=True, choices=LANGUAGES)
    g.add_argument("--strict", action="store_true")
    g.add_argument("--report-only", action="store_true")
    g.add_argument("-v", "--verbose", action="store_true")
    sub.add_parser("stats")
    args = ap.parse_args()
    os.chdir(ROOT)
    return {"extract": cmd_extract, "generate": cmd_generate, "stats": cmd_stats}[args.cmd](args) or 0


if __name__ == "__main__":
    sys.exit(main())
