# Compatibility and rollback

Backward compatibility is a release requirement. DialogBlocks 5.22 retains the existing project format, the 5.21 generator modes and the original toolkit choices for existing projects. The 5.22 number identifies the application. Your project’s file format and target toolkit have their own versions.

The test references are Dr. Julian Smart’s original Windows 5.21 installer and the separately identified CI packages for Windows x86 and Linux GTK2 x86-64. The source reference is the `archive-5.21` tag. Consult each candidate’s report for the exact packages and workflows exercised.

## Try a project in both versions

1. Copy the project folder with its resource files and generated sources. Check for absolute references to external source files before regenerating. Point the test copy at disposable copies of those files.
2. Open the copy in 5.22. Confirm the saved target and active configuration. Change a label, save and reopen the project.
3. Open that copy in 5.21, change a second label and save it again. Check that the layout, resource paths, IDs and event bindings survived.
4. Regenerate in merge mode and compile and run with the project’s existing tools. Trigger a hand-written event handler. Reopen the resulting design in 5.22.
5. Test the complete workflow on a copy before adopting the candidate for a production project.

## Return to 5.21

Close the candidate. For an in-place update, uninstall the candidate from Installed Apps and run the preserved 5.21 setup again. For a candidate run from a portable ZIP, launch the separate 5.21 copy. Back up projects, generated source, templates and the shared preferences profile before evaluating the candidate. Save edited copies of bundled examples to your own project directory, since the original 5.21 uninstaller tracks the sample files it installed.

When an update or repair fails, Setup attempts to restore program files it had already replaced. If it cannot restore one, it reports the `DialogBlocks Setup Recovery` directory in the installation. Close any programs using the affected files and recover them from that directory before retrying.

Record the reference build, candidate commit, platform, project structure and actual result when reporting a compatibility issue. Remove confidential project information before sharing a fixture.
