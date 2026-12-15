# Windows builds for MIDI Workflow

In Actions, select **MIDI Workflow: Windows x64 ZIP** and run it on main.
By default, each successful build on main publishes the same ZIP as a
public GitHub pre-release. Uncheck publication for an artifact-only test.
Other branches only produce artifacts. Existing releases are kept.
The README badge finds Windows builds by the release title prefix
`MuseScore-MIDI-Workflow-Windows-x64`. Keep that prefix when publishing.

Extract the whole ZIP to a new folder. Start **MuseScore MIDI Workflow.exe**.
The app uses the Windows user profile under the name MuseScore4MIDIWorkflow.
Settings survive replacing the folder on the same account. They do not travel
with the ZIP. No settings are imported from Studio or older development builds.

The devel channel keeps the fork off the stable distribution channel.
The install target compiles Release. The official updater is disabled.
Keep these packaging changes separate from upstream MIDI contributions.

## Retry publication without rebuilding

Open **MIDI Workflow: Publish Windows ZIP** on main and enter the numeric
artifact ID from the build's artifact link. The workflow reuses the original
tag and commit. It verifies the artifact digest, then downloads the public
ZIP without credentials and compares it byte for byte with the build.
An existing release is checked without replacing its files.
