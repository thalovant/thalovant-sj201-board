#!/usr/bin/env python3
"""Check that the DKMS binary package contains only the intended SJ201 files."""

import argparse
import subprocess
import tarfile
from pathlib import Path, PurePosixPath


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("package", type=Path)
    parser.add_argument("--dpkg-deb", default="dpkg-deb")
    args = parser.parse_args()

    root = Path(__file__).resolve().parent.parent
    name = "vocalfusion-soundcard-dkms"
    config = (root / "driver/dkms.conf").read_text().splitlines()
    version = next(line.split('"')[1] for line in config if line.startswith('PACKAGE_VERSION="'))
    driver = f"usr/src/vocalfusion-soundcard-{version}"
    docs = f"usr/share/doc/{name}"
    expected = {f"{driver}/{file}" for file in ("Makefile", "dkms.conf", "vocalfusion-soundcard.c")}
    expected.update(f"{docs}/{file}" for file in ("LICENSE", "COPYING.GPL-2.0", "copyright"))
    for overlay in root.glob("sj201*.dts"):
        expected.add(f"{driver}/overlays/{overlay.name}")
        expected.add(f"usr/share/vocalfusion-soundcard/overlays/{overlay.stem}.dtbo")

    metadata = subprocess.check_output(
        [args.dpkg_deb, "--field", args.package, "Package", "Architecture"], text=True
    )
    if set(metadata.splitlines()) != {f"Package: {name}", "Architecture: all"}:
        parser.exit(1, f"Unexpected package metadata:\n{metadata}")

    actual = set()
    with subprocess.Popen(
        [args.dpkg_deb, "--fsys-tarfile", args.package], stdout=subprocess.PIPE
    ) as process:
        with tarfile.open(fileobj=process.stdout, mode="r|") as archive:
            for entry in archive:
                if entry.isdir():
                    continue
                path = PurePosixPath(entry.name).as_posix()
                if not entry.isfile() or path in actual:
                    parser.exit(1, f"Unexpected archive entry: {entry.name}\n")
                actual.add(path)
        if process.wait():
            parser.exit(1, "Could not read package data\n")

    missing = expected - actual
    extra = actual - expected - {f"{docs}/changelog.gz", f"{docs}/changelog.Debian.gz"}
    if missing or extra:
        parser.exit(1, f"Missing: {sorted(missing)}\nUnexpected: {sorted(extra)}\n")
    print(f"Verified {len(actual)} package files against the SJ201 allowlist")


if __name__ == "__main__":
    main()
