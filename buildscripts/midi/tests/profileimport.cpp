// SPDX-License-Identifier: GPL-3.0-only
// Standalone Linux smoke test. QSettings and XDG_DATA_HOME must both be isolated.
#include "../../../src/app/midiworkflow/profileimport.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QDialog>
#include <QGroupBox>
#include <QSpinBox>
#include <QDir>
#include <QMessageBox>
#include <QRadioButton>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTimer>

#ifndef Q_OS_LINUX
#error Run this test in an isolated Linux environment.
#endif

using mu::app::midiworkflow::offerProfileImport;

static void check(bool passed)
{
    if (!passed) {
        qFatal("Profile import test failed");
    }
}

static void writeFile(const QString& path, const QByteArray& contents)
{
    check(QDir().mkpath(QFileInfo(path).absolutePath()));
    QFile file(path);
    check(file.open(QIODevice::WriteOnly) && file.write(contents) == contents.size());
}

static QByteArray readFile(const QString& path)
{
    QFile file(path);
    check(file.open(QIODevice::ReadOnly));
    return file.readAll();
}

// A negative choice closes the dialog without accepting it.
static void choose(int index, int count)
{
    bool shown = false;
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&]() {
        auto dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        check(dialog && !shown);
        shown = true;
        const auto buttons = dialog->findChildren<QRadioButton*>();
        check(buttons.size() == count && buttons.last()->isChecked());
        if (index < 0) {
            dialog->reject();
        } else {
            buttons.at(index)->click();
            dialog->accept();
        }
    });
    timer.start(10);
    offerProfileImport();
    check(shown);
}

int main(int argc, char** argv)
{
    QTemporaryDir root;
    check(root.isValid());
    qputenv("XDG_DATA_HOME", root.path().toUtf8());
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    app.setApplicationName("MuseScore4MIDIWorkflow");
    app.setOrganizationName("MuseScore");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, root.path());
    QSettings dest;
    QSettings studio(QSettings::IniFormat, QSettings::UserScope, "MuseScore", "MuseScore4");
    QSettings dev(QSettings::IniFormat, QSettings::UserScope, "MuseScore", "MuseScore4Development");
    const auto data = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    check(dest.fileName().startsWith(root.path()) && data.startsWith(root.path()));
    const auto source = root.filePath("MuseScore/MuseScore4");
    studio.setValue("account/token", "secret");
    studio.setValue("project/recentList", "private");
    studio.sync();
    offerProfileImport(); // No compatible data yet.
    check(!dest.contains("midiWorkflow/profileImportOffered"));

    studio.setValue("language", "fr_FR");
    studio.setValue("io/inputDeviceId", "studio");
    studio.setValue("io/midi/advanceOnRelease", false);
    studio.setValue("workspace", "Custom");
    studio.sync();
    const auto original = readFile(studio.fileName());
    writeFile(source + "/shortcuts.xml", "studio keys");
    writeFile(source + "/midi_mappings.xml", "MIDI controls");
    writeFile(source + "/workspaces/Custom.mws", "palettes");
    writeFile(source + "/workspaces/session.json", "ignored");
    writeFile(source + "/session", "ignored");
    dest.setValue("io/inputDeviceId", "old");
    dest.setValue("midiWorkflow/preset", 42);
    dest.sync();
    writeFile(data + "/shortcuts.xml", "old keys");
    choose(-1, 2);
    check(dest.value("io/inputDeviceId") == "old");
    dev.setValue("io/inputDeviceId", "dev");
    dev.sync();
    choose(0, 3);
    dest.sync();
    check(dest.value("io/inputDeviceId") == "studio" && dest.value("language") == "fr_FR");
    check(dest.value("midiWorkflow/preset").toInt() == 42);
    check(!dest.contains("account/token") && !dest.contains("project/recentList"));
    check(readFile(data + "/shortcuts.xml") == "studio keys");
    check(readFile(data + "/midi_mappings.xml") == "MIDI controls");
    check(!dest.value("io/midi/advanceOnRelease", true).toBool());
    check(readFile(data + "/workspaces/Custom.mws") == "palettes");
    check(!QFile::exists(data + "/session") && !QFile::exists(data + "/workspaces/session.json"));
    check(readFile(studio.fileName()) == original);
    const auto backups = QDir(data).entryList({ "profile-backup-*" }, QDir::Dirs);
    check(backups.size() == 1);
    const QString backup = data + "/" + backups.first();
    check(readFile(backup + "/shortcuts.xml") == "old keys");
    check(QSettings(backup + "/MuseScore4MIDIWorkflow.ini", QSettings::IniFormat).value("io/inputDeviceId") == "old");
    offerProfileImport(); // Should not prompt again.

    dest.setValue("midiWorkflow/requestProfileImport", true);
    choose(1, 3);
    dest.sync();
    check(dest.value("io/inputDeviceId") == "dev" && !dest.value("midiWorkflow/requestProfileImport").toBool());
    dest.setValue("midiWorkflow/requestProfileImport", true);
    choose(2, 3);
    check(dest.value("io/inputDeviceId") == "dev");
    offerProfileImport();
    // Lose a source file after discovery. The earlier shortcut write must roll back.
    writeFile(data + "/shortcuts.xml", "local keys");
    dest.setValue("midiWorkflow/requestProfileImport", true);
    int dialogs = 0;
    QTimer failure;
    QObject::connect(&failure, &QTimer::timeout, [&]() {
        auto dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        check(dialog && dialogs < 2);
        if (dialogs++ == 0) {
            check(QFile::remove(source + "/midi_mappings.xml"));
            dialog->findChildren<QRadioButton*>().first()->click();
        } else {
            check(qobject_cast<QMessageBox*>(dialog));
        }
        dialog->accept();
    });
    failure.start(10);
    offerProfileImport();
    check(dialogs == 2 && readFile(data + "/shortcuts.xml") == "local keys");
    check(dest.value("io/inputDeviceId") == "dev" && dest.value("midiWorkflow/requestProfileImport").toBool());
    failure.stop();

    // A brand new install has no roaming INI or local data directory.
    const auto fresh = root.filePath("fresh");
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, fresh);
    qputenv("XDG_DATA_HOME", fresh.toUtf8());
    QSettings firstRun;
    check(!QFile::exists(firstRun.fileName()));
    writeFile(fresh + "/MuseScore/MuseScore4Development/shortcuts.xml", "dev keys");
    choose(0, 2);
    firstRun.sync();
    check(firstRun.value("midiWorkflow/profileImportOffered").toBool());
    check(readFile(fresh + "/MuseScore/MuseScore4MIDIWorkflow/shortcuts.xml") == "dev keys");
    using mu::app::midiworkflow::offerScoreDefaults;
    QTimer::singleShot(0, [] {
        auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        check(dialog && dialog->findChild<QSpinBox*>()->value() == 1);
        check(dialog->findChildren<QRadioButton*>().first()->isChecked());
        dialog->reject();
    });
    offerScoreDefaults();
    check(!firstRun.contains("midiWorkflow/scoreDefaultsConfigured"));

    firstRun.setValue("language", "fr_FR");
    QTimer::singleShot(0, [] {
        auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        check(dialog != nullptr);
        auto* modern = dialog->findChildren<QRadioButton*>().last();
        check(modern->text() == "Moderne");
        modern->click();
        auto* measures = dialog->findChild<QSpinBox*>();
        measures->setValue(3);
        dialog->findChild<QCheckBox*>()->click();
        auto* courtesy = qobject_cast<QGroupBox*>(measures->parent());
        check(courtesy && courtesy->isChecked());
        courtesy->setChecked(false);
        check(!measures->isEnabled());
        dialog->accept();
    });
    offerScoreDefaults();
    firstRun.sync();
    check(firstRun.value("midiWorkflow/scoreDefaultsConfigured").toBool());
    check(firstRun.value("midiWorkflow/modern").toBool());
    check(!firstRun.value("midiWorkflow/courtesy", true).toBool());
    check(firstRun.value("midiWorkflow/lookback").toInt() == 3);
    check(firstRun.value("midiWorkflow/parentheses").toBool());
    offerScoreDefaults(); // No prompt after acceptance.

    firstRun.setValue("midiWorkflow/requestScoreDefaults", true);
    QTimer::singleShot(0, [] {
        auto* dialog = qobject_cast<QDialog*>(QApplication::activeModalWidget());
        check(dialog && dialog->findChildren<QRadioButton*>().last()->isChecked());
        auto* measures = dialog->findChild<QSpinBox*>();
        check(measures->value() == 3 && !measures->isEnabled());
        dialog->findChildren<QRadioButton*>().first()->click();
        qobject_cast<QGroupBox*>(measures->parent())->setChecked(true);
        dialog->accept();
    });
    offerScoreDefaults();
    firstRun.sync();
    check(!firstRun.value("midiWorkflow/requestScoreDefaults").toBool());
    check(!firstRun.value("midiWorkflow/modern").toBool() && firstRun.value("midiWorkflow/courtesy").toBool());
    check(readFile(studio.fileName()) == original);
    qInfo("Profile import and new score defaults tests passed");
}
