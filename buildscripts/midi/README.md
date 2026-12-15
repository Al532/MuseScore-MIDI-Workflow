# Windows builds for MIDI Workflow

In Actions, select **MIDI Workflow: Windows x64 ZIP** and run it on main.
By default, each successful build on main publishes the same ZIP as a
public GitHub pre-release. Uncheck publication for an artifact-only test.
Other branches only produce artifacts. Existing releases are kept.
The permanent download uses the midi-windows pre-release and the fixed
asset name MuseScore-MIDI-Workflow-Windows-x64.zip. Its notes link to the
numbered release for the exact source. The channel tag stays at its initial
commit. Republishing an older build leaves the newer download in place.

Extract the whole ZIP to a new folder. Start **MuseScore MIDI Workflow.exe**.
The app uses the Windows user profile under the name MuseScore4MIDIWorkflow.
Settings survive replacing the folder on the same account. They do not travel
with the ZIP.

The devel channel keeps the fork off the stable distribution channel.
The install target compiles Release. The official updater is disabled.
Keep these packaging changes separate from upstream MIDI contributions.

## Defaults for new scores

After the optional import, choose Classical or Modern spelling and configure automatic
courtesy accidentals. Save applies these defaults to new scores, including scores
created from templates. Later leaves the settings unchanged and asks again next time.
Existing scores keep their own style.

To revisit the dialog, enable **Set defaults for new scores on next start** under
**Preferences → General → MIDI Workflow**, apply and restart. For a single score,
use **Format → Style → Accidentals**.

## Import preferences on Windows

Close all MuseScore windows before launching the new build. When a compatible
profile is detected, choose Studio 4 or the previous development profile
(shared with any other MuseScore4Development builds). This prompt also appears
after upgrading an existing MIDI Workflow installation. Keep your current
settings to dismiss it, or select **Ask me later** to decide on a later launch.

To repeat the import, open **Preferences → General → MIDI Workflow**, enable
the import prompt, apply changes, then fully quit and restart. The app copies
saved audio, MIDI, note entry, appearance, playback and folder preferences,
along with shortcuts, MIDI mappings, custom signatures and workspaces.
Only matching entries are replaced. Files in custom score and soundfont
directories stay in place. Accounts, recent documents, sessions, caches and
fork-specific preference keys are excluded.

The original profile remains unchanged. Before an import, MIDI Workflow
backs up its INI and any files it will replace in a new
`%LOCALAPPDATA%\MuseScore\MuseScore4MIDIWorkflow\profile-backup-*` folder.
The live INI is `%APPDATA%\MuseScore\MuseScore4MIDIWorkflow.ini`.

Run the standalone dialog and file tests on Linux with Qt 6 development files
from the repository root.

```sh
g++ -std=c++17 -fPIC src/app/midiworkflow/profileimport.cpp buildscripts/midi/tests/profileimport.cpp \
    $(pkg-config --cflags --libs Qt6Widgets) -o /tmp/midi-profile-test
timeout 15s /tmp/midi-profile-test
```

## Retry publication without rebuilding

Open **MIDI Workflow: Publish Windows ZIP** on main and enter the numeric
artifact ID from the build's artifact link. The workflow reuses the original
tag and commit. It verifies the artifact digest, then downloads the public
ZIP without credentials and compares it byte for byte with the build.
An existing release is checked without replacing its files.
