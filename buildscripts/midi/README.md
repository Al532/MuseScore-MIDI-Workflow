# Windows builds for MIDI Workflow

In Actions, select **MIDI Workflow: Windows x64 ZIP** and run it on main.
Leave publication unchecked for a test run (artifacts are accessible
to users with repository read access). Check it to also create a public
pre-release from the same ZIP. The existing download badge is pinned to
a specific release and must be updated separately after testing.

Extract the whole ZIP to a new folder. Start **MuseScore MIDI Workflow.exe**.
The app uses the Windows user profile under the name MuseScore4MIDIWorkflow.
Settings survive replacing the folder on the same account. They do not travel
with the ZIP. No settings are imported from Studio or older development builds.

The devel channel keeps the fork off the stable distribution channel.
The install target compiles Release. The official updater is disabled.
Keep these packaging changes separate from upstream MIDI contributions.
