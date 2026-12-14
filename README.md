# MuseScore MIDI Workflow

**MuseScore MIDI Workflow** is my custom fork of **MuseScore Studio 4.7.8** for step-time entry with a MIDI keyboard. It helps you enter music with fewer manual corrections by choosing spellings that fit the musical context, simplifying chord respelling, and adding courtesy accidentals as you play.

### MIDI input comparison

**MuseScore Studio** (official release) vs. **MuseScore MIDI Workflow** (custom fork)

https://github.com/user-attachments/assets/b1b2c33c-5b08-467c-90f0-051565fede5e

[![Download for Windows](https://img.shields.io/badge/Download_for_Windows-0969DA?style=for-the-badge)](https://github.com/Al532/MuseScore-MIDI-Workflow/releases/download/v4.7.8-midi.20261213/MuseScore-MIDI-Workflow-4.7.8-20261213-Windows-x64.zip)

## Highlights

- **Automatic, context-aware spelling for notes and chords.** As you enter notes on a MIDI keyboard, MuseScore chooses how to spell them using the key signature, nearby melody, and the intervals within each chord.
- **Improved enharmonic respelling.** Whether you select a single note or an entire chord, press **J** to cycle through alternative spellings, with the most likely ones presented first based on the musical context.
- **Automatic courtesy accidentals.** Courtesy accidentals are added in real time as you enter notes, without any manual intervention. Customize the lookback period, choose whether to display them in parentheses, and override individual accidentals as needed. Per-note overrides are saved with the score.

**Same chord, same shortcut**

![Original chord and the result of pressing J in MuseScore Studio (official release, two double flats) and MuseScore MIDI Workflow (custom fork, four sharps).](docs/respelling-comparison.png)

## More workflow improvements

- By default, pressing **J** in transposed view leaves the concert-pitch spelling intact, preventing accidental overwrites.
- After entering a chord, you can respell, copy, or delete it as a whole even after the input cursor advances.
- Apply a tie to a selected rest to extend the preceding note or chord in the same voice. This lets you tie into a triplet without leaving note input mode.

## Build and test

The fork guide covers engraving tests, portable Windows builds with GitHub Actions, and checks to run on a score. [Build and test guide (French)](docs/personal.md)

This fork is licensed under GPL v3 and based on MuseScore Studio 4.7.8. [License](LICENSE.txt) · [Upstream release](https://github.com/musescore/MuseScore/releases/tag/v4.7.8)

The MIDI chord spelling changes were also submitted upstream. [MuseScore pull request #35907](https://github.com/musescore/MuseScore/pull/35907)

## Disclaimer

I’m a vibe coder, and my code changes get no human review. This fork lets me put my energy into improving my own workflow and iterate quickly, independently of upstream approval and MuseScore’s official release process. I’ll test every change extensively myself, since this is the version of MuseScore I’ll use.
