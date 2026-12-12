# DigitalBlocks

Julian Smart created DialogBlocks at [Anthemion Software](http://www.anthemion.co.uk/) and supplied the 5.21 source as the basis for DigitalBlocks, the maintained continuation. Brett Estrade maintains this repository and plans to extend DialogBlocks with Perl generation for wxPerl. See the [project history and credits](HISTORY.md).

The [archive branch](https://github.com/oodler577/DigitalBlocks/tree/archive/original-5.21) and [annotated tag](https://github.com/oodler577/DigitalBlocks/tree/archive-5.21) preserve the reviewed 5.21 import. Development takes place on `main`.

This repository contains the reviewed portions of the DialogBlocks source and the modified Windows wxWidgets and Linux wxGTK 2.8.12 kits. The original downloads are held under restricted access.

| Original file | SHA-256 |
| --- | --- |
| DialogBlocks-2026-10-19.zip | f5908db100d1c75c04ba1c40222167f08b216e9b85798393513d0f909929bfa4 |
| wxGTK-2.8.12.tar.gz | 2008d1ada0519052e048eb36e54e3efa9fe90d40ca888da3da6d913e22967161 |

The import omitted historical deployment and account material, installed binaries, build products, backups, nested distribution archives, and the separate ImageBlocks application. Source copyright and component notices remain with their respective files.

The first milestone preserves DialogBlocks 5.21 and reproduces its Windows x86 Unicode and Linux x86-64 GTK2 builds. The CI smoke tests exercise C++ and XRC generation with a clean profile. The CI builds and the original Windows installer have separate provenance, described in the [project history](HISTORY.md).

The next milestone is to build DigitalBlocks against wxWidgets 3.x. Perl code generation for wxPerl is planned after that port.

## Licensing

See the [repository licensing notice](LICENSE.md) for the status of the DialogBlocks source and the terms that accompany bundled components.
