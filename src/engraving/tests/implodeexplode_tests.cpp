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

#include <memory>

#include "engraving/dom/chord.h"
#include "engraving/dom/masterscore.h"
#include "engraving/dom/measure.h"
#include "engraving/dom/note.h"
#include "engraving/editing/undo.h"

#include "utils/scorerw.h"
#include "utils/scorecomp.h"

using namespace mu::engraving;

static const String IMPLODEEXP_DATA_DIR("implode_explode_data/");

class Engraving_ImplodeExplodeTests : public ::testing::Test
{
public:
    void testUndoExplode(String fileName);
    void testUndoImplode(String fileName);
};

void Engraving_ImplodeExplodeTests::testUndoExplode(String fileName)
{
    String readFile(IMPLODEEXP_DATA_DIR + fileName + ".mscx");
    String writeFile1(fileName + "01-test.mscx");
    String reference1(IMPLODEEXP_DATA_DIR + fileName + "01-ref.mscx");
    String writeFile2(fileName + "02-test.mscx");
    String reference2(IMPLODEEXP_DATA_DIR + fileName + "02-ref.mscx");

    MasterScore* score = ScoreRW::readScore(readFile);
    EXPECT_TRUE(score);
    score->doLayout();

    // select all
    score->startCmd(TranslatableString::untranslatable("Implode/explode select all"));
    score->cmdSelectAll();
    score->endCmd();

    // do
    score->startCmd(TranslatableString::untranslatable("Implode/explode tests"));
    score->cmdExplode();
    score->endCmd();
    EXPECT_TRUE(ScoreComp::saveCompareScore(score, writeFile1, reference1));

    // undo
    EditData ed;
    score->undoStack()->undo(&ed);
    EXPECT_TRUE(ScoreComp::saveCompareScore(score, writeFile2, reference2));

    delete score;
}

void Engraving_ImplodeExplodeTests::testUndoImplode(String filename)
{
    String readFile(IMPLODEEXP_DATA_DIR + filename + ".mscx");
    String writeFile1(filename + "01-test.mscx");
    String reference1(IMPLODEEXP_DATA_DIR + filename + "01-ref.mscx");
    String writeFile2(filename + "02-test.mscx");
    String reference2(IMPLODEEXP_DATA_DIR + filename + "02-ref.mscx");

    MasterScore* score = ScoreRW::readScore(readFile);
    EXPECT_TRUE(score);
    score->doLayout();

    // select all
    score->startCmd(TranslatableString::untranslatable("Implode/explode select all"));
    score->cmdSelectAll();
    score->endCmd();

    // do
    score->startCmd(TranslatableString::untranslatable("Implode/explode tests"));
    score->cmdImplode();
    score->endCmd();
    EXPECT_TRUE(ScoreComp::saveCompareScore(score, writeFile1, reference1));

    // undo
    EditData ed;
    score->undoStack()->undo(&ed);
    EXPECT_TRUE(ScoreComp::saveCompareScore(score, writeFile2, reference2));

    delete score;
}

TEST_F(Engraving_ImplodeExplodeTests, optimizeOutputAndUndoTogether)
{
    for (auto scope : { SpellingScope::NONE, SpellingScope::TRANSPOSED, SpellingScope::BOTH }) {
        SCOPED_TRACE(int(scope));
        std::unique_ptr<MasterScore> score(ScoreRW::readScore(IMPLODEEXP_DATA_DIR + u"undoExplode.mscx"));
        ASSERT_TRUE(score);
        score->doLayout();
        score->style().set(Sid::spellingForbidDoubles, true);
        score->style().set(Sid::spellingAvoidRare, true);
        Chord* source = score->firstMeasure()->findChord(Fraction(0, 1), 0);
        ASSERT_TRUE(source);
        ASSERT_EQ(source->notes().size(), 4u);
        score->startCmd(TranslatableString::untranslatable("Prepare four B-flat trumpets"));
        score->undoChangePitch(source->upNote(), 72, TPC_B_S, TPC_C_SS);
        score->cmdSelectAll();
        score->endCmd();

        score->startCmd(TranslatableString::untranslatable("Explode and optimize"));
        ASSERT_TRUE(score->cmdExplode(scope));
        score->endCmd();
        ASSERT_EQ(source->notes().size(), 1u);
        EXPECT_EQ(source->upNote()->pitch(), 72);
        EXPECT_EQ(source->upNote()->tpc1(), scope == SpellingScope::BOTH ? TPC_C : TPC_B_S);
        EXPECT_EQ(source->upNote()->tpc2(), scope == SpellingScope::NONE ? TPC_C_SS : TPC_D);

        EditData ed;
        score->undoStack()->undo(&ed);
        ASSERT_EQ(source->notes().size(), 4u);
        EXPECT_EQ(source->upNote()->tpc1(), TPC_B_S);
        EXPECT_EQ(source->upNote()->tpc2(), TPC_C_SS);
    }
}

TEST_F(Engraving_ImplodeExplodeTests, undoExplode)
{
    testUndoExplode(u"undoExplode");
}

TEST_F(Engraving_ImplodeExplodeTests, undoImplode)
{
    testUndoImplode(u"undoImplode");
}

TEST_F(Engraving_ImplodeExplodeTests, undoImplodeVoice)
{
    testUndoImplode(u"undoImplodeVoice");
}

TEST_F(Engraving_ImplodeExplodeTests, implodeScore)
{
    testUndoImplode(u"implodeScore");
}

TEST_F(Engraving_ImplodeExplodeTests, explodeDynamics)
{
    testUndoExplode(u"explodeDynamics");
}

TEST_F(Engraving_ImplodeExplodeTests, implodeDynamics)
{
    testUndoImplode(u"implodeDynamics");
}

TEST_F(Engraving_ImplodeExplodeTests, implodeArticulations)
{
    testUndoImplode(u"implodeArticulations");
}
