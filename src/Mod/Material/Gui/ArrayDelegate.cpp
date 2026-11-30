// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2023 David Carter <dcarter@david.carter.ca>             *
 *                                                                         *
 *   This file is part of FreeCAD.                                         *
 *                                                                         *
 *   FreeCAD is free software: you can redistribute it and/or modify it    *
 *   under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1 of the  *
 *   License, or (at your option) any later version.                       *
 *                                                                         *
 *   FreeCAD is distributed in the hope that it will be useful, but        *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
 *   Lesser General Public License for more details.                       *
 *                                                                         *
 *   You should have received a copy of the GNU Lesser General Public      *
 *   License along with FreeCAD. If not, see                               *
 *   <https://www.gnu.org/licenses/>.                                      *
 *                                                                         *
 **************************************************************************/

#include <QColorDialog>
#include <QDesktopServices>
#include <QIODevice>
#include <QItemSelectionModel>
#include <QPainter>
#include <QString>
#include <QStringList>
#include <QTextStream>
#include <QVariant>
#include <limits>


#include <App/Application.h>
#include <Base/Interpreter.h>
#include <Base/Quantity.h>
#include <Gui/Application.h>
#include <Gui/Command.h>
#include <Gui/InputField.h>
#include <Gui/PrefWidgets.h>
#include <Gui/SpinBox.h>
#include <Gui/WaitCursor.h>

#include <Mod/Material/App/Exceptions.h>
#include <Mod/Material/App/ModelManager.h>

#include "Array2D.h"
#include "Array3D.h"
#include "ArrayDelegate.h"
#include "MaterialSave.h"


using namespace MatGui;

namespace
{
// On a number editor : the value it opened with, and whether the user typed in it
constexpr const char* OPENED = "openedValue";
constexpr const char* TYPED = "typedIn";

double numberIn(const QWidget* editor)
{
    if (auto input = qobject_cast<const Gui::QuantitySpinBox*>(editor)) {
        return input->rawValue();
    }
    return static_cast<const Gui::DoubleSpinBox*>(editor)->value();
}

bool isTextValid(const QWidget* editor)
{
    if (auto input = qobject_cast<const Gui::QuantitySpinBox*>(editor)) {
        return input->hasValidInput();
    }
    return editor->findChild<QLineEdit*>()->hasAcceptableInput();
}
}  // namespace

ArrayDelegate::ArrayDelegate(Materials::MaterialValue::ValueType type,
                             const QString& units,
                             QObject* parent)
    : QStyledItemDelegate(parent)
    , _type(type)
    , _units(units)
{}

void ArrayDelegate::paint(QPainter* painter,
                          const QStyleOptionViewItem& option,
                          const QModelIndex& index) const
{
    if (isNumeric()) {
        auto* tableModel = dynamic_cast<const AbstractArrayModel*>(index.model());
        painter->save();

        QString text;
        QVariant item = tableModel->data(index);
        if (!tableModel->newRow(index) && !Materials::MaterialValue::isEmptyCell(item)) {
            auto quantity = Materials::MaterialValue::quantityOf(item);
            text = QString::fromStdString(quantity.getUserString());
        }
        painter->drawText(option.rect, 0, text);
        painter->restore();
    }
    else {
        QStyledItemDelegate::paint(painter, option, index);
    }
}

void ArrayDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const
{
    if (!isNumeric()) {
        QStyledItemDelegate::setEditorData(editor, index);
        return;
    }

    auto item = index.model()->data(index);
    bool empty = Materials::MaterialValue::isEmptyCell(item);
    if (_type == Materials::MaterialValue::Quantity) {
        auto input = static_cast<Gui::QuantitySpinBox*>(editor);
        // An empty cell has no unit of its own, a bare number typed there takes the one shown
        auto quantity = empty ? Base::Quantity(0, _units.toStdString())
                              : Materials::MaterialValue::quantityOf(item);
        // The value typed keeps this format, the default one rounds it to 2 decimals in the card
        quantity.setFormat(Materials::MaterialValue::getQuantityFormat());
        input->setValue(quantity);
    }
    else {
        auto spinner = static_cast<Gui::DoubleSpinBox*>(editor);
        spinner->setValue(empty ? 0.0 : Materials::MaterialValue::quantityOf(item).getValue());
    }
    editor->setProperty(OPENED, numberIn(editor));
    editor->setProperty(TYPED, false);
}

void ArrayDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const
{
    if (isNumeric()) {
        // The editor still holds the last number it could read, 2 for a cell cleared after typing 2
        if (!isTextValid(editor)) {
            return;
        }
        // A cell closed without a change stay as it was, an empty one or the new row would become 0
        if (!editor->property(TYPED).toBool()
            && numberIn(editor) == editor->property(OPENED).toDouble()) {
            return;
        }
    }
    QStyledItemDelegate::setModelData(editor, model, index);
}

bool ArrayDelegate::isNumeric() const
{
    return _type == Materials::MaterialValue::Quantity || _type == Materials::MaterialValue::Float;
}

QWidget* ArrayDelegate::createEditor(QWidget* parent,
                                     const QStyleOptionViewItem& styleOption,
                                     const QModelIndex& index) const
{
    Q_UNUSED(styleOption)

    auto tableModel = dynamic_cast<const QAbstractTableModel*>(index.model());
    auto item = tableModel->data(index);

    QWidget* editor = createWidget(parent, item);

    return editor;
}

QWidget* ArrayDelegate::createWidget(QWidget* parent, const QVariant& item) const
{
    QWidget* widget = nullptr;

    if (_type == Materials::MaterialValue::String || _type == Materials::MaterialValue::URL
        || _type == Materials::MaterialValue::List) {
        widget = new Gui::PrefLineEdit(parent);
    }
    else if (_type == Materials::MaterialValue::Integer) {
        Gui::UIntSpinBox* spinner = new Gui::UIntSpinBox(parent);
        spinner->setMinimum(0);
        spinner->setMaximum(std::numeric_limits<unsigned>::max());
        spinner->setValue(item.toUInt());
        widget = spinner;
    }
    else if (_type == Materials::MaterialValue::Float) {
        auto spinner = new Gui::DoubleSpinBox(parent);

        // the magnetic permeability is the parameter for which many decimals matter
        // the most however, even for this, 6 digits are sufficient
        spinner->setDecimals(6);

        // for almost all Float parameters of materials a step of 1 would be too large
        spinner->setSingleStep(0.1);

        spinner->setMinimum(std::numeric_limits<double>::lowest());
        spinner->setMaximum(std::numeric_limits<double>::max());
        widget = spinner;
    }
    else if (_type == Materials::MaterialValue::Boolean) {
        auto combo = new Gui::PrefComboBox(parent);
        combo->insertItem(0, QStringLiteral(""));
        combo->insertItem(1, tr("False"));
        combo->insertItem(2, tr("True"));
        combo->setCurrentText(item.toString());
        widget = combo;
    }
    else if (_type == Materials::MaterialValue::Quantity) {
        auto input = new Gui::QuantitySpinBox();
        // min() is the smallest positive double, it refused 0 K and negative values
        input->setMinimum(std::numeric_limits<double>::lowest());
        input->setMaximum(std::numeric_limits<double>::max());
        input->setUnitText(_units);

        widget = input;
    }
    else if (_type == Materials::MaterialValue::FileList) {
        auto chooser = new Gui::FileChooser();
        auto propertyValue = item.toString();
        if (!propertyValue.isEmpty()) {
            chooser->setFileName(propertyValue);
        }

        widget = chooser;
    }
    else {
        // Default editor
        widget = new QLineEdit(parent);
    }

    if (isNumeric()) {
        // Typing 0 in an empty cell changes no value, the text tells it from a cell left alone
        auto line = widget->findChild<QLineEdit*>();
        connect(line, &QLineEdit::textEdited, widget, [widget, line]() {
            widget->setProperty(TYPED, line->hasAcceptableInput());
        });
    }

    widget->setParent(parent);

    return widget;
}
