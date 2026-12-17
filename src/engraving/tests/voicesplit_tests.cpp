/*
 * SPDX-License-Identifier: GPL-3.0-only
 * MuseScore-Studio-CLA-applies
 *
 * MuseScore Studio
 * Music Composition & Notation
 *
 * Copyright (C) 2025 MuseScore Limited and others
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
#include "engraving/editing/voicesplit.h"

using namespace mu::engraving::voicesplit;

TEST(Engraving_VoiceSplit, orderOverridesActiveVoice)
{
    EXPECT_EQ(assign({ { 72, 60 }, { 74, MISSING }, { 58, MISSING } }), (std::vector<int>{ 0, 0, 1 }));
}

TEST(Engraving_VoiceSplit, followingDyadResolvesAmbiguity)
{
    EXPECT_EQ(assign({ { 72, 60 }, { 66, MISSING }, { 62, MISSING }, { 72, 60 } }),
              (std::vector<int>{ 0, 1, 1, 0 }));
}

TEST(Engraving_VoiceSplit, persistenceAcrossSingleAttacks)
{
    EXPECT_EQ(assign({ { 72, 60 }, { 65, MISSING }, { 71, MISSING }, { 74, 61 } }),
              (std::vector<int>{ 0, 0, 0, 0 }));
}
