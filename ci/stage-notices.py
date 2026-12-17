"""Stage or verify license files for maintained DialogBlocks packages."""

import argparse
import zipfile
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
WINDOWS_WX = ROOT / "wxWidgets-2.8.12"
LINUX_WX = ROOT / "wxGTK-2.8.12"


def package_files(target):
    toolkit = WINDOWS_WX if target == "windows" else LINUX_WX
    licenses = [
        ("wxWindows Library Licence", toolkit / "docs/licence.txt"),
        ("GNU Library General Public License", LINUX_WX / "docs/lgpl.txt"),
        ("Scintilla", WINDOWS_WX / "contrib/src/stc/scintilla/License.txt"),
        ("Expat", toolkit / "src/expat/COPYING"),
        ("Independent JPEG Group", toolkit / "src/jpeg/README"),
        ("TIFF", toolkit / "src/tiff/COPYRIGHT"),
    ]
    if target == "windows":
        licenses.extend([
            ("libpng", toolkit / "src/png/LICENSE"),
            ("zlib", toolkit / "src/zlib/README"),
        ])
    notices = [(ROOT / "THIRD-PARTY-NOTICES").read_bytes()]
    for name, path in licenses:
        notices.append(b"\n\n" + name.encode("ascii") + b"\n" + b"-" * len(name) + b"\n")
        notices.append(path.read_bytes())

    return {
        "LICENSE": (ROOT / "LICENSE").read_bytes(),
        "LICENSE.md": (ROOT / "LICENSE.md").read_bytes(),
        "license.txt": (ROOT / "ci/license-notice.txt").read_bytes(),
        "THIRD-PARTY-NOTICES": b"".join(notices),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", choices=("windows", "linux"))
    parser.add_argument("directory", type=Path)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    # The resource file is the runtime copy, not merely a source HTML template.
    app = ROOT / "StartingBlocks/apps/dialogblocks"
    try:
        with zipfile.ZipFile(args.directory / "dialogblocks.bin") as archive:
            if archive.testzip() is not None:
                parser.exit(1, "Corrupt dialogblocks.bin resource archive\n")
            for name in ("about.htm", "welcome.htm"):
                if archive.read(name) != (app / "resources" / name).read_bytes():
                    parser.exit(1, f"Packaged resource differs from source: {name}\n")
            about = archive.read("about.htm")
            if b"MIT License" not in about or b"Julian Smart" not in about or b"No registration key required" not in about:
                parser.exit(1, "Missing updated About notice\n")
    except (OSError, KeyError, zipfile.BadZipFile) as exc:
        parser.exit(1, f"Invalid DialogBlocks resources: {exc}\n")
    for filename, content in package_files(args.target).items():
        path = args.directory / filename
        if args.check:
            if not path.is_file() or path.read_bytes() != content:
                parser.exit(1, f"Missing or incorrect package notice: {path}\n")
        else:
            path.write_bytes(content)


if __name__ == "__main__":
    main()
