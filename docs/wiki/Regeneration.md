# Regenerating C++ and XRC

Choose merge when regenerating an existing project. Keep hand-written code outside the generated comment regions. Generate into a copy when testing a new release or altering project-wide build settings.

The existing commands remain available.

```text
dialogblocks --generate project.pjd
dialogblocks --resource project.pjd
```

Use `--overwrite` only when you intend to replace generated source files wholesale. That mode replaces hand-written edits too. If an overwrite is interrupted, check for files ending in `.dialogblocks-backup` beside the generated outputs. Keep both copies, compare them, and restore the original filenames before retrying.

For automation, verify the files you expected to be regenerated and capture diagnostics. Old command invocations may return a nonzero status even after completing. Use `--write=path/to/log` to capture DialogBlocks log messages for unattended runs.
