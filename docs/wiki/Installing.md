# Installing or building DialogBlocks 5.22

The 5.22 candidate targets Windows x86 Unicode with the supplied modified wxWidgets 2.8.12, and Linux x86-64 GTK2 with the supplied modified wxGTK 2.8.12. Use the platform results on the candidate’s Actions run to establish which packages passed. The GitHub Releases page preserves the previous 5.21 packages separately.

## Windows

Extract the portable ZIP into a new directory and run `dialogblocks.exe` to try the candidate alongside 5.21. A registration key is unnecessary.

Windows Setup uses the existing DialogBlocks directory for a registered installation. It shows **Update** for an older version and **Repair / Reinstall** for the same version. Choose the same install scope as before. Julian Smart’s original 5.21 installer uses **Install for all users**. For an unattended update or repair of an all-users installation, pass `/ALLUSERS`. A new installation defaults to the current user. Setup stops on newer versions, conflicting registrations and unregistered copies in the proposed destination.

The **License and notices** page is informational. Setup and the portable ZIP include the full MIT text, its scope, and the third-party notices. These same files accompany the Linux tarball. Julian Smart’s original 5.21 installer keeps the EULA that shipped with it.

To build from the maintenance branch, use the existing Windows x86 MSVC build on Windows Server 2022 with Visual Studio 2022 C++ tools, Python and Inno Setup 6. The candidate workflow calls `ci/windows.ps1`. The workflow has the precise runner and inputs for reproducing the package.

## Linux

Extract the archive into a new directory. Run `./dialogblocks` from that directory. Install the GTK2 runtime if it is missing. The offline manual is included in the package. A registration key is unnecessary.

The existing package build runs on Ubuntu 24.04 with GCC 12, the GTK2 development libraries, Python and Xvfb. See the dependency list and command in `.github/workflows/dialogblocks-522.yml`. Run `bash ci/linux.sh /path/to/output` from the checkout with those prerequisites installed.

See [Compatibility and rollback](Compatibility.md) before opening a production design in a candidate.
