"""Update selected 5.21 help topics and rebuild the offline 5.22 books.

Use the HTB from the preserved 5.21 tree as input. It contains the rendered
HTML, navigation and images. The corresponding edits to the HelpBlocks
source are kept under manual/. Supply Free Pascal's chmcmd to rebuild CHM.
"""
import argparse
from html.parser import HTMLParser
from pathlib import Path, PurePosixPath
import re
import shutil
import subprocess
import tempfile
from urllib.parse import urlsplit, unquote
from zipfile import ZipFile

def replace(text, old, new):
    if text.count(old) != 1:
        raise ValueError(f"Expected one instance of {old!r}")
    return text.replace(old, new)

def update_topics(pages):
    manual = Path(__file__).resolve().parents[1] / "StartingBlocks/apps/dialogblocks/manual"
    license_source = (manual / "doc-0016.htd").read_bytes().decode("latin-1")
    scintilla_title = "<B>License for Scintilla and SciTE</B>"
    license_notice = license_source.split("\r\n", 1)[1].lstrip("\r\n").split(scintilla_title, 1)[0]
    license_page = pages["doc-0016.htm"]
    start = license_page.index("<B>DialogBlocks End User License Agreement</B>")
    end = license_page.index(scintilla_title, start)
    pages["doc-0016.htm"] = license_page[:start] + license_notice + license_page[end:]
    pages["doc-0005.htm"] = replace(pages["doc-0005.htm"], "Version 5.21", "Version 5.22")
    pages["doc-0026.htm"] = replace(
        pages["doc-0026.htm"], '<A NAME="formatting">Element shortcuts',
        '<A NAME="element"></A><A NAME="formatting">Element shortcuts',
    )
    pages["doc-0015.htm"] = re.sub(
        r"(?s)(<H2>Registration</H2>).*?(</FONT>\s*</BODY>)",
        r"\1" + "\r\nDialogBlocks 5.20 and later run without a registration key. "
        r"DialogBlocks 5.22 uses the same registration behavior.<P>" + "\r\n" + r"\2",
        pages["doc-0015.htm"],
    )
    pages["doc-0063.htm"] = re.sub(
        r"(?s)(<H2>Registration dialog</H2>).*?(</FONT>\s*</BODY>)",
        r"\1" + "\r\nThis dialog applied to releases earlier than 5.20. "
        r"DialogBlocks 5.22 does not require a name or key.<P>" + "\r\n" + r"\2",
        pages["doc-0063.htm"],
    )
    menu = replace(
        pages["doc-0022.htm"], 'HREF="doc-0057.htm">New Project Dialog',
        'HREF="doc-0073.htm">New Project Wizard',
    )
    menu, count = re.subn(
        r"(?s)<TR><TD WIDTH=30>\s*<TD VALIGN=TOP WIDTH=158>\s*"
        r'<FONT FACE="Arial, Lucida, Helvetica">\s*<B>Register DialogBlocks\.\.\.</B>'
        r".*?</FONT></TD></TR>", "", menu,
    )
    if count != 1:
        raise ValueError("Registration menu markup changed")
    pages["doc-0022.htm"] = menu
    pages["doc-0142.htm"] = replace(
        pages["doc-0142.htm"], "If you have registered DialogBlocks, you can\r\nuse ImageBlocks",
        "The separate historical ImageBlocks utility can be used",
    )
    pages["doc-0167.htm"] = replace(
        pages["doc-0167.htm"], "In registered copies of DialogBlocks,\r\nWindows RC",
        "Windows RC",
    )
    if "demo version" in pages["doc-0015.htm"] or "enter your user" in pages["doc-0063.htm"]:
        raise ValueError("Registration topic markup changed")

class LocalLinks(HTMLParser):
    def __init__(self):
        super().__init__()
        self.targets = set()

    def handle_starttag(self, tag, attrs):
        for name, value in attrs:
            if name not in ("href", "src") or not value:
                continue
            parsed = urlsplit(value)
            if not parsed.scheme and not parsed.netloc and parsed.path:
                self.targets.add(unquote(parsed.path))

def check_links(pages, filenames):
    for name, markup in pages.items():
        if name.endswith(".htm"):
            links = LocalLinks()
            links.feed(markup)
            missing = links.targets - filenames
            if missing:
                raise ValueError(f"{name} links to missing files {sorted(missing)}")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--chmcmd", default="chmcmd")
    args = parser.parse_args()
    output = args.destination.resolve()
    output.mkdir(parents=True, exist_ok=True)
    with ZipFile(args.reference) as old, tempfile.TemporaryDirectory() as directory:
        contents = old.infolist()
        names = set(old.namelist())
        pages = {name: old.read(name).decode("latin-1") for name in names if name.endswith(".htm")}
        update_topics(pages)
        check_links(pages, names)
        work = Path(directory)
        with ZipFile(output / "dialogblocks.htb", "w") as new:
            for info in contents:
                name = info.filename
                path = PurePosixPath(name)
                if path.is_absolute() or ".." in path.parts or info.is_dir():
                    raise ValueError(f"Unexpected help archive entry {name!r}")
                data = pages[name].encode("latin-1") if name in pages else old.read(name)
                new.writestr(info, data)
                dest = work / name
                dest.parent.mkdir(exist_ok=True, parents=True)
                dest.write_bytes(data)
        subprocess.run([args.chmcmd, "dialogblocks.hhp"], cwd=work, check=True)
        chm = work / "dialogblocks.chm"
        if not chm.read_bytes().startswith(b"ITSF"):
            raise ValueError("The compiler did not produce a CHM file")
        shutil.copyfile(chm, output / chm.name)

if __name__ == "__main__":
    main()
