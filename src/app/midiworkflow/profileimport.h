// SPDX-License-Identifier: GPL-3.0-only
#pragma once

namespace mu::app::midiworkflow {
// Call before MuseScore loads its settings or opens any workspaces.
void offerProfileImport();
void offerScoreDefaults();
}
