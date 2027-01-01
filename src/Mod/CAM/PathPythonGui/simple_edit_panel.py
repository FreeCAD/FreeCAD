# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

import FreeCAD
import FreeCADGui
from Path.Base.Gui.Util import QuantitySpinBox
from PySide import QtGui

translate = FreeCAD.Qt.translate

PROP_TYPE_QTYES = ["App::PropertyDistance", "App::PropertyAngle"]
PROP_TYPE_NUMERIC = PROP_TYPE_QTYES + [
    "App::PropertyFloat",
    "App::PropertyInteger",
    "App::PropertyLength",
    "App::PropertyPercent",
]


class SimpleEditPanel:
    """A simple property edit panel for a FreeCAD object

    Attributes:
        _transaction_name: Name to use for the undo transaction used in this panel.
        _ui_file: Path to the Qt UI file to use when creating this panel. Must be
            overridden by the subclass.
    """

    _transaction_name = "Property Edit"
    _ui_file = ""

    def __init__(self, obj, view):
        self.deleteOnReject = view.deleteOnReject
        self.obj = obj
        self.viewProvider = view
        FreeCAD.ActiveDocument.openTransaction(self._transaction_name)
        self.form = FreeCADGui.PySideUic.loadUi(self._ui_file)
        self._fc = {}
        self._fc_qsb = {}  # QuantitySpinBox widgets
        self.buttonBox = None
        self.isDirty = True
        self.setupUi()

    def getFields(self):
        self.setDirty()
        for prop_name, (_, get_field, _) in self._fc.items():
            val = get_field()
            if isinstance(getattr(self.obj, prop_name), int):
                val = int(val)
            setattr(self.obj, prop_name, val)
        for prop in self._fc_qsb.values():
            prop.updateProperty()

    def setFields(self, blockSignals=False):
        for prop_name, (widget, _, set_field) in self._fc.items():
            if blockSignals:
                widget.blockSignals(blockSignals)
            set_field(getattr(self.obj, prop_name))
            if blockSignals:
                widget.blockSignals(False)
        for qsb in self._fc_qsb.values():
            if blockSignals:
                qsb.widget.blockSignals(blockSignals)
            qsb.updateWidget()
            if blockSignals:
                qsb.widget.blockSignals(False)

    def connectWidget(self, prop_name, widget, custom_lbls=None, signal=None):
        """Connect a widget to a proxy object property

        This registers a connection between a UI widget and an object property,
        performing a series of convenience functions in the process, namely:
          * It copies the tooltip from the object property, with proper handling
            of translation.
          * If it is an enum property, it loads the translated choices from the
            property into the widget. Optionally the caller can override some or
            all of these labels using the `custom_lbls` dictionary.
          * It registers type conversion functions so when the form is applied or
            accepted the data is converted and stored/retrieved without manual
            intervention.
        """
        if custom_lbls is None:
            custom_lbls = {}

        widget.blockSignals(True)
        if signal:
            getattr(widget, signal).connect(self.getFields)

        prop_type = self.obj.getTypeIdOfProperty(prop_name)
        widget_type = type(widget).__name__
        if prop_type == "App::PropertyEnumeration" and widget_type == "QComboBox":
            enum = self.obj.getEnumerationsOfProperty(prop_name)
            # Populate the combo box with the enumeration elements, use the form context for translation
            elements = [
                translate(self.form.objectName(), custom_lbls.get(itm, itm)) for itm in enum
            ]
            widget.clear()
            widget.addItems(elements)

            def _getter():
                return enum[widget.currentIndex()]

            def _setter(val):
                widget.setCurrentIndex(enum.index(val))

            self._fc[prop_name] = widget, _getter, _setter

        elif prop_type in PROP_TYPE_NUMERIC and widget_type == "QAbstractSpinBox":
            self._fc_qsb[prop_name] = QuantitySpinBox(widget, self.obj, prop_name)
        elif prop_type == "App::PropertyBool" and widget_type in ("QCheckBox", "QGroupBox"):
            self._fc[prop_name] = widget, widget.isChecked, widget.setChecked
        elif prop_type in PROP_TYPE_NUMERIC and widget_type == "QDoubleSpinBox":
            self._fc[prop_name] = widget, widget.value, widget.setValue
        elif prop_type in PROP_TYPE_QTYES and widget_type == "QLineEdit":
            self._fc[prop_name] = widget, widget.text, lambda v: widget.setText(v.UserString)
        elif prop_type == "App::PropertyFile" and widget_type == "QLineEdit":
            self._fc[prop_name] = widget, widget.text, lambda v: widget.setText(v)
        else:
            raise ValueError(
                f"Unsupported connection between '{prop_type}' property and '{widget_type}' widget"
            )
        # Set the tooltip to the one corresponding to the property.
        widget.setToolTip(
            translate("App::Property", self.obj.getDocumentationOfProperty(prop_name))
        )
        widget.blockSignals(False)

    def getStandardButtons(self):
        return (
            QtGui.QDialogButtonBox.Ok | QtGui.QDialogButtonBox.Apply | QtGui.QDialogButtonBox.Cancel
        )

    def modifyStandardButtons(self, buttonBox):
        self.buttonBox = buttonBox
        if not self.deleteOnReject:
            self.setClean()  # disactive Apply button for old dressup while opening Task panel

    def setDirty(self):
        self.isDirty = True
        self.buttonBox.button(QtGui.QDialogButtonBox.Apply).setEnabled(True)

    def setClean(self):
        self.isDirty = False
        self.buttonBox.button(QtGui.QDialogButtonBox.Apply).setEnabled(False)

    def clicked(self, button):
        """Callback for standard buttons"""
        if button == QtGui.QDialogButtonBox.Apply:
            self.updateModel()

    def abort(self):
        """Calling by viewProvider.unsetEdit()"""
        FreeCAD.ActiveDocument.abortTransaction()
        self.cleanup(False)

    def reject(self):
        """Cancel button pressed"""
        FreeCAD.ActiveDocument.abortTransaction()
        if self.deleteOnReject:
            FreeCAD.ActiveDocument.openTransaction("Uncreate Dressup")
            self.viewProvider.onDelete(self.viewProvider.vobj)  # return dressup base to the group
            FreeCAD.ActiveDocument.removeObject(self.obj.Name)  # will run viewProvider unset
        self.cleanup(True)
        FreeCAD.ActiveDocument.commitTransaction()

    def accept(self):
        """Ok button pressed"""
        FreeCAD.ActiveDocument.commitTransaction()
        self.cleanup(True)

    def cleanup(self, gui):
        self.viewProvider.clearTaskPanel()
        if gui:
            FreeCADGui.ActiveDocument.resetEdit()
            FreeCADGui.Control.closeDialog()
            if self.isDirty:
                FreeCAD.ActiveDocument.recompute()

    def updateModel(self):
        self.getFields()
        self.obj.Proxy.execute(self.obj)
        self.setClean()

    def open(self):
        pass

    def getWidgetByProp(self, prop):
        """Returns widget by given property name"""
        if prop in self._fc:
            return self._fc[prop][0]
        if prop in self._fc_qsb:
            return self._fc_qsb[prop].widget
        return
