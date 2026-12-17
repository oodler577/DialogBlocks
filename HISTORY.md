# Project history

## DialogBlocks and Julian Smart

Julian Smart created DialogBlocks at [Anthemion Software](http://www.anthemion.co.uk/) as a visual builder for wxWidgets applications. It lets developers design windows and dialogs and generate C++ or XRC. Its C++ generator uses comment markers so developers can regenerate a design while keeping their own code outside the generated sections.

In 2026, Julian shared the DialogBlocks 5.21 source with Brett Estrade, along with supporting libraries and the modified wxWidgets 2.8.12 kits used for Windows and Linux. Julian gave Brett permission to preserve DialogBlocks and carry the project forward. On December 17, 2026, Brett confirmed Julian’s authorization to redistribute DialogBlocks-owned portions and documentation under MIT, including rebuilt binaries. Original artifacts remain separate under their historical terms. Brett is maintaining the continuation, with Perl generation for wxPerl as its first planned major extension. The original source files retain their copyright and contributor notices, including those for the supporting components.

### More of Julian Smart’s work

- [Jutoh](https://www.jutoh.com/), Anthemion’s ebook editing and publishing software.
- [Books by Julian Smart](https://www.juliansmart.com/books.html), including the Thomas Rufford Mysteries.
- [Cross-Platform GUI Programming with wxWidgets](https://wxwidgets.org/docs/book/), by Julian Smart and Kevin Hock with Stefan Csomor. The book includes a chapter on DialogBlocks.

## The DialogBlocks 5.21 preservation snapshot

The [annotated archive tag](https://github.com/oodler577/DialogBlocks/tree/archive-5.21) pins [the reviewed import](https://github.com/oodler577/DialogBlocks/commit/eb4de492835066f73c1e042aaa06f9457ca12ff7) (`eb4de492835066f73c1e042aaa06f9457ca12ff7`). The [archive branch](https://github.com/oodler577/DialogBlocks/tree/archive/original-5.21) adds a README and licensing notice to that snapshot. Build fixes and new development belong on `main`. The reviewed import records the original source baseline. The [README](README.md) lists the source archives, their checksums, and the scope of the import.

The historical Windows installer is `DialogBlocks-5.21-Setup.exe`. The copy supplied with the handoff measures 8,096,106 bytes and has SHA-256 `ea333f50a6fe0a0409b2d5198abe9e63548dfdb446ab0f8689379fcb327205b7`. The original installer is retained with the private handoff. Its distribution is a separate decision from distribution of the source and CI builds.

## First builds from the maintained repository

The first maintenance work reproduced the 5.21 build and tested C++ and XRC generation with no registration key. The [Linux x86-64 GTK2 package](https://github.com/oodler577/DialogBlocks/releases/tag/v5.21-linux-ci-4) and [Windows x86 installer and ZIP](https://github.com/oodler577/DialogBlocks/releases/tag/ci-windows-5.21-1) are historical CI rebuilds from the maintained branch. Each release identifies the revision used to build it.
