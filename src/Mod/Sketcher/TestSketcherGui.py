# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

from SketcherTests.TestConstraintPreselectionGui import SketcherGuiTestCases
from SketcherTests.TestDistanceLabelExtensionGui import TestDistanceLabelExtensionGui
from SketcherTests.TestConstraintCommandsGui import TestConstraintCommandsGui
from SketcherTests.TestCoincidentCommandGui import TestCoincidentCommandGui
from SketcherTests.TestOnViewParameterGui import TestOnViewParameterGui
from SketcherTests.TestPlacementUpdate import TestSketchPlacementUpdate
from SketcherTests.TestExternalFacePreselection import TestExternalFacePreselection
from SketcherTests.TestVisualLayerListGui import TestVisualLayerListGui
from SketcherTests.TestCarbonCopyModelTreeDragging import TestCarbonCopyModelTreeDragging
from SketcherTests.TestViewSectionGui import TestViewSectionGui
from SketcherTests.TestConvertToNURBSGui import TestConvertToNURBSGui
from SketcherTests.TestAttachmentSupport import TestSketchAttachmentSupport
from SketcherTests.TestSketchPastePlacementGui import TestSketchPastePlacementGui
from SketcherTests.TestStdClipboardGui import TestStdClipboardGui

# Use the module so that code checkers don't complain (flake8)
(
    True
    if SketcherGuiTestCases
    and TestDistanceLabelExtensionGui
    and TestConstraintCommandsGui
    and TestCoincidentCommandGui
    and TestSketchPlacementUpdate
    and TestOnViewParameterGui
    and TestExternalFacePreselection
    and TestVisualLayerListGui
    and TestCarbonCopyModelTreeDragging
    and TestViewSectionGui
    and TestConvertToNURBSGui
    and TestSketchAttachmentSupport
    and TestSketchPastePlacementGui
    and TestStdClipboardGui
    else False
)
