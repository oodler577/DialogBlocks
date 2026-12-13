"""Exercise C++ and XRC generation without changing the packaged samples."""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import xml.etree.ElementTree as ET

NAMESPACE = "http://www.anthemion.co.uk"
NS = {"db": NAMESPACE}
FORMS = {"FrameOne": ("wxFrame", "ID_FRAME"), "MyDialog": ("wxDialog", "ID_DIALOG")}
EDIT = b"// DialogBlocks CI: preserve this hand-written code."
NEW_TITLE = "Frame One Maintenance Test"

def configure_project(source, destination, title=None):
    ET.register_namespace("", NAMESPACE)
    design = ET.parse(source)
    header = design.find("db:header", NS)
    header.find('db:string[@name="xrc_filename"]', NS).text = '"smoke.xrc"'
    found = set()
    for definition in design.findall(".//db:document", NS):
        name = definition.findtext('db:string[@name="proxy-Class"]', namespaces=NS)
        if name is None or name.strip('"') not in FORMS:
            continue
        name = name.strip('"')
        found.add(name)
        for field, suffix in (("Header filename", "h"), ("Implementation filename", "cpp")):
            definition.find(f'db:string[@name="proxy-{field}"]', NS).text = (
                f'"{name.lower()}.{suffix}"'
            )
        if name == "FrameOne" and title:
            for field in ("proxy-Title", "title"):
                definition.find(f'db:string[@name="{field}"]', NS).text = f'"{title}"'
    if found != set(FORMS):
        raise SystemExit(f"Expected both sample forms, found {found}")
    design.write(destination, encoding="utf-8", xml_declaration=True)

def run(exe, profile, env, output, label, args):
    log = output / f"{label}.log"
    command = [str(exe), f"--write={log}", *map(str, args)]
    try:
        result = subprocess.run(
            command, cwd=profile, env=env, capture_output=True,
            text=True, errors="replace", timeout=50, check=False,
        )
    except subprocess.TimeoutExpired as error:
        raise SystemExit(f"{label} did not finish within {error.timeout} seconds. See {log}")
    print(f"{label} exit {result.returncode}", flush=True)
    (output / f"{label}.txt").write_text(
        f"Exit {result.returncode}\n{result.stdout}\n{result.stderr}", encoding="utf-8"
    )
    # Old wxWidgets uses a nonzero status when OnInit returns false after
    # completing a command. Validate fresh outputs and record the status.
    legacy_status = 0xFFFFFFFF if os.name == "nt" else 255
    if result.returncode not in (0, legacy_status):
        raise SystemExit(f"{label}: unexpected process status {result.returncode}")

def check_xrc(path, title):
    root = ET.parse(path).getroot()
    objects = root.findall("{*}object")
    for form, (widget, control_id) in FORMS.items():
        if not any(
            obj.get("class") == widget and obj.get("name") in (form, control_id)
            for obj in objects
        ):
            raise SystemExit(f"Missing {widget} for {form} in {path}")
    if title not in [node.text for node in root.iterfind(".//{*}title")]:
        raise SystemExit(f"Missing {title!r} in {path}")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("sample", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--version", default="5.22")
    parser.add_argument("--reference", action="store_true")
    parser.add_argument("--cxx-config", type=Path)
    args = parser.parse_args()
    exe, sample, output = (p.resolve() for p in (args.exe, args.sample, args.output))
    output.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="dialogblocks smoke ") as directory:
        workspace = Path(directory)
        profile = workspace / "profile"
        profile.mkdir()
        env = dict(os.environ, **dict.fromkeys(
            ("HOME", "XDG_CONFIG_HOME", "APPDATA", "LOCALAPPDATA", "USERPROFILE"), str(profile)
        ))
        env.pop("DIALOGBLOCKSDIR", None)
        if os.name != "nt":
            run(exe, profile, env, output, "version", ["--version"])
            version = (output / "version.txt").read_text(encoding="utf-8")
            log = output / "version.log"
            if log.exists():
                version += log.read_text(encoding="utf-8", errors="replace")
            if not re.search(rf"\bVersion {re.escape(args.version)}\b", version):
                raise SystemExit(f"Unexpected version output: {version}")
        fixture_dir = workspace / "project files"
        shutil.copytree(sample.parent, fixture_dir)
        project = fixture_dir / sample.name
        for form in FORMS:
            for suffix in ("h", "cpp"):
                (fixture_dir / f"{form.lower()}.{suffix}").unlink(missing_ok=True)
        xrc = fixture_dir / "smoke.xrc"
        xrc.unlink(missing_ok=True)
        configure_project(sample, project)
        run(exe, profile, env, output, "generate", ["--generate", "--overwrite", project])
        for form in FORMS:
            for suffix in ("h", "cpp"):
                path = fixture_dir / f"{form.lower()}.{suffix}"
                if not path.is_file() or form.encode("ascii") not in path.read_bytes():
                    raise SystemExit(f"Missing fresh {form} code in {path}")
        run(exe, profile, env, output, "resource", ["--resource", project])
        check_xrc(xrc, "Frame One")
        frame = fixture_dir / "frameone.cpp"
        original = frame.read_bytes()
        newline = b"\r\n" if b"\r\n" in original else b"\n"
        other_newline = b"\n" if newline == b"\r\n" else b"\r\n"
        custom = EDIT + other_newline + b"// Keep the final line unterminated."
        frame.write_bytes(original + newline + custom)
        configure_project(sample, project, NEW_TITLE)
        run(exe, profile, env, output, "merge", ["--generate", project])
        merged = frame.read_bytes()
        if merged.count(EDIT) != 1:
            raise SystemExit("The merge did not preserve exactly one copy of the custom edit")
        header = (fixture_dir / "frameone.h").read_bytes()
        if NEW_TITLE.encode() not in header and NEW_TITLE.encode() not in merged:
            raise SystemExit("The merge did not update the C++ title")
        if not args.reference and not merged.endswith(custom):
            raise SystemExit("The merge changed the custom code's line endings")
        run(exe, profile, env, output, "merge-again", ["--generate", project])
        if not args.reference and frame.read_bytes() != merged:
            raise SystemExit("No-change regeneration changed the C++ implementation")
        xrc.unlink()
        run(exe, profile, env, output, "resource-after-edit", ["--resource", project])
        check_xrc(xrc, NEW_TITLE)
        if args.cxx_config:
            flags = subprocess.check_output(
                [str(args.cxx_config.resolve()), "--cxxflags"], text=True
            )
            import shlex
            subprocess.run(
                ["g++-12", *shlex.split(flags), "-fsyntax-only",
                 str(fixture_dir / "frameone.cpp"), str(fixture_dir / "mydialog.cpp")],
                cwd=fixture_dir, check=True, timeout=40,
            )
        if not args.reference:
            before = frame.read_bytes()
            run(exe, profile, env, output, "missing-project",
                ["--generate", fixture_dir / "absent.pjd"])
            details = (output / "missing-project.txt").read_text(encoding="utf-8")
            log = output / "missing-project.log"
            if log.exists():
                details += log.read_text(encoding="utf-8", errors="replace")
            if "Could not open" not in details or frame.read_bytes() != before:
                raise SystemExit("Missing-project failure was not reported safely")
        if not args.reference:
            original_header = (fixture_dir / "frameone.h").read_bytes()
            # Keep the implementation path valid, but make the header's
            # parent an ordinary file so the second write cannot succeed.
            (fixture_dir / "blocked").write_text("This is not a directory.", encoding="ascii")
            design = ET.parse(project)
            for definition in design.findall(".//db:document", NS):
                if definition.findtext('db:string[@name="proxy-Class"]', namespaces=NS) == '"FrameOne"':
                    definition.find('db:string[@name="proxy-Header filename"]', NS).text = '"blocked/frameone.h"'
                    break
            design.write(project, encoding="utf-8", xml_declaration=True)
            run(exe, profile, env, output, "failed-overwrite",
                ["--generate", "--overwrite", project])
            if frame.read_bytes() != before:
                raise SystemExit("A failed header write changed the previous implementation")
            if (fixture_dir / "frameone.h").read_bytes() != original_header:
                raise SystemExit("A failed header write changed the previous header")
            if list(fixture_dir.glob("*.dialogblocks-backup")):
                raise SystemExit("Rollback left a backup after restoring the outputs")
            diagnostic = output / "failed-overwrite.log"
            if not diagnostic.exists() or "Generation stopped" not in diagnostic.read_text(
                encoding="utf-8", errors="replace"
            ):
                raise SystemExit("The failed overwrite was not reported")
            configure_project(sample, project, NEW_TITLE)
            run(exe, profile, env, output, "retry", ["--generate", project])
            if frame.read_bytes().count(EDIT) != 1:
                raise SystemExit("Retry failed to preserve the custom edit")
        generated = output / "generated"
        generated.mkdir(exist_ok=True)
        for pattern in ("*.h", "*.cpp", "*.xrc"):
            for path in fixture_dir.glob(pattern):
                shutil.copy2(path, generated / path.name)
    print("Fresh-profile C++ and XRC checks passed.", flush=True)

if __name__ == "__main__":
    main()
