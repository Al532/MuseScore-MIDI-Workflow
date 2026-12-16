# MuseScore MIDI Workflow

**MuseScore MIDI Workflow** is my custom fork of **MuseScore Studio 4.7.8** for step-time entry with a MIDI keyboard. It helps you enter music with fewer manual corrections by choosing spellings that fit the musical context, simplifying chord respelling, and adding courtesy accidentals as you play.

### MIDI input comparison

**MuseScore Studio** (official release) vs. **MuseScore MIDI Workflow** (custom fork)

[![MIDI input comparison — MuseScore Studio on the left and MuseScore MIDI Workflow on the right](docs/midi-comparison.webp)](https://raw.githubusercontent.com/Al532/MuseScore-MIDI-Workflow/main/docs/MuseScore-MIDI-Workflow.mp4)

[![Download for Windows (64-bit)](https://img.shields.io/badge/Download_for_Windows-64--bit-0969DA?style=for-the-badge)](https://github.com/Al532/MuseScore-MIDI-Workflow/releases/download/midi-windows/MuseScore-MIDI-Workflow-Windows-x64.zip)

**No installation required.** Extract the entire ZIP to a new folder and run **MuseScore MIDI Workflow.exe**.

MIDI Workflow keeps its settings separate from MuseScore Studio. To import your preferences, shortcuts and workspaces, close all MuseScore windows before starting MIDI Workflow. Choose **MuseScore Studio 4** when prompted, or keep the defaults. Your original profile stays unchanged.

[Import settings later](buildscripts/midi/README.md#import-preferences-on-windows) · [Windows pre-releases and previous versions](https://github.com/Al532/MuseScore-MIDI-Workflow/releases)

## Highlights

- **Automatic, context-aware spelling for notes and chords.** As you enter notes on a MIDI keyboard, MuseScore chooses how to spell them using the key signature, the preceding melody, and the intervals within each chord.
- **Improved enharmonic respelling.** Whether you select a single note or an entire chord, press **J** to cycle through alternative spellings, with the most likely ones presented first based on the musical context.

  ![Original chord and the result of pressing J in MuseScore Studio (official release, two double flats) and MuseScore MIDI Workflow (custom fork, four sharps).](docs/respelling-comparison.png)

- **Optimize enharmonic spelling.** Select a passage or leave nothing selected to optimize the entire score. The command looks both backward and forward in each voice, combining harmonic and melodic analysis with David Meredith’s PS13 pitch spelling algorithm.
- **Classical and Modern spelling presets.** Classical allows double accidentals. Modern forbids them and discourages E♯, B♯, F♭ and C♭, which can make jazz, pop and rock charts easier to read.
- **Automatic courtesy accidentals.** Courtesy accidentals are added in real time as you enter notes, without any manual intervention. Customize the lookback period, choose whether to display them in parentheses, and override individual accidentals as needed. Per-note overrides are saved with the score.

## More workflow improvements

- **Single or continuous tuplets.** In step-time note input, choose the written note value. For eighth-note triplets, press **4**, then **Ctrl+3** once for one group or twice before the first note or rest for a series. The toolbar shows **3** or **3∞**. There is no time limit between presses. Press **Esc** to stop repeating and stay in note input. The same gesture works with **Ctrl+2** through **Ctrl+9** (**Cmd** on Mac). Outside note input, the shortcuts still subdivide the selection.
- By default, pressing **J** in transposed view leaves the concert-pitch spelling intact, preventing accidental overwrites.
- After entering a chord, you can respell, copy, or delete it as a whole even after the input cursor advances.
- Apply a tie to a selected rest to extend the preceding note or chord in the same voice. This lets you tie into a triplet without leaving note input mode.

## Benchmarking

Across 210 piano scores, the tested version of MIDI Workflow needed **55.7% fewer simulated J presses** than MuseScore Studio 4.7.8 to match the original spellings during step-time MIDI entry.

[Read the two-minute summary](docs/benchmark.md) · [Explore the benchmark and data](https://github.com/Al532/MuseScore-Spelling-Benchmark)

## Disclaimer

I use this independent, experimental fork daily and test each change personally. Development is AI-assisted, and the code changes do not undergo manual review. Please keep backups of your scores.

Maintaining my own fork lets me try out ideas and refine my workflow without waiting for upstream approval or the next official MuseScore release.

The MIDI chord spelling changes were also submitted upstream. [MuseScore pull request #35907](https://github.com/musescore/MuseScore/pull/35907)

Based on MuseScore Studio 4.7.8 · [GPL v3](LICENSE.txt) · [Upstream release](https://github.com/musescore/MuseScore/releases/tag/v4.7.8)
