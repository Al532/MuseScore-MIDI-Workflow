/*
 * SPDX-License-Identifier: GPL-3.0-only
 * MuseScore-Studio-CLA-applies
 *
 * MuseScore Studio
 * Music Composition & Notation
 *
 * Copyright (C) 2021 MuseScore Limited and others
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <gtest/gtest.h>

#include "engraving/dom/spellingoptimizer.h"

using namespace mu::engraving;
using namespace mu::engraving::spelling;

namespace {
constexpr Settings classical {};
constexpr Settings modern { true, true };

TEST(Engraving_SpellingOptimizer, singleNoteCycleRanksByKeyAndNeighbors)
{
    Event d { Key::F_S, { { 62, TPC_D } } };
    const std::vector<Spelling> sharps { { TPC_C_SS }, { TPC_E_BB } };
    const std::vector<Spelling> flats { { TPC_E_BB }, { TPC_C_SS } };
    EXPECT_EQ(alternatives(d, classical, {}), sharps);
    EXPECT_EQ(alternatives(d, modern, {}), sharps);
    d.key = Key::G_B;
    EXPECT_EQ(alternatives(d, classical, {}), flats);

    d.key = Key::C;
    const Event fs { Key::C, { { 66, TPC_F_S } } };
    const Event gb { Key::C, { { 66, TPC_G_B } } };
    EXPECT_EQ(alternatives(d, classical, { { fs }, {} }), sharps);
    EXPECT_EQ(alternatives(d, classical, { {}, { gb } }), flats);
}

TEST(Engraving_SpellingOptimizer, manualOctavesShareTheFullSingleNoteCycle)
{
    const Event octaves { Key::F_S, { { 50, TPC_D }, { 62, TPC_D }, { 74, TPC_D } } };
    const std::vector<Spelling> expected { { TPC_C_SS, TPC_C_SS, TPC_C_SS }, { TPC_E_BB, TPC_E_BB, TPC_E_BB } };
    for (const Settings& settings : { classical, modern }) {
        EXPECT_EQ(alternatives(octaves, settings, {}), expected);
        const Event mixed { Key::C, { { 54, TPC_F_S }, { 56, TPC_G_S }, { 66, TPC_F_S }, { 68, TPC_G_S } } };
        const auto choices = alternatives(mixed, settings, {});
        ASSERT_FALSE(choices.empty());
        for (const auto& choice : choices) {
            EXPECT_EQ(choice[0], choice[2]);
            EXPECT_EQ(choice[1], choice[3]);
        }
    }
}

TEST(Engraving_SpellingOptimizer, singleNoteCycleSoftensPresetRestrictions)
{
    const Event c { Key::C, { { 60, TPC_C } } };
    const std::vector<Spelling> rareFirst { { TPC_B_S }, { TPC_D_BB } };
    const std::vector<Spelling> doubleFirst { { TPC_D_BB }, { TPC_B_S } };
    EXPECT_EQ(alternatives(c, classical, {}), rareFirst);
    EXPECT_EQ(alternatives(c, Settings { false, true }, {}), doubleFirst);
    EXPECT_EQ(alternatives(c, modern, {}), rareFirst);
}

TEST(Engraving_SpellingOptimizer, looksAheadAndCoversShortTails)
{
    const Event ambiguous { Key::C, { { 61, TPC_D_B } } };
    const Event anchor { Key::C, { { 64, TPC_E, true } } };
    for (size_t size = 2; size <= 14; ++size) {
        SCOPED_TRACE(size);
        std::vector<Event> phrase(size, ambiguous);
        phrase.back() = anchor;
        const auto path = optimize(phrase, classical);
        ASSERT_EQ(path.size(), size);
        EXPECT_EQ(path.back(), Spelling { TPC_E });
        for (size_t i = 0; i + 1 < size; ++i) {
            EXPECT_EQ(path[i], Spelling { TPC_C_S });
        }
    }
}

TEST(Engraving_SpellingOptimizer, independentKeysAndOctaveDoubling)
{
    Event sounding { Key::B_B, { { 64, TPC_E }, { 68, TPC_A_B }, { 71, TPC_B } } };
    Event written { Key::C, { { 66, TPC_F_S }, { 70, TPC_A_S }, { 73, TPC_C_S } } };
    EXPECT_EQ(optimize({ sounding }, classical).front(), (Spelling { TPC_E, TPC_G_S, TPC_B }));
    EXPECT_EQ(optimize({ written }, classical).front(), (Spelling { TPC_G_B, TPC_B_B, TPC_D_B }));
    written.notes.push_back({ 78, TPC_F_S });
    EXPECT_EQ(optimize({ written }, classical).front(), (Spelling { TPC_G_B, TPC_B_B, TPC_D_B, TPC_G_B }));
}

TEST(Engraving_SpellingOptimizer, modernReadabilityIsSoftAndDoublesAreForbidden)
{
    const Event triad { Key::C_S, { { 61, TPC_C_S }, { 65, TPC_E_S }, { 68, TPC_G_S } } };
    EXPECT_EQ(optimize({ triad }, classical).front(), (Spelling { TPC_C_S, TPC_E_S, TPC_G_S }));
    EXPECT_EQ(optimize({ triad }, modern).front(), (Spelling { TPC_D_B, TPC_F, TPC_A_B }));
    for (int tpc : { TPC_C_B, TPC_F_B, TPC_E_S, TPC_B_S }) {
        Event e { Key::C, { { 60, tpc } } };
        Settings neutral = modern;
        neutral.keyWeight = 0;
        EXPECT_NE(optimize({ e }, neutral).front()[0], tpc);
    }
    const Event leadingTone { Key::F_S, { { 65, TPC_F } } };
    EXPECT_EQ(optimize({ leadingTone }, modern).front()[0], TPC_E_S);
    for (int key = -7; key <= 7; ++key) {
        for (int tpc = TPC_MIN; tpc <= TPC_MAX; ++tpc) {
            const Event e { Key(key), { { 60, tpc } } };
            const int result = optimize({ e }, modern).front()[0];
            EXPECT_GE(result, TPC_F_B);
            EXPECT_LE(result, TPC_B_S);
            EXPECT_EQ((result - tpc) % 12, 0);
        }
    }
}

TEST(Engraving_SpellingOptimizer, octaveInheritsManualNaturalInSharpKeys)
{
    for (Key key : { Key::F_S, Key::C_S }) {
        const Event octave { key, { { 65, TPC_F, true }, { 77, TPC_E_S } } };
        for (const Settings& settings : { classical, modern }) {
            EXPECT_EQ(optimize({ octave }, settings).front(), (Spelling { TPC_F, TPC_F }));
        }
    }
    const Event doubled { Key::C, { { 62, TPC_C_SS, true }, { 74, TPC_D } } };
    EXPECT_EQ(optimize({ doubled }, modern).front(), (Spelling { TPC_C_SS, TPC_D }));
}

TEST(Engraving_SpellingOptimizer, partialChordUsesUnselectedNotesAsAnchors)
{
    const Event partial { Key::C, { { 61, TPC_C_S, true }, { 65, TPC_F }, { 68, TPC_G_S, true } } };
    EXPECT_EQ(optimize({ partial }, classical).front(), (Spelling { TPC_C_S, TPC_E_S, TPC_G_S }));
}

TEST(Engraving_SpellingOptimizer, symmetricCommonTonesAndManualCycle)
{
    const Event before { Key::G, { { 53, TPC_F }, { 57, TPC_A }, { 62, TPC_D } } };
    const Event diminished { Key::G, { { 53, TPC_F }, { 56, TPC_A_B }, { 62, TPC_D } } };
    const Spelling expected { TPC_F, TPC_G_S, TPC_D };
    EXPECT_EQ(optimize({ diminished }, classical, { { before }, {} }).front(), expected);
    EXPECT_EQ(optimize({ before, diminished }, classical).back(), expected);
    const auto choices = alternatives(diminished, classical, {});
    ASSERT_EQ(choices.size(), 2u);
    EXPECT_EQ(choices.front(), expected);
    const Event seventh { Key::G, { { 54, TPC_F_S }, { 57, TPC_A }, { 60, TPC_C }, { 63, TPC_E_B } } };
    const Event flat { Key::G, { { 54, TPC_G_B } } };
    const auto flatChoices = alternatives(seventh, classical, { { flat }, {} });
    ASSERT_FALSE(flatChoices.empty());
    EXPECT_EQ(flatChoices.front(), (Spelling { TPC_G_B, TPC_A, TPC_C, TPC_E_B }));
}

TEST(Engraving_SpellingOptimizer, denseChordsPreservePitchClassesAndAreStable)
{
    std::vector<Event> events;
    for (int mask = 1; mask < 4096; ++mask) {
        Event chord { Key::C, {} };
        for (int i = 0; i < 12; ++i) {
            if (mask & (1 << i)) {
                chord.notes.push_back({ 60 + (7 * i) % 12, TPC_C + i });
            }
        }
        events.push_back(std::move(chord));
    }
    for (const Settings& settings : { classical, modern }) {
        auto updated = events;
        const auto path = optimize(events, settings);
        ASSERT_EQ(path.size(), events.size());
        for (size_t i = 0; i < path.size(); ++i) {
            ASSERT_EQ(path[i].size(), events[i].notes.size());
            for (size_t j = 0; j < path[i].size(); ++j) {
                EXPECT_EQ((path[i][j] - events[i].notes[j].tpc) % 12, 0);
                EXPECT_GE(path[i][j], settings.forbidDoubles ? TPC_F_B : TPC_F_BB);
                EXPECT_LE(path[i][j], settings.forbidDoubles ? TPC_B_S : TPC_B_SS);
                updated[i].notes[j].tpc = path[i][j];
            }
        }
        EXPECT_TRUE(optimize(updated, settings) == path);
    }
}

TEST(Engraving_SpellingOptimizer, liveInputUsesSpelledHistory)
{
    // Same MIDI pitches in both histories, but different written intervals.
    const Event fs { Key::C, { { 66, TPC_F_S } } };
    const Event gb { Key::C, { { 66, TPC_G_B } } };
    for (int initial : { TPC_C_S, TPC_D_B }) {
        const Event current { Key::C, { { 61, initial } } };
        EXPECT_EQ(optimize({ current }, classical, { { fs, fs, fs }, {} }).front(), Spelling { TPC_C_S });
        EXPECT_EQ(optimize({ current }, classical, { { gb, gb, gb }, {} }).front(), Spelling { TPC_D_B });
    }
}

TEST(Engraving_SpellingOptimizer, signatureAndManualAlternatives)
{
    for (Key key : { Key::F_S, Key::C_S }) {
        EXPECT_EQ(bestEnharmonicFit({ TPC_F, TPC_E_S }, key), TPC_E_S);
        const Event leadingTone { key, { { 65, TPC_E_S } } };
        const std::vector<Spelling> expected { { TPC_F }, { TPC_G_BB } };
        EXPECT_EQ(alternatives(leadingTone, classical, {}), expected);
        EXPECT_EQ(alternatives(leadingTone, modern, {}), expected);
    }
    EXPECT_EQ(bestEnharmonicFit({ TPC_B, TPC_C_B }, Key::G_B), TPC_C_B);
}

TEST(Engraving_SpellingOptimizer, globalConsensusPreservesFixedPitches)
{
    EXPECT_TRUE(optimizeGlobal({}, classical).empty());
    for (const Settings& settings : { classical, modern }) {
        for (int k = int(Key::MIN); k <= int(Key::MAX); ++k) {
            const Event c { Key(k), { { 60, TPC_C } } };
            const Event e { Key(k), { { 64, TPC_E } } };
            for (int spelling : { TPC_E_B, TPC_D_S }) {
                const Event fixed { Key(k), { { 63, spelling, true } } };
                EXPECT_EQ(optimizeGlobal({ c, fixed, e }, settings)[1], Spelling { spelling });
                EXPECT_EQ(optimizeGlobal({ c, e, fixed }, settings)[2], Spelling { spelling });
            }
        }
    }
}

TEST(Engraving_SpellingOptimizer, restsRestartConsensusButKeepLocalContext)
{
    const Event c { Key::C, { { 60, TPC_C } } };
    const Event middle { Key::C, { { 63, TPC_E_B } }, true };
    const Event e { Key::C, { { 64, TPC_E } }, true };
    EXPECT_EQ(optimizeGlobal({ middle }, classical)[0], Spelling { TPC_E_B });
    EXPECT_EQ(optimizeGlobal({ c, middle, e }, classical)[1], Spelling { TPC_D_S });
}

TEST(Engraving_SpellingOptimizer, consensusResumesAfterRestAtCorrectOffset)
{
    const Event chord { Key::C, { { 48, TPC_C }, { 55, TPC_G } } };
    const Event c { Key::C, { { 60, TPC_C } }, true };
    const Event middle { Key::C, { { 63, TPC_E_B } } };
    const Event e { Key::C, { { 64, TPC_E } } };
    const std::vector<Event> events { chord, c, middle, e };
    EXPECT_EQ(optimize(events, classical)[2], Spelling { TPC_D_S });
    EXPECT_EQ(optimizeGlobal(events, classical)[2], Spelling { TPC_E_B });
}

TEST(Engraving_SpellingOptimizer, globalWindowsCrossTheirBoundariesWithoutSplittingOctaves)
{
    const Event chord { Key::B_B, { { 63, TPC_E_B }, { 67, TPC_G }, { 75, TPC_E_B } } };
    const std::vector<Event> phrase(48, chord);
    for (const Spelling& row : optimizeGlobal(phrase, modern)) {
        EXPECT_EQ(row, (Spelling { TPC_E_B, TPC_G, TPC_E_B }));
    }
}
}
