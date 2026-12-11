import os
from pathlib import Path
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET

exe, project, output = (Path(argument).resolve() for argument in sys.argv[1:])
with tempfile.TemporaryDirectory() as directory:
    profile = Path(directory)
    env = dict(os.environ, HOME=directory, XDG_CONFIG_HOME=directory,
               APPDATA=directory, LOCALAPPDATA=directory, USERPROFILE=directory)
    results = []
    # Windows displays --version in a modal wxLog GUI. The PowerShell
    # packager checks the version from the executable's PE resource.
    commands = ([] if os.name == 'nt' else [['--version']])
    commands.extend((['--generate', str(project)], ['--resource', str(project)]))
    for command in commands:
        if command[0] == '--resource':
            for old_resource in project.parent.glob('*.xrc'):
                old_resource.unlink()
        if command != ['--version']:
            command[1:1] = ['--write', str(output / (command[0][2:] + '.log'))]
        run = subprocess.run([str(exe), *command], cwd=profile, env=env,
                             capture_output=True, text=True, errors='replace', timeout=75)
        results.append(f'{command[0]} exit {run.returncode}\n{run.stdout}\n{run.stderr}')
    (output / 'smoke.txt').write_text('\n'.join(results), encoding='utf-8')
    if '5.21' not in results[0] and os.name != 'nt':
        raise SystemExit('Version output did not identify 5.21')
    generated = list(project.parent.glob('*.cpp'))
    if not any('FrameOne' in p.read_text(errors='replace') for p in generated):
        raise SystemExit('Fresh FrameOne C++ was not generated')
    xrc = list(project.parent.glob('*.xrc'))
    if not xrc or not any(
        element.get('class','').startswith('wx')
        for path in xrc for element in ET.parse(path).iter()
    ):
        raise SystemExit('Fresh XRC containing a wx object was not generated')
