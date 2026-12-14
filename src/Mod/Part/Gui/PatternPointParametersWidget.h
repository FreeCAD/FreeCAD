// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <memory>

#include <App/PropertyLinks.h>
#include <Mod/Part/PartGlobal.h>

#include "PatternReferenceWidget.h"
#include "App/PropertyStandard.h"

class QComboBox;

namespace PartGui
{

class Ui_PatternPointParametersWidget;

class PartGuiExport PatternPointParametersWidget: public PatternReferenceWidget
{
    Q_OBJECT

public:
    explicit PatternPointParametersWidget(QWidget* parent = nullptr);
    ~PatternPointParametersWidget() override;

    void bindProperty(
        App::PropertyLinkSub* pointObject,
        App::PropertyBool* relativeToFirst,
        App::PropertyInteger* originPointIndex,
        App::PropertyBool* distanceBasedIndex
    );
    void updateUI();
    void getPointObject(App::DocumentObject*& object, std::vector<std::string>& subnames) const;
    bool getRelativeToFirst() const;
    bool getDistanceBasedIndex() const;
    QComboBox* referenceCombo() const;
    int getOriginPointIndex() const;

private:
    void updateVisibility();
    void updatePointObjectButton();

    std::unique_ptr<Ui_PatternPointParametersWidget> ui;
    App::PropertyLinkSub* pointObjectProperty = nullptr;
    App::PropertyBool* relativeToFirstProperty = nullptr;
    App::PropertyBool* distanceBasedIndexProperty = nullptr;
    App::PropertyInteger* originPointIndexProperty = nullptr;
    bool blockUpdate = false;
};

}  // namespace PartGui
