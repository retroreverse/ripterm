#!/usr/bin/env python3
"""Check RIPterm source conventions and the link-order crosswalks."""

import argparse
import csv
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
SRC = ROOT / "src" / "ripterm"
MAP = ROOT / "build" / "ripterm" / "link" / "RIPTERM.MAP"
OLD = re.compile(r"f_[0-9a-f]{5}|o\d{2,}_[0-9a-f]{4}|g_[0-9a-f]{4}", re.I)
LOCAL = re.compile(r"\b(?:[aprv]\d+|v_[0-9a-f]+|L[0-9a-f]{3,})\b")
PROSE = re.compile(
    r"\b(?:was\s+\w+|original|match|byte|exact|reconstruct\w*|decomp\w*|"
    r"preserve|intentional|do\s+not|rule\s+\d+|IDA|Ghidra|Capstone)\b"
    r"|NOTE:|\(sic\)|`|[\u2190-\u21ff\u2014]|\b[0-9a-f]{4}:[0-9a-f]{4}\b",
    re.I,
)
# TASM also uses BYTE to specify segment alignment and symbol types.
TYPE = re.compile(
    r"\bbyte(?=\s+ptr\b)|(?<=segment )byte\b|(?<=label )byte\b|"
    r"(?<=:)byte\b",
    re.I,
)
DOS = re.compile(r"[A-Z_][A-Z0-9_]{0,7}")
DEVICE = re.compile(r"(?:CON|PRN|AUX|NUL|COM\d|LPT\d|EGAVGA)$")
errors = []
hits = Counter()


def check(ok, message):
    if not ok:
        errors.append(message)


def table(name):
    with (HERE / (name + ".TSV")).open(encoding="ascii", newline="") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def scan(path):
    rel = path.relative_to(SRC)
    text = path.read_bytes().decode("latin1")
    asm = path.suffix == ".ASM"
    lines = text.splitlines()
    if path.suffix in (".C", ".H", ".ASM"):
        header = lines[0] if lines else ""
        check(header.startswith("; " if asm else "/* ") and len(header) <= 70,
              f"{rel} missing or oversized header")
        if not asm:
            check(header.endswith(" */"), f"{rel} multiline header")
        hits["lines"] += len(lines)
        hits["comments"] += text.count(";" if asm else "/*")
    for no, line in enumerate(lines, 1):
        loc = f"{rel}:{no}"
        check(len(line.expandtabs()) <= 79, f"{loc} over 79 columns")
        check(line.isascii(), f"{loc} non-ASCII source")
        if OLD.search(line):
            hits["synthetic"] += 1
            errors.append(f"{loc} address-based symbol")
        # Command grammar strings can start with a lower-case letter and width.
        code = re.sub(r'"(?:\\.|[^"\\])*"', '', line)
        if LOCAL.search(code):
            hits["locals"] += 1
            errors.append(f"{loc} anonymous argument, local or label")
        if asm:
            code, sep, comment = line.partition(";")
            line = TYPE.sub("", code) + sep + comment
        for token in PROSE.findall(line):
            hits["prose"] += 1
            errors.append(f"{loc} prohibited text {token!r}")
    return text


def check_artwork(sources):
    """Only the BGI planes should need a raw hex dump in a data module."""
    arrays = re.compile(
        r"^unsigned char (\w+)\[(\d+)\]\s*=\s*\{([^}]+)\};", re.M)
    images = []
    for rel, text in sources.items():
        if rel.name != "DATA.C":
            continue
        for name, size, body in arrays.findall(text):
            if rel.parent.name != "ARTWORK":
                check("0x" not in body.lower(), f"{rel} raw hex table {name}")
                continue
            pixels = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
            try:
                data = bytes(int(x.strip(), 0) for x in pixels.split(",") if x.strip())
            except ValueError:
                errors.append(f"{rel} invalid image data in {name}")
                continue
            check(len(data) == int(size), f"{name} incomplete image initializer")
            if name in ("ButtonImagePart3", "ButtonImagePart6") and images:
                images[-1] += data
            else:
                images.append(data)
    check(len(images) == 13, "expected 13 BGI pictures")
    for i, data in enumerate(images, 1):
        width = int.from_bytes(data[:2], "little") + 1
        height = int.from_bytes(data[2:4], "little") + 1
        # BGI stores the maximum coordinates, four planes and a spare word.
        expected = 6 + height * 4 * ((width + 7) // 8)
        check(len(data) == expected, f"BGI picture {i} size for {width} x {height}")


def check_map(layout, symbols, private):
    text = MAP.read_text(encoding="latin1")
    segments = {}
    for start, size, name, group in re.findall(
        r"^ +([0-9A-F]+)H +[0-9A-F]+H +([0-9A-F]+)H +(\w+_TEXT) *(\S*) *$",
        text, re.M
    ):
        segments[name, group] = (start, int(size, 16))
    for row in layout:
        seg = row["segment"]
        group = {"overlay": ":OVY", "last": ""}.get(row["group"], "CODE")
        check(segments.get((seg, group)) == (row["start_hex"], int(row["code_bytes"])),
              f"{seg} differs from TLINK map")
        if group == ":OVY":
            check(segments.get((seg, "STUBSEG"), ("",))[0] == row["stub_hex"],
                  f"{seg} overlay stub differs")
    public = {name: (int(seg, 16), int(off, 16)) for seg, off, name in re.findall(
        r"^ +([0-9A-F]{4}):([0-9A-F]{4}) +(?:idle +)?_(\w+) *$", text, re.M
    )}
    modules = {r["module"]: r for r in layout}
    for row in symbols:
        name = row["symbol"]
        if name in private:
            check(name not in public, f"{name} unexpectedly public")
            continue
        mod = modules[row["module"]]
        seg, off = public.get(name, (-1, -1))
        if row["kind"] != "data":
            if mod["group"] == "overlay":
                check(seg * 16 == int(mod["stub_hex"], 16), f"{name} wrong stub")
            else:
                off += seg * 16 - int(mod["start_hex"], 16)
        check(off == int(row["offset_hex"], 16), f"{name} wrong map position")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--map", action="store_true",
                        help="also compare against the last TLINK map")
    args = parser.parse_args()
    sys.dont_write_bytecode = True
    sys.path.insert(0, str(ROOT / "tools"))
    import ripterm

    try:
        modules = ripterm.modules()
    except (ValueError, UnboundLocalError) as exc:
        print(f"Invalid MODULES.TXT ({exc})", file=sys.stderr)
        return 1
    layout, shape, symbols = map(table, ("LAYOUT", "SHAPE", "SYMBOLS"))
    sources = {p.relative_to(SRC): scan(p) for p in SRC.rglob("*") if p.is_file()}
    check_artwork(sources)
    expected = {Path("MODULES.TXT"), Path("RIPTYPES.H")}
    check(Counter(r["group"] for r in layout) ==
          {"root": 55, "library": 103, "last": 1, "overlay": 127},
          "link group counts changed")
    check(len(layout) == len(modules) == 286, "module count changed")
    for name in ("C", "ASM"):
        size = sum(int(r["code_bytes"]) for r in shape if r["language"] == name)
        check(size == {"C": 279854, "ASM": 11315}[name], f"{name} code size changed")
    check(len(set(m.name for m in modules)) == len(modules), "duplicate module")
    check(Counter(r["language"] for r in shape) == {"C": 1219, "ASM": 27},
          "function counts changed")
    check(Counter(r["kind"] for r in symbols) ==
          {"data": 4015, "function": 1246, "entry": 8}, "symbol counts changed")
    for col in ("legacy", "symbol"):
        check(len({r[col] for r in symbols}) == len(symbols), f"duplicate {col}")
    crosswalk = {r["symbol"]: r for r in symbols}
    by_module = defaultdict(list)
    data_count = Counter()
    definitions = {}
    for rel, text in sources.items():
        if rel.suffix == ".ASM":
            found = re.findall(r"^_(\w+)\s+label\s+", text, re.M)
        elif rel.name == "DATA.C":
            found = re.findall(
                r"^(?!extern )\w[^=;\n]*?\b(\w+)\s*(?=[\[;=])", text, re.M)
        else:
            found = re.findall(
                r"^(?!extern )\w[^;(\n]*?\b(\w+)\([^;{}]*?\)(?:\s+[^{}]*)?\n\{",
                text, re.M)
        definitions[rel] = set(found)
    for row in symbols:
        name = row["symbol"]
        rel = Path(row["module"]) / row["source"]
        if row["kind"] == "data":
            data_count[row["module"]] += 1
        check(name in definitions.get(rel, set()), f"{rel} missing {name}")
    for row in shape:
        by_module[row["module"]].append(row)
        item = crosswalk.get(row["function"], {})
        check(item.get("kind") == "function" and
              all(item.get(k) == row[k] for k in ("module", "source", "offset_hex")),
              f"{row['function']} inconsistent symbol and shape records")
    for i, (m, row) in enumerate(zip(modules, layout), 1):
        name = m.name
        check(DOS.fullmatch(name) and not DEVICE.fullmatch(name),
              f"{name} invalid or reserved module")
        check((name, i, m.part, " ".join(m.attr), m.opt, name + "_TEXT") ==
              (row["module"], int(row["order"]), row["group"], row["attributes"],
               row["switches"], row["segment"]), f"{name} layout changed")
        entries = by_module[name]
        for entry in entries:
            scope = "public" if m.public is None or entry["public_order"] else "private"
            check(entry["scope"] == scope, f"{name} visibility changed")
        check([r["function"] for r in entries] == list(m.entry.values()),
              f"{name} source order changed")
        exported = sorted((int(r["public_order"]), r["function"])
                          for r in entries if r["public_order"])
        check(exported == list(enumerate(m.public or [], 1)),
              f"{name} overlay public order changed")
        check(int(row["globals"]) == data_count[name], f"{name} data count")
        check([f for f, _ in m.src if f.startswith("DATA.")] ==
              ([row["data"]] if row["data"] else []), f"{name} data file")
        for ext in ("C", "ASM"):
            check(sum(r["language"] == ext for r in entries) == int(row[ext.lower()]),
                  f"{name} {ext} count")
        offset = 0
        for j, entry in enumerate(entries, 1):
            f = entry["source"]
            check(m.entry.get(f) == entry["function"] and j == int(entry["order"])
                  and entry["switches"] == dict(m.src).get(f)
                  and f.endswith("." + entry["language"]), f"{name}/{f} entry")
            check(offset == int(entry["offset_hex"], 16), f"{name}/{f} offset")
            offset += int(entry["code_bytes"])
        check(offset == int(row["code_bytes"]), f"{name} segment size")
        for f, _ in m.src:
            rel = Path(name) / f
            check(DOS.fullmatch(rel.stem) and not DEVICE.fullmatch(rel.stem)
                  and rel.suffix in (".C", ".ASM"), f"{rel} invalid DOS name")
            check(rel not in expected, f"{rel} duplicate source")
            expected.add(rel)
    for path in set(sources) ^ expected:
        errors.append(f"{path} manifest and source tree disagree")
    glossary = table("GLOSSARY")
    check(bool(glossary), "empty glossary")
    for row in glossary:
        for name in row["symbols"].split():
            check(name in crosswalk, f"unknown glossary symbol {name}")
    density = 100 * hits["comments"] / max(hits["lines"], 1)
    check(2 <= density <= 5, f"comment density {density:.2f}")
    if args.map:
        if MAP.exists():
            private = {r["function"] for r in shape if r["scope"] == "private"}
            check_map(layout, symbols, private)
        else:
            errors.append("TLINK map missing. Run python3 build.py RIPTERM first.")
    print(f"{len(layout)} modules, {len(shape)} functions, {len(symbols)} symbols")
    print(f"{hits['synthetic']} synthetic addresses, {hits['locals']} anonymous locals"
          f" or labels, {hits['prose']} banned prose tokens")
    print(f"{density:.2f} comments per 100 lines, {len(errors)} errors")
    for error in errors[:40]:
        print(error, file=sys.stderr)
    return int(bool(errors))


if __name__ == "__main__":
    sys.exit(main())
