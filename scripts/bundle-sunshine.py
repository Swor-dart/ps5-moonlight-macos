#!/usr/bin/env python3
"""Stage a macOS Sunshine App with its dylibs and local pairing tool."""

import re
import shutil
import subprocess
import sys
from pathlib import Path


def run(*args):
    subprocess.run(args, check=True)


def inspect(file, option):
    return subprocess.check_output(("otool", option, file), text=True)


def stage(app, chiaki, pair, output):
    run("ditto", app, output)
    bin_dir = output / "Contents/MacOS"
    shutil.copy2(chiaki, bin_dir / "libchiaki.dylib")
    shutil.copy2(pair, bin_dir / "ps5-pair")
    queue = [bin_dir / name for name in ("Sunshine", "libchiaki.dylib", "ps5-pair")]
    copied = {}
    for file in queue:
        for line in inspect(file, "-L").splitlines()[1:]:
            dep = line.strip().split(" (", 1)[0]
            if not dep.startswith("/opt/homebrew/"):
                continue
            source = Path(dep)
            destination = bin_dir / source.name
            if source.name in copied:
                if copied[source.name] != source.resolve():
                    raise RuntimeError(f"Conflicting library versions: {dep}")
            else:
                copied[source.name] = source.resolve()
                shutil.copy2(source, destination)
                destination.chmod(0o755)
                queue.append(destination)
            if file == destination:
                run("install_name_tool", "-id", f"@rpath/{source.name}", file)
            else:
                run("install_name_tool", "-change", dep, f"@loader_path/{source.name}", file)

        rpaths = re.findall(r"\bpath (.+) \(offset \d+\)", inspect(file, "-l"))
        for rpath in rpaths:
            if rpath.startswith("/"):
                run("install_name_tool", "-delete_rpath", rpath, file)
        if file.name in ("Sunshine", "ps5-pair") and "@executable_path" not in rpaths:
            run("install_name_tool", "-add_rpath", "@executable_path", file)
    for file in queue:
        if "/opt/homebrew/" in inspect(file, "-L"):
            raise RuntimeError(f"Unresolved Homebrew dependency: {file}")
        run("codesign", "--force", "--sign", "-", file)
    run("codesign", "--force", "--sign", "-", output)
    run("codesign", "--verify", "--deep", "--strict", output)


if __name__ == "__main__":
    if len(sys.argv) != 5:
        sys.exit("Usage: bundle-sunshine.py <Sunshine.app> <libchiaki.dylib> <ps5-pair> <new-output.app>")
    app, chiaki, pair, output = map(Path, sys.argv[1:])
    if output.exists():
        sys.exit("Output already exists")
    stage(app, chiaki, pair, output)
