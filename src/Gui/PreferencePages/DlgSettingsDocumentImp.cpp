// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2002 Jürgen Riegel
// SPDX-FileNotice: Part of the FreeCAD project.

/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#include <limits>
#include <string_view>

#include <zlib.h>
#include <App/License.h>
#include <Gui/AutoSaver.h>

#include "DlgSettingsDocumentImp.h"
#include "ui_DlgSettingsDocument.h"


using namespace Gui::Dialog;

/* TRANSLATOR Gui::Dialog::DlgSettingsDocumentImp */

/**
 *  Constructs a DlgSettingsDocumentImp which is a child of 'parent', with the
 *  name 'name' and widget flags set to 'f'
 */
DlgSettingsDocumentImp::DlgSettingsDocumentImp(QWidget* parent)
    : PreferencePage(parent)
    , ui(new Ui_DlgSettingsDocument)
{
    ui->setupUi(this);
    addLicenseTypes();

    ui->prefSaveTransaction->hide();
    ui->prefDiscardTransaction->hide();

    QString tip = QStringLiteral(
                      "<html><head/><body><p>%1</p>"
                      "<p>%2: %Y%m%d-%H%M%S</p>"
                      "</p></body></html>"
    )
                      .arg(tr("The format of the date to use."), tr("Default"));
    QString link = QString::fromLatin1(
                       "<html><head/><body>"
                       "<a href=\"http://www.cplusplus.com/reference/ctime/strftime/\">%1</a>"
                       "</body></html>"
    )
                       .arg(tr("Show format documentation"));
    ui->prefSaveBackupDateFormat->setToolTip(tip);
    ui->FormatTimeDocsLabel->setText(link);

    ui->prefCountBackupFiles->setMaximum(std::numeric_limits<int>::max());
    ui->prefCompression->setMinimum(Z_NO_COMPRESSION);
    ui->prefCompression->setMaximum(Z_BEST_COMPRESSION);
    connect(
        ui->prefLicenseType,
        qOverload<int>(&QComboBox::currentIndexChanged),
        this,
        &DlgSettingsDocumentImp::onLicenseTypeChanged
    );
    connect(
        ui->prefSaveBackupDateFormat,
        &QLineEdit::textChanged,
        this,
        &DlgSettingsDocumentImp::onDateFormatChanged
    );
}

/**
 *  Destroys the object and frees any allocated resources
 */
DlgSettingsDocumentImp::~DlgSettingsDocumentImp() = default;

namespace
{
bool isValidStrftimeFormat(std::string_view fmt)
{
    constexpr std::string_view validSpecifiers = "aAbBcCdDeFgGhHIjmMnprRStTuUVwWxXyYzZ%";
    for (std::size_t i = 0; i < fmt.size(); ++i) {
        if (fmt[i] != '%') {
            continue;
        }
        if (++i >= fmt.size()) {
            return false;
        }
        if (fmt[i] == 'E' || fmt[i] == 'O') {
            if (++i >= fmt.size()) {
                return false;
            }
        }
        if (validSpecifiers.find(fmt[i]) == std::string_view::npos) {
            return false;
        }
    }
    return true;
}
}  // namespace

void DlgSettingsDocumentImp::onDateFormatChanged(const QString& text)
{
    const QByteArray utf8Format = text.toUtf8();
    if (!isValidStrftimeFormat(
            std::string_view(utf8Format.constData(), static_cast<std::size_t>(utf8Format.size()))
        )) {
        ui->prefSaveBackupDateFormat->setToolTip(
            tr("Warning: The format '%1' is not a valid date/time format.").arg(text)
        );
        ui->prefSaveBackupDateFormat->setStyleSheet(
            QStringLiteral("QLineEdit { background-color: yellow; color: black; }")
        );
        return;
    }

    std::time_t now = std::time(nullptr);
    std::tm local_tm {};
#if defined(_WIN32)
    localtime_s(&local_tm, &now);
#else
    localtime_r(&now, &local_tm);
#endif
    constexpr size_t bufferLength = 128;
    std::array<char, bufferLength> buffer {};
    std::strftime(buffer.data(), bufferLength, utf8Format.constData(), &local_tm);
    QString preview = QString::fromUtf8(buffer.data());

    QString invalidChars;
#if defined(_WIN32)
    invalidChars = QStringLiteral("<>:\"/\\|?*");
#else
    invalidChars = QStringLiteral("/");
#endif

    bool hasInvalid = false;
    for (const auto& ch : preview) {
        if (invalidChars.contains(ch)) {
            hasInvalid = true;
            break;
        }
    }

    if (hasInvalid) {
        ui->prefSaveBackupDateFormat->setToolTip(
            tr("Warning: The format '%1' produces '%2' which contains invalid characters. "
               "They will be replaced with '-' when saving.")
                .arg(text, preview)
        );
        ui->prefSaveBackupDateFormat->setStyleSheet(
            QStringLiteral("QLineEdit { background-color: yellow; color: black; }")
        );
    }
    else {
        ui->prefSaveBackupDateFormat->setToolTip(QString());
        ui->prefSaveBackupDateFormat->setStyleSheet(QString());
    }
}

void DlgSettingsDocumentImp::saveSettings()
{
    ui->prefCheckNewDoc->onSave();
    ui->prefCompression->onSave();

    ui->prefUndoRedoSize->onSave();
    ui->prefSaveTransaction->onSave();
    ui->prefDiscardTransaction->onSave();
    ui->prefSaveThumbnail->onSave();
    ui->prefThumbnailSize->onSave();
    ui->prefAddLogo->onSave();
    ui->prefSaveBackupFiles->onSave();
    ui->prefCountBackupFiles->onSave();
    ui->prefSaveBackupExtension->onSave();
    ui->prefSaveBackupDateFormat->onSave();
    ui->prefOpenBackupExtension->onSave();
    ui->prefDisableVersionCheckOnSave->onSave();
    ui->prefDuplicateLabel->onSave();
    ui->prefPartialLoading->onSave();
    ui->prefLicenseType->onSave();
    ui->prefLicenseUrl->onSave();
    ui->prefAuthor->onSave();
    ui->prefSetAuthorOnSave->onSave();
    ui->prefCompany->onSave();
    ui->prefRecovery->onSave();
    ui->prefAutoSaveEnabled->onSave();
    ui->prefAutoSaveTimeout->onSave();
    ui->prefCanAbortRecompute->onSave();
    ui->prefEnableAsyncRecompute->onSave();

    int timeout = ui->prefAutoSaveTimeout->value();
    if (!ui->prefAutoSaveEnabled->isChecked()) {
        timeout = 0;
    }
    AutoSaver::instance()->setTimeout(timeout * 60000);
}

void DlgSettingsDocumentImp::loadSettings()
{
    ui->prefCheckNewDoc->onRestore();
    ui->prefCompression->onRestore();

    ui->prefUndoRedoSize->onRestore();
    ui->prefSaveTransaction->onRestore();
    ui->prefDiscardTransaction->onRestore();
    ui->prefSaveThumbnail->onRestore();
    ui->prefThumbnailSize->onRestore();
    ui->prefAddLogo->onRestore();
    ui->prefSaveBackupFiles->onRestore();
    ui->prefCountBackupFiles->onRestore();
    ui->prefSaveBackupExtension->onRestore();
    ui->prefSaveBackupDateFormat->onRestore();
    ui->prefOpenBackupExtension->onRestore();
    ui->prefDisableVersionCheckOnSave->onRestore();
    ui->prefDuplicateLabel->onRestore();
    ui->prefPartialLoading->onRestore();
    ui->prefLicenseType->onRestore();
    ui->prefLicenseUrl->onRestore();
    ui->prefAuthor->onRestore();
    ui->prefSetAuthorOnSave->onRestore();
    ui->prefCompany->onRestore();
    ui->prefRecovery->onRestore();
    ui->prefAutoSaveEnabled->onRestore();
    ui->prefAutoSaveTimeout->onRestore();
    ui->prefCanAbortRecompute->onRestore();
    ui->prefEnableAsyncRecompute->onRestore();
}

/**
 * Sets the strings of the subwidgets using the current language.
 */
void DlgSettingsDocumentImp::changeEvent(QEvent* e)
{
    if (e->type() == QEvent::LanguageChange) {
        ui->retranslateUi(this);
        int index = ui->prefLicenseType->currentIndex();
        addLicenseTypes();
        ui->prefLicenseType->setCurrentIndex(index);
    }
    else {
        QWidget::changeEvent(e);
    }
}

void DlgSettingsDocumentImp::addLicenseTypes()
{
    auto add = [&](const char* what) {
        ui->prefLicenseType->addItem(QApplication::translate("Gui::Dialog::DlgSettingsDocument", what));
    };

    ui->prefLicenseType->clear();
    for (const auto& licenseItem : App::licenseItems) {
        add(licenseItem.at(App::posnOfFullName));
    }
    add("Other");
}

/**
 * Fix Url according to changed type
 */
void DlgSettingsDocumentImp::onLicenseTypeChanged(int index)
{
    if (index >= 0 && index < App::countOfLicenses) {
        // existing license
        const char* url {App::licenseItems.at(index).at(App::posnOfUrl)};
        ui->prefLicenseUrl->setText(QString::fromLatin1(url));
        ui->prefLicenseUrl->setReadOnly(true);
    }
    else {
        // Other
        ui->prefLicenseUrl->clear();
        ui->prefLicenseUrl->setReadOnly(false);
    }
}

#include "moc_DlgSettingsDocumentImp.cpp"
