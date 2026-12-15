# MuseScore MIDI Workflow

**MuseScore MIDI Workflow** is my custom fork of **MuseScore Studio 4.7.8** for step-time entry with a MIDI keyboard. It helps you enter music with fewer manual corrections by choosing spellings that fit the musical context, simplifying chord respelling, and adding courtesy accidentals as you play.

### MIDI input comparison

**MuseScore Studio** (official release) vs. **MuseScore MIDI Workflow** (custom fork)

[![MIDI input comparison — MuseScore Studio on the left and MuseScore MIDI Workflow on the right](docs/midi-comparison.webp)](https://raw.githubusercontent.com/Al532/MuseScore-MIDI-Workflow/main/docs/MuseScore-MIDI-Workflow.mp4)

[![Windows x64 pre-releases](https://img.shields.io/badge/Windows_x64-pre--releases-0969DA?style=for-the-badge)](https://github.com/Al532/MuseScore-MIDI-Workflow/releases?q=MuseScore-MIDI-Workflow-Windows-x64)

Under **Assets**, download the ZIP named `MuseScore-MIDI-Workflow-Windows-x64-…zip`. Extract the entire archive and run **MuseScore MIDI Workflow.exe**.

[Previous Windows release (4.7.8 MIDI 20261215.2)](https://github.com/Al532/MuseScore-MIDI-Workflow/releases/download/v4.7.8-midi.20261215.2/MuseScore-MIDI-Workflow-4.7.8-20261215-r2-Windows-x64.zip)

## Highlights

- **Automatic, context-aware spelling for notes and chords.** As you enter notes on a MIDI keyboard, MuseScore chooses how to spell them using the key signature, the preceding melody, and the intervals within each chord.
- **Improved enharmonic respelling.** Whether you select a single note or an entire chord, press **J** to cycle through alternative spellings, with the most likely ones presented first based on the musical context.

  ![Original chord and the result of pressing J in MuseScore Studio (official release, two double flats) and MuseScore MIDI Workflow (custom fork, four sharps).](docs/respelling-comparison.png)

- **Optimize enharmonic spelling.** Select a passage or leave nothing selected to optimize the entire score. The command looks both backward and forward in each voice, combining harmonic and melodic analysis with David Meredith’s PS13 pitch spelling algorithm.
- **Classical and Modern spelling presets.** Classical allows double accidentals. Modern forbids them and discourages E♯, B♯, F♭ and C♭, which can make jazz, pop and rock charts easier to read.
- **Automatic courtesy accidentals.** Courtesy accidentals are added in real time as you enter notes, without any manual intervention. Customize the lookback period, choose whether to display them in parentheses, and override individual accidentals as needed. Per-note overrides are saved with the score.

## More workflow improvements

- By default, pressing **J** in transposed view leaves the concert-pitch spelling intact, preventing accidental overwrites.
- After entering a chord, you can respell, copy, or delete it as a whole even after the input cursor advances.
- Apply a tie to a selected rest to extend the preceding note or chord in the same voice. This lets you tie into a triplet without leaving note input mode.

## Benchmarking

I test the spelling algorithms on piano scores by simulating step-time MIDI entry and counting how many presses of **J** it takes to match the original spellings. I also compare the results before and after running **Optimize enharmonic spelling**.

[Explore the benchmarks, methodology and results.](https://github.com/Al532/MuseScore-Spelling-Benchmark)

## Disclaimer

I’m a vibe coder. I use AI to develop this fork, and the code changes don’t undergo manual review. I use this version of MuseScore every day and personally test each change extensively.

Maintaining my own fork lets me try out ideas and refine my workflow without waiting for upstream approval or the next official MuseScore release.

The MIDI chord spelling changes were also submitted upstream. [MuseScore pull request #35907](https://github.com/musescore/MuseScore/pull/35907)

Based on MuseScore Studio 4.7.8 · [GPL v3](LICENSE.txt) · [Upstream release](https://github.com/musescore/MuseScore/releases/tag/v4.7.8)
