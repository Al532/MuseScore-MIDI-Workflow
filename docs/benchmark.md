# How often would you need to press J?

A MIDI keyboard sends the same pitch for F♯ and G♭. When MuseScore picks the spelling you didn’t want, you can press **J** to try another. How often would you need that shortcut to reproduce a published score?

Across **210 piano scores**, the tested version of MIDI Workflow needed **55.7% fewer simulated J presses** than MuseScore Studio 4.7.8 during step-time entry. That works out to about **30 presses per 1,000 notes**, down from **67**.

## Where the difference comes from

| During MIDI entry | MuseScore Studio 4.7.8 | [MIDI Workflow](https://github.com/Al532/MuseScore-MIDI-Workflow/tree/74d3e22e6f08cb33e9506b9263e04dbf23bc48ff) |
| --- | ---: | ---: |
| Notes spelled differently from the score | 29,897 | 17,727 |
| J presses to match the score | 36,991 | 16,370 |

The fork matched the score more often on the first try. It also took fewer presses to fix the remaining differences. One press can respell several notes in a chord, while a single note can take several presses.

The fork needed fewer presses in **165 scores**, the same number in **2**, and more in **43**. Even two Bach fugues went in opposite directions. In BWV 883, the count fell from 60 to 17. In BWV 854, it rose from 2 to 12.

## What if you correct everything at the end?

In a separate run, the simulator entered the entire score without corrections, then ran **Optimize enharmonic spelling**. Matching the reference afterward took 38,607 presses in Studio and 20,054 in the fork, a **48.1% reduction**. For this repertoire, correcting as you go took fewer presses in both versions.

## Does the order of alternatives matter?

A [later experiment](https://github.com/Al532/MuseScore-Spelling-Benchmark/blob/e0da37743ce03a1283ccd599278d265948fa1cf4/valid/actuel/README.md) used 220 scores and held the initial spellings fixed. Changing only the order in which J offered alternatives for individual notes reduced presses during entry by **6.5% in Classic** and **8.7% in Modern**. These percentages compare two versions of the shortcut within the fork and cannot be added to the Studio comparison.

## How to read the numbers

The simulator replayed 552,921 note attacks from the [ASAP piano corpus](https://github.com/Al532/MuseScore-Spelling-Benchmark/blob/e0da37743ce03a1283ccd599278d265948fa1cf4/large/Piano/Source-ASAP.md) for the 210-score comparison. It evaluated each completed chord and corrected the spelling before continuing. Two events fell outside the shortcut cycle and were excluded from the press totals.

A different spelling can be musically valid. The benchmark measures agreement with a particular edition and counts J presses only. It excludes selection, navigation and editing time. Results apply to the tested code snapshots and repertoire.

[Benchmark repository and method (French)](https://github.com/Al532/MuseScore-Spelling-Benchmark) · [Results by score](https://github.com/Al532/MuseScore-Spelling-Benchmark/blob/e0da37743ce03a1283ccd599278d265948fa1cf4/references/Validation.csv) · [Shortcut experiment data](https://github.com/Al532/MuseScore-Spelling-Benchmark/blob/e0da37743ce03a1283ccd599278d265948fa1cf4/references/faa7182/Bilan-J.csv)
