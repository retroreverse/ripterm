"""Prepare a DOS work disk, then join the objects produced by BUILD RIPTERM."""
import argparse
from pathlib import Path
import shutil
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import build
import bc
import ripterm

ROOT = Path(ripterm.H)
DOS = ROOT / "work" / "dosbuild"
SRC = ROOT / "src"


def prepare():
    if DOS.exists():
        shutil.rmtree(DOS)
    DOS.mkdir(parents=True)
    shutil.copyfile(ROOT / "BUILD.BAT", DOS / "BUILD.BAT")
    dialconv = SRC / "DIALCONV.C"
    text = dialconv.read_text(encoding="utf-8")
    (DOS / dialconv.name).write_bytes(text.replace("\n", "\r\n").encode("cp437"))

    plan = ripterm.compile_plan(ripterm.modules())
    commands, names = ripterm.stage_sources(DOS / "RIP", plan)
    with (DOS / "RIP" / "RIPCC.BAT").open("w", newline="\r\n") as batch:
        print("@echo off", file=batch)
        for line in commands:
            print(line, file=batch)
            level = 2 if "TASM " in line else 1
            print("if errorlevel", level, "goto end", file=batch)
        print("echo ok>RIPCC.OK\n:end", file=batch)
    with (DOS / "RIP" / "FILES.TXT").open("w", newline="\r\n") as index:
        for stem, (module, filename) in names.items():
            print(stem, module, filename, file=index)
    print("DOS files in", DOS)


def join():
    src = DOS / "RIP"
    files = {path.name.upper(): path for path in src.iterdir()}
    if "RIPCC.OK" not in files:
        sys.exit("Run BUILD RIPTERM in DOS first.")
    objects = {}
    for line in (src / "FILES.TXT").read_text().splitlines():
        stem, module, filename = line.split()
        obj = files.get(stem + ".OBJ")
        if not obj:
            sys.exit("Missing object for %s/%s" % (module, filename))
        objects[module, filename] = obj.read_bytes()
    link = DOS / "RIPLINK"
    if link.exists():
        shutil.rmtree(link)
    link.mkdir()
    ripterm.link_inputs(ripterm.modules(), objects, str(link))
    print("Run BUILD RIPLINK in DOS.")


def pack():
    """Leave the unpacked DOS program available for debugging."""
    target = DOS / "PACKED"
    target.mkdir(exist_ok=True)
    (target / "DIALCONV.EXE").write_bytes(build.pack_dialconv(str(DOS)))
    print("Packed DIALCONV.EXE in", target)


def build_all():
    """Run both native batches, with the host join between DOS sessions."""
    prepare()
    bc.run(str(DOS), ["call BUILD.BAT ALL"], timeout=1800)
    join()
    bc.run(str(DOS), ["date " + ripterm.LINKDATE, "call BUILD.BAT RIPLINK"])
    pack()
    shutil.copyfile(DOS / "RIPTERM.EXE", DOS / "PACKED" / "RIPTERM.EXE")
    for name, (size, digest) in build.WANT.items():
        data = (DOS / "PACKED" / name).read_bytes()
        if len(data) != size or build.sha(data) != digest:
            sys.exit("Unexpected DOS build of " + name)
    print("Verified both sizes and SHA-256 hashes in", DOS / "PACKED")


if __name__ == "__main__":
    steps = {"prepare": prepare, "join": join, "pack": pack, "all": build_all}
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("step", choices=steps)
    steps[parser.parse_args().step]()
