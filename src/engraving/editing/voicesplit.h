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
#pragma once

#include <algorithm>
#include <array>
#include <cstdlib>
#include <map>
#include <utility>
#include <vector>

namespace mu::engraving::voicesplit {
// One event per onset, higher pitch first. A missing lower pitch denotes a single attack.
using Attack = std::array<int, 2>;
constexpr int MISSING = -1;
constexpr int SWITCH_COST = 5;

// Result for single attacks: 0 = upper, 1 = lower. Dyads always split by pitch.
// Between dyads, keep only the best path to each pair of sounding pitches and active voice.
// Equal costs prefer the lexicographically first assignment, as in the benchmark.
inline std::vector<int> assign(const std::vector<Attack>& attacks)
{
    using State = std::pair<Attack, int>;
    using Path = std::pair<int, std::vector<int> >;
    std::map<State, Path> paths;
    std::vector<int> result;
    for (const Attack& attack : attacks) {
        const bool dyad = attack[1] != MISSING;
        if (dyad) {
            if (!paths.empty()) {
                Path best;
                bool first = true;
                for (const auto& [state, path] : paths) {
                    const int cost = path.first + std::abs(attack[0] - state.first[0]) + std::abs(attack[1] - state.first[1]);
                    if (first || cost < best.first || (cost == best.first && path.second < best.second)) {
                        best = { cost, path.second };
                        first = false;
                    }
                }
                result.insert(result.end(), best.second.begin(), best.second.end());
            }
            result.push_back(0);
            paths.clear();
            paths[{ attack, MISSING }] = {};
            continue;
        }

        std::map<State, Path> next;
        for (const auto& [state, path] : paths) {
            for (int voice : { 0, 1 }) {
                Attack pitches = state.first;
                int cost = path.first + std::abs(attack[0] - pitches[voice]);
                pitches[voice] = attack[0];
                if (pitches[0] <= pitches[1]) {
                    continue;
                }
                if (state.second != MISSING && state.second != voice) {
                    cost += SWITCH_COST;
                }
                Path candidate { cost, path.second };
                candidate.second.push_back(voice);
                auto [it, inserted] = next.try_emplace({ pitches, voice }, candidate);
                if (!inserted && candidate < it->second) {
                    it->second = std::move(candidate);
                }
            }
        }
        paths.swap(next);
    }
    if (!paths.empty()) {
        auto best = std::min_element(paths.begin(), paths.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
        result.insert(result.end(), best->second.second.begin(), best->second.second.end());
    }
    return result;
}
}
