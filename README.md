# DialogBlocks 5.21

This private repository contains the reviewed portions of Julian Smart’s DialogBlocks 5.21 source and modified Windows wxWidgets and Linux wxGTK 2.8.12 kits. The pinned import is available at `archive-5.21` and `archive/original-5.21`. Keep the original downloads under restricted access.

| Original file | SHA-256 |
| --- | --- |
| DialogBlocks-2026-10-19.zip | f5908db100d1c75c04ba1c40222167f08b216e9b85798393513d0f909929bfa4 |
| wxGTK-2.8.12.tar.gz | 2008d1ada0519052e048eb36e54e3efa9fe90d40ca888da3da6d913e22967161 |

The import omitted historical deployment and account material, installed binaries, build products, backups, nested distribution archives, and the separate ImageBlocks application. Source copyright and component notices remain with their respective files.

GitHub Actions builds native Windows x86 Unicode and Linux x86-64 GTK2 packages. The build scripts use the supplied application registration behavior and exercise code generation in a clean profile. Use the workflow's publish input for a private prerelease after the build and package checks pass. CI build outputs and the original historical installer have different provenance.
