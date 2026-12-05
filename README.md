# MuseScore MIDI Workflow

A personal fork of **MuseScore Studio 4.7.8** for step-time entry with a MIDI keyboard.

## Highlights

- **Automatic, context-aware spelling for notes and chords.** As you enter notes on a MIDI keyboard, MuseScore chooses how to spell them using the key signature, nearby melody, and the intervals within each chord.
- **Improved enharmonic respelling.** Press **J**, the default shortcut, to cycle through enharmonic spellings while preserving the sounding pitch. In concert-pitch view, it updates both concert and written spellings. In transposed view, it updates only the written spelling.
- **Customizable courtesy accidentals.** Set how many measures automatic reminders look back, choose whether to show them in parentheses, and override individual reminders. Per-note overrides are saved with the score.

## More workflow improvements

- For transposing instruments, MIDI entry chooses concert and written spellings separately.
- Hold **Shift** to add notes to an existing chord while preserving the spelling of the notes already entered.
- After entering a chord, you can respell, copy, or delete it as a whole even after the input cursor advances.
- During step-time entry, apply a tie to a selected rest to extend the note or chord immediately before it in the same voice.
- Choose how the respelling command handles concert and written pitch in **Tools → Enharmonic spelling** and the note input preferences.

## Build and test

The fork guide covers engraving tests, portable Windows builds with GitHub Actions, and checks to run on a score. [Build and test guide (French)](docs/personal.md)

This fork is licensed under GPL v3 and based on MuseScore Studio 4.7.8. [License](LICENSE.txt) · [Upstream release](https://github.com/musescore/MuseScore/releases/tag/v4.7.8)

The MIDI chord spelling changes were also submitted upstream. [MuseScore pull request #35907](https://github.com/musescore/MuseScore/pull/35907)
