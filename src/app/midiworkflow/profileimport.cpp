// SPDX-License-Identifier: GPL-3.0-only
#include "profileimport.h"

#include <QButtonGroup>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QLabel>
#include <QLocale>
#include <QLockFile>
#include <QMessageBox>
#include <QPushButton>
#include <QRadioButton>
#include <QSaveFile>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QVBoxLayout>

namespace mu::app::midiworkflow {
namespace {
constexpr auto IMPORT_REQUESTED = "midiWorkflow/requestProfileImport";
constexpr auto IMPORT_OFFERED = "midiWorkflow/profileImportOffered";

// Only shared user preferences. Never transfer whole settings groups, session
// state, credentials, plug-in paths or MIDI Workflow's own flags.
const QStringList PREFERENCE_KEYS {
    "application/metricUnit", "application/paletteDragEnabled", "application/paletteScale",
    "application/paths/myMusicFonts", "application/paths/myScores", "application/paths/mySoundfonts",
    "application/paths/myStyles", "application/paths/myTemplates", "application/paths/userInstruments",
    "application/playback/countInEnabled", "application/playback/cursorType",
    "application/playback/metronomeEnabled", "application/playback/panPlayback",
    "application/playback/playChordSymbols", "application/playback/playPreviewNotesInInputByDuration",
    "application/playback/playPreviewNotesWithScoreDynamics", "application/playback/playRepeats",
    "application/playback/soundPresetsMultiSelectionEnabled", "application/singleClickToOpenPalette",
    "application/useSinglePalette", "application/playback/smoothPan",
    "engraving/style/defaultStyleFile", "engraving/style/partStyleFile",
    "engraving/colors/allVoicesColor", "engraving/colors/formattingColor", "engraving/colors/frameColor",
    "engraving/color/scoreGreyColor", "engraving/colors/invisibleColor", "engraving/colors/unlinkedColor",
    "engraving/colors/voice1", "engraving/colors/voice2", "engraving/colors/voice3", "engraving/colors/voice4",
    "engraving/scoreColorInversion",
    "io/audioApi", "io/bufferSize", "io/inputDeviceId", "io/measureInputLag", "io/midi/enableInput",
    "io/midi/advanceOnRelease", "io/midi/realtimeDelay", "io/midi/useMIDI20Output", "io/midi/useMidiVelocityAndDurationDuringNoteInput",
    "io/midi/useRemoteControl", "io/midi/useWrittenPitch", "io/onlineSounds/processInBackground",
    "io/outputDevice", "io/outputDeviceId", "io/sampleRate",
    "language", "museSampler/useLegacyAudition", "pianoKeyboard/numberOfKeys",
    "playback/mixer/audioFxSectionVisible", "playback/mixer/balanceSectionVisible",
    "playback/mixer/faderSectionVisible", "playback/mixer/labelsSectionVisible",
    "playback/mixer/muteAndSoloSectionVisible", "playback/mixer/muteHiddenInstruments",
    "playback/mixer/needToShowAboutResetSoundFlagsWhwnChangePlaybackProfileWarning",
    "playback/mixer/needToShowAboutResetSoundFlagsWhwnChangeSoundWarning",
    "playback/mixer/soundSectionVisible", "playback/mixer/titleSectionVisible",
    "playback/mixer/volumeSectionVisible", "playback/profiles/defaultProfileName",
    "project/autoSaveEnabled", "project/autoSaveInterval", "project/createBackupBeforeSaving",
    "score/addAccidentalDotsArticulationsToNextNoteEntered", "score/chord/playOnAddNote",
    "score/defaultInputMethod", "score/harmony/play/onedit", "score/note/defaultPlayDuration",
    "score/note/playOnClick", "score/note/playOnMidiInput", "score/note/warnGuitarBends",
    "score/note/warnPitchRange", "score/startNoteInputAtSelectionWhenPressingMidiKey",
    "score/useLegacyEnharmonicShortcuts", "score/dynamicsApplyToAllVoices", "score/fretboardDiagramsAutoUpdate",
    "synthesizer/useSoundFontLowPassFilter",
    "ui/application/currentThemeCode", "ui/application/customColors", "ui/application/followSystemTheme",
    "ui/application/raster/horizontal", "ui/application/raster/isSnappedToHorizontalGrid",
    "ui/application/raster/isSnappedToVerticalGrid", "ui/application/raster/vertical",
    "ui/application/themes", "ui/canvas/background/darkTheme_score_background_color",
    "ui/canvas/background/hc_black_score_background_color",
    "ui/canvas/background/hc_white_score_background_color",
    "ui/canvas/background/lightTheme_score_background_color", "ui/canvas/background/useColor",
    "ui/canvas/background/wallpaper", "ui/canvas/foreground/color", "ui/canvas/foreground/useColor",
    "ui/canvas/foreground/wallpaper", "ui/canvas/misc/selectionProximity", "ui/canvas/noteInputPreviewColor",
    "ui/canvas/onlyInvertInDarkTheme", "ui/canvas/scroll/verticalOrientation",
    "ui/canvas/thinNoteInputCursor", "ui/canvas/useNoteInputCursorInInputByDuration",
    "ui/canvas/zoomDefaultLevel", "ui/canvas/zoomDefaultType", "ui/canvas/zoomPrecisionKeyboard",
    "ui/canvas/zoomPrecisionMouse", "ui/theme/fontFamily", "ui/theme/fontSize", "ui/theme/iconsFontFamily",
    "ui/theme/musicalFontFamily", "ui/theme/musicalFontSize", "ui/theme/musicalTextFontFamily",
    "ui/theme/musicalTextFontSize",
    "ui/canvas/scroll/limitScrollArea", "ui/useNewPercussionPanel", "ui/percussionPanelUseNotationPreview",
    "ui/percussionPanelAutoShowMode", "ui/autoClosePercussionPanel", "ui/percussionPanelMoveMidiNotesAndShortcuts",
    "workspace",
};

struct Profile {
    QString name;
    QDir data;
    QVariantMap values;
    QStringList files;
};

Profile readProfile(const QString& name, const QDir& parent)
{
    Profile profile { name, QDir(parent.filePath(name)), {}, {} };
    QSettings source(QSettings::IniFormat, QSettings::UserScope, "MuseScore", name);
    source.setFallbacksEnabled(false);
    for (const QString& key : PREFERENCE_KEYS) {
        if (source.contains(key)) {
            profile.values.insert(key, source.value(key));
        }
    }
    if (source.status() != QSettings::NoError) {
        profile.values.clear();
    }

    for (const QString& file : QStringList { "shortcuts.xml", "midi_mappings.xml", "keysigs", "timesigs" }) {
        QFileInfo info(profile.data.filePath(file));
        if (info.isFile() && !info.isSymLink()) {
            profile.files << file;
        }
    }
    QDir workspaces(profile.data.filePath("workspaces"));
    for (const QString& file : workspaces.entryList({ "*.mws" }, QDir::Files | QDir::NoSymLinks)) {
        profile.files << "workspaces/" + file;
    }
    return profile;
}

bool replaceFile(const QString& from, const QString& to)
{
    QFile source(from);
    QSaveFile target(to);
    if (!source.open(QIODevice::ReadOnly) || !QDir().mkpath(QFileInfo(to).absolutePath())
        || !target.open(QIODevice::WriteOnly)) {
        return false;
    }
    const QByteArray bytes = source.readAll();
    return source.error() == QFile::NoError && target.write(bytes) == bytes.size() && target.commit();
}

bool importProfile(const Profile& source, QSettings& settings, const QDir& data, QString& backupPath)
{
    if (!settings.isWritable() || settings.status() != QSettings::NoError
        || QFileInfo(settings.fileName()).isSymLink() || QFileInfo(data.absolutePath()).isSymLink()
        || QFileInfo(data.filePath("workspaces")).isSymLink()) {
        return false;
    }

    // Back up every file that will be replaced before changing the first one.
    QTemporaryDir backup(data.filePath("profile-backup-XXXXXX"));
    if (!backup.isValid()) {
        return false;
    }
    if (QFile::exists(settings.fileName()) && !QFile::copy(settings.fileName(), backup.filePath("MuseScore4MIDIWorkflow.ini"))) {
        return false;
    }
    for (const QString& file : source.files) {
        const QString path = data.filePath(file);
        if (QFileInfo(path).isSymLink() || (QFile::exists(path) && !replaceFile(path, backup.filePath(file)))) {
            return false;
        }
    }

    backup.setAutoRemove(false);
    backupPath = backup.path();
    QStringList written;
    for (const QString& file : source.files) {
        if (!replaceFile(source.data.filePath(file), data.filePath(file))) {
            break;
        }
        written << file;
    }
    if (written == source.files) {
        for (auto it = source.values.cbegin(); it != source.values.cend(); ++it) {
            settings.setValue(it.key(), it.value());
        }
        settings.setValue(IMPORT_OFFERED, true);
        settings.setValue(IMPORT_REQUESTED, false);
        settings.sync();
        if (settings.status() == QSettings::NoError) {
            return true;
        }
    }

    for (const QString& file : written) {
        if (QFile::exists(backup.filePath(file))) {
            replaceFile(backup.filePath(file), data.filePath(file));
        } else {
            QFile::remove(data.filePath(file));
        }
    }
    return false;
}

// The application translator is not loaded until after preferences are read.
int chooseProfile(const QList<Profile>& profiles, bool french)
{
    QDialog dialog;
    dialog.setWindowTitle(french ? "Importer les préférences" : "Import preferences");
    auto* layout = new QVBoxLayout(&dialog);
    layout->setSpacing(14);
    auto* description = new QLabel(french
        ? "Choisissez un profil pour MIDI Workflow. Les réglages compatibles, les raccourcis et les espaces de travail "
          "du même nom seront sauvegardés puis remplacés. Le profil d’origine restera intact."
        : "Choose a profile for MIDI Workflow. Matching preferences, shortcuts and workspaces will be backed up "
          "and replaced. The original profile will stay unchanged.");
    description->setWordWrap(true);
    description->setMinimumWidth(420);
    layout->addWidget(description);

    QButtonGroup choices;
    for (int i = 0; i < profiles.size(); ++i) {
        const bool studio = profiles.at(i).name == "MuseScore4";
        auto* radio = new QRadioButton(studio ? "MuseScore Studio 4"
                                      : french ? "Ancien profil de développement (MuseScore4Development)"
                                      : "Previous development profile (MuseScore4Development)");
        choices.addButton(radio, i);
        layout->addWidget(radio);
    }
    auto* keep = new QRadioButton(french ? "Conserver mes réglages actuels ou par défaut"
                                        : "Keep my current or default preferences");
    choices.addButton(keep, profiles.size());
    keep->setChecked(true);
    layout->addWidget(keep);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons->button(QDialogButtonBox::Ok)->setText(french ? "Continuer" : "Continue");
    buttons->button(QDialogButtonBox::Cancel)->setText(french ? "Me le rappeler plus tard" : "Ask me later");
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    layout->addWidget(buttons);
    return dialog.exec() == QDialog::Accepted ? choices.checkedId() : -1;
}
} // namespace

void offerProfileImport()
{
    QSettings settings(QSettings::IniFormat, QSettings::UserScope, "MuseScore", "MuseScore4MIDIWorkflow");
    settings.setFallbacksEnabled(false);
    const bool requested = settings.value(IMPORT_REQUESTED).toBool();
    if (!requested && settings.value(IMPORT_OFFERED).toBool()) {
        return;
    }

    const QDir data(QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation));
    if (!data.mkpath(".")) {
        return;
    }
    QLockFile lock(data.filePath("profile-import.lock"));
    if (!lock.tryLock()) {
        return;
    }

    const QString language = settings.value("language").toString();
    const bool french = language.startsWith("fr") || ((language.isEmpty() || language == "system")
                                                      && QLocale::system().language() == QLocale::French);
    QList<Profile> profiles;
    for (const QString& name : QStringList { "MuseScore4", "MuseScore4Development" }) {
        Profile profile = readProfile(name, QFileInfo(data.absolutePath()).dir());
        if (!profile.values.isEmpty() || !profile.files.isEmpty()) {
            profiles.append(profile);
        }
    }

    if (profiles.isEmpty()) {
        if (requested) {
            QMessageBox::information(nullptr, "MuseScore MIDI Workflow",
                                     french ? "Aucun profil MuseScore 4 compatible trouvé."
                                            : "No compatible MuseScore 4 profile found.");
            settings.setValue(IMPORT_REQUESTED, false);
        }
        return;
    }

    const int choice = chooseProfile(profiles, french);
    if (choice < 0) {
        return;
    }
    if (choice == profiles.size()) {
        settings.setValue(IMPORT_OFFERED, true);
        settings.setValue(IMPORT_REQUESTED, false);
        settings.sync();
        return;
    }

    QString backup;
    if (!importProfile(profiles.at(choice), settings, data, backup)) {
        QString message = french ? "Import impossible. Vérifiez les droits d’accès et l’espace disponible."
                                 : "Import failed. Check file permissions and available space.";
        if (!backup.isEmpty()) {
            message += (french ? "\nSauvegarde : " : "\nBackup: ") + QDir::toNativeSeparators(backup);
        }
        QMessageBox::warning(nullptr, "MuseScore MIDI Workflow", message);
    }
}
} // namespace mu::app::midiworkflow
