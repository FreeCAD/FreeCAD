<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ru" sourcelanguage="en">
  <context>
    <name>CmdPathArea</name>
    <message>
      <location filename="../../Command.cpp" line="47"/>
      <source>CAM</source>
      <translation>ЧПУ</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="48"/>
      <source>Area</source>
      <translation>Площадь</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="49"/>
      <source>Creates a feature area from the selected objects</source>
      <translation>Создаёт объект области обработки из выбранных объектов</translation>
    </message>
  </context>
  <context>
    <name>CmdPathAreaWorkplane</name>
    <message>
      <location filename="../../Command.cpp" line="146"/>
      <source>CAM</source>
      <translation>ЧПУ</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="147"/>
      <source>Area Workplane</source>
      <translation>Рабочая плоскость области</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="148"/>
      <source>Selects a workplane for a feature area</source>
      <translation>Задаёт рабочую плоскость для области обработки</translation>
    </message>
  </context>
  <context>
    <name>CmdPathCompound</name>
    <message>
      <location filename="../../Command.cpp" line="243"/>
      <source>CAM</source>
      <translation>ЧПУ</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="244"/>
      <source>Compound</source>
      <translation>Составной объект</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="245"/>
      <source>Creates a compound from the selected toolpaths</source>
      <translation>Создаёт составной объект из выбранных траекторий инструмента</translation>
    </message>
  </context>
  <context>
    <name>CmdPathShape</name>
    <message>
      <location filename="../../Command.cpp" line="306"/>
      <source>CAM</source>
      <translation>ЧПУ</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="307"/>
      <source>From Shape</source>
      <translation>Из Фигуры</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="308"/>
      <source>Creates a toolpath from a selected shape</source>
      <translation>Создает траекторию инструмента из выбранной формы</translation>
    </message>
  </context>
  <context>
    <name>Command</name>
    <message>
      <location filename="../../Command.cpp" line="101"/>
      <source>Create Path Area View</source>
      <translation>Создать просмотр области пути</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="118"/>
      <source>Create Path Area</source>
      <translation>Создать область пути</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="213"/>
      <source>Select Workplane for Path Area</source>
      <translation>Выберите рабочую плоскость для области пути</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="275"/>
      <source>Create Path Compound</source>
      <translation>Создать составную траекторию</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="350"/>
      <source>Create Path Shape</source>
      <translation>Создать фигуру пути</translation>
    </message>
  </context>
  <context>
    <name>Dialog</name>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="14"/>
      <source>New Job</source>
      <translation>Новое задание</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="23"/>
      <source>Template</source>
      <translation>Шаблон</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="32"/>
      <source>Select a template for the job. Templates are creatable from an existing job&apos;s context menu. Template files use the `job_*.json` naming convention and are stored in the macro or path directory (path configurable in preferences).</source>
      <translation>Выберите шаблон задания. Шаблоны можно создавать из контекстного меню существующего задания. Имена файлов шаблонов имеют вид `job_*.json`; файлы хранятся в каталоге макросов или CAM (путь задаётся в настройках).</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="42"/>
      <source>Model</source>
      <translation>Модель</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="79"/>
      <source>Document Units</source>
      <translation>Единицы измерения документа</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="82"/>
      <source>Velocity per minute (mm/min, in/min) is required for safe G-code feed rates. Schemas marked in red express velocity per second and may produce unsafe output.</source>
      <translation>Для корректного задания безопасных подач в G-коде требуются единицы скорости в минуту (мм/мин, дюйм/мин). Системы единиц, выделенные красным, выражают скорость в секунду и могут приводить к небезопасному G-коду.</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="94"/>
      <source>Unit schema for this document. Green-shaded entries express velocity per minute (recommended). Red-shaded entries express velocity per second and are unsafe for G-code feed rates.</source>
      <translation>Система единиц документа. Варианты, выделенные зелёным, выражают скорость в минуту (рекомендуется). Варианты, выделенные красным, выражают скорость в секунду и небезопасны для задания подач в G-коде.</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobModelSelect.ui" line="14"/>
      <source>Base Model Selection</source>
      <translation>Выбор базовой модели</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobModelSelect.ui" line="24"/>
      <source>Solids</source>
      <translation>Твердотельные объекты</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobModelSelect.ui" line="34"/>
      <source>2D</source>
      <translation>двумерный</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobModelSelect.ui" line="44"/>
      <source>Base Models</source>
      <translation>Базовые модели</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="14"/>
      <source>Job Template Export</source>
      <translation>Экспорт шаблона задания</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="42"/>
      <source>Post Processing</source>
      <translation>Постобработка</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="70"/>
      <source>Tools</source>
      <translation>Инструменты</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="92"/>
      <source>Setup Sheet</source>
      <translation>Лист настроек</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="39"/>
      <source>If enabled, include all post processing settings in the template</source>
      <translation>Если включено, то все настройки постобработки будут включены в шаблон</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="20"/>
      <source>Description is shown in the tooltip when selecting a template during job creation</source>
      <translation>Описание отображается во всплывающей подсказке при выборе шаблона во время создания задания</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="23"/>
      <source>Description</source>
      <translation>Описание</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="29"/>
      <source>Optional. e.g. &quot;Metric defaults for 3-axis router with 600x900 work area&quot;</source>
      <translation>Необязательно. Например, &quot;Метрические настройки по умолчанию для 3-осевого станка с рабочей зоной 600x900&quot;</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="57"/>
      <source>Hint about the current post processing configuration</source>
      <translation>Подсказка о текущей конфигурации постобработки</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="67"/>
      <source>If enabled, tool controller definitions are stored in the template</source>
      <translation>Если включено, определения контроллера инструментов хранятся в шаблоне</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="79"/>
      <source>Check all tool controllers which should be included in the template</source>
      <translation>Отметьте все контроллеры инструментов, которые должны быть включены в шаблон</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="89"/>
      <source>Includes SetupSheet values in the template. Any SetupSheet values modified from their default are preselected.</source>
      <translation>Включает значения SetupSheet в шаблон. Значения, отличающиеся от установленных по умолчанию, предварительно выбраны.</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="101"/>
      <source>Enable to include the default heights for operations in the template</source>
      <translation>Включить высоту по умолчанию для операций в шаблоне</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="104"/>
      <source>Operation heights</source>
      <translation>Высоты операции</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="114"/>
      <source>Operation depths</source>
      <translation>Глубины операции</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="124"/>
      <source>Enable to include the default rapid tool speeds in the template</source>
      <translation>Включает в шаблон скорости быстрого хода инструмента по умолчанию</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="127"/>
      <source>Tool rapid speeds</source>
      <translation>Скорости быстрого хода инструмента</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="137"/>
      <source>Enable to include the default coolant mode in the template</source>
      <translation>Включите, чтобы включить в шаблон режим охлаждающей жидкости по умолчанию</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="140"/>
      <source>Coolant Mode</source>
      <translation>Режим охлаждения</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="150"/>
      <source>Enable all operations for which the configuration values should be exported.

Note that only operations which currently have configuration values set are listed.</source>
      <translation>Включите все операции, для которых необходимо экспортировать значения конфигурации.

Обратите внимание, что перечислены только операции, для которых в настоящее время установлены значения конфигурации.</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="162"/>
      <source>If enabled, the creation of stock is included in the template. If a template does not include a stock definition the default stock creation algorithm will be used (creation from the Base object&apos;s bounding box).

This option is most useful if stock is a box or cylinder, or if the machine has a standard placement for machining.

Note that this option is disabled if a stock object from an existing solid is used in the job - they cannot be stored in a template.</source>
      <translation>Если флажок установлен, определение заготовки включается в шаблон. Если оно отсутствует в шаблоне, используется стандартный алгоритм создания заготовки по габаритному параллелепипеду базового объекта.

Эта настройка особенно полезна для заготовок в форме параллелепипеда или цилиндра, а также при стандартном расположении заготовки на станке.

Настройка недоступна, если в задании используется заготовка из существующего твёрдого тела: такие объекты нельзя сохранять в шаблоне.</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="169"/>
      <source>Stock</source>
      <translation>Заготовка</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="178"/>
      <source>If enabled, the current size settings for the stock object are included in the template.

For box and cylinder stocks this means the actual size of the stock solid being created.

For stock from the base object&apos;s bounding box it means the extra material in all directions. A stock object created from such a template will get its basic size from the new job&apos;s base object and apply the stored extra settings.</source>
      <translation>Если флажок установлен, текущие размеры заготовки включаются в шаблон.

Для заготовок в форме параллелепипеда или цилиндра сохраняются фактические размеры создаваемого твёрдого тела.

Для заготовки по габаритному параллелепипеду базового объекта сохраняются припуски по всем направлениям. При создании заготовки по такому шаблону размеры берутся из базового объекта нового задания с учётом сохранённых припусков.</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="185"/>
      <source>Extent</source>
      <translation>Габариты</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="201"/>
      <source>Hint about the current stock extent setting</source>
      <translation>Сведения о текущих габаритах заготовки</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="208"/>
      <source>If enabled, the current placement of the stock solid is stored in the template</source>
      <translation>Если эта функция включена, текущее размещение твердого тела заготовки сохраняется в шаблоне</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="211"/>
      <source>Placement</source>
      <translation>Расположение</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="227"/>
      <source>Hint about the current stock placement</source>
      <translation>Подсказка о текущем размещении заготовки</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="265"/>
      <source>Export</source>
      <translation>Экспорт</translation>
    </message>
    <message>
      <location filename="../panels/DlgSelectPostProcessor.ui" line="14"/>
      <source>Post Processor</source>
      <translation>Пост-процессор</translation>
    </message>
    <message>
      <location filename="../panels/DlgSelectPostProcessor.ui" line="42"/>
      <source>Displays available post processors. FreeCAD includes several pre-installed post processors. At least one post processor must be enabled in preferences.</source>
      <translation>Отображает доступные пост-процессоры. FreeCAD включает несколько предустановленных постпроцессоров. По крайней мере один пост-процессор должен быть включен в настройках.</translation>
    </message>
    <message>
      <location filename="../panels/DlgToolControllerEdit.ui" line="14"/>
      <source>Tool Controller Editor</source>
      <translation>Редактор инструментов</translation>
    </message>
    <message>
      <location filename="../panels/DlgToolEdit.ui" line="14"/>
      <source>Tool Editor</source>
      <translation>Редактор инструментов</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="14"/>
      <source>Create Property</source>
      <translation>Создать параметр</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="20"/>
      <source>Name</source>
      <translation>Название</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="27"/>
      <source>Name of the property. Can only contain letters, numbers, and underscores. MixedCase names will display with spaces &quot;Mixed Case&quot;</source>
      <translation>Имя свойства. Может содержать только буквы, цифры и подчеркивания. Имена MixedCase будут отображаться с пробелами &quot;Mixed Case&quot;</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="34"/>
      <source>The category group the property belongs to</source>
      <translation>Группа категорий, к которой принадлежит свойство</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="44"/>
      <source>Group</source>
      <translation>Группа</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="51"/>
      <source>The type of the property value</source>
      <translation>Тип значения свойства</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="58"/>
      <source>Type</source>
      <translation>Тип</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="65"/>
      <source>val1,val2,val3,…</source>
      <translation>знач1,знач2,знач3,…</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="72"/>
      <source>ToolTip to be displayed when user hovers mouse over property</source>
      <translation>Подсказка, которая будет отображаться, когда пользователь наводит указатель мыши на свойство</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="82"/>
      <source>Enums</source>
      <translation>Перечисления</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="89"/>
      <source>ToolTip</source>
      <translation>Подсказка</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="117"/>
      <source>Check to create several properties in a batch</source>
      <translation>Отметьте, хотите ли вы создать несколько свойств в пакете</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="120"/>
      <source>Create another</source>
      <translation>Создать другое</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="14"/>
      <source>Library Manager</source>
      <translation>Менеджер библиотеки</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="27"/>
      <source>Adds a new library</source>
      <translation>Добавляет новую библиотеку</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="38"/>
      <source>Removes the library</source>
      <translation>Удаляет библиотеку</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="49"/>
      <source>Renames the library</source>
      <translation>Переименовывает библиотеку</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="60"/>
      <source>Imports a library</source>
      <translation>Импортирует библиотеку</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="71"/>
      <source>Exports the library</source>
      <translation>Экспортирует библиотеку</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="111"/>
      <source>Adds a toolbit</source>
      <translation>Добавляет инструмент</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="122"/>
      <source>Imports a toolbit</source>
      <translation>Импортирует инструмент</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="133"/>
      <source>Exports the toolbit</source>
      <translation>Экспорт инструмента</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="203"/>
      <source>Table of toolbits of the library</source>
      <translation>Таблица инструментов библиотеки</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="14"/>
      <source>Toolbit Parameter Editor</source>
      <translation>Редактор параметров инструмента</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="50"/>
      <source>Toolbit</source>
      <translation>Инструмент</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="75"/>
      <source>Notes</source>
      <translation>Заметки</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="92"/>
      <source>Coating</source>
      <translation>Покрытие</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="102"/>
      <source>Hardness</source>
      <translation>Твердость</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="112"/>
      <source>Materials</source>
      <translation>Материалы</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="125"/>
      <source>Supplier</source>
      <translation>Поставщик</translation>
    </message>
  </context>
  <context>
    <name>DlgJobChooser</name>
    <message>
      <location filename="../panels/DlgToolCopy.ui" line="23"/>
      <source>Copy Selected Tools</source>
      <translation>Скопировать выбранные инструменты</translation>
    </message>
    <message>
      <location filename="../panels/DlgToolCopy.ui" line="29"/>
      <source>Destination</source>
      <translation>Место назначения</translation>
    </message>
    <message>
      <location filename="../../DlgJobChooser.ui" line="17"/>
      <source>CAM Job Selection</source>
      <translation>Выбор задания ЧПУ</translation>
    </message>
    <message>
      <location filename="../panels/DlgTCChooser.ui" line="23"/>
      <source>Tool Controller Selection</source>
      <translation>Выбор контроллера инструмента</translation>
    </message>
    <message>
      <location filename="../panels/DlgTCChooser.ui" line="29"/>
      <source>Tool controller</source>
      <translation>Контроллер инструмента</translation>
    </message>
  </context>
  <context>
    <name>DlgProcessorChooser</name>
    <message>
      <location filename="../../DlgProcessorChooser.ui" line="14"/>
      <source>Processor Selection</source>
      <translation>Выбор обработчика</translation>
    </message>
    <message>
      <location filename="../../DlgProcessorChooser.ui" line="20"/>
      <source>Processor</source>
      <translation>Процессор</translation>
    </message>
    <message>
      <location filename="../../DlgProcessorChooser.ui" line="33"/>
      <source>Arguments</source>
      <translation>Аргументы</translation>
    </message>
  </context>
  <context>
    <name>Form</name>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="20"/>
      <source>Boundary Body</source>
      <translation>Габаритные размеры</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="38"/>
      <source>Select what type of shape to use to constrain the underlying Path.</source>
      <translation>Выберите, какой тип формы использовать для ограничения основного контура.</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="45"/>
      <source>Create box</source>
      <translation>Создать параллелепипед</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="50"/>
      <source>Create cylinder</source>
      <translation>Создать цилиндр</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="55"/>
      <source>Extend model&apos;s bounding box</source>
      <translation>Увеличить габаритный параллелепипед модели</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="60"/>
      <source>Use existing solid</source>
      <translation>Использовать существующее твердое тело</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="87"/>
      <source>Select the body to be used to constrain the underlying path</source>
      <translation>Выберите тело, ограничивающее исходную траекторию инструмента</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="100"/>
      <source>Ext. X</source>
      <translation>Припуск по X</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="107"/>
      <source>Extension of bounding box&apos;s MinX</source>
      <translation>Увеличение габаритного параллелепипеда со стороны MinX</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="120"/>
      <source>Extension of bounding box&apos;s MaxX</source>
      <translation>Увеличение габаритного параллелепипеда со стороны MaxX</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="127"/>
      <source>Ext. Y</source>
      <translation>Припуск по Y</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="134"/>
      <source>Extension of bounding box&apos;s MinY</source>
      <translation>Увеличение габаритного параллелепипеда со стороны MinY</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="141"/>
      <source>Extension of bounding box&apos;s MaxY</source>
      <translation>Увеличение габаритного параллелепипеда со стороны MaxY</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="148"/>
      <source>Ext. Z</source>
      <translation>Припуск по Z</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="155"/>
      <source>Extension of bounding box&apos;s MinZ</source>
      <translation>Увеличение габаритного параллелепипеда со стороны MinZ</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="162"/>
      <source>Extension of bounding box&apos;s MaxZ</source>
      <translation>Увеличение габаритного параллелепипеда со стороны MaxZ</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="260"/>
      <source>Constrained to inside</source>
      <translation>Ограничить внутренней областью</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="175"/>
      <source>Radius</source>
      <translation>Радиус</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="182"/>
      <source>Radius of the cylinder</source>
      <translation>Радиус цилиндра</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="189"/>
      <location filename="../panels/DressupPathBoundary.ui" line="237"/>
      <source>Height</source>
      <translation>Высота</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="196"/>
      <source>Height of the cylinder</source>
      <translation>Высота цилиндра</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="209"/>
      <source>Length</source>
      <translation>Длина</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="216"/>
      <source>Length of the box</source>
      <translation>Длина параллелепипеда</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="223"/>
      <source>Width</source>
      <translation>Ширина</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="230"/>
      <source>Width of the box</source>
      <translation>Ширина параллелепипеда</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="244"/>
      <source>Height of the box</source>
      <translation>Высота параллелепипеда</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="257"/>
      <source>If checked, the path is constrained by the solid. Otherwise the volume of the solid describes a &apos;keep out&apos; zone</source>
      <translation>Если флажок установлен, траектория ограничивается внутренней областью твёрдого тела. Иначе объём тела задаёт &apos;запретную зону&apos;.</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="43"/>
      <source>Import</source>
      <translation>Импорт</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="59"/>
      <source>Select one or more features in the 3D view and press &apos;Add&apos; to add them as the base items for this operation. Selected features can be deleted entirely.</source>
      <translation>Выберите один или несколько элементов в трёхмерном виде и нажмите &apos;Добавить&apos;, чтобы включить их в базовую геометрию операции. Выбранные элементы можно полностью удалить из списка.</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="69"/>
      <source>Add selected features to the list of base geometries for this operation</source>
      <translation>Добавить выбранные элементы в список базовых геометрий для этой операции</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="79"/>
      <source>Remove the selected list items from the list of base geometries. The operation will not be applied to them.</source>
      <translation>Удалить выбранные элементы списка из списка базовых геометрий. К ним операция применяться не будет.</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="89"/>
      <source>Clears list of base geometries</source>
      <translation>Очищает список базовых геометрий</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="99"/>
      <source>All objects will be processed using the same operation properties</source>
      <translation>Все объекты будут обработаны с использованием одинаковых свойств операции</translation>
    </message>
    <message>
      <location filename="../panels/PropertyBag.ui" line="62"/>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="72"/>
      <location filename="../panels/PageBaseLocationEdit.ui" line="43"/>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="157"/>
      <source>Add</source>
      <translation>Добавить</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="36"/>
      <source>List of operations with base geometry in the current job</source>
      <translation>Список операций с базовой геометрией в текущем задании</translation>
    </message>
    <message>
      <location filename="../panels/PropertyBag.ui" line="48"/>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="82"/>
      <location filename="../panels/PageBaseLocationEdit.ui" line="53"/>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="167"/>
      <source>Remove</source>
      <translation>Убрать</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="149"/>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="92"/>
      <source>Clear</source>
      <translation>Очистить</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="39"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="52"/>
      <source>Automatic</source>
      <translation>Автоматически</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="44"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="57"/>
      <source>Manual</source>
      <translation>Руководство</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="62"/>
      <source>Select All</source>
      <translation>Выделить всё</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="72"/>
      <source>Filter</source>
      <translation>Фильтр</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="84"/>
      <source>Table of hole features and the determined radius of the associated hole.

Add features for processing by selecting them and then pressing &apos;Add&apos;. If a feature is accidentally added to the list, it can be removed through &apos;Remove&apos; and will no longer be processed.

Reset deletes all current items from the list and fills the list with all circular holes eligible for the operation from the model. You can again refine the list afterwards by enabling/disabling, removing and adding features.</source>
      <translation>Таблица элементов отверстий и определённых для них радиусов.

Для добавления элементов к обработке выберите их и нажмите &apos;Добавить&apos;. Случайно добавленный элемент можно исключить из списка кнопкой &apos;Убрать&apos;, и он больше не будет обрабатываться.

Сброс удаляет все текущие элементы списка и заполняет его всеми круглыми отверстиями модели, подходящими для операции. Затем список можно уточнить, включая, отключая, удаляя и добавляя элементы.</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="119"/>
      <source>#</source>
      <translation>#</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="124"/>
      <source>Feature</source>
      <translation>Характеристика</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="129"/>
      <location filename="../panels/ToolEditor.ui" line="96"/>
      <source>Diameter</source>
      <translation>Диаметр</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="144"/>
      <source>Blind</source>
      <translation>Глухое</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="154"/>
      <source>Add selected items from 3D view to the list of base geometries</source>
      <translation>Добавить выбранные элементы из 3D-вида в список базовых геометрий</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="164"/>
      <source>Remove selected list items from the list of base geometries. The operation is no longer applied to them.</source>
      <translation>Удалить выбранные элементы списка из списка базовых геометрий. Операция с ними не будет выполнена.</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="178"/>
      <source>Remove all list items and auto-fill list with all eligible features from the job&apos;s base object.</source>
      <translation>Удаляет все элементы списка и автоматически заполняет его подходящими элементами базового объекта задания.</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="181"/>
      <source>Auto-select</source>
      <translation>Автовыбор</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="188"/>
      <source>Clear All</source>
      <translation>Очистить все</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="197"/>
      <source>All objects will be processed using the same operation properties.</source>
      <translation>Все объекты будут обработаны с использованием одинаковых свойств операции.</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="20"/>
      <source>List of locations to be processed</source>
      <translation>Список позиций обработки</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="24"/>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="134"/>
      <location filename="../panels/PageOpProbeEdit.ui" line="26"/>
      <source>X</source>
      <translation>X</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="29"/>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="139"/>
      <location filename="../panels/PageOpProbeEdit.ui" line="43"/>
      <source>Y</source>
      <translation>Y</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="40"/>
      <source>Opens a dialog to add arbitrary locations</source>
      <translation>Открыть диалог для добавления произвольного положения</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="60"/>
      <source>Edit selected location</source>
      <translation>Изменить выбранное положение</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="70"/>
      <source>All locations will be processed using the same operation properties</source>
      <translation>Все позиции обрабатываются с одинаковыми параметрами операции</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="50"/>
      <source>Remove selected location from the list. The operation is no longer applied to them.</source>
      <translation>Удалить выбранное местоположение из списка. Операция к ним больше не применяется.</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="63"/>
      <source>Edit</source>
      <translation>Редактировать</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="36"/>
      <location filename="../panels/PageDepthsEdit.ui" line="39"/>
      <source>Start depth</source>
      <translation>Начальная глубина</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="27"/>
      <location filename="../panels/PageDepthsEdit.ui" line="46"/>
      <source>Start depth of the operation. The highest point in Z-axis the operation needs to process.</source>
      <translation>Начальная глубина операции. Самая высокая точка по оси Z, которую необходимо обработать.</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="40"/>
      <location filename="../panels/PageDepthsEdit.ui" line="59"/>
      <source>Transfer the Z value of the selected feature as the start depth for the operation</source>
      <translation>Передайте значение Z выбранного объекта в качестве начальной глубины операции</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="52"/>
      <location filename="../panels/PageDepthsEdit.ui" line="85"/>
      <source>Final depth</source>
      <translation>Конечная глубина</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="61"/>
      <location filename="../panels/PageDepthsEdit.ui" line="92"/>
      <source>The depth of the operation which corresponds to the lowest value in Z-axis the operation needs to process.</source>
      <translation>Глубина операции, которая соответствует наименьшему значению по оси Z, которое необходимо обработать операции.</translation>
    </message>
    <message>
      <location filename="../panels/PageDepthsEdit.ui" line="105"/>
      <source>Transfer the Z value of the selected feature as the final depth for the operation</source>
      <translation>Передайте значение Z выбранного объекта в качестве конечной глубины операции</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="26"/>
      <source>Work plane</source>
      <translation>Рабочая плоскость</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="33"/>
      <source>The frame this operation works in. Heights and depths are measured in it, so changing it makes manually entered values stale.</source>
      <translation>Система координат, в которой выполняется эта операция. Высоты и глубины измеряются в ней, поэтому при её изменении введённые вручную значения становятся неактуальными.</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="144"/>
      <source>Start</source>
      <translation>Запустить</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="151"/>
      <source>Start height of the operation. The highest point in Z-axis the operation needs to process.</source>
      <translation>Начальная высота операции. Самая высокая точка по оси Z, которую необходимо обработать.</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="164"/>
      <source>Transfer the Z value of the selected feature as the start height for the operation</source>
      <translation>Использовать координату Z выбранного элемента как начальную высоту операции</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="190"/>
      <location filename="../panels/SetupGlobal.ui" line="68"/>
      <location filename="../panels/PageDepthsEdit.ui" line="131"/>
      <source>Step down</source>
      <translation>Шаг по глубине</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="197"/>
      <location filename="../panels/PageDepthsEdit.ui" line="138"/>
      <source>The depth in Z-axis the operation moves downwards between layers. This value depends on the tool being used, the material to be cut, available cooling and many other factors. Consult the tool manufacturers data sheets for the proper value.</source>
      <translation>Величина заглубления по оси Z между проходами на соседних уровнях. Зависит от инструмента, обрабатываемого материала, охлаждения и других факторов. Выбирайте значение по техническим данным производителя инструмента.</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="222"/>
      <location filename="../panels/PageDepthsEdit.ui" line="163"/>
      <source>Finish step down</source>
      <translation>Шаг чистового прохода по глубине</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="229"/>
      <source>Height of the final cut of the operation. Can be used to produce a cleaner finish.</source>
      <translation>Высота последнего прохода операции. Может использоваться для улучшения качества обработанной поверхности.</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="254"/>
      <source>Final</source>
      <translation>Конечная</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="261"/>
      <source>The height of the operation which corresponds to the lowest value in Z-axis the operation needs to process.</source>
      <translation>Высота операции, соответствующая самому низкому значению по оси Z, которое необходимо обработать.</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="274"/>
      <source>Transfer the Z value of the selected feature as the final height for the operation</source>
      <translation>Использовать координату Z выбранного элемента как конечную высоту операции</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="320"/>
      <source>Recompute all heights and depths from this operation&apos;s work plane, stock and model. Discards manual edits to these fields.</source>
      <translation>Пересчитывает все высоты и глубины по рабочей плоскости операции, заготовке и модели. Отменяет ручные изменения этих полей.</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="323"/>
      <source>Reset to defaults</source>
      <translation>Восстановить значения по умолчанию</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="332"/>
      <source>Linking</source>
      <translation>Связующие перемещения</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="338"/>
      <source>Collision Avoidance Strategy</source>
      <translation>Стратегия предотвращения столкновений</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="345"/>
      <source>How collision detection is performed when the tool moves between features.

Retract Height: No collision detection, uses retract height for rapid moves between areas
Clearance Height: No collision detection, uses clearance height for rapid moves between areas
Line of Sight: fastest - checks the path centerline.
Tool Diameter: balanced - checks clearance using the tool diameter.
Tool Shape: safest - checks clearance using the cross section of the tool shape
          </source>
      <translation>Способ обнаружения столкновений при перемещении инструмента между элементами.

Высота подъёма: проверка столкновений не выполняется; быстрые перемещения между областями выполняются на высоте подъёма.
Высота отвода: проверка столкновений не выполняется; быстрые перемещения между областями выполняются на высоте отвода.
Прямая видимость: самый быстрый способ — проверяется осевая линия траектории.
Диаметр инструмента: компромиссный способ — зазор проверяется с учётом диаметра инструмента.
Форма инструмента: наиболее безопасный способ — зазор проверяется с учётом поперечного сечения инструмента.
          </translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="359"/>
      <source>Collision Clearance</source>
      <translation>Минимальный зазор до препятствий</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="366"/>
      <source>Minimum clearance distance between the tool and any solid during linking moves. Applies to all linking modes.</source>
      <translation>Минимальное расстояние между инструментом и любым твёрдым телом при связующих перемещениях. Применяется во всех режимах связующих перемещений.</translation>
    </message>
    <message>
      <location filename="../panels/PageDepthsEdit.ui" line="170"/>
      <source>Depth of the final cut of the operation. Can be used to produce a cleaner finish.</source>
      <translation>Глубина резания на последнем проходе операции. Позволяет повысить качество обработанной поверхности.</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="20"/>
      <source>Min Diameter</source>
      <translation>Мин. диаметр</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="318"/>
      <location filename="../panels/PageDiametersEdit.ui" line="54"/>
      <source>Max diameter</source>
      <translation>Макс. диаметр</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="74"/>
      <source>Transfer the Z value of the selected feature as the final depth for the operation.</source>
      <translation>Передайте значение Z выбранного объекта в качестве конечной глубины операции.</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="119"/>
      <source>The height above which it is safe to move the tool bit with rapid movements. Below this height all lateral and downward movements are performed with feed rate speeds.</source>
      <translation>Высота, выше которой допускаются перемещения инструмента на быстром ходу. Ниже неё все горизонтальные перемещения и движения вниз выполняются с рабочей подачей.</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="87"/>
      <source>The height where lateral movement of the toolbit is not obstructed by any fixtures or the part / stock material itself.</source>
      <translation>Высота, на которой горизонтальному перемещению инструмента не препятствуют приспособления, деталь или заготовка.</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="255"/>
      <source>Coolant Mode</source>
      <translation>Режим охлаждения</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="180"/>
      <source>Tool Controller</source>
      <translation>Контроллер инструмента</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="249"/>
      <source>Coolant</source>
      <translation>Охлаждающая жидкость</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="96"/>
      <source>Type of adaptive operation</source>
      <translation>Тип адаптивной операции</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="45"/>
      <source>Influences calculation performance vs stability and accuracy.

Larger values (further to the right) will calculate faster; smaller values (further to the left) will result in more accurate toolpaths.</source>
      <translation>Определяет соотношение производительности вычислений, устойчивости и точности.

Большие значения (правее) ускоряют расчёт; меньшие значения (левее) повышают точность траекторий инструмента.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="82"/>
      <source>Cut inside or outside of the selected shapes</source>
      <translation>Вырезать внутри или снаружи выбранных фигур</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="159"/>
      <source>How much to lift the tool up during the rapid linking moves over cleared regions. If linking path is not clear tool is raised to clearance height.</source>
      <translation>Величина подъёма инструмента при быстрых связующих перемещениях над уже обработанными областями. Если связующая траектория не свободна, инструмент поднимается на высоту отвода.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="176"/>
      <source>Max length of keep-tool-down linking path compared to direct distance between points. If exceeded link will be done by raising the tool to clearance height.</source>
      <translation>Максимальное отношение длины связующей траектории без отвода инструмента к прямому расстоянию между точками. При превышении этого отношения переход выполняется с подъёмом инструмента на высоту отвода.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="308"/>
      <source>Angle of the helix entry cone</source>
      <translation>Угол входного конуса спирали</translation>
    </message>
    <message>
      <location filename="../panels/PageToolControllerEdit.ui" line="33"/>
      <source>Tool controller</source>
      <translation>Контроллер инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PageToolControllerEdit.ui" line="54"/>
      <source>The coolant mode to be used for this operation</source>
      <translation>Режим охлаждения, используемый для этой операции</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="38"/>
      <source>Accuracy vs performance</source>
      <translation>Точность или Производительность</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="103"/>
      <source>Step over (percent)</source>
      <translation>Поперечный шаг (процент)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="110"/>
      <source>The sideways distance the cutting tool moves between successive passes, as percentage of the tool&apos;s diameter.</source>
      <translation>Расстояние бокового смещения режущего инструмента между последовательными проходами, в процентах от диаметра инструмента.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="135"/>
      <source>Step over (distance)</source>
      <translation>Поперечный шаг (расстояние)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="142"/>
      <source>The sideways distance the cutting tool moves between successive passes.</source>
      <translation>Расстояние бокового смещения режущего инструмента между последовательными проходами.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="189"/>
      <source>Toggle keep tool down ratio between 0 and tool diameter</source>
      <translation>Переключить коэффициент перемещения без отвода между 0 и диаметром инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="204"/>
      <source>How much stock to leave on the walls for this operation</source>
      <translation>Сколько припуска оставить на стенках для этой операции</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="227"/>
      <source>Force clearing inside-out</source>
      <translation>Принудительная выборка материала изнутри наружу</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="260"/>
      <source>&lt;b&gt;Helix Parameters&lt;/b&gt;</source>
      <translation>&lt;b&gt;Параметры спирали&lt;/b&gt;</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="267"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="86"/>
      <source>Max pitch</source>
      <translation>Макс. шаг</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="274"/>
      <source>The maximum allowable descent in a single revolution of the helix. Set to zero to disable limitation by pitch.</source>
      <translation>Максимально допустимое заглубление за один оборот винтовой линии. Нулевое значение отключает ограничение по шагу.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="284"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="100"/>
      <source>Max ramp angle</source>
      <translation>Макс. угол наклона</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="291"/>
      <source>The maximum allowable angle of the helix ramp entry. Set to zero to disable limitation by ramp angle.</source>
      <translation>Максимально допустимый угол входа по спирали. Установите ноль, чтобы отключить ограничение по углу наклона.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="301"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="160"/>
      <source>Cone angle</source>
      <translation>Угол конусности</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="325"/>
      <source>Maximum (and nominal) helix entry diameter, as a percentage of the tool diameter.</source>
      <translation>Максимальный (и номинальный) диаметр входа по спирали, в процентах от диаметра инструмента.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="347"/>
      <source>Min diameter</source>
      <translation>Мин. диаметр</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="354"/>
      <source>Minimum acceptable entry diameter, as a percentage of the tool diameter.</source>
      <translation>Минимально допустимый диаметр входа, в процентах от диаметра инструмента.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="49"/>
      <source>Cut pattern Z-Level</source>
      <translation>Схема обработки по уровням Z</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="72"/>
      <source>Performance and Accuracy</source>
      <translation>Производительность и точность</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="84"/>
      <source>Controls the smoothness of the mesh generated from the solid model.
Does not affect the toolpath point spacing (Sample Interval).</source>
      <translation>Определяет гладкость полигональной сетки, построенной по твердотельной модели.
Не влияет на расстояние между точками траектории (Sample Interval).</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="109"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="476"/>
      <source>Accuracy</source>
      <translation>Точность</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="116"/>
      <source>Adjust mesh quality vs processing speed: 1=Fastest (coarse), 7=Ultra (fine)</source>
      <translation>Баланс качества сетки и скорости обработки: 1 — максимальная скорость (грубая сетка), 7 — максимальное качество (мелкая сетка)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="141"/>
      <source>Description of current mesh accuracy level</source>
      <translation>Описание текущего уровня точности сетки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="144"/>
      <source>Balanced - Good compromise with solid results</source>
      <translation>Сбалансированный — хороший компромисс с надёжным результатом</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="174"/>
      <source>Adaptive sampling</source>
      <translation>Адаптивная дискретизация</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="181"/>
      <source>Min sample interval</source>
      <translation>Минимальный шаг дискретизации</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="204"/>
      <source>Boundary Control</source>
      <translation>Управление границами</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="216"/>
      <source>Boundary box</source>
      <translation>Габаритный параллелепипед</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="246"/>
      <source>Stock to leave (XY)</source>
      <translation>Оставляемый припуск (XY)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="266"/>
      <source>Depth offset (Z)</source>
      <translation>Смещение по глубине (Z)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="296"/>
      <source>Avoid faces overlap</source>
      <translation>Перекрытие исключаемых граней</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="319"/>
      <source>Clearing Options</source>
      <translation>Параметры выборки материала</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="367"/>
      <source>Pattern angle</source>
      <translation>Угол схемы обработки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="387"/>
      <source>Reverse cut pattern</source>
      <translation>Обратить направление схемы резания</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="394"/>
      <source>Clear planar only</source>
      <translation>Обрабатывать только плоские участки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="401"/>
      <source>Ignore Outer</source>
      <translation>Игнорировать внешние контуры</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="408"/>
      <source>Fill selected holes</source>
      <translation>Заполнить выбранные отверстия</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="425"/>
      <source>Optimization</source>
      <translation>Оптимизация</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="470"/>
      <source>Adaptive Pattern Settings</source>
      <translation>Параметры адаптивной обработки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="506"/>
      <source>Keep tool down threshold</source>
      <translation>Порог перехода без подъёма инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="526"/>
      <source>Helix max ramp angle</source>
      <translation>Максимальный угол спирального врезания</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="572"/>
      <source>Force inside-out</source>
      <translation>Принудительно обрабатывать изнутри наружу</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="579"/>
      <source>Finishing profile</source>
      <translation>Чистовой контур</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="234"/>
      <source>Use outline</source>
      <translation>Использовать контур</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="89"/>
      <source>Operation type</source>
      <translation>Тип операции</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="152"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="486"/>
      <source>Lift distance</source>
      <translation>Расстояние подъема</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="75"/>
      <source>Cut region</source>
      <translation>Область обработки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="546"/>
      <source>Helix max diameter</source>
      <translation>Максимальный диаметр спирали</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="382"/>
      <source>Stop</source>
      <translation>Остановить</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="33"/>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="140"/>
      <location filename="../panels/PageOpDeburrEdit.ui" line="49"/>
      <source>Direction</source>
      <translation>Направление</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="59"/>
      <location filename="../panels/PageOpDeburrEdit.ui" line="66"/>
      <source>CW</source>
      <translation>ПЧ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="71"/>
      <source>CCW</source>
      <translation>ПРЧ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="200"/>
      <source>Join</source>
      <translation>Операции полых фигур</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="207"/>
      <source>Round joint</source>
      <translation>Скруглённое сопряжение</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="226"/>
      <source>Miter joint</source>
      <translation>Угловое соединение</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="37"/>
      <source>Reverse the cut direction (enters at the deep end)</source>
      <translation>Обратить направление резания (врезание с глубокого конца)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="40"/>
      <source>Reverse Direction</source>
      <translation>Изменить направление на обратное</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="48"/>
      <source>Pull the path end back by the tool radius when the flute terminates at depth (blind end). Has no effect when the path ramps back up to stock surface.</source>
      <translation>Смещает конец траектории назад на радиус инструмента, если канавка заканчивается на глубине (глухой конец). Не влияет на траекторию, выходящую по наклонному участку на поверхность заготовки.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="51"/>
      <source>Blind End Compensation</source>
      <translation>Компенсация глухого конца</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="59"/>
      <source>Merge connected edges that meet tangent-continuously (collinear lines or smoothly-joined curves) into a single flute path. Uncheck to keep every selected edge as its own independent flute path.</source>
      <translation>Объединяет соединённые рёбра с непрерывной касательной (коллинеарные отрезки или плавно сопряжённые кривые) в единую траекторию обработки канавки. Снимите флажок, чтобы каждое выбранное ребро имело независимую траекторию.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="62"/>
      <source>Combine Tangent Segments</source>
      <translation>Объединять касательные сегменты</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="70"/>
      <source>Axial Stock to Leave</source>
      <translation>Осевой припуск</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="77"/>
      <source>Stock to leave in the axial (depth) direction</source>
      <translation>Припуск в осевом направлении (по глубине)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="80"/>
      <location filename="../panels/PageOpFluteEdit.ui" line="173"/>
      <location filename="../panels/PageOpDeburrEdit.ui" line="116"/>
      <location filename="../panels/PageOpDeburrEdit.ui" line="143"/>
      <location filename="../panels/ToolEditor.ui" line="77"/>
      <location filename="../panels/ToolEditor.ui" line="134"/>
      <location filename="../panels/ToolEditor.ui" line="144"/>
      <location filename="../panels/ToolEditor.ui" line="154"/>
      <location filename="../panels/ToolEditor.ui" line="174"/>
      <location filename="../panels/ToolEditor.ui" line="206"/>
      <location filename="../panels/ToolEditor.ui" line="223"/>
      <location filename="../panels/ToolEditor.ui" line="240"/>
      <location filename="../panels/ToolEditor.ui" line="280"/>
      <source>mm</source>
      <translation>мм</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="107"/>
      <source>2D Fluting (flat wire selected)</source>
      <translation>Обработка 2D-канавки (выбран плоский контур)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="110"/>
      <source>font-weight: bold;</source>
      <translation>font-weight: bold;</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="118"/>
      <source>Fluting Type</source>
      <translation>Тип канавки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="125"/>
      <source>Z profile for a flat (2D) wire: RampFull ramps the full length; RampStart ramps only the entry; RampStartEnd ramps entry and exit.</source>
      <translation>Профиль по Z для плоского (2D) контура: RampFull — наклонное врезание по всей длине; RampStart — только на входе; RampStartEnd — на входе и выходе.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="133"/>
      <source>Ramp Type</source>
      <translation>Тип наклонного участка</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="140"/>
      <source>Shape of the Z ramp: Linear is a constant-rate plunge; S-Curve eases at both ends (smoothstep); Smooth is tangent to the floor with an angled entry; Fillet rolls tangentially into the floor for a rounded bottom.</source>
      <translation>Форма наклонного участка по Z: Linear — врезание с постоянной скоростью по Z; S-Curve — плавный переход с обоих концов (smoothstep); Smooth — касательное сопряжение с дном при входе под углом; Fillet — касательное скругление перехода к дну.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="148"/>
      <source>Ramp Length Type</source>
      <translation>Способ задания длины наклонного участка</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="155"/>
      <source>Whether Ramp Length or Ramp % defines the ramp size. They are independent — only the selected one is used, and it applies to every selected wire.</source>
      <translation>Определяет размер наклонного участка по длине или в процентах. Значения независимы — используется только выбранное, применяемое ко всем выбранным контурам.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="163"/>
      <source>Ramp Length</source>
      <translation>Длина наклонного участка</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="170"/>
      <source>Length of each ramp segment in mm. Used when Ramp Length Type is set to Length.</source>
      <translation>Длина каждого наклонного участка в мм. Используется, если способ задания длины — Length.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="181"/>
      <source>Ramp %</source>
      <translation>Длина наклонного участка, %</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="188"/>
      <source>Ramp size as a percentage of each wire&apos;s own length. Used when Ramp Length Type is set to Percent; applied independently to every selected wire.</source>
      <translation>Размер наклонного участка в процентах от длины соответствующего контура. Используется, если способ задания длины — Percent; применяется независимо к каждому выбранному контуру.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="197"/>
      <source> %</source>
      <translation> %</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="205"/>
      <source>Reverse which end of the flat wire is the ramp entry point.</source>
      <translation>Меняет конец плоского контура, с которого начинается наклонное врезание.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="208"/>
      <source>Flip Start</source>
      <translation>Обратить начало</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="113"/>
      <source>Width of chamfer cut</source>
      <translation>Ширина фаски</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="140"/>
      <source>Extra depth of tool immersion</source>
      <translation>Дополнительная глубина погружения инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="299"/>
      <source>TextLabel</source>
      <translation>Текстовая надпись</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="35"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="20"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="29"/>
      <source>Strategy</source>
      <translation>Стратегия</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="43"/>
      <source>Drilling</source>
      <translation>Сверление</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="48"/>
      <source>Tapping</source>
      <translation>Нажатие Сверления</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="56"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="440"/>
      <source>Keep tool down</source>
      <translation>Не отводить инструмент</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="68"/>
      <source>Peck</source>
      <translation>Долбить[Клевать]</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="85"/>
      <location filename="../panels/PageOpTappingEdit.ui" line="65"/>
      <source>Extend depth</source>
      <translation>Увеличить глубину</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="112"/>
      <source>Retract</source>
      <translation>Отвод</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="159"/>
      <source>Chip break</source>
      <translation>Дробление стружки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="125"/>
      <location filename="../panels/PageOpTappingEdit.ui" line="32"/>
      <source>Dwell</source>
      <translation>Задержка(Остановка)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpTappingEdit.ui" line="14"/>
      <source>Form</source>
      <translation>Форма</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="78"/>
      <location filename="../panels/PageOpTappingEdit.ui" line="25"/>
      <source>Time</source>
      <translation>Время</translation>
    </message>
    <message>
      <location filename="../panels/PageOpTappingEdit.ui" line="45"/>
      <source>Tap tip</source>
      <translation>Заходная часть метчика</translation>
    </message>
    <message>
      <location filename="../panels/PageOpTappingEdit.ui" line="50"/>
      <source>2x tap tip</source>
      <translation>Две длины заходной части метчика</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="100"/>
      <location filename="../panels/PageOpTappingEdit.ui" line="40"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="105"/>
      <source>Tool tip</source>
      <translation>Вершина инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="110"/>
      <source>2x tool tip</source>
      <translation>2× вершина инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="135"/>
      <source>Peck depth</source>
      <translation>Глубина шага сверления</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="145"/>
      <source>Peck retract</source>
      <translation>Отвод при прерывистом сверлении</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="166"/>
      <source>Feed retract</source>
      <translation>Отвод с рабочей подачей</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="44"/>
      <source>Start from</source>
      <translation>От</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="23"/>
      <source>Side</source>
      <translation>Сбоку</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="31"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="52"/>
      <source>Inside</source>
      <translation>Внутри</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="36"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="57"/>
      <source>Outside</source>
      <translation>Снаружи</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="65"/>
      <source>Cut mode</source>
      <translation>Режим резания</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="140"/>
      <source>Radial stock to leave (outer)</source>
      <translation>Радиальный припуск (наружный)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="150"/>
      <source>Radial stock to leave (inner)</source>
      <translation>Радиальный припуск (внутренний)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="173"/>
      <source>Define cone angle if all base geometry is Part.Cone and all surfaces has identical angle</source>
      <translation>Задать угол конуса, если вся базовая геометрия представляет собой Part.Cone и все поверхности имеют одинаковый угол</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="185"/>
      <source>Starting angle</source>
      <translation>Начальный угол</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="195"/>
      <source>Spiral mill</source>
      <translation>Фрезерование по спирали</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="202"/>
      <source>Single helix</source>
      <translation>Одиночная винтовая линия</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="209"/>
      <source>Override arc feed rate</source>
      <translation>Переопределить подачу на дугах</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="216"/>
      <source>Start from bottom</source>
      <translation>Начинать снизу</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="223"/>
      <source>Retract from wall</source>
      <translation>Отвод от стенки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="58"/>
      <source>Show All</source>
      <translation>Показать Все</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="55"/>
      <source>If selected all potential extensions are visualised. Enabled extensions in purple and not enabled extensions in yellow</source>
      <translation>Если выбрано, отображаются все возможные расширения. Включенные расширения выделены фиолетовым, а неактивные — желтым</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="101"/>
      <source>Tree of existing edges and their potential extensions</source>
      <translation>Дерево существующих ребер и их потенциальных расширений</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="126"/>
      <source>Enable the currently selected pocket extension</source>
      <translation>Включить выбранное расширение кармана</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="136"/>
      <source>Disable the currently selected pocket extension</source>
      <translation>Отключить выбранное в данный момент расширение кармана</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="146"/>
      <source>Remove all currently enabled extensions - leaving the plain pocket operation</source>
      <translation>Удаляет все включённые расширения, оставляя обычную операцию обработки кармана</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="129"/>
      <source>Enable</source>
      <translation>Включить</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="22"/>
      <source>Enable extensions</source>
      <translation>Включить расширения</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="65"/>
      <source>Extend the corner between two edges of a pocket. Selected adjacent edges are combined.</source>
      <translation>Расширяет угол между двумя рёбрами кармана. Выбранные соседние рёбра объединяются.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="68"/>
      <source>Extend corners</source>
      <translation>Расширить углы</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="78"/>
      <source>Default length</source>
      <translation>Длина по умолчанию</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="85"/>
      <source>Set the extent of the dimension. The default value is half the tool diameter.</source>
      <translation>Задаёт величину расширения. По умолчанию — половина диаметра инструмента.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="139"/>
      <source>Disable</source>
      <translation>Отключить</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="23"/>
      <source>Boundary Shape</source>
      <translation>Граница формы</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="86"/>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="62"/>
      <source>°</source>
      <translation>°</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="207"/>
      <source>Ignore holes</source>
      <translation>Игнорировать отверстия</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="29"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="39"/>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="45"/>
      <source>Cut Mode</source>
      <translation>Режим резки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="36"/>
      <source>Climb: rotary advances in the positive direction. Conventional: rotary advances in the negative direction. Affects the sign of A in cutting moves; pick to match how the cutter engages the material on your machine.</source>
      <translation>Попутное фрезерование: вращение в положительном направлении. Встречное фрезерование: вращение в отрицательном направлении. Влияет на знак A в режущих перемещениях; выберите в соответствии с тем, как фреза входит в материал на вашем станке.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="43"/>
      <source>Cut Pattern</source>
      <translation>Схема резания</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="50"/>
      <source>Spiral: continuous helical sweep — fastest, best surface continuity. Parallel: axial zig-zag passes stepped over angularly. Rings: full-revolution rings stepped axially. All three produce continuous 4-axis XYZA motion.</source>
      <translation>Спираль: непрерывный винтовой проход — самый быстрый вариант с наилучшей непрерывностью обработанной поверхности. Параллельная: осевые зигзагообразные проходы с угловым шагом. Кольца: проходы на полный оборот с осевым шагом. Все три схемы формируют непрерывное четырёхосевое движение XYZA.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="57"/>
      <source>Feed Mode</source>
      <translation>Режим подачи</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="64"/>
      <source>How the tool controller&apos;s HorizFeed is interpreted. Axial Only: emit F=HorizFeed on every cut move; the controller&apos;s own feed math determines how the rotary keeps up — F values in the G-code are constant. Surface Speed: scale F per move so the cutter contact point holds HorizFeed (mm/min) along the surface — F = HorizFeed × 360 / (2π·r). F varies with radius and is capped by Max Feed.</source>
      <translation>Как интерпретируется HorizFeed контроллера инструмента. Только осевая: вывод F=HorizFeed на каждом режущем перемещении; собственная математика подачи контроллера определяет, как вращается ось — значения F в G-коде постоянны. Скорость поверхности: масштабирование F на перемещение, чтобы точка контакта фрезы сохраняла HorizFeed (мм/мин) вдоль поверхности — F = HorizFeed × 360 / (2π·r). F изменяется в зависимости от радиуса и ограничивается Max Feed.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="71"/>
      <source>Start X</source>
      <translation>Начало X</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="78"/>
      <source>Axial start position along the rotary axis (mm). Defines the lower end of the surfaced region.</source>
      <translation>Осевая начальная позиция вдоль оси вращения (мм). Определяет нижнюю границу обрабатываемой области.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="85"/>
      <source>Stop X</source>
      <translation>Конец X</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="92"/>
      <source>Axial stop position along the rotary axis (mm). Must be greater than Start X.</source>
      <translation>Осевая конечная позиция вдоль оси вращения (мм). Должна быть больше, чем Start X.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="99"/>
      <source>Start Angle</source>
      <translation>Начальный угол</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="106"/>
      <source>Angular start position (degrees, unwound). Where the rotary begins; allows partial-revolution surfacing.</source>
      <translation>Угловая начальная позиция (градусы, развернутая). Откуда начинается вращение; позволяет обрабатывать неполный оборот.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="113"/>
      <source>Stop Angle</source>
      <translation>Конечный угол</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="120"/>
      <source>Angular stop position (degrees, unwound). 360 covers a full revolution; warns at execute if it exceeds the machine&apos;s rotary axis limits.</source>
      <translation>Угловая конечная позиция (градусы, развернутая). 360 охватывает полный оборот; предупреждает при выполнении, если превышает пределы оси вращения станка.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="127"/>
      <source>Step Over</source>
      <translation>Поперечный шаг</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="134"/>
      <source>Axial advance per full revolution (mm). Spiral: pitch. Rings: distance between rings. Parallel: also drives the angular stepover, derived as StepOver / max_radius.</source>
      <translation>Осевое продвижение за полный оборот (мм). Спираль: шаг. Кольца: расстояние между кольцами. Параллельная: также управляет угловым шагом, производным как StepOver / max_radius.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="141"/>
      <source>Angular Resolution</source>
      <translation>Угловой шаг дискретизации</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="148"/>
      <source>Angular sample density along the cutting direction (degrees). Smaller = smoother surface but more G-code; 5–15° is typical.</source>
      <translation>Угловой шаг дискретизации вдоль направления резания (градусы). Меньший шаг даёт более гладкую поверхность, но увеличивает объём G-кода; типичное значение 5–15°.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="162"/>
      <source>How much stock to leave on the walls for this operation. Use a small positive value for a finish allowance; 0 cuts directly to the surface.</source>
      <translation>Припуск, оставляемый на стенках при этой операции. Небольшое положительное значение задаёт припуск на чистовую обработку; при 0 обработка ведётся непосредственно до поверхности.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="169"/>
      <source>Max Feed</source>
      <translation>Макс. подача</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="176"/>
      <source>Upper cap on the effective rotary feed rate emitted in cutting moves (mm/min). Prevents the rotary from being asked to spin arbitrarily fast as the cut approaches the centerline. 0 = unset; falls back to max(HorizRapid, VertRapid, 1000). When Feed Mode = Surface Speed, the surface feed is scaled down so the rotary stays at this cap; clamp events are summarized in the log at end of path.</source>
      <translation>Верхний предел эффективной скорости вращения, выдаваемой в режущих перемещениях (мм/мин). Предотвращает требование вращаться сколь угодно быстро по мере приближения реза к центральной линии. 0 = не установлено; возвращается к max(HorizRapid, VertRapid, 1000). Когда Feed Mode = Surface Speed, подача поверхности масштабируется вниз, чтобы вращение оставалось в пределах этого предела; события ограничения суммируются в журнале в конце пути.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="183"/>
      <source>Restrict to Selected Faces</source>
      <translation>Ограничить выбранными гранями</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="186"/>
      <source>When checked, restricts the toolpath to the projected (axial, angular) region of the faces selected on the part. When unchecked, the toolpath covers the full Start X…Stop X / Start Angle…Stop Angle window.</source>
      <translation>Если установлено, ограничивает траекторию инструмента спроецированной (осевой, угловой) областью граней, выбранных на детали. Если снято, траектория инструмента покрывает полное окно Start X…Stop X / Start Angle…Stop Angle.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="73"/>
      <source>Climb</source>
      <translation>Подъём</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="78"/>
      <source>Conventional</source>
      <translation>Общепринятый</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="49"/>
      <source>Pattern</source>
      <translation>Шаблон</translation>
    </message>
    <message>
      <location filename="../panels/PageToolControllerEdit.ui" line="40"/>
      <source>The tool and its settings to be used for this operation</source>
      <translation>Инструмент и его настройки, которые будут использоваться для этой операции</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="261"/>
      <location filename="../panels/PageToolControllerEdit.ui" line="47"/>
      <source>Coolant mode</source>
      <translation>Режим охлаждения</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="79"/>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="55"/>
      <source>Angle</source>
      <translation>Угол</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="228"/>
      <source>Specify if this operation uses a starting point</source>
      <translation>Укажите, использует ли эта операция начальную точку</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="204"/>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="224"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="231"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="415"/>
      <source>Use start point</source>
      <translation>Использовать начальную точку</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="214"/>
      <source>Clear edges</source>
      <translation>Обработка кромок</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="241"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="221"/>
      <source>Use rest machining</source>
      <translation>Использовать обработку остаточного материала</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="20"/>
      <source>Probe grid points</source>
      <translation>Измерение точек сетки щупом</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="63"/>
      <source>Probe</source>
      <translation>Измерительный щуп</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="69"/>
      <source>X offset</source>
      <translation>Смещение X</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="83"/>
      <source>Y offset</source>
      <translation>Смещение Y</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="106"/>
      <source>File name</source>
      <translation>Имя файла</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="100"/>
      <source>Output</source>
      <translation>Вывод</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="113"/>
      <source>Enter the filename where the probe points should be written</source>
      <translation>Введите имя файла для записи измеренных точек</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="116"/>
      <source>ProbePoints.txt</source>
      <translation>ProbePoints.txt</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="56"/>
      <source>The direction in which the profile is performed, clockwise or counterclockwise</source>
      <translation>Направление, в котором выполняется профиль, по часовой стрелке или против часовой стрелки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="23"/>
      <source>Cut side</source>
      <translation>Сторона обработки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="102"/>
      <source>Number of passes</source>
      <translation>Количество проходов</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="119"/>
      <source>Pass stepover</source>
      <translation>Поперечный шаг проходов</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="169"/>
      <source>Process holes</source>
      <translation>Обрабатывать отверстия</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="183"/>
      <source>Process circles</source>
      <translation>Обрабатывать окружности</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="43"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="59"/>
      <source>Start at</source>
      <translation>Начать с</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="53"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="69"/>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="31"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="44"/>
      <source>Sorting</source>
      <translation>Сортировка</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="63"/>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="155"/>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="214"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="158"/>
      <source>Radial stock to leave</source>
      <translation>Радиальный припуск</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="73"/>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="169"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="168"/>
      <source>Retract threshold</source>
      <translation>Порог подъема</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="87"/>
      <source>Toggle retract threshold between 0 and tool diameter</source>
      <translation>Переключить порог подъема между 0 и диаметром инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="129"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="131"/>
      <source>Finishing passes</source>
      <translation>Чистовые проходы</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="146"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="148"/>
      <source>Finishing offset</source>
      <translation>Чистовое смещение</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="162"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="200"/>
      <source>Finishing one step down</source>
      <translation>Чистовой проход на полную глубину за один шаг</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="176"/>
      <source>Use Compensation</source>
      <translation>Использовать Компенсацию</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="190"/>
      <source>Process Perimeter</source>
      <translation>Делать периметр</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="197"/>
      <source>Use longest edge</source>
      <translation>Использовать самое длинное ребро</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="211"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="238"/>
      <source>Set picked point as start point</source>
      <translation>Установить выбранную точку как начальную</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="88"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="150"/>
      <source>Vertex</source>
      <translation>Вершина</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="102"/>
      <source>End Feature Reference</source>
      <translation>Закрыть справочник параметров</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="51"/>
      <source>Choose what point to use on the first selected feature</source>
      <translation>Выберите, какую точку использовать на первом выбранном объекте</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="32"/>
      <source>Start feature reference</source>
      <translation>Опорная точка начального элемента</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="58"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="130"/>
      <source>Center of mass</source>
      <translation>Центр масс</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="63"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="135"/>
      <source>Center of bounding box</source>
      <translation>Центр габаритного параллелепипеда</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="68"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="140"/>
      <source>Lowest point</source>
      <translation>Нижняя точка</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="73"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="145"/>
      <source>Highest point</source>
      <translation>Верхняя точка</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="78"/>
      <source>Long edge</source>
      <translation>Длинное ребро</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="83"/>
      <source>Short edge</source>
      <translation>Короткое ребро</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="123"/>
      <source>Choose what point to use on the second selected feature</source>
      <translation>Выберите, какую точку использовать на втором выбранном объекте</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="183"/>
      <source>No base geometry Selected</source>
      <translation>Базовая геометрия не выбрана</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="189"/>
      <source>No base geometry selected</source>
      <translation>Базовая геометрия не выбрана</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="202"/>
      <source>Currently using custom point inputs in the property view of the data tab</source>
      <translation>Используются точки, заданные вручную в редакторе свойств на вкладке данных</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="205"/>
      <source>Currently using custom point inputs available in the property view of the data tab</source>
      <translation>Используются точки, заданные вручную в редакторе свойств на вкладке данных</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="236"/>
      <source>Extend path start</source>
      <translation>Удлинение начала траектории</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="313"/>
      <source>Set the cut pattern for the operation</source>
      <translation>Установить схему резания для операции</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="51"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="59"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="62"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="306"/>
      <source>Layer mode</source>
      <translation>Режим слоя</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="330"/>
      <source>Path orientation</source>
      <translation>Ориентация траектории</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="337"/>
      <source>Choose the path orientation with regard to the features selected</source>
      <translation>Выберите ориентацию траектории обработки относительно выбранных элементов</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="341"/>
      <source>Start to end</source>
      <translation>От начала до конца</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="252"/>
      <source>Positive extends the beginning of the path, negative shortens</source>
      <translation>Положительное значение удлиняет траекторию в начале, отрицательное — укорачивает</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="262"/>
      <source>Extend Path End</source>
      <translation>Удлинение конца траектории</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="278"/>
      <source>Positive extends the end of the path, negative shortens</source>
      <translation>Положительное значение удлиняет траекторию в конце, отрицательное — укорачивает</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="58"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="74"/>
      <source>Complete the operation in a single pass at depth, or multiple passes to final depth</source>
      <translation>Выполнить операцию за один проход на заданную глубину или за несколько проходов до конечной глубины</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="346"/>
      <source>Perpendicular</source>
      <translation>Перпендикулярно</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="354"/>
      <source>Enable to reverse the cut direction of the slot path</source>
      <translation>Меняет направление обработки паза на обратное</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="357"/>
      <source>Reverse cut direction</source>
      <translation>Поменять направление обработки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="23"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="43"/>
      <source>Bounding box</source>
      <translation>Габаритная рамка</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="30"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="55"/>
      <source>Select the overall boundary for the operation</source>
      <translation>Выберите общую границу операции</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="37"/>
      <source>Scan type</source>
      <translation>Тип сканирования</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="44"/>
      <source>Planar: flat, 3D surface scan. Rotational: 4th-axis rotational scan.</source>
      <translation>Плоское: трёхмерное сканирование поверхности в плоском режиме. Вращательное: сканирование с вращением вокруг четвёртой оси.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="65"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="39"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="81"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="23"/>
      <source>Cut pattern</source>
      <translation>Схема обработки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="72"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="93"/>
      <source>Set the geometric clearing pattern to use for the operation</source>
      <translation>Задаёт геометрическую схему выборки материала для операции</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="79"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="357"/>
      <source>Profile edges</source>
      <translation>Обрабатывать контур по рёбрам</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="86"/>
      <source>Profile the edges of the selection</source>
      <translation>Обработать контур по выбранным рёбрам</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="93"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="286"/>
      <source>Avoid last X faces</source>
      <translation>Исключить последние X граней</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="100"/>
      <source>Avoid cutting the last &apos;n&apos; faces in the base geometry list of selected faces</source>
      <translation>Исключить из обработки последние &apos;n&apos; граней списка выбранной базовой геометрии</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="107"/>
      <source>Bounding box extra offset X, Y</source>
      <translation>Дополнительное смещение габаритов детали X, Y</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="122"/>
      <source>Additional offset to the selected bounding box along the X axis</source>
      <translation>Дополнительное смещение выбранного габаритного параллелепипеда по оси X</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="132"/>
      <source>Additional offset to the selected bounding box along the Y axis</source>
      <translation>Дополнительное смещение выбранного габаритного параллелепипеда по оси Y</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="144"/>
      <source>Drop cutter direction</source>
      <translation>Направление обработки методом Dropcutter</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="151"/>
      <source>Dropcutter lines are created parallel to this axis.</source>
      <translation>Линии обработки методом Dropcutter строятся параллельно этой оси.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="165"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="113"/>
      <source>Set the Z-axis depth offset from the target surface</source>
      <translation>Установите смещение глубины по оси Z от целевой поверхности</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="221"/>
      <source>Set to true if specifying a start point</source>
      <translation>Установите true, если задана начальная точка</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="234"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="447"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="188"/>
      <source>Optimize linear paths</source>
      <translation>Оптимизировать линейные траектории</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="241"/>
      <source>If true, the cutter will remain inside the boundaries of the model or selected faces</source>
      <translation>При значении true фреза остаётся внутри границ модели или выбранных граней</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="244"/>
      <source>Boundary enforcement</source>
      <translation>Ограничение траектории границей</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="257"/>
      <source>Optimize stepover transitions</source>
      <translation>Оптимизировать переходы между проходами</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="211"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="158"/>
      <source>Set the sampling resolution. Smaller values quickly increase processing time.</source>
      <translation>Задаёт шаг дискретизации. Его уменьшение быстро увеличивает время расчёта.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="182"/>
      <source>The sideways distance* the cutting tool moves between successive passes (*percentage of the tool&apos;s diameter).</source>
      <translation>Расстояние бокового смещения* режущего инструмента между последовательными проходами (*процент от диаметра инструмента).</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="185"/>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="113"/>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="337"/>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="366"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="112"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="338"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="553"/>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="95"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="121"/>
      <source>%</source>
      <translation>%</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="231"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="185"/>
      <source>Enable optimization of linear paths (co-linear points). Removes unnecessary co-linear points from G-code output.</source>
      <translation>Включает оптимизацию линейных траекторий. Удаляет лишние коллинеарные точки из выходного G-кода.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="254"/>
      <source>Enable separate optimization of transitions between, and breaks within, each step over path.</source>
      <translation>Включает отдельную оптимизацию переходов между проходами и разрывов внутри каждого прохода.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="158"/>
      <source>Depth offset</source>
      <translation>Смещение Глубины</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="226"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="106"/>
      <source>Boundary adjustment</source>
      <translation>Настройка границ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="175"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="105"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="331"/>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="88"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="123"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="114"/>
      <source>Step over</source>
      <translation>Шаг с обходом</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="30"/>
      <source>Select the algorithm to use: &apos;OCL Dropcutter*&apos;, &apos;OCL Adaptive*&apos; or &apos;Experimental&apos; (not OCL based).</source>
      <translation>Выберите алгоритм для использования: &apos;OCL Dropcutter*&apos;, &apos;OCL Adaptive*&apos; или &apos;Экспериментальный&apos; (не на основе OCL).</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="136"/>
      <source>The amount by which the tool is laterally displaced on each cycle of the pattern, specified in percent of the tool diameter.

A step over of 100% results in no overlap between two different cycles.</source>
      <translation>Величина поперечного смещения инструмента между проходами, выраженная в процентах от диаметра инструмента.

При шаге 100% соседние проходы не перекрываются.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="168"/>
      <source>Min Sample interval</source>
      <translation>Мин. шаг дискретизации</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="175"/>
      <source>Set the minimum sampling resolution. Smaller values quickly increase processing time.</source>
      <translation>Задаёт минимальный шаг дискретизации. Его уменьшение быстро увеличивает время расчёта.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="204"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="154"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="151"/>
      <source>Sample interval</source>
      <translation>Пример интервала</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="14"/>
      <source>Setup Global</source>
      <translation>Общие настройки наладки</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="30"/>
      <source>Depths</source>
      <translation>Глубины</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="43"/>
      <source>Expression set as the StartDepth of a newly created operation.

Default: OpStartDepth</source>
      <translation>Выражение, задающее StartDepth (начальную глубину) новой операции.

По умолчанию: OpStartDepth</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="59"/>
      <source>Expression set as the FinalDepth for a newly created operation.

Default: OpFinalDepth</source>
      <translation>Выражение, задающее FinalDepth (конечную глубину) новой операции.

По умолчанию: OpFinalDepth</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="75"/>
      <source>Expression set as the StepDown of a newly created operation.

Default: OpToolDiameter</source>
      <translation>Выражение, задающее StepDown (шаг по глубине) новой операции.

По умолчанию: OpToolDiameter</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="87"/>
      <source>Heights</source>
      <translation>Высоты</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="93"/>
      <source>Expression</source>
      <translation>Выражение</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="103"/>
      <source>Offset</source>
      <translation>Смещение</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="80"/>
      <location filename="../panels/SetupGlobal.ui" line="113"/>
      <source>Clearance</source>
      <translation>Отклонение</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="120"/>
      <source>Expression set as ClearanceHeight for new operations.

Default: &quot;OpStockZMax+SetupSheet.ClearanceHeightOffset&quot;</source>
      <translation>Выражение установлено как ClearanceHeight для новых операций.

По умолчанию: &quot;OpStockZMax+SetupSheet.ClearanceHeightOffset&quot;</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="145"/>
      <source>Expression set as SafeHeight for new operations.

Default: &quot;OpStockZMax+SetupSheet.SafeHeightOffset&quot;</source>
      <translation>Выражение установлено как SafeHeight для новых операций.

По умолчанию: &quot;OpStockZMax+SetupSheet.SafeHeightOffset&quot;</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="154"/>
      <source>SafeHeightOffset can be for expressions to set the SafeHeight for new operations.

Default: &quot;5mm&quot;</source>
      <translation>SafeHeightOffset можно использовать в выражениях для задания SafeHeight новых операций.

По умолчанию: &quot;5mm&quot;</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="225"/>
      <source>Rapid vertical speed assigned to VertRapid of new ToolController.</source>
      <translation>Скорость вертикального быстрого хода, назначаемая свойству VertRapid нового ToolController.</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="138"/>
      <source>Safe</source>
      <translation>Безопасно</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="129"/>
      <source>ClearanceHeightOffset - can be used by expressions to set the default ClearanceHeight for new operations.

Default: 3 mm</source>
      <translation>Смещение высоты зазора — может быть использовано как выражение для установки значения по умолчанию высоты зазора в новых операциях

По умолчанию: 3 мм</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="186"/>
      <source>Rapid Speeds</source>
      <translation>Большая скорость</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="192"/>
      <source>Horizontal</source>
      <translation>Горизонтальная</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="205"/>
      <source>Rapid horizontal speed assigned as HorizRapid to new ToolController</source>
      <translation>Скорость горизонтального быстрого хода, назначаемая свойству HorizRapid нового ToolController</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="212"/>
      <source>Vertical</source>
      <translation>Вертикальный</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="20"/>
      <source>Thread</source>
      <translation>Резьба</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="26"/>
      <source>Orientation</source>
      <translation>Ориентация</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="40"/>
      <location filename="../panels/ToolEditor.ui" line="43"/>
      <source>Type</source>
      <translation>Тип</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="53"/>
      <source>Fit</source>
      <translation>Посадка</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="73"/>
      <source>Major diameter</source>
      <translation>Основной диаметр</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="84"/>
      <source>Minor diameter</source>
      <translation>Малый диаметр</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="150"/>
      <source>Lead in/out</source>
      <translation>Подвод/отвод инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="95"/>
      <source>Pitch</source>
      <translation>Шаг подачи</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="110"/>
      <source>TPI</source>
      <translation>Шаг на дюйм</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="24"/>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="120"/>
      <source>Operation</source>
      <translation>Операция</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="126"/>
      <source>Passes</source>
      <translation>Проходы</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="25"/>
      <source>Discretization Deflection</source>
      <translation>Отклонение дискретизации</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="32"/>
      <source>This value is used in discretizing arcs into segments. Smaller values will result in larger G-code. Larger values may cause unwanted segments in the medial line path.</source>
      <translation>Значение используется для разбиения дуг на отрезки. Меньшие значения увеличивают объём G-кода. Большие значения могут приводить к нежелательным отрезкам на траектории по срединной линии.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="57"/>
      <source>Filter colinear lines</source>
      <translation>Фильтровать коллинеарные отрезки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="64"/>
      <source>Sets how aggressively colinear segments are filtered from the voronoi diagram. Valid values are 0 - 90 degrees (larger numbers filter more). Default = 10</source>
      <translation>Задаёт интенсивность фильтрации коллинеарных отрезков диаграммы Вороного. Допустимые значения: 0–90 градусов (большие значения усиливают фильтрацию). По умолчанию = 10</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="77"/>
      <source>Finishing pass Z offset</source>
      <translation>Смещение Z при чистовом проходе</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="84"/>
      <source>Endmill offset for the finishing pass run. Use small value like -0.2 mm to help clean &quot;fuzzy skin&quot; or other artefacts.</source>
      <translation>Смещение концевой фрезы при чистовом проходе. Небольшое значение, например -0,2 мм, помогает удалить &quot;ворсистость поверхности&quot; и другие дефекты.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="100"/>
      <source>After carving, travel again the path to remove artifacts and imperfections</source>
      <translation>После гравирования повторно проходит по траектории для устранения дефектов и неровностей</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="106"/>
      <source>Finishing pass</source>
      <translation>Чистовой проход</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="113"/>
      <source>Optimize path to avoid raising endmill when moving to adjacent edges. May result in sub-millimeter inaccuracies.</source>
      <translation>Оптимизируйте траекторию, чтобы избежать подъёма фрезы при перемещении к соседним кромкам. Это может привести к субмиллиметровым погрешностям.</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="116"/>
      <source>Optimize movements</source>
      <translation>Оптимизировать движения</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="23"/>
      <source>Algorithm</source>
      <translation>Алгоритм</translation>
    </message>
    <message>
      <location filename="../panels/PointEdit.ui" line="14"/>
      <source>Point Edit</source>
      <translation>Изменить точку</translation>
    </message>
    <message>
      <location filename="../panels/PointEdit.ui" line="22"/>
      <source>Global X</source>
      <translation>Глобальный X</translation>
    </message>
    <message>
      <location filename="../panels/PointEdit.ui" line="29"/>
      <source>Global Y</source>
      <translation>Глобальный Y</translation>
    </message>
    <message>
      <location filename="../panels/PointEdit.ui" line="39"/>
      <source>Global Z</source>
      <translation>Глобальный Z</translation>
    </message>
    <message>
      <location filename="../panels/PropertyBag.ui" line="14"/>
      <source>Property Bag</source>
      <translation>Хранилище свойств</translation>
    </message>
    <message>
      <location filename="../panels/PropertyBag.ui" line="55"/>
      <source>Modify</source>
      <translation>Изменить</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="20"/>
      <source>Tool</source>
      <translation>Инструмент</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="26"/>
      <source>Name</source>
      <translation>Название</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="36"/>
      <source>Display Name</source>
      <translation>Показать имя</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="57"/>
      <source>Material</source>
      <translation>Материал</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="67"/>
      <source>Length offset</source>
      <translation>Длина смещения</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="103"/>
      <source>Flat radius</source>
      <translation>Радиус плоской торцевой части</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="110"/>
      <source>Corner radius</source>
      <translation>Радиус закругления</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="117"/>
      <source>Point/tip angle</source>
      <translation>Угол при вершине инструмента</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="124"/>
      <source>Cutting edge height</source>
      <translation>Длина режущей части</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="87"/>
      <location filename="../panels/ToolEditor.ui" line="184"/>
      <source>Tool Parameter</source>
      <translation>Параметр инструмента</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="308"/>
      <source>Image</source>
      <translation>Изображение</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="20"/>
      <source>Tag Parameters</source>
      <translation>Параметры удерживающих перемычек</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="26"/>
      <source>Default width</source>
      <translation>Ширина по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="33"/>
      <source>Set the default width of holding tags.

If the width is set to 0 the dressup will try to guess a reasonable value based on the path itself.</source>
      <translation>Ширина удерживающих перемычек по умолчанию.

При нулевой ширине модификатор траектории автоматически подбирает значение на основе самой траектории.</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="42"/>
      <source>Default height</source>
      <translation>Высота по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="49"/>
      <source>Default height of holding tags.

If the specified height is 0 the dressup will use half the height of the part. Should the height be bigger than the height of the part the dressup will reduce the height to the height of the part.</source>
      <translation>Высота удерживающих перемычек по умолчанию.

При нулевом значении используется половина высоты детали. Если заданная высота превышает высоту детали, она ограничивается высотой детали.</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="58"/>
      <source>Default angle</source>
      <translation>Угол по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="65"/>
      <source>Plunge angle for ascent and descent of holding tag</source>
      <translation>Угол подъёма и заглубления инструмента на удерживающей перемычке</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="87"/>
      <source>Default radius</source>
      <translation>Радиус по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="112"/>
      <source>Initial # tags</source>
      <translation>Начальное число перемычек</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="119"/>
      <source>Specify the number of tags generated when a new dressup is created</source>
      <translation>Задайте количество перемычек, создаваемых при добавлении нового модификатора траектории</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="94"/>
      <source>Radius of the fillet on the tag&apos;s top edge.

If the radius is bigger than that which the tag shape itself supports, the resulting shape will be that of a dome.</source>
      <translation>Радиус скругления верхнего ребра перемычки.

Если радиус превышает допустимый для формы перемычки, она приобретает куполообразную форму.</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="106"/>
      <source>Tag Generation</source>
      <translation>Создание перемычек</translation>
    </message>
    <message>
      <location filename="../panels/PageOpEngraveEdit.ui" line="31"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="322"/>
      <source>Bidirectional</source>
      <translation>Двунаправленная</translation>
    </message>
    <message>
      <location filename="../panels/PageOpEngraveEdit.ui" line="36"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="317"/>
      <source>Directional</source>
      <translation>Однонаправленная</translation>
    </message>
    <message>
      <location filename="../panels/PageOpEngraveEdit.ui" line="65"/>
      <source>Start at vertex</source>
      <translation>Начать с вершины</translation>
    </message>
    <message>
      <location filename="../panels/PageOpEngraveEdit.ui" line="86"/>
      <source>Approximation</source>
      <translation>Аппроксимация</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="20"/>
      <source>Post Process Output</source>
      <translation>Выполнять постобработку вывода</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="23"/>
      <source>Post processing can reformat G-code added in custom operations.
This includes reordering parameters, stripping unsupported parameters,
changing the number of decimals behind numbers
and converting feed rate from an internal system to the current units.

Post processing the commands is useful for freecad macros and using similar code on multiple machines.
Use ! at the start of the line to individually disable post processing on a given line. Eg.
!#101 = 2</source>
      <translation>Постпроцессор может переформатировать G-код, добавленный в пользовательских операциях.
Это включает изменение порядка параметров, удаление неподдерживаемых параметров,
изменение числа знаков после запятой
и преобразование подачи из внутренней системы в текущие единицы измерения.

Постобработка команд полезна для макросов FreeCAD и использования одного кода на разных станках.
Добавьте ! в начало строки, чтобы отключить постобработку только для этой строки. Например:
!#101 = 2</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="40"/>
      <source>G-code source</source>
      <translation>Источник G-кода</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="47"/>
      <source>Select source of the G-code</source>
      <translation>Выберите источник G-кода</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="51"/>
      <source>Text</source>
      <translation>Текст</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="56"/>
      <source>File</source>
      <translation>Файл</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="86"/>
      <source>Enter the filename containing the G-code</source>
      <translation>Введите имя файла, содержащего G-код</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="35"/>
      <source>Clearing Pattern</source>
      <translation>Схема обработки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="81"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="79"/>
      <source>Reverse</source>
      <translation>Развернуть</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="117"/>
      <source>Pass Extension</source>
      <translation>Удлинение прохода</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="134"/>
      <source>Stock Extension</source>
      <translation>Увеличение габаритов заготовки</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="151"/>
      <source>Axial stock to leave</source>
      <translation>Осевой припуск</translation>
    </message>
  </context>
  <context>
    <name>Gui::Dialog::DlgSettingsPath</name>
    <message>
      <location filename="../preferences/PathJob.ui" line="14"/>
      <source>Job Preferences</source>
      <translation>Настройки задания</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="24"/>
      <source>General</source>
      <translation>Общие</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="30"/>
      <source>Defaults</source>
      <translation>По умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="47"/>
      <source>Template</source>
      <translation>Шаблон</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="36"/>
      <source>The default template to be selected when creating a new job.

This can be helpful when almost all jobs will be processed by the same machine with a similar setup.

If left empty no template will be preselected.</source>
      <translation>Шаблон, предварительно выбираемый при создании нового задания.

Это удобно, если почти все задания выполняются на одном станке с похожей наладкой.

Если поле пусто, шаблон предварительно не выбирается.</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="81"/>
      <source>Geometry</source>
      <translation>Геометрия</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="273"/>
      <source>Post Processor</source>
      <translation>Постпроцессор</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="160"/>
      <source>Output File</source>
      <translation>Выходной файл</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="255"/>
      <source>Overwrite existing file</source>
      <translation>Перезаписать существующий файл</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="260"/>
      <source>Append Unique ID on conflict</source>
      <translation>Добавить уникальный ID при конфликте</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="182"/>
      <source>Enter a path and optionally file name (see below) to be used as the default for the post processor export.
The following substitutions are performed before the name is resolved at the time of the post processing:
Substitution allows the following:
%D ... directory of the active document
%d ... name of the active document (with extension)
%M ... user macro directory
%j ... name of the active Job object

The Following can be used if output is being split. If Output is not split
these will be ignored.
%T ... Tool Number
%t ... Tool Controller label

%W ... Work Coordinate System
%O ... Operation Label

When splitting output, a sequence number will always be added.

if %S is included, you can specify where the number occurs.  Without it, the number will be added to the end of the string.

%S ... Sequence Number

The following example stores all files with the same name as the document in the directory /home/freecad (please remove quotes):
&amp;quot;/home/cnc/%d.g-code&amp;quot;
See the file save policy below on how to deal with name conflicts.</source>
      <translation>Введите путь и, при необходимости, имя файла (см. ниже), которые будут использоваться по умолчанию для экспорта постпроцессора.
Следующие замены выполняются до разрешения имени во время постобработки:
Подстановка позволяет следующее:
%D ... каталог активного документа
%d ... имя активного документа (с расширением)
%M ... каталог макросов пользователя
%j ... имя активного объекта задания

Следующее может использоваться, если вывод разделяется. Если вывод не разделен, они будут проигнорированы.
%T ... Номер инструмента
%t ... Метка контроллера инструмента

%W ... Система координат работы
%O ... Метка операции

При разделении вывода всегда будет добавлен порядковый номер.

Если включен %S, вы можете указать, где находится номер. Без него номер будет добавлен в конец строки.

%S ... Порядковый номер

В следующем примере все файлы с тем же именем, что и у документа, сохраняются в каталоге /home/freecad (пожалуйста, удалите кавычки):
&amp;quot;/home/cnc/%d.g-code&amp;quot;
См. политику сохранения файлов ниже, чтобы узнать, как решать конфликты имен.</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="241"/>
      <source>Choose how to deal with potential file name conflicts. Always open a dialog, only open a dialog if the output file already exists, overwrite any existing file or add a unique (3 digit) sequential ID to the file name.</source>
      <translation>Выберите, как поступать с потенциальными конфликтами имен файлов. Всегда открывать диалоговое окно, открывать диалоговое окно только в том случае, если выходной файл уже существует, перезаписывать любой существующий файл или добавлять уникальный (3-значный) последовательный идентификатор к имени файла.</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="292"/>
      <source>It doesn&apos;t seem there are any post processor scripts installed. Please add some into your macro directory and make sure the file name ends with &amp;quot;_post.py&amp;quot;.</source>
      <translation>Кажется, не установлены скрипты постпроцессора. Добавьте их в каталог макросов и убедитесь, что имя файла заканчивается на &amp;quot;_post.py&amp;quot;.</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="356"/>
      <source>Setup</source>
      <translation>Конфигурация</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="362"/>
      <source>Stock</source>
      <translation>Заготовка</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="89"/>
      <source>Default geometry tolerance</source>
      <translation>Допуск на геометрию по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="61"/>
      <source>Sanity report output file</source>
      <translation>Файл отчёта проверки корректности</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="96"/>
      <source>Default value for new jobs, used for computing Paths. Smaller increases accuracy, but slows down computation</source>
      <translation>Значение по умолчанию для новых заданий, используемое при расчёте траекторий. Уменьшение значения повышает точность, но замедляет вычисления</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="109"/>
      <source>Default curve accuracy</source>
      <translation>Точность кривой по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="116"/>
      <source>Uses while calculates arcs. Smaller increases accuracy, but slows down computation</source>
      <translation>Используется при вычислении дуг. Меньшее значение повышает точность, но замедляет вычисления</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="148"/>
      <source>Post processor</source>
      <translation>Постпроцессор</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="171"/>
      <source>Default path</source>
      <translation>Путь по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="224"/>
      <source>File save policy</source>
      <translation>Политика сохранения файлов</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="245"/>
      <source>Open file dialog</source>
      <translation>Открывать диалог выбора файла</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="250"/>
      <source>Open file dialog on conflict</source>
      <translation>Открывать диалог выбора файла при конфликте имён</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="282"/>
      <source>Post processors selection</source>
      <translation>Выбор постпроцессоров</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="299"/>
      <source>Default post processor</source>
      <translation>Постпроцессор по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="306"/>
      <source>Select one of the post processors as the default</source>
      <translation>Выберите один из постпроцессоров в качестве используемого по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="319"/>
      <source>Default arguments</source>
      <translation>Аргументы по умолчанию</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="326"/>
      <source>Optional arguments passed to the default post processor specified above. See the post processor&apos;s documentation for supported arguments.</source>
      <translation>Необязательные аргументы, передаваемые в указанный выше постпроцессор по умолчанию. Поддерживаемые аргументы см. в документации по постпроцессору.</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="381"/>
      <source>Create box</source>
      <translation>Создать Параллелепипед</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="386"/>
      <source>Create cylinder</source>
      <translation>Создать Цилиндр</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="391"/>
      <source>Extend model&apos;s bounding box</source>
      <translation>Увеличить габаритный параллелепипед модели</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="415"/>
      <source>Ext. X</source>
      <translation>Припуск по X</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="435"/>
      <source>Ext. Y</source>
      <translation>Припуск по Y</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="448"/>
      <source>Ext. Z</source>
      <translation>Припуск по Z</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="467"/>
      <source>Radius</source>
      <translation>Радиус</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="477"/>
      <location filename="../preferences/PathJob.ui" line="513"/>
      <source>Height</source>
      <translation>Высота</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="493"/>
      <source>Length</source>
      <translation>Длина</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="503"/>
      <source>Width</source>
      <translation>Ширина</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="539"/>
      <source>Placement</source>
      <translation>Размещение</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="551"/>
      <source>Angle</source>
      <translation>Угол</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="561"/>
      <source>Axis</source>
      <translation>Ось</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="589"/>
      <source>Position</source>
      <translation>Позиция</translation>
    </message>
  </context>
  <context>
    <name>PathGui::DlgProcessorChooser</name>
    <message>
      <location filename="../../DlgProcessorChooser.cpp" line="43"/>
      <location filename="../../DlgProcessorChooser.cpp" line="72"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
  </context>
  <context>
    <name>PathGui::DlgSettingsPathColor</name>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="14"/>
      <source>GUI</source>
      <translation>Графический Интерфейс</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="36"/>
      <source>Tool Bit Shape Drawing</source>
      <translation>Чертёж формы режущего инструмента</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="48"/>
      <source>Dimension color (light theme)</source>
      <translation>Цвет размеров (светлая тема)</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="55"/>
      <source>Color of the dimension lines and labels on a light theme</source>
      <translation>Цвет размерных линий и надписей в светлой теме</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="81"/>
      <source>Dimension color (dark theme)</source>
      <translation>Цвет размеров (тёмная тема)</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="88"/>
      <source>Color of the dimension lines and labels on a dark theme</source>
      <translation>Цвет размерных линий и надписей в тёмной теме</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="114"/>
      <source>Dimension highlight color</source>
      <translation>Цвет подсветки размера</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="121"/>
      <source>Color of the dimension the mouse is pointing at</source>
      <translation>Цвет размера, на который наведён указатель мыши</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="147"/>
      <source>Tool artwork brightness (dark theme)</source>
      <translation>Яркость изображения инструмента (тёмная тема)</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="154"/>
      <source>How brightly the tool itself is drawn on a dark theme. The artwork is drawn for a white page, so it is dimmed to keep it from glaring.</source>
      <translation>Яркость изображения самого инструмента в тёмной теме. Изображение рассчитано на белый фон, поэтому оно затемняется, чтобы не слепить.</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="216"/>
      <source>Path highlight color</source>
      <translation>Цвет выделения пути</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="229"/>
      <source>Default normal path color</source>
      <translation>Нормальный цвет пути по умолчанию</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="262"/>
      <source>Bounding box normal color</source>
      <translation>Цвет габаритного параллелепипеда</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="269"/>
      <source>The default color for new shapes</source>
      <translation>Цвет по умолчанию для новых фигур</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="315"/>
      <source>Probe path color</source>
      <translation>Цвет пути зонда</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="361"/>
      <source>Bounding box selection color</source>
      <translation>Цвет выделения габаритного параллелепипеда</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="407"/>
      <source>Default pathline width</source>
      <translation>Ширина линии по умолчанию</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="472"/>
      <source>Path selection style</source>
      <translation>Режим выбора траектории</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="500"/>
      <source>Bounding box</source>
      <translation>Габаритная рамка</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="513"/>
      <source>Task panel layout</source>
      <translation>Компоновка панели задач</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="537"/>
      <source>Multi-panel</source>
      <translation>Многопанельный</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="542"/>
      <source>Multi-panel - reversed</source>
      <translation>Многопанельный — обратный</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="550"/>
      <source>Hide the initial rapid move in path visualization by setting the start index to the first feed move</source>
      <translation>Скрывает начальное перемещение на быстром ходу при визуализации траектории, устанавливая начальный индекс на первое перемещение с рабочей подачей</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="553"/>
      <source>Hide first rapid move</source>
      <translation>Скрывать первое перемещение на быстром ходу</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="566"/>
      <source>Pop up the G-code editor for review and editing before writing the output file</source>
      <translation>Открывать редактор G-кода для просмотра и редактирования перед записью выходного файла</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="569"/>
      <source>Show editor before writing G-code</source>
      <translation>Показывать редактор перед записью G-кода</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="582"/>
      <source>Maximum lines of G-code to use highlighter</source>
      <translation>Максимальное число строк G-кода для подсветки синтаксиса</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="589"/>
      <source>Limits lines of G-code which will allow to use highlighter.
Decrease value if gets perfomance problem in Inspect or export G-code windows.
Set to zero to disable G-code highlighter.</source>
      <translation>Ограничивает количество строк G-кода, для которых разрешена подсветка.
Уменьшите значение, если возникают проблемы с производительностью в окнах Inspect или экспорта G-кода.
Установите ноль, чтобы отключить подсветку G-кода.</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="188"/>
      <source>The default line thickness for new shapes</source>
      <translation>Толщина линии по умолчанию для новых деталей</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="374"/>
      <source>Default path marker color</source>
      <translation>Цвет маркера траектории по умолчанию</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="236"/>
      <location filename="../../DlgSettingsPathColor.ui" line="289"/>
      <location filename="../../DlgSettingsPathColor.ui" line="335"/>
      <location filename="../../DlgSettingsPathColor.ui" line="381"/>
      <location filename="../../DlgSettingsPathColor.ui" line="414"/>
      <location filename="../../DlgSettingsPathColor.ui" line="434"/>
      <source>The default line color for new shapes</source>
      <translation>Цвет линии по умолчанию для новых фигур</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="182"/>
      <source>Default Path Colors</source>
      <translation>Цвета траекторий по умолчанию</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="328"/>
      <source>Rapid path color</source>
      <translation>Цвет траектории быстрого перемещения</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="463"/>
      <source>UI Settings</source>
      <translation>Настройки интерфейса</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="485"/>
      <source>Default path shape selection behavior in 3D viewer</source>
      <translation>Поведение выбора формы пути по умолчанию в средстве трехмерного просмотра</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="495"/>
      <source>Shape</source>
      <translation>Фигура</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="505"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="527"/>
      <source>Classic</source>
      <translation>Классический</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="532"/>
      <source>Classic - reversed</source>
      <translation>Классика - обратная</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="14"/>
      <source>Advanced</source>
      <translation>Расширенные</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="20"/>
      <source>Warnings</source>
      <translation>Предупреждения</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="26"/>
      <source>Suppress all warnings about setting speed rates for accurate cycle time calculation</source>
      <translation>Отключить все предупреждения о задании скорости для точного расчета времени цикла</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="29"/>
      <source>Suppress all missing speeds warning</source>
      <translation>Не предупреждать об отсутствии скоростей перемещения</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="45"/>
      <source>Suppress warning about setting the rapid speed rates for accurate cycle time calculation. Ignored if all speed warnings are already suppressed.</source>
      <translation>Отключить предупреждение об установке быстрой скорости для точного расчета времени цикла. Игнорируется, если все предупреждения о скорости уже подавляются.</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="48"/>
      <source>Suppress missing rapid speeds warning</source>
      <translation>Не предупреждать об отсутствии скоростей быстрого хода</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="64"/>
      <source>Suppress warning whenever a path selection mode is activated</source>
      <translation>Отключить предупреждение при активации режима выбора траектории</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="92"/>
      <source>OpenCAMLib</source>
      <translation>OpenCAMLib</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="67"/>
      <source>Suppress selection mode warning</source>
      <translation>Отключить предупреждение о режиме выбора</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="98"/>
      <source>If OpenCAMLib is installed with Python bindings, it can be used by some additional 3D operations. NOTE: Enabling OpenCAMLib here requires a restart of FreeCAD to take effect.</source>
      <translation>Если OpenCAMLib установлена с привязками Python, её можно использовать для некоторых дополнительных 3D-операций. ПРИМЕЧАНИЕ. Включение OpenCAMLib здесь требует перезапуска FreeCAD, чтобы изменения вступили в силу.</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="108"/>
      <source>Enable OCL dependent features</source>
      <translation>Включить зависящие от OCL функции</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="121"/>
      <source>Suppress warning if openCAMlib cannot be found</source>
      <translation>Отключить предупреждение, если openCAMlib не найден</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="124"/>
      <source>Suppress openCAMlib warning</source>
      <translation>Отключить предупреждение openCAMlib</translation>
    </message>
  </context>
  <context>
    <name>PathGui::TaskWidgetPathCompound</name>
    <message>
      <location filename="../../TaskDlgPathCompound.cpp" line="49"/>
      <source>Compound paths</source>
      <translation>Составные траектории</translation>
    </message>
  </context>
  <context>
    <name>TaskDlgPathCompound</name>
    <message>
      <location filename="../../TaskDlgPathCompound.ui" line="14"/>
      <source>Paths List</source>
      <translation>Список траекторий</translation>
    </message>
    <message>
      <location filename="../../TaskDlgPathCompound.ui" line="20"/>
      <source>Reorder children by dragging and dropping them to their correct location</source>
      <translation>Упорядочить дочерние элементы, перетаскивая их в нужное место</translation>
    </message>
  </context>
  <context>
    <name>TaskPanel</name>
    <message>
      <location filename="../panels/AxisMapEdit.ui" line="14"/>
      <source>AxisMap Dressup</source>
      <translation>Модификатор соответствия осей</translation>
    </message>
    <message>
      <location filename="../panels/AxisMapEdit.ui" line="40"/>
      <source>Invert Direction</source>
      <translation>Обратное направление</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="288"/>
      <location filename="../panels/AxisMapEdit.ui" line="20"/>
      <source>Radius</source>
      <translation>Радиус</translation>
    </message>
    <message>
      <location filename="../panels/AxisMapEdit.ui" line="30"/>
      <source>Axis mapping</source>
      <translation>Соответствие осей</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="14"/>
      <source>Dogbones</source>
      <translation>Разгрузочные вырезы (Dogbone)</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="35"/>
      <location filename="../panels/ZCorrectEdit.ui" line="35"/>
      <source>Dressup</source>
      <translation>Модификатор траектории</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="41"/>
      <source>Style</source>
      <translation>Стиль</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="48"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Select desired style of the bone dressup:&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;Dogbone&lt;/span&gt; … take the shortest path to cover the corner,&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;T-bone&lt;/span&gt; … extend a certain direction until corner is covered&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Выберите тип разгрузочного выреза в углу:&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;Dogbone&lt;/span&gt; … обработка угла по кратчайшей траектории,&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;T-bone&lt;/span&gt; … удлинение траектории в заданном направлении до полной обработки угла&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="52"/>
      <source>Dogbone</source>
      <translation>Диагональный вырез (Dogbone)</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="57"/>
      <source>T-bone horizontal</source>
      <translation>Горизонтальный Т-образный вырез</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="62"/>
      <source>T-bone vertical</source>
      <translation>Вертикальный Т-образный вырез</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="67"/>
      <source>T-bone long edge</source>
      <translation>Т-образный вырез вдоль длинной стороны</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="72"/>
      <source>T-bone short edge</source>
      <translation>Т-образный вырез вдоль короткой стороны</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="80"/>
      <source>Side</source>
      <translation>Сторона</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="87"/>
      <source>On which side of the profile bones are inserted - this also determines which corners are dressed up. The default value is determined based on the profile being dressed up.</source>
      <translation>Сторона контура, на которой создаются разгрузочные вырезы. Определяет обрабатываемые углы. Значение по умолчанию зависит от исходного контура.</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="94"/>
      <source>Left</source>
      <translation>Слева</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="99"/>
      <source>Right</source>
      <translation>Справа</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="107"/>
      <source>Incision</source>
      <translation>Длина врезания</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="114"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Determines the incision length of the bone to be inserted into the profile.&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;adaptive&lt;/span&gt; … the length is adapted to cover the corner based on the angle of its edges, taking the current tool radius into account (default)&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;fixed&lt;/span&gt; … is the same as adaptive for straight angles. For T-bones it&apos;s the radius of the tool (R) and for dogbones it&apos;s R * (2/√2 - 1).&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;custom&lt;/span&gt; … lets you specify a custom (fixed) length below&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Определяет длину врезания для обработки угла.&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;адаптивная&lt;/span&gt; … длина адаптируется для охвата угла на основе угла его ребер, с учетом текущего радиуса инструмента (по умолчанию)&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;фиксированная&lt;/span&gt; … такая же, как адаптивная для прямых углов. Для T-bone это радиус инструмента (R), а для dogbone это R * (2/√2 - 1).&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;пользовательская&lt;/span&gt; … позволяет указать пользовательскую (фиксированную) длину ниже&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="121"/>
      <source>Adaptive</source>
      <translation>Адаптивный</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="126"/>
      <source>Custom</source>
      <translation>Произвольный</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="131"/>
      <source>Fixed</source>
      <translation>Без поворота</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="142"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Enter length for each bone if &lt;span style=&quot; font-weight:600;&quot;&gt;Incision&lt;/span&gt; is set to &lt;span style=&quot; font-weight:600;&quot;&gt;custom&lt;/span&gt;, ignored otherwise.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Введите длину каждого разгрузочного выреза, если для параметра &lt;span style=&quot; font-weight:600;&quot;&gt;Глубина выреза&lt;/span&gt; выбрано значение &lt;span style=&quot; font-weight:600;&quot;&gt;Произвольная&lt;/span&gt;. Иначе значение игнорируется.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="155"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;List of bone locations (with all bones at that location) that are part of this dressup. The list is determined by the corners in the profile and the selected &lt;span style=&quot; font-weight:600;&quot;&gt;Side&lt;/span&gt; for the bones. &lt;/p&gt;&lt;p&gt;You can &lt;span style=&quot; font-weight:600;&quot;&gt;un-check&lt;/span&gt; the bones you don&apos;t want to be dressed up.&lt;/p&gt;&lt;p&gt;If a bone is &lt;span style=&quot; font-weight:600;&quot;&gt;grayed out&lt;/span&gt; it means that it is already dressed up by a previous dressup. Or put another way, if you dress up this dogbone dressup again you will only be able to select the bones that are un-checked here.&lt;/p&gt;&lt;p&gt;If this list is empty it probably means you&apos;re trying to create bones on the wrong side of the profile.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Список мест расположения разгрузочных вырезов (со всеми вырезами в каждом месте), включённых в этот модификатор. Список определяется углами контура и выбранной &lt;span style=&quot; font-weight:600;&quot;&gt;стороной&lt;/span&gt; вырезов. &lt;/p&gt;&lt;p&gt;Можно &lt;span style=&quot; font-weight:600;&quot;&gt;снять флажки&lt;/span&gt; с вырезов, которые не требуется обрабатывать.&lt;/p&gt;&lt;p&gt;Если вырез &lt;span style=&quot; font-weight:600;&quot;&gt;выделен серым цветом&lt;/span&gt;, он уже обработан предыдущим модификатором. При повторном применении модификатора Dogbone можно выбрать только вырезы, флажки которых здесь сняты.&lt;/p&gt;&lt;p&gt;Пустой список, вероятно, означает, что выбрана неверная сторона контура.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="165"/>
      <source>Length</source>
      <translation>Длина</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="14"/>
      <source>Dragknife Dressup</source>
      <translation>Модификатор траектории поворотного ножа</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="20"/>
      <source>Filter Angle</source>
      <translation>Угол фильтра</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="27"/>
      <source>Angles less than filter angle will not receive corner actions</source>
      <translation>Для углов меньше порогового значения коррекция траектории в углах не выполняется</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="37"/>
      <source>Offset distance</source>
      <translation>Расстояние смещения</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="44"/>
      <source>Distance the point trails behind the spindle</source>
      <translation>Расстояние, на которое острие ножа отстаёт от оси шпинделя</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="63"/>
      <source>Pivot height</source>
      <translation>Высота поворота</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="70"/>
      <source>Height to raise during corner action</source>
      <translation>Высота подъёма ножа при обработке угла</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="14"/>
      <source>Holding Tags</source>
      <translation>Удерживающие перемычки</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="224"/>
      <source>Width</source>
      <translation>Ширина</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="274"/>
      <source>Height</source>
      <translation>Высота</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="238"/>
      <source>Angle</source>
      <translation>Угол</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="231"/>
      <source>Width of the resulting holding tag</source>
      <translation>Ширина результирующей удерживающей перемычки</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="245"/>
      <source>Plunge angle for ascent and descent of holding tag</source>
      <translation>Угол погружения для подъема и опускания удерживающей перемычек</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="124"/>
      <source>Edit</source>
      <translation>Редактировать</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="101"/>
      <source>Remove all tags from list</source>
      <translation>Удалить все перемычки из списка</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="104"/>
      <source>Clear</source>
      <translation>Очистить</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="111"/>
      <source>Remove selected tag from list</source>
      <translation>Удалить выбранную перемычку из списка</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="114"/>
      <source>Remove</source>
      <translation>Удалить</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="121"/>
      <source>Edit position of selected tag</source>
      <translation>Изменить положение выбранной перемычки</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="131"/>
      <source>Replace all tags by tags from another DressupTag</source>
      <translation>Заменить все перемычки перемычками из другого DressupTag</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="134"/>
      <source>Copy</source>
      <translation>Копировать</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="141"/>
      <source>Enable/disable all tags</source>
      <translation>Включить/отключить все перемычки</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="144"/>
      <source>Enable All</source>
      <translation>Включить все</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="177"/>
      <source>Add new tags</source>
      <translation>Добавить новые перемычки</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="180"/>
      <source>Add</source>
      <translation>Добавить</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="248"/>
      <source> °</source>
      <translation> °</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="281"/>
      <source>Height of holding tag. Note that resulting tag might be smaller if the tag&apos;s width and angle result in a triangular shape.</source>
      <translation>Высота удерживающей перемычки. Обратите внимание, что полученная перемычка может быть меньше, если ширина и угол перемычки приводят к треугольной форме.</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="295"/>
      <source>Radius of the fillet at the top. If the radius is too big for the tag shape it gets reduced to the maximum possible radius - resulting in a spherical shape.</source>
      <translation>Радиус скругления вверху. Если радиус слишком велик для формы перемычки, он уменьшается до максимально возможного радиуса, что приводит к сферической форме.</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="312"/>
      <source>Min</source>
      <translation>Мин</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="325"/>
      <source>Minimum number of tags per short wire</source>
      <translation>Минимальное число перемычек на короткий контур</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="335"/>
      <source>Max</source>
      <translation>Макс</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="348"/>
      <source>Maximum number of tags per long wire</source>
      <translation>Максимальное число перемычек на длинный контур</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="358"/>
      <source>Create the specified number of tags for each bottom wire</source>
      <translation>Создать заданное количество перемычек для каждого нижнего контура</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="361"/>
      <source>Replace Existing Tags</source>
      <translation>Заменить существующие перемычки</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="34"/>
      <source>List of current tags. Edit coordinates by double click or Edit button. Tags are automatically disabled if they overlap with the previous tag, or don&apos;t lie on the base wire.</source>
      <translation>Список текущих перемычек. Координаты редактируются двойным щелчком или кнопкой «Изменить». Перемычки автоматически отключаются, если перекрывают предыдущую перемычку или не лежат на исходном контуре.</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="306"/>
      <source>Auto Generate</source>
      <translation>Создать автоматически</translation>
    </message>
    <message>
      <location filename="../panels/ZCorrectEdit.ui" line="14"/>
      <source>Z Depth Correction</source>
      <translation>Коррекция глубины Z</translation>
    </message>
    <message>
      <location filename="../panels/ZCorrectEdit.ui" line="41"/>
      <source>Probe Points File</source>
      <translation>Файл с точками проверки</translation>
    </message>
    <message>
      <location filename="../panels/ZCorrectEdit.ui" line="47"/>
      <source>File Name</source>
      <translation>Имя файла</translation>
    </message>
    <message>
      <location filename="../panels/ZCorrectEdit.ui" line="54"/>
      <source>Enter the filename containing the probe data</source>
      <translation>Введите имя файла с данными измерительного щупа</translation>
    </message>
  </context>
  <context>
    <name>TaskPathSimulator</name>
    <message>
      <location filename="../panels/TaskPathCamoticsSim.ui" line="14"/>
      <location filename="../panels/TaskCAMSimulator.ui" line="14"/>
      <location filename="../panels/TaskPathSimulator.ui" line="14"/>
      <source>Path Simulator</source>
      <translation>Симулятор пути</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="31"/>
      <location filename="../panels/TaskPathSimulator.ui" line="229"/>
      <source>Accuracy</source>
      <translation>Точность</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="86"/>
      <location filename="../panels/TaskPathSimulator.ui" line="278"/>
      <source>Job</source>
      <translation>Задание</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="103"/>
      <location filename="../panels/TaskPathSimulator.ui" line="55"/>
      <source>Activate/resume simulation</source>
      <translation>Активация/продолжение эмуляции</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="127"/>
      <source>Set default state in accordance with operations visibility</source>
      <translation>Установить состояние по умолчанию в соответствии с видимостью операций</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="130"/>
      <source>Follow operations visibility</source>
      <translation>Учитывать видимость операций</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="35"/>
      <source>Stop running simulation</source>
      <translation>Остановить симуляцию</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="38"/>
      <source>Stop</source>
      <translation>Остановить</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="106"/>
      <location filename="../panels/TaskPathSimulator.ui" line="58"/>
      <source>Play</source>
      <translation>Воспроизвести</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="75"/>
      <source>Pause simulation</source>
      <translation>Пауза симуляции</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="78"/>
      <source>Pause</source>
      <translation>Пауза</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="95"/>
      <source>Single step simulation</source>
      <translation>Симуляция - один шаг</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="98"/>
      <source>Step</source>
      <translation>Шаг</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="115"/>
      <source>Run the simulation until it ends without an animation</source>
      <translation>Выполнить имитацию обработки до конца без анимации</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="180"/>
      <source>Speed</source>
      <translation>Скорость</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="300"/>
      <source>* Note: Volumetric simulation, inaccuracies are inherent</source>
      <translation>* Примечание: объёмная имитация обработки имеет неизбежные погрешности</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="118"/>
      <source>Fast Forward</source>
      <translation>Быстрое перемещение</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="209"/>
      <source>G/s</source>
      <translation>G/сек</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathCamoticsSim.ui" line="29"/>
      <source>TextLabel</source>
      <translation>Текстовая надпись</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathCamoticsSim.ui" line="68"/>
      <source>Launch CAMotics</source>
      <translation>Запустить CAMotics</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathCamoticsSim.ui" line="75"/>
      <source>New CAMotics File</source>
      <translation>Новый файл CAMotics</translation>
    </message>
  </context>
  <context>
    <name>pathEdit</name>
    <message>
      <location filename="../panels/PathEdit.ui" line="14"/>
      <source>Job Edit</source>
      <translation>Редактировать задание</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1326"/>
      <source>General</source>
      <translation>Главный</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1344"/>
      <source>Job</source>
      <translation>Задание</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1350"/>
      <source>Label</source>
      <translation>Метка</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="354"/>
      <location filename="../panels/PathEdit.ui" line="1362"/>
      <source>Model</source>
      <translation>Модель</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1390"/>
      <location filename="../panels/PathEdit.ui" line="1840"/>
      <location filename="../panels/PathEdit.ui" line="2091"/>
      <source>Edit</source>
      <translation>Редактировать</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1402"/>
      <source>Description</source>
      <translation>Описание</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1419"/>
      <source>Output</source>
      <translation>Вывод</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1462"/>
      <source>Enter a path and optionally file name (see below) to be used as the default for the post processor export.
The following substitutions are performed before the name is resolved at the time of the post processing:
Substitution allows the following:
%D ... directory of the active document
%d ... name of the active document (with extension)
%M ... user macro directory
%j ... name of the active Job object

The Following can be used if output is being split. If Output is not split
these will be ignored.
%T ... Tool Number
%t ... Tool Controller label

%W ... Work Coordinate System
%O ... Operation Label

When splitting output, a sequence number will always be added.

if %S is included, you can specify where the number occurs.  Without it, the number will be    added to the end of the string.

%S ... Sequence Number

The following example stores all files with the same name as the document in the directory /home/freecad (please remove quotes):
&quot;/home/cnc/%d.g-code&quot;
See the file save policy below on how to deal with name conflicts.</source>
      <translation>Введите путь и, при необходимости, имя файла (см. ниже), которые будут использоваться по умолчанию для экспорта постпроцессора.
Следующие замены выполняются до разрешения имени во время постобработки:
Подстановка позволяет следующее:
%D ... каталог активного документа
%d ... имя активного документа (с расширением)
%M ... каталог макросов пользователя
%j ... имя активного объекта задания

Следующее может использоваться, если вывод разделяется. Если вывод не разделен, они будут проигнорированы.
%T ... Номер инструмента
%t ... Метка контроллера инструмента

%W ... Система координат работы
%O ... Метка операции

При разделении вывода всегда будет добавлен порядковый номер.

Если включен %S, вы можете указать, где находится номер. Без него номер будет добавлен в конец строки.

%S ... Порядковый номер

В следующем примере все файлы с тем же именем, что и у документа, сохраняются в каталоге /home/freecad (пожалуйста, удалите кавычки):
&quot;/home/cnc/%d.g-code&quot;
См. политику сохранения файлов ниже, чтобы узнать, как решать конфликты имен.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1500"/>
      <source>Processor</source>
      <translation>Процессор</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1510"/>
      <source>Arguments</source>
      <translation>Аргументы</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1530"/>
      <source>Work Coordinate Systems</source>
      <translation>Рабочая система координат WCS</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1549"/>
      <source>Systems</source>
      <translation>Системы</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1536"/>
      <source>Ordering by Fixture, will cause all operations to be performed in the first coordinate system before switching to the second. Then all operations will be performed there in the same order.

This is useful if the operator can safely load work into one coordinate system while the machine is doing work in another.

Ordering by Tool, will minimize the Tool Changes. A tool change will be done, then all operations in all coordinate systems before changing tools.

Ordering by operation will do each operation in all coordinate systems before moving to the next operation. This is especially useful in conjunction with the &apos;split output&apos; even with only a single work coordinate system since it will put each operation into a separate file.</source>
      <translation>При упорядочении по приспособлениям все операции сначала выполняются в первой системе координат, затем во второй и так далее в том же порядке.

Это полезно, если оператор может безопасно устанавливать заготовку в одной рабочей позиции, пока станок выполняет обработку в другой.

Упорядочение по инструментам минимизирует число смен инструмента. После смены инструмента выполняются все соответствующие операции во всех системах координат, прежде чем инструмент будет сменён снова.

При упорядочении по операциям каждая операция выполняется во всех системах координат перед переходом к следующей. Это особенно полезно в сочетании с «Разделить вывод» даже при одной рабочей системе координат: каждая операция записывается в отдельный файл.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1575"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;&lt;span style=&quot; font-style:italic;&quot;&gt;Work Coordinate Systems&lt;/span&gt; also called &lt;span style=&quot; font-style:italic;&quot;&gt;Work Offsets&lt;/span&gt;, &lt;span style=&quot; font-style:italic;&quot;&gt;Fixture Offsets&lt;/span&gt;, or &lt;span style=&quot; font-style:italic;&quot;&gt;Fixtures &lt;/span&gt;are useful for building efficient production jobs where the same part is done many times on the machine.
FreeCAD has no knowledge of where a particular coordinate system exists within the machine coordinate system so adding additional coordinate systems to your job will have no visual change within your job. It will, however, change your G-code output. The exact way in which the output is affected is controlled by the &apos;order by&apos; setting.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;&lt;span style=&quot; font-style:italic;&quot;&gt;Рабочие системы координат&lt;/span&gt;, также называемые &lt;span style=&quot; font-style:italic;&quot;&gt;рабочими смещениями&lt;/span&gt;, &lt;span style=&quot; font-style:italic;&quot;&gt;смещениями приспособлений&lt;/span&gt; или &lt;span style=&quot; font-style:italic;&quot;&gt;приспособлениями&lt;/span&gt;, полезны при организации серийной обработки одинаковых деталей на станке.
FreeCAD не располагает сведениями о положении конкретной рабочей системы координат относительно системы координат станка. Поэтому добавление рабочих систем координат не изменяет визуальное представление задания, но изменяет выходной G-код. Характер этих изменений определяется настройкой «Упорядочить по».&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1730"/>
      <source>Split Output</source>
      <translation>Разделить вывод</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="21"/>
      <source>Setup</source>
      <translation>Настройка</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="39"/>
      <source>Layout</source>
      <translation>Макет</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="45"/>
      <location filename="../panels/PathEdit.ui" line="375"/>
      <source>Stock</source>
      <translation>Заготовка</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="92"/>
      <source>Refresh</source>
      <translation>Обновить</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1455"/>
      <source>Output file</source>
      <translation>Выходной файл</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1517"/>
      <source>Optional arguments passed to the post processor. The arguments are specific for each post processor, please see its documentation for details.</source>
      <translation>Необязательные аргументы, передаваемые в постпроцессор. Аргументы специфичны для каждого постпроцессора, подробности см. в его документации.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1556"/>
      <source>Order by</source>
      <translation>Сортировать по</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1718"/>
      <source>If multiple coordinate systems are in use, setting this to TRUE will cause the G-code to be written to multiple output files as controlled by the &apos;order by&apos; property. For example, if ordering by fixture, the first output file will be for the first fixture and separate file for the second.</source>
      <translation>При использовании нескольких систем координат значение TRUE включает запись G-кода в несколько выходных файлов в соответствии со свойством «Упорядочить по». Например, при упорядочении по приспособлениям для каждого приспособления создаётся отдельный файл.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="69"/>
      <source>Create box</source>
      <translation>Создать Параллелепипед</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="74"/>
      <source>Create cylinder</source>
      <translation>Создать Цилиндр</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="79"/>
      <source>Extend model&apos;s bounding box</source>
      <translation>Увеличить габаритный параллелепипед модели</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="84"/>
      <source>Use existing solid</source>
      <translation>Использовать существующее твердое тело</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="296"/>
      <source>Assign stock material</source>
      <translation>Назначить материал заготовки</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="132"/>
      <source>Ext. X</source>
      <translation>Припуск по X</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="159"/>
      <source>Ext. Y</source>
      <translation>Припуск по Y</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="186"/>
      <source>Ext. Z</source>
      <translation>Припуск по Z</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="229"/>
      <source>Radius</source>
      <translation>Радиус</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="239"/>
      <location filename="../panels/PathEdit.ui" line="275"/>
      <source>Height</source>
      <translation>Высота</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="255"/>
      <source>Length</source>
      <translation>Длина</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="265"/>
      <source>Width</source>
      <translation>Ширина</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="415"/>
      <source>Move to Origin</source>
      <translation>Переместить в начало координат</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="436"/>
      <source>Set Origin</source>
      <translation>Установить точку начала координат</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="502"/>
      <source>X-Axis</source>
      <translation>Ось X</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="523"/>
      <source>Y-Axis</source>
      <translation>Ось Y</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="544"/>
      <source>Z-Axis</source>
      <translation>Ось Z</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="565"/>
      <source>X=0</source>
      <translation>X=0</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="575"/>
      <source>Y=0</source>
      <translation>Y=0</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="585"/>
      <source>Z=0</source>
      <translation>Z=0</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1087"/>
      <source>Compound</source>
      <translation>Составной объект</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1147"/>
      <source>Default values</source>
      <translation>Значения по умолчанию</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1159"/>
      <source>Start depth</source>
      <translation>Начальная глубина</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1175"/>
      <source>Final depth</source>
      <translation>Конечная глубина</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1191"/>
      <source>Step down</source>
      <translation>Шаг вниз</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1295"/>
      <source>Coolant mode</source>
      <translation>Режим охлаждения</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1878"/>
      <source>Default Values</source>
      <translation>Значения по умолчанию</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1153"/>
      <source>Depths</source>
      <translation>Глубины</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1243"/>
      <source>Expression set as ClearanceHeight for new operations.

Default: &quot;OpStockZMax+SetupSheet.ClearanceHeightOffset&quot;</source>
      <translation>Выражение, задающее ClearanceHeight (высоту отвода) новых операций.

По умолчанию: &quot;OpStockZMax+SetupSheet.ClearanceHeightOffset&quot;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1268"/>
      <source>Expression set as SafeHeight for new operations.

Default: &quot;OpStockZMax+SetupSheet.SafeHeightOffset&quot;</source>
      <translation>Выражение, задающее SafeHeight (безопасную высоту) новых операций.

По умолчанию: &quot;OpStockZMax+SetupSheet.SafeHeightOffset&quot;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1277"/>
      <source>SafeHeightOffset can be for expressions to set the SafeHeight for new operations.

Default: &quot;5mm&quot;</source>
      <translation>SafeHeightOffset можно использовать в выражениях для задания SafeHeight новых операций.

По умолчанию: &quot;5mm&quot;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1966"/>
      <source>Active Tool</source>
      <translation>Активный инструмент</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1721"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;If True, post processing will create multiple output files based on the &lt;span style=&quot; font-style:italic;&quot;&gt;order by&lt;/span&gt; setting.


For example, if &lt;span style=&quot; font-style:italic;&quot;&gt;order by&lt;/span&gt; is set to Tool, the first output file will contain the first tool change and all operations, in all coordinate systems, that can be done with that tool before the next tool change is called.


If &lt;span style=&quot; font-style:italic;&quot;&gt;order by&lt;/span&gt; is set to &lt;span style=&quot; font-style:italic;&quot;&gt;operation&lt;/span&gt; and &lt;span style=&quot; font-style:italic;&quot;&gt;split output&lt;/span&gt; is true, each operation will be written to a separate file.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;При значении True постпроцессор создаёт несколько выходных файлов в соответствии с настройкой &lt;span style=&quot; font-style:italic;&quot;&gt;Упорядочить по&lt;/span&gt;.


Например, если для параметра &lt;span style=&quot; font-style:italic;&quot;&gt;Упорядочить по&lt;/span&gt; выбрано значение «Инструмент», первый выходной файл будет содержать первую смену инструмента и все операции во всех системах координат, выполняемые этим инструментом до следующей смены инструмента.


Если для параметра &lt;span style=&quot; font-style:italic;&quot;&gt;Упорядочить по&lt;/span&gt; выбрано значение &lt;span style=&quot; font-style:italic;&quot;&gt;Операция&lt;/span&gt; и включён параметр &lt;span style=&quot; font-style:italic;&quot;&gt;Разделить вывод&lt;/span&gt;, каждая операция записывается в отдельный файл.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="62"/>
      <source>Sets the stock creation method: box (explicit dimensions), cylinder, bounding box extension of the model (default), or an existing solid from the document.</source>
      <translation>Задаёт способ создания заготовки: параллелепипед (заданные размеры), цилиндр, увеличенный габаритный параллелепипед модели (по умолчанию) или существующее твёрдое тело из документа.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="95"/>
      <source>Recreates the stock from the current settings. Useful after changing the model bounding box or stock parameters.</source>
      <translation>Создаёт заготовку заново по текущим настройкам. Полезно после изменения габаритного параллелепипеда модели или параметров заготовки.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="219"/>
      <source>Axis</source>
      <translation>Ось</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="299"/>
      <source>Assign Material</source>
      <translation>Назначить материал</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="330"/>
      <source>Stock material currently assigned. Click the material button to change.</source>
      <translation>Текущий материал заготовки. Нажмите кнопку материала, чтобы изменить его.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="348"/>
      <source>Selection Target</source>
      <translation>Цель выбора</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="357"/>
      <source>Set selection target to Model; stock becomes unselectable</source>
      <translation>Выбрать модель в качестве цели выбора; заготовка становится недоступной для выбора</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="378"/>
      <source>Set selection target to Stock; model becomes unselectable</source>
      <translation>Выбрать заготовку в качестве цели выбора; модель становится недоступной для выбора</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="409"/>
      <source>Origin &amp;&amp; Alignment</source>
      <translation>Начало координат &amp;&amp; выравнивание</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="418"/>
      <source>Moves the selection to the origin point</source>
      <translation>Перемещает выбранное в начало координат</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="439"/>
      <source>Sets the origin point to a selected point: a vertex, the center
of an edge (or arc center), or the center of the selected face.
The Selection Target buttons control whether the selection comes
from the model or the stock.</source>
      <translation>Задаёт начало координат по выбранной точке: вершине, центру
ребра (или центру дуги) либо центру выбранной грани.
Кнопки выбора цели определяют, относится ли выбранный элемент
к модели или к заготовке.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="460"/>
      <source>Center XYZ in Stock</source>
      <translation>Центрировать по XYZ в заготовке</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="463"/>
      <source>Centers the model in the stock in X, Y and Z</source>
      <translation>Центрирует модель в заготовке по X, Y и Z</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="481"/>
      <source>Center XY in Stock</source>
      <translation>Центрировать по XY в заготовке</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="484"/>
      <source>Centers the model in the stock in X and Y; Z is unchanged</source>
      <translation>Центрирует модель в заготовке по X и Y; Z не изменяется</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="505"/>
      <source>Rotates the model so a picked edge becomes the X-axis</source>
      <translation>Поворачивает модель так, чтобы выбранное ребро стало осью X</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="526"/>
      <source>Rotates the model so a picked edge becomes the Y-axis</source>
      <translation>Поворачивает модель так, чтобы выбранное ребро стало осью Y</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="547"/>
      <source>Rotates the model so a picked edge becomes the Z-axis</source>
      <translation>Поворачивает модель так, чтобы выбранное ребро стало осью Z</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="568"/>
      <source>Translates the model so the picked vertex has X = 0</source>
      <translation>Перемещает модель так, чтобы выбранная вершина имела X = 0</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="578"/>
      <source>Translates the model so the picked vertex has Y = 0</source>
      <translation>Перемещает модель так, чтобы выбранная вершина имела Y = 0</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="588"/>
      <source>Translates the model so the picked vertex has Z = 0</source>
      <translation>Перемещает модель так, чтобы выбранная вершина имела Z = 0</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="595"/>
      <source>Link stock and model</source>
      <translation>Связать заготовку и модель</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="598"/>
      <source>When checked, stock follows model translations and rotations
performed in this dialog. When unchecked, stock can be
positioned independently of the model.</source>
      <translation>Если флажок установлен, заготовка перемещается и поворачивается
вместе с моделью при выполнении действий в этом диалоговом окне.
Если флажок снят, положение заготовки можно изменять независимо от модели.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="610"/>
      <source>Transform</source>
      <translation>Переместить</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="665"/>
      <source>X/Y</source>
      <translation>X/Y</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="672"/>
      <source>Z</source>
      <translation>Z</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="709"/>
      <source>Moves the selection along the +Z axis by the step distance</source>
      <translation>Перемещает выбранное вдоль оси +Z на величину шага</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="742"/>
      <source>Moves the selection along the -Z axis by the step distance</source>
      <translation>Перемещает выбранное вдоль оси -Z на величину шага</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="790"/>
      <source>Moves the selection along the +Y axis by the step distance</source>
      <translation>Перемещает выбранное вдоль оси +Y на величину шага</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="823"/>
      <source>Moves the selection along the -X axis by the step distance</source>
      <translation>Перемещает выбранное вдоль оси -X на величину шага</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="850"/>
      <source>Step distance for model move buttons (in document units)</source>
      <translation>Шаг перемещения модели кнопками (в единицах документа)</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="869"/>
      <source>Moves the selection along the +X axis by the step distance</source>
      <translation>Перемещает выбранное вдоль оси +X на величину шага</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="902"/>
      <source>Moves the selection along the -Y axis by the step distance</source>
      <translation>Перемещает выбранное вдоль оси -Y на величину шага</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="941"/>
      <source>Rotate</source>
      <translation>Повернуть</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="971"/>
      <source>Rotates the selection counter-clockwise around the selected axis</source>
      <translation>Поворачивает выбранное против часовой стрелки вокруг выбранной оси</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1004"/>
      <source>Axis the model is rotated around</source>
      <translation>Ось вращения модели</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1008"/>
      <source>X Axis</source>
      <translation>Ось X</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1013"/>
      <source>Y Axis</source>
      <translation>Ось Y</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1018"/>
      <source>Z Axis</source>
      <translation>Ось Z</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1035"/>
      <source>Rotation angle applied by each press of the rotate buttons</source>
      <translation>Угол поворота при каждом нажатии кнопки вращения</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1038"/>
      <source>°</source>
      <translation>°</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1066"/>
      <source>Rotates the selection clockwise around the selected axis</source>
      <translation>Поворачивает выбранное по часовой стрелке вокруг выбранной оси</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1090"/>
      <source>Only has an effect when more than one object is selected.
When checked, all selected objects rotate together around
the center of their combined bounding box. When unchecked,
each object rotates around its own center.</source>
      <translation>Действует только при выборе нескольких объектов.
Если флажок установлен, все выбранные объекты поворачиваются вместе
вокруг центра общего габаритного параллелепипеда. Если флажок снят,
каждый объект поворачивается вокруг собственного центра.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1166"/>
      <source>Expression set as the StartDepth of a newly created operation.

Default: OpStartDepth</source>
      <translation>Выражение, задающее StartDepth (начальную глубину) новой операции.

По умолчанию: OpStartDepth</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1182"/>
      <source>Expression set as the FinalDepth for a newly created operation.

Default: OpFinalDepth</source>
      <translation>Выражение, задающее FinalDepth (конечную глубину) новой операции.

По умолчанию: OpFinalDepth</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1198"/>
      <source>Expression set as the StepDown of a newly created operation.

Default: OpToolDiameter</source>
      <translation>Выражение, задающее StepDown (шаг по глубине) новой операции.

По умолчанию: OpToolDiameter</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1210"/>
      <source>Heights</source>
      <translation>Высоты</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1216"/>
      <source>Expression</source>
      <translation>Выражение</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1226"/>
      <source>Offset</source>
      <translation>Смещение</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1236"/>
      <source>Clearance</source>
      <translation>Высота отвода</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1252"/>
      <source>ClearanceHeightOffset - can be used by expressions to set the default ClearanceHeight for new operations.

Default: 3 mm</source>
      <translation>ClearanceHeightOffset можно использовать в выражениях для задания высоты отвода (ClearanceHeight) по умолчанию в новых операциях.

По умолчанию: 3 мм</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1261"/>
      <source>Safe</source>
      <translation>Безопасная высота</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1289"/>
      <location filename="../panels/PathEdit.ui" line="2005"/>
      <source>Coolant</source>
      <translation>Охлаждающая жидкость</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1425"/>
      <source>Machine</source>
      <translation>Станок</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1438"/>
      <source>Machine configuration for this job, drawn from machines available in the asset path. New machines can be added with the New Machine button.</source>
      <translation>Конфигурация станка для этого задания, выбранная из доступных в каталоге ресурсов. Новые станки можно добавить кнопкой «Новый станок».</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1445"/>
      <source>New Machine</source>
      <translation>Новый станок</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1448"/>
      <source>Opens the Machine Editor to create a new machine. The new machine will be available for selection once saved.</source>
      <translation>Открывает редактор станков для создания нового станка. Новый станок будет доступен для выбора после сохранения.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1754"/>
      <location filename="../panels/PathEdit.ui" line="1772"/>
      <source>Tools</source>
      <translation>Инструменты</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1791"/>
      <source>Name</source>
      <translation>Название</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1796"/>
      <source>Nr.</source>
      <translation>№.</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1801"/>
      <location filename="../panels/PathEdit.ui" line="1814"/>
      <source>Feed</source>
      <translation>Подача</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1804"/>
      <source>Horizontal feed</source>
      <translation>Горизонтальная подача</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1817"/>
      <source>Vertical feed</source>
      <translation>Вертикальная подача</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1827"/>
      <source>Spindle</source>
      <translation>Шпиндель</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1847"/>
      <source>Add</source>
      <translation>Добавить</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1857"/>
      <source>Remove</source>
      <translation>Убрать</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1884"/>
      <source>Rapid Speeds</source>
      <translation>Скорости быстрого хода</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1893"/>
      <source>Horizontal</source>
      <translation>Горизонталь</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1906"/>
      <source>Rapid horizontal speed assigned as HorizRapid to new ToolController</source>
      <translation>Быстрая горизонтальная скорость назначена как HorizRapid для нового контроллера инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1913"/>
      <source>Vertical</source>
      <translation>Вертикальный</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1926"/>
      <source>Rapid vertical speed assigned to VertRapid of new ToolController</source>
      <translation>Скорость вертикального быстрого хода, назначаемая свойству VertRapid нового ToolController</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1954"/>
      <source>Workplan</source>
      <translation>План работы</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1982"/>
      <source>#</source>
      <translation>#</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1987"/>
      <source>Operation</source>
      <translation>Операция</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1992"/>
      <source>Tool</source>
      <translation>Инструмент</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2000"/>
      <source>Tool Controller</source>
      <translation>Контроллер инструмента</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2010"/>
      <source>Time</source>
      <translation>Время</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2111"/>
      <source>Delete</source>
      <translation>Удалить</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2122"/>
      <source>Advanced</source>
      <translation>Расширенные настройки</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2132"/>
      <source>Operation Defaults</source>
      <translation>Настройки операций по умолчанию</translation>
    </message>
  </context>
  <context>
    <name>Workbench</name>
    <message>
      <location filename="../../../InitGui.py" line="270"/>
      <source>Project Setup</source>
      <translation>Настройка проекта</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="274"/>
      <source>Tool Commands</source>
      <translation>Команды инструментов</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="278"/>
      <source>New Operations</source>
      <translation>Новые операции</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="282"/>
      <location filename="../../../InitGui.py" line="321"/>
      <source>Path Modification</source>
      <translation>Изменения траектории</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="285"/>
      <source>Helpful Tools</source>
      <translation>Вспомогательные инструменты</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="288"/>
      <location filename="../../../InitGui.py" line="306"/>
      <location filename="../../../InitGui.py" line="313"/>
      <location filename="../../../InitGui.py" line="320"/>
      <location filename="../../../InitGui.py" line="328"/>
      <location filename="../../../InitGui.py" line="334"/>
      <location filename="../../../InitGui.py" line="336"/>
      <location filename="../../../InitGui.py" line="339"/>
      <source>&amp;CAM</source>
      <translation>&amp;ЧПУ</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="307"/>
      <source>Path Dressup</source>
      <translation>Путь, для которого делаем технологические поддерживающие перемычки</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="314"/>
      <source>Supplemental Commands</source>
      <translation>Дополнительные Команды</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="329"/>
      <source>Specialty Operations</source>
      <translation>Специализирующие операции</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="340"/>
      <source>Utils</source>
      <translation>Утилиты</translation>
    </message>
  </context>
  <context>
    <name>Path</name>
    <message>
      <location filename="../../../Path/Base/Gui/IconViewProvider.py" line="101"/>
      <source>Edit</source>
      <translation>Редактировать</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Camotics.py" line="75"/>
      <source>Drag Slider to Simulate</source>
      <translation>Перетащите слайдер для симуляции</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Camotics.py" line="85"/>
      <source>Save Project As</source>
      <translation>Сохранить проект как</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Camotics.py" line="87"/>
      <source>CAMotics Project (*.camotics)</source>
      <translation>Проект CAMotics (*.camotics)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="839"/>
      <source>H</source>
      <comment>H is horizontal feed rate. Must be as short as possible</comment>
      <translation>H</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="842"/>
      <source>V</source>
      <comment>V is vertical feed rate. Must be as short as possible</comment>
      <translation>V</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="845"/>
      <source>Tool number</source>
      <translation>Номер инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="848"/>
      <source>Horizontal feedrate</source>
      <translation>Скорость горизонтальной подачи</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="851"/>
      <source>Vertical feedrate</source>
      <translation>Вертикальная подача</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="854"/>
      <source>Spindle RPM</source>
      <translation>Обороты шпинделя</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="732"/>
      <source>Selected tool has no TipAngle, treating as 0</source>
      <translation>У выбранного инструмента отсутствует TipAngle; принимается равным 0</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="739"/>
      <source>Invalid Cutting Edge Angle %.2f, must be &gt;0° and &lt;=180°</source>
      <translation>Недопустимый угол резки %.2f, должен быть &gt;0° и &lt;=180°</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="749"/>
      <source>Cutting Edge Angle (%.2f) results in negative tool tip length</source>
      <translation>Угол режущей кромки (%.2f) приводит к отрицательной длине наконечника инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="99"/>
      <source>Save Sanity Check Report</source>
      <translation>Сохранить отчет о проверке работоспособности</translation>
    </message>
    <message>
      <location filename="../../../PathScripts/PathUtilsGui.py" line="89"/>
      <source>Choose a CAM Job</source>
      <translation>Выберите задание ЧПУ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="181"/>
      <source>CW</source>
      <translation>ПЧ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="182"/>
      <source>CCW</source>
      <translation>ПРЧ</translation>
    </message>
    <message>
      <location filename="../../../PathScripts/PathUtils.py" line="586"/>
      <source>Didn&apos;t find job {0}</source>
      <translation type="unfinished">Didn&apos;t find job {0}</translation>
    </message>
  </context>
  <context>
    <name>PathGeom</name>
    <message>
      <location filename="../../../Path/Geom.py" line="229"/>
      <source>face %s not handled, assuming not vertical</source>
      <translation>грань %s не обрабатывается, предполагается, что она не вертикальная</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="249"/>
      <source>edge %s not handled, assuming not vertical</source>
      <translation>край %s не обрабатывается, предполагается, что он не вертикальный</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="253"/>
      <source>isVertical(%s) not supported</source>
      <translation>isVertical(%s) не поддерживается</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="283"/>
      <source>isHorizontal(%s) not supported</source>
      <translation>isHorizontal(%s) не поддерживается</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="868"/>
      <source>%s not supported for flipping</source>
      <translation>%s не поддерживает переворот</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="938"/>
      <source>combineHorizontalFaces: Zero working area to process</source>
      <translation>combineHorizontalFaces: нулевая площадь рабочей области</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="961"/>
      <source>Can not restore order of faces.</source>
      <translation>Не удается восстановить порядок граней.</translation>
    </message>
  </context>
  <context>
    <name>App::Property</name>
    <message>
      <location filename="../../../Path/Base/PropertyBag.py" line="77"/>
      <location filename="../../../Path/Base/PropertyBag.py" line="114"/>
      <source>List of custom property groups</source>
      <extracomment>float = field(default=0) float = field(default=0) float = field(default=0) float = field(default=0) float = field(default=0) float = field(default=0) float = field(default=None) bool = field(default=False) str = field(default=&quot;G54&quot;) str = field(default=&quot;off&quot;) str = Z|R for G98/G99, for drill cycles float = field(default=None) int = field(default=0) int = field(default=None)</extracomment>
      <translation>Список групп пользовательских свойств</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="125"/>
      <source>Default speed for horizontal rapid moves.</source>
      <translation>Скорость горизонтальных перемещений на быстром ходу по умолчанию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="131"/>
      <source>Default speed for vertical rapid moves.</source>
      <translation>Скорость вертикальных перемещений на быстром ходу по умолчанию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="137"/>
      <location filename="../../../Path/Base/SetupSheet.py" line="414"/>
      <source>Coolant Modes</source>
      <translation>Режимы охлаждения</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="143"/>
      <location filename="../../../Path/Base/SetupSheet.py" line="423"/>
      <source>Default coolant mode.</source>
      <translation>Режим охлаждения по умолчанию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="152"/>
      <source>The usage of this field depends on SafeHeightExpression - by default its value is added to the start depth and used for the safe height of an operation.</source>
      <translation>Использование этого поля зависит от SafeHeightExpression. По умолчанию его значение добавляется к начальной глубине для определения безопасной высоты операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="158"/>
      <source>Expression for the safe height of new operations.</source>
      <translation>Выражение для безопасной высоты новых операций.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="167"/>
      <source>The usage of this field depends on ClearanceHeightExpression - by default is value is added to the start depth and used for the clearance height of an operation.</source>
      <translation>Использование этого поля зависит от ClearanceHeightExpression. По умолчанию его значение добавляется к начальной глубине для определения высоты отвода операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="176"/>
      <source>Expression for the clearance height of new operations.</source>
      <translation>Выражение для габаритной высоты новых операций.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="184"/>
      <source>Expression used for the start depth of new operations.</source>
      <translation>Выражение, используемое для начальной глубины новых операций.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="192"/>
      <source>Expression used for the final depth of new operations.</source>
      <translation>Выражение, используемое для конечной глубины новых операций.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="198"/>
      <source>Expression used for step down of new operations.</source>
      <translation>Выражение для шага по глубине новых операций.</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="222"/>
      <location filename="../../../Path/Base/SetupSheet.py" line="435"/>
      <source>Default collision avoidance strategy for new operations.</source>
      <translation>Стратегия предотвращения столкновений по умолчанию для новых операций.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="63"/>
      <location filename="../../../Path/Dressup/Tags.py" line="912"/>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="56"/>
      <source>The base path to modify</source>
      <translation>Базовый путь для модификации</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="73"/>
      <source>Solid object to be used to limit the generated Path.</source>
      <translation>Твёрдое тело, ограничивающее создаваемую траекторию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="84"/>
      <source>Determines if Boundary describes an inclusion or exclusion mask.</source>
      <translation>Определяет, задаёт ли Boundary область включения или исключения.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="94"/>
      <location filename="../../../Path/Dressup/Boundary.py" line="145"/>
      <location filename="../../../Path/Op/PocketBase.py" line="192"/>
      <location filename="../../../Path/Op/PocketBase.py" line="347"/>
      <source>Set distance which will attempts to avoid unnecessary retractions.</source>
      <translation>Задаёт расстояние, в пределах которого система пытается избежать лишних отводов инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="103"/>
      <location filename="../../../Path/Dressup/Boundary.py" line="159"/>
      <source>Apply boundary to Rest Machining.</source>
      <translation>Применить ограничивающую границу к обработке остаточного материала.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="112"/>
      <location filename="../../../Path/Dressup/Boundary.py" line="169"/>
      <source>Apply offset to stock shape.</source>
      <translation>Применить смещение к форме заготовки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="203"/>
      <source>The base path to dress up</source>
      <translation>Основной путь к перемычкам</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="211"/>
      <source>The side of path to insert bones</source>
      <translation>Сторона траектории для создания разгрузочных вырезов</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="228"/>
      <source>The style of bones</source>
      <translation>Тип разгрузочных вырезов</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="243"/>
      <source>The algorithm to determine the bone length

Adaptive: length depend from shape
Fixed: length equal tool radius
Custom: length from Custom property</source>
      <translation>Алгоритм определения длины разгрузочного выреза

Адаптивный: длина зависит от формы
Фиксированный: длина равна радиусу инструмента
Произвольный: длина задаётся свойством Custom</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="256"/>
      <source>Dressup length if incision is set to &apos;custom&apos;
Also non zero value limit max &apos;adaptive&apos; length</source>
      <translation>Длина разгрузочного выреза при выборе режима «Произвольный».
Ненулевое значение также ограничивает максимальную длину в адаптивном режиме</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="264"/>
      <source>Bones that aren&apos;t dressed up</source>
      <translation>Разгрузочные вырезы, исключённые из модификации</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="275"/>
      <source>Create bones only for outer closed profiles
Can be useful for multi profile operations, e.g. Pocket with ZigZagOffset pattern</source>
      <translation>Создавать разгрузочные вырезы только для внешних замкнутых контуров.
Полезно при обработке нескольких контуров, например кармана со схемой ZigZagOffset.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="918"/>
      <source>Width of tags.</source>
      <translation>Ширина перемычек.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="924"/>
      <source>Height of tags.</source>
      <translation>Высота технологических перемычек.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="930"/>
      <source>Angle of tag plunge and ascent.</source>
      <translation>Угол погружения и подъёма технологической перемычки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="936"/>
      <source>Radius of the fillet for the tag.</source>
      <translation>Радиус скругления кромки технологической перемычки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="942"/>
      <source>Locations of inserted holding tags</source>
      <translation>Места вставленных технологических перемычек</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="948"/>
      <source>IDs of disabled holding tags</source>
      <translation>Идентификаторы отключенных технологических перемычек</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="957"/>
      <location filename="../../../Path/Dressup/Tags.py" line="1006"/>
      <source>Split B-Spline by arcs and ignore not vertical arcs axis (experimental).</source>
      <translation>Аппроксимировать B-сплайн дугами и исключать дуги с невертикальной осью (экспериментально).</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="62"/>
      <source>The input mapping axis</source>
      <translation>Исходная ось преобразования</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="68"/>
      <source>The radius of the wrapped axis</source>
      <translation>Радиус цилиндрического преобразования траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="74"/>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="132"/>
      <source>Reverse rotary axis direction</source>
      <translation>Инвертировать направление оси вращения</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="83"/>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="142"/>
      <source>The centre of rotation.
Affects only to Path repesentation in 3d view.</source>
      <translation>Центр вращения.
Влияет только на отображение траектории в 3D-виде.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="43"/>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="49"/>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="62"/>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="60"/>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="49"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="74"/>
      <source>The base toolpath to modify</source>
      <translation>Базовая траектория инструмента, которую нужно изменить</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="69"/>
      <source>Angles less than filter angle will not receive corner actions</source>
      <translation>Для углов меньше порогового значения коррекция траектории в углах не выполняется</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="75"/>
      <source>Distance the point trails behind the spindle</source>
      <translation>Расстояние, на которое острие ножа отстаёт от оси шпинделя</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="81"/>
      <source>Height to raise during corner action</source>
      <translation>Высота подъёма ножа при обработке угла</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="80"/>
      <source>Modify lead in to toolpath</source>
      <translation>Изменить подвод инструмента к траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="86"/>
      <source>Modify lead out from toolpath</source>
      <translation>Изменить отвод инструмента от траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="55"/>
      <source>Shape to limit toolpath</source>
      <translation>Форма, ограничивающая траекторию инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="61"/>
      <source>Keep path inside or outside the shape</source>
      <translation>Ограничить траекторию внутренней или внешней областью формы</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="70"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="94"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="358"/>
      <location filename="../../../Path/Op/Profile.py" line="202"/>
      <source>Set distance which will attempts to avoid unnecessary retractions</source>
      <translation>Установите расстояние, которое позволит избежать ненужных отводов</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="81"/>
      <source>Apply boundary to Rest Machining
Does not affects to current path, but can be used by other operations with Rest Machining feature</source>
      <translation>Применить границу к обработке остаточного материала
Не влияет на текущую траекторию, но может использоваться другими операциями с функцией обработки остаточного материала</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="87"/>
      <source>Apply offset to boundary shape</source>
      <translation>Применить смещение к ограничивающей форме</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="100"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="226"/>
      <source>The style of motion into the toolpath</source>
      <translation>Способ подвода инструмента к траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="107"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="243"/>
      <source>The style of motion out of the toolpath</source>
      <translation>Способ отвода инструмента от траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="171"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="375"/>
      <source>Extends Lead-in distance
Only for styles: Arc, Line, Perpendicular and Tangent</source>
      <translation>Увеличивает длину подвода
Только для способов: дуга, прямая, по перпендикуляру и по касательной</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="180"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="388"/>
      <source>Extends Lead-out distance
Only for styles: Arc, Line, Perpendicular and Tangent</source>
      <translation>Увеличивает длину отвода
Только для способов: дуга, прямая, по перпендикуляру и по касательной</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="259"/>
      <source>Angle of the Lead-In (1..90)</source>
      <translation>Угол подвода (1..90)</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="267"/>
      <source>Angle of the Lead-Out (1..90)</source>
      <translation>Угол отвода (1..90)</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="132"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="294"/>
      <source>Determine length of the Lead-In</source>
      <translation>Задаёт длину подвода</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="120"/>
      <source>Angle of the Lead-In</source>
      <translation>Угол подвода</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="126"/>
      <source>Angle of the Lead-Out</source>
      <translation>Угол отвода</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="138"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="309"/>
      <source>Determine length of the Lead-Out</source>
      <translation>Задаёт длину отвода</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="144"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="327"/>
      <source>Invert Lead-In direction</source>
      <translation>Изменить направление подвода на обратное</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="150"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="334"/>
      <source>Invert Lead-Out direction</source>
      <translation>Изменить направление отвода на обратное</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="156"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="341"/>
      <source>Move start point</source>
      <translation>Переместить начальную точку</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="162"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="348"/>
      <source>Move end point</source>
      <translation>Переместить конечную точку</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="114"/>
      <source>Perform plunges with G0</source>
      <translation>Выполнять заглубления командой G0</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="55"/>
      <source>Angle of ramp</source>
      <translation>Угол наклонного врезания</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="73"/>
      <source>Select ramping method.

Ramp Method 0: Helix like path.
Ramp Method 1: Ramp down at rampangle along the path and move backwards to the original plunge end point.
Ramp Method 2: Travel at start depth along the path and Ramp backwards at rampangle along the path to the original plunge end point.
Ramp Method 3: Ramp down along the path until traveled half of the Z distance, change direction and ramp backwards to the original plunge end point.
Ramp Method 4: Ramp down at rampangle along the path, continue with the original path, extend and close the path on the final loop</source>
      <translation>Выберите способ наклонного врезания.

Метод 0: траектория в виде винтовой линии.
Метод 1: наклонное врезание вдоль траектории под углом rampangle с возвратом к исходной конечной точке врезания.
Метод 2: движение вдоль траектории на начальной глубине и обратное наклонное врезание под углом rampangle до исходной конечной точки врезания.
Метод 3: наклонное врезание вдоль траектории до прохождения половины расстояния по Z, затем изменение направления и обратное наклонное врезание до исходной конечной точки.
Метод 4: наклонное врезание вдоль траектории под углом rampangle, продолжение исходной траектории, её продление и замыкание на последнем витке</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="93"/>
      <source>The depth where the ramp dressup is enabled.
Above this depth ramps are not generated, but motion commands are passed through as is.</source>
      <translation>Глубина включения модификатора наклонного врезания.
Выше этой глубины наклонные траектории не создаются, а команды перемещения остаются неизменными.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="99"/>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="185"/>
      <source>Calculate ramp angle from vertical plane</source>
      <translation>Вычислять угол наклона от вертикальной плоскости</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="82"/>
      <source>Should the dressup ignore motion commands above DressupStartDepth</source>
      <translation>Определяет, следует ли модификатору игнорировать команды перемещения выше DressupStartDepth</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="68"/>
      <source>The point file from the surface probing.</source>
      <translation>Файл точек измерения поверхности.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="75"/>
      <source>Deflection distance for arc interpolation</source>
      <translation>Допустимое отклонение при аппроксимации дуг</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="84"/>
      <source>break segments into smaller segments of this length.</source>
      <translation>Разбивать отрезки на более короткие отрезки заданной длины.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="296"/>
      <source>The G-code output file for this project</source>
      <translation>Выходной файл G-кода для этого проекта</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="302"/>
      <source>Select the Post Processor</source>
      <translation>Выберите пост процессор</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="311"/>
      <source>Arguments for the Post Processor (specific to the script)</source>
      <translation>Аргументы для постпроцессора (специфические для скрипта)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="317"/>
      <location filename="../../../Path/Main/Job.py" line="324"/>
      <source>Last Time the Job was post processed</source>
      <translation>Время последнего выполнения постпроцессора для задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="332"/>
      <source>An optional description for this job</source>
      <translation>Необязательное описание задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="338"/>
      <source>Job Cycle Time Estimation</source>
      <translation>Оценка времени рабочего цикла</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="348"/>
      <source>For computing Paths; smaller increases accuracy, but slows down computation</source>
      <translation>Параметр расчёта траекторий: уменьшение значения повышает точность, но замедляет вычисления</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="355"/>
      <source>Solid object to be used as stock.</source>
      <translation>Твердый объект для использования в качестве заготовки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="364"/>
      <source>Compound path of all operations in the order they are processed.</source>
      <translation>Составная траектория из всех операций в порядке их выполнения.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="371"/>
      <source>Select the Type of Job</source>
      <translation>Выберите тип работы</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="379"/>
      <location filename="../../../Path/Main/Job.py" line="848"/>
      <source>Split output into multiple G-code files</source>
      <translation>Разделить вывод на несколько gcode файлов</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="385"/>
      <location filename="../../../Path/Main/Job.py" line="839"/>
      <source>If multiple WCS, order the output this way</source>
      <translation>Если несколько WCS(рабочих координат), закажите вывод таким образом</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="391"/>
      <location filename="../../../Path/Main/Job.py" line="830"/>
      <source>The Work Coordinate Systems for the Job</source>
      <translation>Система рабочих координат для обработки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="397"/>
      <location filename="../../../Path/Main/Job.py" line="769"/>
      <location filename="../../../Path/Main/Job.py" line="778"/>
      <location filename="../../../Path/Main/Job.py" line="866"/>
      <source>The Machine for the Job</source>
      <translation>Станок для задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="406"/>
      <location filename="../../../Path/Main/Job.py" line="876"/>
      <source>JSON dict of postprocessor properties that override machine defaults for this job</source>
      <translation>Словарь JSON свойств постпроцессора, которые переопределяют настройки станка по умолчанию для этого задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="508"/>
      <source>Group of named work planes the Operations can share</source>
      <translation>Группа именованных рабочих плоскостей, доступных нескольким операциям</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="544"/>
      <source>SetupSheet holding the settings for this job</source>
      <translation>УстановочныйЛист содержащий настройки задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="563"/>
      <source>The base objects for all operations</source>
      <translation>Базовые объекты для всех операций</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="593"/>
      <source>Collection of all tool controllers for the job</source>
      <translation>Коллекция всех контроллеров инструментов для обработки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="653"/>
      <source>The links to models taken out of the Job, for when they are added back</source>
      <translation>Ссылки на модели, исключённые из задания, для их последующего возврата</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="811"/>
      <location filename="../../../Path/Op/Base.py" line="313"/>
      <location filename="../../../Path/Op/Base.py" line="672"/>
      <source>Operations Cycle Time Estimation</source>
      <translation>Оценка времени цикла операций</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="857"/>
      <source>Select the type of Job</source>
      <translation>Выберите тип обработки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="118"/>
      <source>The base object this stock is derived from</source>
      <translation>Базовый объект, из которого получена заготовка</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="127"/>
      <source>Extra allowance from part bound box in negative X-direction</source>
      <translation>Дополнительный припуск от габаритного параллелепипеда детали в отрицательном направлении X</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="136"/>
      <source>Extra allowance from part bound box in positive X-direction</source>
      <translation>Дополнительный припуск от габаритного параллелепипеда детали в положительном направлении X</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="145"/>
      <source>Extra allowance from part bound box in negative Y-direction</source>
      <translation>Дополнительный припуск от габаритного параллелепипеда детали в отрицательном направлении Y</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="154"/>
      <source>Extra allowance from part bound box in positive Y-direction</source>
      <translation>Дополнительный припуск от габаритного параллелепипеда детали в положительном направлении Y</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="163"/>
      <source>Extra allowance from part bound box in negative Z-direction</source>
      <translation>Дополнительный припуск от габаритного параллелепипеда детали в отрицательном направлении Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="172"/>
      <source>Extra allowance from part bound box in positive Z-direction</source>
      <translation>Дополнительный припуск от габаритного параллелепипеда детали в положительном направлении Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="266"/>
      <source>Length of this stock box</source>
      <translation>Длина этого бруса заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="272"/>
      <source>Width of this stock box</source>
      <translation>Ширина этого бруса заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="278"/>
      <source>Height of this stock box</source>
      <translation>Высота этого бруса заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="318"/>
      <source>Radius of this stock cylinder</source>
      <translation>Радиус этого цилиндра заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="324"/>
      <source>Height of this stock cylinder</source>
      <translation>Высота этого цилиндра заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="330"/>
      <location filename="../../../Path/Main/Stock.py" line="374"/>
      <source>Axis of this stock cylinder</source>
      <translation>Ось цилиндрической заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="387"/>
      <source>Internal representation of stock type</source>
      <translation>Внутреннее представление типа заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Fixture.py" line="39"/>
      <source>Fixture Offset Number</source>
      <translation>Номер отступа крепления</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Fixture.py" line="64"/>
      <location filename="../../../Path/Op/Base.py" line="287"/>
      <source>Make False, to prevent operation from generating code</source>
      <translation>Установите значение в False, чтобы предотвратить генерацию G-кода для операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1597"/>
      <source>Side of selected faces that tool should cut</source>
      <translation>Сторона выбранных граней, которую должен обрезать инструмент</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1606"/>
      <source>Type of adaptive operation</source>
      <translation>Тип адаптивной операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="171"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1624"/>
      <location filename="../../../Path/Op/Adaptive.py" line="2011"/>
      <location filename="../../../Path/Op/Helix.py" line="162"/>
      <source>Percent of cutter diameter to step over on each pass</source>
      <translation>Процент диаметра фрезы, который необходимо преодолеть при каждом проходе</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1633"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="564"/>
      <source>Lift distance for rapid moves</source>
      <translation>Расстояние подъема для быстрых перемещений</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1642"/>
      <source>Max length of keep tool down path compared to direct distance between points</source>
      <translation>Максимальное отношение длины связующей траектории без отвода инструмента к прямому расстоянию между точками</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1615"/>
      <source>Influences calculation performance vs stability and accuracy.

Larger values (further to the right) will calculate faster; smaller values (further to the left) will result in more accurate toolpaths.</source>
      <translation>Влияние на эффективность расчета против стабильности и точности.

Большие значения (кроме справа) будут вычисляться быстрее; меньшие значения (далее слева) позволят получить более точные пути инструментов.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1660"/>
      <source>Set how much stock to leave on the floor for the operation. This property is only used if the ModelAwareExperiment is enabled.</source>
      <translation>Установите, сколько припуска оставить на дне для операции. Это свойство используется только в том случае, если включен ModelAwareExperiment.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1669"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="584"/>
      <source>Force plunging into material inside and clearing towards the edges</source>
      <translation>Принудительное врезание внутри материала и выборка материала в направлении кромок</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1678"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="593"/>
      <source>To take a finishing profile path at the end</source>
      <translation>Выполнить чистовой проход по контуру в конце операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1685"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1695"/>
      <source>Stop processing</source>
      <translation>Остановить обработку</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1726"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="603"/>
      <source>The maximum allowable helix ramp entry angle (degrees)
Set to zero to disable limitation by ramp angle</source>
      <translation>Максимально допустимый угол винтового врезания (градусы)
Нулевое значение отключает ограничение по углу наклона</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1736"/>
      <location filename="../../../Path/Op/Helix.py" line="286"/>
      <location filename="../../../Path/Op/Helix.py" line="544"/>
      <source>The maximum allowable descent in a single revolution of the helix
Set to zero to disable limitation by pitch</source>
      <translation>Максимально допустимое заглубление за один оборот винтовой линии
Нулевое значение отключает ограничение по шагу</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1754"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1950"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="612"/>
      <source>Maximum (and nominal) helix entry diameter, as a percentage of the tool diameter</source>
      <translation>Максимальный (и номинальный) диаметр входа по спирали, в процентах от диаметра инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1763"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1959"/>
      <source>Minimum acceptable helix entry diameter, as a percentage of the tool diameter</source>
      <translation>Минимально допустимый диаметр входа по спирали, в процентах от диаметра инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1981"/>
      <source>The maximum allowable descent in a single revolution of the helix. Set to 0 to disable the pitch limit.</source>
      <translation>Максимальное допустимое заглубление за один оборот винтовой линии. Значение 0 отключает ограничение по шагу.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1705"/>
      <source>Internal input state</source>
      <translation>Внутреннее состояние входных данных</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1714"/>
      <source>Internal output state</source>
      <translation>Внутреннее состояние вывода</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1745"/>
      <source>Helix cone angle (degrees)</source>
      <translation>Угол конуса спирали (градусы)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1772"/>
      <location filename="../../../Path/Op/PocketShape.py" line="78"/>
      <source>Uses the outline of the base geometry.</source>
      <translation>Использует контур базовой геометрии.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1790"/>
      <source>Orders cuts by region instead of depth. This property is only used if the ModelAwareExperiment is enabled.</source>
      <translation>Упорядочивает проходы по областям, а не по глубине. Свойство используется только при включённом ModelAwareExperiment.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1805"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1931"/>
      <source>Enable the experimental model awareness feature to respect 3D geometry and prevent cutting under overhangs</source>
      <translation>Включает экспериментальный учёт трёхмерной геометрии модели для предотвращения обработки под нависающими элементами</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1909"/>
      <source>Orders cuts by region instead of depth.</source>
      <translation>Упорядочивает проходы по областям, а не по глубине.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Area.py" line="93"/>
      <location filename="../../../Path/Op/Area.py" line="144"/>
      <source>Split Arcs into discrete segments</source>
      <translation>Разделить дуги на дискретные сегменты</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="205"/>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="68"/>
      <source>The base geometry for this operation</source>
      <translation>Базовая геометрия для этой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="214"/>
      <source>Holds the calculated value for the StartDepth</source>
      <translation>Хранит вычисленное значение StartDepth</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="222"/>
      <source>Holds the calculated value for the FinalDepth</source>
      <translation>Хранит вычисленное значение FinalDepth</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="230"/>
      <source>Holds the diameter of the tool</source>
      <translation>Хранит диаметр инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="238"/>
      <source>Holds the max Z value of Stock</source>
      <translation>Хранит максимальное значение Z заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="245"/>
      <source>Holds the min Z value of Stock</source>
      <translation>Хранит минимальное значение Z заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="262"/>
      <source>Method collision detection to create optimal path between areas

Clearance Height: no collision detection, uses clearance height for rapid moves between areas
Retract Height: no collision detection, uses safe height for rapid moves between areas
Line of Sight: fastest - checks the path centerline
Tool Diameter: balanced - checks clearance using the tool diameter
Tool Shape: safest - checks clearance using the cross section of the tool shape</source>
      <translation>Способ обнаружения столкновений для построения оптимальной траектории между областями

Высота отвода: без проверки столкновений; перемещения на быстром ходу между областями выполняются на высоте отвода
Высота подъёма: без проверки столкновений; перемещения на быстром ходу между областями выполняются на безопасной высоте
Прямая видимость: самый быстрый способ — проверяется осевая линия траектории
Диаметр инструмента: компромиссный способ — зазор проверяется с учётом диаметра инструмента
Форма инструмента: наиболее безопасный способ — зазор проверяется с учётом поперечного сечения инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="275"/>
      <source>Distance for collision detection</source>
      <translation>Расстояние для обнаружения столкновений</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="295"/>
      <location filename="../../../Path/Op/Base.py" line="681"/>
      <source>Enable post processor to add block delete commands</source>
      <translation>Разрешить постпроцессору добавлять команды пропуска кадров</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="301"/>
      <source>An optional comment for this Operation</source>
      <translation>Необязательный комментарий для этой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="307"/>
      <source>User Assigned Label</source>
      <translation>Пользовательская Метка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="335"/>
      <source>Base locations for this operation</source>
      <translation>Базовое расположение для этой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="346"/>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="90"/>
      <source>The tool controller that will be used to calculate the path</source>
      <translation>Контроллер инструмента, который будет использоваться для расчета пути</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="355"/>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="96"/>
      <source>Coolant mode for this operation</source>
      <translation>Режим охлаждения для этой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="363"/>
      <source>Starting Depth of Tool- first cut depth in Z</source>
      <translation>Начальная глубина инструмента - первая глубина резания в Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="369"/>
      <source>Final Depth of Tool- lowest value in Z</source>
      <translation>Окончательная глубина инструмента - наименьшее значение в Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="383"/>
      <source>Starting Depth internal use only for derived values</source>
      <translation>Начальная глубина для внутреннего использования только для производных значений</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="394"/>
      <location filename="../../../Path/Op/Base.py" line="689"/>
      <source>Incremental Step Down of Tool</source>
      <translation>Наращиваемое погружение инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="402"/>
      <source>Maximum material removed on final pass.</source>
      <translation>Максимально количество материала снимаемое за последний проход.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="413"/>
      <source>The height needed to clear clamps and obstructions</source>
      <translation>Высота, необходимая для перемещения над зажимами и препятствиями</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="419"/>
      <source>Rapid Safety Height between locations.</source>
      <translation>Безопасная высота быстрого перемещения между позициями.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="427"/>
      <source>The start point of this path</source>
      <translation>Начальная точка этой траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="538"/>
      <source>The named work plane this operation works in, shared with other operations of the Job. Its local +Z is the tool axis. Empty means the Job&apos;s own XY, which is ordinary Z-up milling.</source>
      <translation>Именованная рабочая плоскость операции, доступная другим операциям задания. Её локальная ось +Z совпадает с осью инструмента. Пустое значение означает плоскость XY самого задания, то есть обычное фрезерование с осью Z вверх.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="223"/>
      <location filename="../../../Path/Op/Surface.py" line="418"/>
      <location filename="../../../Path/Op/Waterline.py" line="463"/>
      <location filename="../../../Path/Op/Base.py" line="433"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="544"/>
      <source>Make True, if specifying a Start Point</source>
      <translation>Установите True, если задана начальная точка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="441"/>
      <source>Lower limit of the turning diameter</source>
      <translation>Нижний предел диаметра токарной обработки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="447"/>
      <source>Upper limit of the turning diameter.</source>
      <translation>Верхний предел диаметра токарной обработки.</translation>
    </message>
    <message>
      <location filename="../../../CAMTests/TestTestPost.py" line="657"/>
      <location filename="../../../Path/Op/Base.py" line="652"/>
      <source>Coolant option for this operation</source>
      <translation>Опция охлаждения для этой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="87"/>
      <source>List of disabled features</source>
      <translation>Список исключённых элементов</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="94"/>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="312"/>
      <source>Manual or Automatic mode sorting of holes</source>
      <translation>Ручная или автоматическая сортировка отверстий</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="105"/>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="326"/>
      <source>Start point for automatic sorting (x,y used, z ignored)</source>
      <translation>Начальная точка для автоматической сортировки (используются x,y, z игнорируется)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="112"/>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="335"/>
      <source>Enable to use end point for automatic sorting</source>
      <translation>Включить использование конечной точки для автоматической сортировки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="121"/>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="347"/>
      <source>End point for automatic sorting (x,y used, z ignored)</source>
      <translation>Конечная точка для автоматической сортировки (используются x,y, z игнорируется)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="105"/>
      <source>The G-code to be inserted</source>
      <translation>Gcode будет вставлен</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="112"/>
      <location filename="../../../Path/Op/Custom.py" line="151"/>
      <source>Pass Custom G-code through Post Processor</source>
      <translation>Передавать пользовательский G-код постпроцессору</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="125"/>
      <source>The desired width of the chamfer</source>
      <translation>Желаемая ширина фаски</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="131"/>
      <source>The additional depth of the toolpath</source>
      <translation>Дополнительная глубина траектории инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="145"/>
      <source>Direction of toolpath</source>
      <translation>Направление траектории инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="152"/>
      <source>Side of base object</source>
      <translation>Сторона базового объекта</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="160"/>
      <source>The segment where the toolpath starts</source>
      <translation>Сегмент, где начинается траектория инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="137"/>
      <source>How to join chamfer segments</source>
      <translation>Как соединить сегменты фаски</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="108"/>
      <location filename="../../../Path/Op/Drilling.py" line="259"/>
      <source>Hole-making strategy (Drilling, Tapping, etc.)</source>
      <translation>Способ обработки отверстий (сверление, нарезание резьбы метчиком и т. д.)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="148"/>
      <location filename="../../../Path/Op/Drilling.py" line="288"/>
      <source>G73: small retracts to break the chip, instead of G83&apos;s full retract to clear it</source>
      <translation>G73: малые отводы для дробления стружки вместо полного отвода для её удаления, как в G83</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="158"/>
      <location filename="../../../Path/Op/Drilling.py" line="345"/>
      <source>Use G85 boring cycle with feed out</source>
      <translation>Использовать цикл растачивания G85 с отводом на рабочей подаче</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="181"/>
      <location filename="../../../Path/Op/Drilling.py" line="316"/>
      <source>R value: height the tool retracts to between pecks and at the end of each canned cycle.
Not the same as the job&apos;s Retract Height.</source>
      <translation>Значение R: высота отвода инструмента между шагами сверления и в конце каждого постоянного цикла.
Не совпадает с высотой отвода задания.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="206"/>
      <location filename="../../../Path/Op/Drilling.py" line="339"/>
      <source>G99: Between holes, retract only to Peck Retract
(or the operation Retract Height if not pecking)
instead of fully retracting like G98.
With Clearance Height or Retract Height collision avoidance, a Peck Retract
below Retract Height is overridden by a climb to Retract Height.</source>
      <translation>G99: между отверстиями отводить инструмент только до высоты отвода при прерывистом сверлении
(или до высоты отвода операции, если сверление непрерывное),
вместо полного отвода, как при G98.
При предотвращении столкновений по безопасной высоте или высоте отвода
отвод ниже высоты отвода заменяется подъёмом до высоты отвода.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="268"/>
      <source>Q value: incremental drill depth per peck before retracting to clear chips</source>
      <translation>Значение Q: глубина одного шага сверления перед отводом для удаления стружки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="278"/>
      <source>G73/G83: retract partially between passes to clear chips,
instead of drilling the full depth in one pass</source>
      <translation>G73/G83: частично отводить инструмент между проходами для удаления стружки,
вместо сверления на полную глубину за один проход</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="297"/>
      <source>P paramter: how long to pause at the bottom of each hole</source>
      <translation>Параметр P: длительность выдержки на дне каждого отверстия</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="306"/>
      <source>G82: pause at the bottom of each hole before retracting</source>
      <translation>G82: выдержка на дне каждого отверстия перед отводом</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="326"/>
      <source>How far past Final Depth to extend the cut, to fully clear the drill/tap tip&apos;s cone at the target depth</source>
      <translation>Дополнительная глубина резания сверх конечной глубины для полного прохождения конической вершины сверла или метчика на целевой глубине</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="110"/>
      <source>Enable dwell</source>
      <translation>Включить выдержку</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="119"/>
      <source>Calculate the tip length and subtract from final depth</source>
      <translation>Вычисляет длину вершины инструмента и вычитает её из конечной глубины</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="108"/>
      <location filename="../../../Path/Op/Vcarve.py" line="409"/>
      <source>Additional base objects to be engraved</source>
      <translation>Дополнительные базовые объекты для гравировки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="118"/>
      <source>The vertex index to start the toolpath from</source>
      <translation>Индекс вершины, с которой начинается траектория инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="125"/>
      <location filename="../../../Path/Op/Engrave.py" line="183"/>
      <source>Reverse milling direction</source>
      <translation>Инвертировать направление фрезерования</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="131"/>
      <location filename="../../../Path/Op/Engrave.py" line="190"/>
      <source>Set the cut pattern for the operation</source>
      <translation>Установить схему резания для операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="137"/>
      <location filename="../../../Path/Op/Engrave.py" line="201"/>
      <source>Approximate complex curves to arcs and lines</source>
      <translation>Аппроксимировать сложные кривые дугами и линиями</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="148"/>
      <location filename="../../../Path/Op/Engrave.py" line="213"/>
      <source>Order processing of the wires

Manual - Using order from selection without sorting
Automatic - Sorting wires by the nearest neighbour method, further improved with 2-opt</source>
      <translation>Порядок обработки контуров

Вручную - Использовать порядок из выбора без сортировки
Автоматически - Сортировать контуры методом ближайшего соседа, дополнительно улучшенным 2-opt</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="155"/>
      <location filename="../../../Path/Op/Engrave.py" line="221"/>
      <source>The start point for sorting</source>
      <translation>Начальная точка для сортировки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="161"/>
      <location filename="../../../Path/Op/Engrave.py" line="229"/>
      <source>The end point for sorting</source>
      <translation>Конечная точка для сортировки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="167"/>
      <location filename="../../../Path/Op/Engrave.py" line="237"/>
      <source>Use end point for sorting</source>
      <translation>Использовать конечную точку для сортировки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/FeatureExtension.py" line="478"/>
      <source>Default length of extensions.</source>
      <translation>Длина по умолчанию для расширений.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/FeatureExtension.py" line="485"/>
      <source>List of features to extend.</source>
      <translation>Список расширяемых элементов</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/FeatureExtension.py" line="495"/>
      <source>When enabled connected extension edges are combined to wires.</source>
      <translation>При включении соседние рёбра расширений объединяются в цепочки рёбер.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="135"/>
      <source>The direction of the circular cuts, ClockWise (CW) or CounterClockWise (CCW)</source>
      <translation>Направление круговых проходов, по часовой стрелке (CW) или против часовой стрелки (CCW)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="144"/>
      <source>Start cutting from the inside or outside</source>
      <translation>Начинать обработку изнутри или снаружи</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="153"/>
      <location filename="../../../Path/Op/Helix.py" line="571"/>
      <source>The direction of the circular cuts</source>
      <translation>Направление круговых проходов</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="174"/>
      <source>Set how much stock to leave on the inner wall for the operation.
Default inner radius for Internal profile is Tool radius, and can not be less than (-ToolRadius)
For External profile - profile radius</source>
      <translation>Установите, сколько припуска оставить на внутренней стенке для операции.
Радиус внутреннего профиля по умолчанию равен радиусу инструмента и не может быть меньше (-ToolRadius)
Для внешнего профиля - радиус профиля</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="183"/>
      <location filename="../../../Path/Op/Helix.py" line="420"/>
      <source>Set how much stock to leave on the outer wall for the operation.</source>
      <translation>Установите, сколько припуска оставить на внешней стенке для операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="192"/>
      <location filename="../../../Path/Op/Helix.py" line="475"/>
      <source>Cone angle of the Helix</source>
      <translation>Угол конуса винтовой линии</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="201"/>
      <location filename="../../../Path/Op/Helix.py" line="433"/>
      <source>Create only one Helix</source>
      <translation>Создать только одну винтовую траекторию</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="210"/>
      <location filename="../../../Path/Op/Helix.py" line="443"/>
      <source>Create spiral mill</source>
      <translation>Создать спиральное фрезерование</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="219"/>
      <location filename="../../../Path/Op/Helix.py" line="453"/>
      <source>Create finish full circle for helix</source>
      <translation>Добавить полный круговой чистовой проход после винтового прохода</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="228"/>
      <location filename="../../../Path/Op/Helix.py" line="464"/>
      <source>Create finish full circle for spiral</source>
      <translation>Добавить полный круговой чистовой проход после спирального прохода</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="237"/>
      <location filename="../../../Path/Op/Helix.py" line="485"/>
      <source>Side of profile on which create Path</source>
      <translation>Сторона контура, на которой строится траектория</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="246"/>
      <location filename="../../../Path/Op/Helix.py" line="496"/>
      <source>Move from wall while retract if there is free space</source>
      <translation>При отводе инструмента отступать от стенки, если имеется свободное пространство</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="255"/>
      <location filename="../../../Path/Op/Helix.py" line="507"/>
      <source>Override arcs feed rate to get constant tool cutting speed</source>
      <translation>Переопределить подачу на дугах для получения постоянной скорости резания инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="265"/>
      <location filename="../../../Path/Op/Helix.py" line="518"/>
      <source>Replace profiles diameter to get identical size of the holes
This value can not be less than tool diameter</source>
      <translation>Заменить диаметры контуров для получения отверстий одинакового размера
Значение не может быть меньше диаметра инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="276"/>
      <location filename="../../../Path/Op/Helix.py" line="530"/>
      <source>Determine position of the start and end point
Angle 0 means start and end points located along axis X
Set -1 to calculate optimal angle automatically</source>
      <translation>Определяет положение начальной и конечной точек
Угол 0 означает, что начальная и конечная точки расположены вдоль оси X
Установите -1 для автоматического вычисления оптимального угла</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="296"/>
      <location filename="../../../Path/Op/Helix.py" line="561"/>
      <source>The maximum allowable ramp entry angle
Set to zero to disable limitation by ramp angle</source>
      <translation>Максимально допустимый угол наклонного врезания
Нулевое значение отключает ограничение по углу наклона</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="305"/>
      <location filename="../../../Path/Op/Helix.py" line="589"/>
      <source>Allows to process cone helix from bottom to top</source>
      <translation>Позволяет выполнять обработку по конической винтовой линии снизу вверх</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="407"/>
      <source>Set how much stock to leave on the inner wall for the operation.
Default inner radius is Tool radius and can not be less than (-ToolRadius)
For External profile - profile radius</source>
      <translation>Установите, сколько припуска оставить на внутренней стенке для операции.
Радиус внутреннего профиля по умолчанию равен радиусу инструмента и не может быть меньше (-ToolRadius)
Для внешнего профиля - радиус профиля</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="108"/>
      <source>Shape to use for calculating Boundary</source>
      <translation>Форма, используемая для расчета границы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="116"/>
      <source>Clear edges of surface (Only applicable to BoundBox)</source>
      <translation>Обрабатывать кромки поверхности (только для BoundBox)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="123"/>
      <source>Exclude milling raised areas inside the face.</source>
      <translation>Исключить фрезеровку частей детали, приподнятых относительно выбранной поверхности.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="114"/>
      <location filename="../../../Path/Op/Pocket.py" line="67"/>
      <location filename="../../../Path/Op/Surface.py" line="240"/>
      <location filename="../../../Path/Op/Waterline.py" line="267"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="289"/>
      <source>Choose how to process multiple Base Geometry features.</source>
      <translation>Выберите способ обработки нескольких элементов базовой геометрии.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="78"/>
      <source>Use adaptive algorithm to eliminate excessive air milling above planar pocket top.</source>
      <translation>Использовать адаптивный алгоритм для сокращения холостых проходов над верхней границей плоского кармана.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="88"/>
      <source>Use adaptive algorithm to eliminate excessive air milling below planar pocket bottom.</source>
      <translation>Использовать адаптивный алгоритм для сокращения холостых проходов ниже дна плоского кармана.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="98"/>
      <source>Process the model and stock in an operation with no Base Geometry selected.</source>
      <translation>Обрабатывать модель и заготовку в операции, для которой не выбрана базовая геометрия.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="157"/>
      <source>Extra offset to apply to the operation. Direction is operation dependent.</source>
      <translation>Дополнительное смещение применяется к операции. Направление зависит от операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="163"/>
      <source>Start pocketing at center or boundary</source>
      <translation>Начинать обработку кармана из центра или от границ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="177"/>
      <source>Angle of the grid, line and zigzag patterns</source>
      <translation>Угол для схем сетки, линии и зигзага</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="212"/>
      <location filename="../../../Path/Op/PocketBase.py" line="359"/>
      <location filename="../../../Path/Op/Profile.py" line="213"/>
      <source>Order processing of the shapes
Automatic: uses nearest neighbour algorithm to sort shapes
Manual: uses order of shapes selection</source>
      <translation>Порядок обработки фигур
Автоматически: использует алгоритм ближайшего соседа для сортировки фигур
Вручную: использует порядок выбора фигур</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="221"/>
      <location filename="../../../Path/Op/PocketBase.py" line="337"/>
      <source>Force maximum stepover even if not all area is cleared. Without this flag set, the stepover may be reduced (for large stepover, &gt;50%) to ensure full area coverage.</source>
      <translation>Принудительно использовать максимальный поперечный шаг, даже если не вся область обработана. Без этого флага поперечный шаг может быть уменьшен (для больших шагов, &gt;50%) для обеспечения полного покрытия области.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="230"/>
      <location filename="../../../Path/Op/PocketBase.py" line="385"/>
      <location filename="../../../Path/Op/Profile.py" line="222"/>
      <source>Distance between roughing and finishing passes</source>
      <translation>Расстояние между черновым и чистовым проходами</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="240"/>
      <location filename="../../../Path/Op/PocketBase.py" line="408"/>
      <location filename="../../../Path/Op/Profile.py" line="250"/>
      <source>Adds an additional finishing pass that clears the stock left over from tool deflection</source>
      <translation>Добавляет дополнительный чистовой проход для снятия припуска, оставшегося из-за упругого прогиба инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="249"/>
      <location filename="../../../Path/Op/PocketBase.py" line="397"/>
      <source>Finishing pass will processing with one step down at final depth</source>
      <translation>Чистовой проход выполняется на конечной глубине за один шаг по Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="183"/>
      <source>Clearing pattern to use</source>
      <translation>Используемая схема выборки материала</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="201"/>
      <location filename="../../../Path/Op/PocketBase.py" line="327"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1781"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1898"/>
      <source>Skips machining regions that have already been cleared by previous operations.</source>
      <translation>Пропускает области, уже обработанные предыдущими операциями.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="55"/>
      <source>X offset between tool and probe</source>
      <translation>Смещение по X между инструментом и измерительным щупом</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="61"/>
      <source>Y offset between tool and probe</source>
      <translation>Смещение по Y между инструментом и измерительным щупом</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="67"/>
      <source>Number of points to probe in X-direction</source>
      <translation>Количество измеряемых точек по оси X</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="73"/>
      <source>Number of points to probe in Y-direction</source>
      <translation>Количество измеряемых точек по оси Y</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="81"/>
      <source>The output location for the probe data to be written</source>
      <translation>Путь к файлу для записи данных измерительного щупа</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="90"/>
      <location filename="../../../Path/Op/Probe.py" line="102"/>
      <source>Limit probe area by shape. Point should be inside shape at final depth</source>
      <translation>Ограничить область зондирования формой. Точка должна быть внутри формы на конечной глубине</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="148"/>
      <location filename="../../../Path/Op/Profile.py" line="105"/>
      <source>The direction that the toolpath should go around the part ClockWise (CW) or CounterClockWise (CCW)</source>
      <translation>Направление движения инструмента вокруг детали: ClockWise (CW) — по часовой стрелке или CounterClockWise (CCW) — против часовой стрелки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="123"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1651"/>
      <location filename="../../../Path/Op/RotarySurface.py" line="173"/>
      <source>Set how much stock to leave on the walls for the operation.</source>
      <translation>Установите, сколько припуска оставить на стенках для операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="132"/>
      <source>Profile holes as well as the outline.
Only with horizontal faces.</source>
      <translation>Обрабатывать по контуру отверстия и внешний контур.
Только для горизонтальных граней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="141"/>
      <source>Profile the outline.
Only with horizontal faces.</source>
      <translation>Обрабатывать внешний контур.
Только для горизонтальных граней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="150"/>
      <source>Profile round holes.
Only with horizontal faces.</source>
      <translation>Обрабатывать круглые отверстия по контуру.
Только для горизонтальных граней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="156"/>
      <source>Side of edge that tool should cut</source>
      <translation>Сторона грани, которую инструмент должен вырезать</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="164"/>
      <source>Make True, if using Cutter Radius Compensation</source>
      <translation>Установить в Истину, если используется компенсация радиуса инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="173"/>
      <source>The number of passes to do. If more than one, requires a non-zero value for Stepover</source>
      <translation>Количество проходов. Если проходов больше одного, значение Stepover должно быть ненулевым</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="182"/>
      <source>If doing multiple passes, the extra offset of each additional pass</source>
      <translation>Дополнительное смещение каждого следующего прохода при многопроходной обработке</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="193"/>
      <source>Override start point
Shoud be used only with Individually HandleMultipleFeaturesand disabled UseStartPoint</source>
      <translation>Переопределение начальной точки
Использовать только при значении Individually свойства HandleMultipleFeatures и отключённом UseStartPoint</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="231"/>
      <source>Finish pass will processing with one step down at final depth</source>
      <translation>Чистовой проход выполняется на конечной глубине за один шаг по Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="240"/>
      <source>Start multiple profile from edge or out of edge</source>
      <translation>Начинать многопроходную контурную обработку с ребра или за его пределами</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="128"/>
      <location filename="../../../Path/Op/Waterline.py" line="205"/>
      <source>Show the temporary path construction objects when module is in DEBUG mode.</source>
      <translation>Показать объекты построения временного пути обработки, когда модуль находится в режиме DEBUG.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="284"/>
      <location filename="../../../Path/Op/Waterline.py" line="329"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="335"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="344"/>
      <source>Set the geometric clearing pattern to use for the operation.</source>
      <translation>Задаёт геометрическую схему выборки материала для операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="319"/>
      <location filename="../../../Path/Op/Waterline.py" line="370"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="380"/>
      <source>Complete the operation in a single pass at depth, or multiple passes to final depth.</source>
      <translation>Завершите операцию за один проход на глубину или за несколько проходов до конечной глубины.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="120"/>
      <source>Show the temporary toolpath construction objects when module is in DEBUG mode.</source>
      <translation>Показывать временные объекты построения траектории инструмента, когда модуль находится в режиме отладки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="128"/>
      <source>Enter custom start point for slot toolpath.</source>
      <translation>Введите пользовательскую начальную точку траектории обработки паза.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="136"/>
      <source>Enter custom end point for slot toolpath.</source>
      <translation>Введите пользовательскую конечную точку траектории обработки паза.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="145"/>
      <source>Set the cut pattern for the operation.</source>
      <translation>Установить схему резания для операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="154"/>
      <source>Positive extends the beginning of the toolpath, negative shortens.</source>
      <translation>Положительное значение расширяет начало траектории, отрицательное — сокращает.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="163"/>
      <source>Positive extends the end of the toolpath, negative shortens.</source>
      <translation>Положительное значение расширяет конец траектории инструмента, отрицательное — укорачивает.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="172"/>
      <source>Choose the toolpath orientation with regard to the feature(s) selected.</source>
      <translation>Выберите ориентацию траектории инструмента в соответствии с выбранными элементами.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="181"/>
      <source>Choose what point to use on the first selected feature.</source>
      <translation>Выберите, какую точку использовать на первом выбранном объекте.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="190"/>
      <source>Choose what point to use on the second selected feature.</source>
      <translation>Выберите, какую точку использовать на втором выбранном объекте.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="199"/>
      <source>For arcs/circular edges, offset the radius for the toolpath.</source>
      <translation>Для дуг/круглых кромок сместите радиус траектории инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="208"/>
      <source>Enable to reverse the cut direction of the slot toolpath.</source>
      <translation>Включите, чтобы изменить направление резания траектории прорези.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="217"/>
      <source>The custom start point for the toolpath of this operation</source>
      <translation>Пользовательская начальная точка траектории этой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="412"/>
      <location filename="../../../Path/Op/Waterline.py" line="457"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="538"/>
      <source>The custom start point for the path of this operation</source>
      <translation>Пользовательская начальная точка пути этой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="137"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="212"/>
      <source>Smaller values yield a finer, more accurate mesh. Smaller values increase processing time a lot.</source>
      <translation>Меньшие значения дают более мелкую и точную сетку. Меньшие значения значительно увеличивают время обработки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="146"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="221"/>
      <source>Smaller values yield a finer, more accurate mesh. Smaller values do not increase processing time much.</source>
      <translation>Меньшие значения дают более мелкую и точную сетку. Меньшие значения не сильно увеличивают время обработки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="152"/>
      <location filename="../../../Path/Op/Surface.py" line="187"/>
      <source>Stop index(angle) for rotational scan</source>
      <translation>Индекс остановки (угол) для сканирования вращением</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="161"/>
      <source>Dropcutter lines are created parallel to this axis.</source>
      <translation>Линии обработки методом Dropcutter строятся параллельно этой оси.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="169"/>
      <source>Additional offset to the selected bounding box</source>
      <translation>Дополнительное смещение к выбранным габаритам детали</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="175"/>
      <source>The model will be rotated around this axis.</source>
      <translation>Модель будет вращаться вокруг этой оси.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="181"/>
      <source>Start index(angle) for rotational scan</source>
      <translation>Начальный индекс (угол) для сканирования вращением</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="196"/>
      <source>Planar: Flat, 3D surface scan.  Rotational: 4th-axis rotational scan.</source>
      <translation>Плоское: трёхмерное сканирование поверхности в плоском режиме. Вращательное: сканирование с вращением вокруг четвёртой оси.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="205"/>
      <location filename="../../../Path/Op/Waterline.py" line="232"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="271"/>
      <source>Avoid cutting the last &apos;N&apos; faces in the Base Geometry list of selected faces.</source>
      <translation>Исключить из обработки последние N граней списка выбранной базовой геометрии.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="213"/>
      <location filename="../../../Path/Op/Waterline.py" line="240"/>
      <source>Do not cut internal features on avoided faces.</source>
      <translation>Не обрабатывать внутренние элементы исключённых граней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="222"/>
      <location filename="../../../Path/Op/Waterline.py" line="249"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="307"/>
      <source>Positive values push the cutter toward, or beyond, the boundary. Negative values retract the cutter away from the boundary.</source>
      <translation>Положительные значения подталкивают фрезу к границе или за ее пределы. Отрицательные значения отводят фрезу от границы.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="231"/>
      <location filename="../../../Path/Op/Waterline.py" line="258"/>
      <source>If true, the cutter will remain inside the boundaries of the model or selected face(s).</source>
      <translation>При значении true фреза остаётся внутри границ модели или выбранных граней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="249"/>
      <location filename="../../../Path/Op/Waterline.py" line="276"/>
      <source>Positive values push the cutter toward, or into, the feature. Negative values retract the cutter away from the feature.</source>
      <translation>Положительные значения подталкивают фрезу к элементу или внутрь него. Отрицательные значения отводят фрезу от элемента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="258"/>
      <location filename="../../../Path/Op/Waterline.py" line="285"/>
      <source>Cut internal feature areas within a larger selected face.</source>
      <translation>Обрабатывать внутренние области элементов в пределах более крупной выбранной грани.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="266"/>
      <location filename="../../../Path/Op/Waterline.py" line="302"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="317"/>
      <source>Select the overall boundary for the operation.</source>
      <translation>Выберите общую границу операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="275"/>
      <location filename="../../../Path/Op/Waterline.py" line="320"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="326"/>
      <source>Set the direction for the cutting tool to engage the material: Climb (ClockWise) or Conventional (CounterClockWise)</source>
      <translation>Задаёт направление взаимодействия режущего инструмента с материалом: Climb — попутное (по часовой стрелке) или Conventional — встречное (против часовой стрелки).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="292"/>
      <location filename="../../../Path/Op/Waterline.py" line="337"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="353"/>
      <source>The yaw angle used for certain clearing patterns</source>
      <translation>Угол поворота некоторых схем выборки материала</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="301"/>
      <location filename="../../../Path/Op/Waterline.py" line="346"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="362"/>
      <source>Reverse the cut order of the stepover paths. For circular cut patterns, begin at the outside and work toward the center.</source>
      <translation>Меняет порядок выполнения проходов на обратный. При круговой схеме обработки проходы выполняются от периферии к центру.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="310"/>
      <location filename="../../../Path/Op/Waterline.py" line="355"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="371"/>
      <source>Set the Z-axis depth offset from the target surface.</source>
      <translation>Установите смещение глубины по оси Z от целевой поверхности.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="325"/>
      <location filename="../../../Path/Op/Waterline.py" line="376"/>
      <source>Set the start point for the cut pattern.</source>
      <translation>Задаёт начальную точку схемы обработки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="334"/>
      <location filename="../../../Path/Op/Waterline.py" line="385"/>
      <source>Choose location of the center point for starting the cut pattern.</source>
      <translation>Задаёт положение центра для начала обработки по выбранной схеме.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="340"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="298"/>
      <source>Profile the edges of the selection.</source>
      <translation>Обработать выделенные края.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="349"/>
      <location filename="../../../Path/Op/Waterline.py" line="394"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="243"/>
      <source>Set the sampling resolution. Smaller values quickly increase processing time.</source>
      <translation>Задаёт шаг дискретизации. Его уменьшение быстро увеличивает время расчёта.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="358"/>
      <location filename="../../../Path/Op/Waterline.py" line="412"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="389"/>
      <source>Set the stepover percentage, based on the tool&apos;s diameter.</source>
      <translation>Задаёт поперечный шаг в процентах от диаметра инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="367"/>
      <location filename="../../../Path/Op/Waterline.py" line="421"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="459"/>
      <source>Enable optimization of linear paths (co-linear points). Removes unnecessary co-linear points from G-code output.</source>
      <translation>Включает оптимизацию линейных траекторий. Удаляет лишние коллинеарные точки из выходного G-кода.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="376"/>
      <location filename="../../../Path/Op/Waterline.py" line="430"/>
      <source>Enable separate optimization of transitions between, and breaks within, each step over path.</source>
      <translation>Включает отдельную оптимизацию переходов между проходами и разрывов внутри каждого прохода.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="385"/>
      <source>Convert co-planar arcs to G2/G3 G-code commands for `Circular` and `CircularZigZag` cut patterns.</source>
      <translation>Преобразует компланарные дуги в команды G-кода G2/G3 для схем обработки Circular и CircularZigZag.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="394"/>
      <location filename="../../../Path/Op/Waterline.py" line="439"/>
      <source>Collinear and co-radial artifact gaps that are smaller than this threshold are closed in the path.</source>
      <translation>Разрывы между коллинеарными отрезками и дугами общего радиуса, размер которых меньше этого порога, устраняются в траектории.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="403"/>
      <location filename="../../../Path/Op/Waterline.py" line="448"/>
      <source>Feedback: three smallest gaps identified in the path geometry.</source>
      <translation>Результат диагностики: три наименьших разрыва, обнаруженных в геометрии траектории.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="355"/>
      <source>Set thread orientation</source>
      <translation>Задаёт направление резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="362"/>
      <source>Currently only internal</source>
      <translation>В настоящее время только внутренняя</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="369"/>
      <source>Defines which standard thread was chosen</source>
      <translation>Определяет, какая стандартная резьба была выбрана</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="375"/>
      <source>Set thread&apos;s major diameter</source>
      <translation>Задаёт наружный диаметр резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="381"/>
      <source>Set thread&apos;s minor diameter</source>
      <translation>Задаёт внутренний диаметр резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="387"/>
      <source>Set thread&apos;s pitch - used for metric threads</source>
      <translation>Установить шаг резьбы - используется для метрической резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="396"/>
      <source>Set thread&apos;s TPI (turns per inch) - used for imperial threads</source>
      <translation>Установите TPI резьбы (витков на дюйм) - используется для дюймовых резьб</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="405"/>
      <source>Override to control how loose or tight the threads are milled</source>
      <translation>Переопределяет параметр, регулирующий плотность посадки фрезеруемой резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="411"/>
      <source>Set how many passes are used to cut the thread</source>
      <translation>Установите, сколько проходов используется для обрезки резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="417"/>
      <source>Direction of thread cutting operation</source>
      <translation>Направление операции нарезания резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="426"/>
      <source>Set to True to get lead in and lead out arcs at the start and end of the thread cut</source>
      <translation>Установите True для построения дуг подвода и отвода в начале и конце нарезания резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="432"/>
      <source>Operation to clear the inside of the thread</source>
      <translation>Операция выборки материала внутри резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="419"/>
      <source>Optimize movements</source>
      <translation>Оптимизировать движения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="428"/>
      <source>Add finishing pass</source>
      <translation>Добавить чистовой проход</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="437"/>
      <source>Finishing pass Z offset</source>
      <translation>Смещение Z при чистовом проходе</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="448"/>
      <source>The deflection value for discretizing arcs</source>
      <translation>Допустимое отклонение при дискретизации дуг</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="458"/>
      <source>Cutoff for removing colinear segments (degrees). 
                        default=10.0.</source>
      <translation>Отсечка для удаления коллинеарных сегментов (градусы).
                         по умолчанию = 10.0.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="464"/>
      <source>Vcarve Tolerance</source>
      <translation>Допуск V-образного гравирования</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="214"/>
      <source>Smaller values yield a finer, more accurate the mesh. Smaller values increase processing time a lot.</source>
      <translation>Меньшие значения дают более мелкую и точную сетку. Меньшие значения значительно увеличивают время обработки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="223"/>
      <source>Smaller values yield a finer, more accurate the mesh. Smaller values do not increase processing time much.</source>
      <translation>Меньшие значения дают более мелкую и точную сетку. Меньшие значения не сильно увеличивают время обработки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="294"/>
      <source>Select the algorithm to use: OCL Dropcutter*, OCL Adaptive or Experimental (Not OCL based).</source>
      <translation>Выберите алгоритм для использования: OCL Dropcutter*, OCL Adaptive или Экспериментальный (не на основе OCL).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="403"/>
      <source>Set the minimum sampling resolution. Smaller values quickly increase processing time.</source>
      <translation>Задаёт минимальный шаг дискретизации. Его уменьшение быстро увеличивает время расчёта.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="311"/>
      <source>Set to clear last layer in a `Multi-pass` operation.</source>
      <translation>Устанавливается для обработки последнего слоя в операции `Multi-pass` (многопроходной).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="361"/>
      <source>Ignore outer waterlines above this height.</source>
      <translation>Игнорировать внешние контуры горизонтальных сечений выше этой высоты.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="49"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="78"/>
      <source>Pattern method</source>
      <translation>Способ построения массива</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="70"/>
      <source>The tool controller that will be used to calculate the toolpath
Should be identical for all base operations</source>
      <translation>Контроллер инструмента, который будет использоваться для расчета траектории
Должен быть одинаковым для всех базовых операций</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="86"/>
      <source>The number of copies in Linear1D and Polar pattern</source>
      <translation>Количество копий в линейном одномерном (Linear1D) и круговом (Polar) массиве</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="132"/>
      <source>Make copies in X direction before Y in Linear 2D pattern</source>
      <translation>В линейном двумерном массиве сначала создавать копии по X, затем по Y</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="141"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="301"/>
      <source>Start from farthest repeat</source>
      <translation>Начинать с самого удалённого экземпляра</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="153"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="315"/>
      <source>Define the offsets and angle of rotation for repeats from selected shapes

If selection without sub elements:
- shape contains only vertexes: create repeats for each vertex
- shape contains edges: create only one repeat (useful for imported nesting shapes)</source>
      <translation>Определяет смещения и углы поворота экземпляров по выбранным формам

При выборе без подэлементов:
- форма содержит только вершины: создать экземпляр для каждой вершины
- форма содержит рёбра: создать один экземпляр (полезно для импортированных контуров раскладки)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="162"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="329"/>
      <source>Define the base offsets and angle of rotation from selected shape</source>
      <translation>Определяет базовые смещения и угол поворота из выбранной фигуры</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="168"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="337"/>
      <source>Sorting mode</source>
      <translation>Режим сортировки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="182"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="272"/>
      <source>Use randomly offset</source>
      <translation>Использовать случайное смещение</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="194"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="265"/>
      <source>Max angle of rotation for jitter randomness</source>
      <translation>Максимальный случайный угол поворота</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="66"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="103"/>
      <source>The number of copies in X-direction in linear pattern</source>
      <translation>Количество копий по оси X в линейном массиве</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="74"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="111"/>
      <source>The number of copies in Y-direction in linear pattern</source>
      <translation>Количество копий по оси Y в линейном массиве</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="103"/>
      <source>Make copies in X-direction before Y in linear 2D pattern</source>
      <translation>В двумерном линейном массиве сначала создавать копии по X, затем по Y</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="109"/>
      <source>Percent of copies to randomly offset</source>
      <translation>Процент копий для случайного смещения</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="115"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="176"/>
      <source>Maximum random offset of copies</source>
      <translation>Максимальное случайное смещение копий</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="121"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="188"/>
      <source>Seed value for jitter randomness</source>
      <translation>Начальное значение генератора случайных смещений</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="55"/>
      <source>The toolpaths to array</source>
      <translation>Траектории инструмента для создания массива</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="58"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="95"/>
      <source>The spacing between the array copies in linear pattern</source>
      <translation>Расстояние между экземплярами линейного массива</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="80"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="117"/>
      <source>Total angle in polar pattern</source>
      <translation>Суммарный угол кругового массива</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="88"/>
      <source>The number of copies in linear 1D and polar pattern</source>
      <translation>Количество копий в одномерном линейном и круговом массивах</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="94"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="123"/>
      <source>The centre of rotation in polar pattern</source>
      <translation>Центр вращения кругового массива</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Copy.py" line="51"/>
      <source>The tool controller that will be used to calculate the toolpath</source>
      <translation>Контроллер инструмента, который будет использоваться для расчета траектории инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="62"/>
      <source>Make &apos;False&apos; to prevent operation from generating code</source>
      <translation>Установите &apos;False&apos;, чтобы предотвратить генерацию кода операцией</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="80"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="61"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="289"/>
      <source>Operations cycle time estimation</source>
      <translation>Оценка времени цикла операций</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="104"/>
      <source>Normal move feed rate</source>
      <translation>Скорость подачи для обычных перемещений</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="110"/>
      <source>Vertical only (step down) move feed rate</source>
      <translation>Рабочая подача при вертикальном заглублении</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="118"/>
      <source>Feed start position</source>
      <translation>Начальная позиция подачи</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="124"/>
      <source>Enable feed start position</source>
      <translation>Включить начальную позицию подачи</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="132"/>
      <source>Use absolute arc center mode (G90.1)</source>
      <translation>Использовать абсолютные координаты центров дуг (G90.1)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="148"/>
      <source>Arc drawing plane, corresponding to G17, G18 and G19.

If not &apos;None&apos;, the output wires will be transformed to align with the selected plane,
and the corresponding GCode will be inserted.

&apos;Auto&apos; means the plane is determined by the first encountered arc plane.
If the found plane does not align to any GCode plane, XY plane is used.

&apos;Variable&apos; means the arc plane can be changed during operation
to align to the arc encountered.</source>
      <translation>Плоскость рисования дуг, соответствующая G17, G18 и G19.

Если не &apos;None&apos;, выходные контуры будут преобразованы для выравнивания по выбранной плоскости,
и будет вставлен соответствующий G-код.

&apos;Auto&apos; означает, что плоскость определяется первой встреченной плоскостью дуги.
Если найденная плоскость не соответствует ни одной плоскости G-кода, используется плоскость XY.

&apos;Variable&apos; означает, что плоскость дуги может быть изменена во время операции
для выравнивания по встреченной дуге.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="159"/>
      <source>Break long curves into segments of this length.
One use case is for PCB autolevel,
so that more correction points can be inserted.</source>
      <translation>Разбивать длинные кривые на отрезки заданной длины.
Например, при автоматической коррекции высоты печатной платы
это позволяет добавить больше точек коррекции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="170"/>
      <source>Deflection for non circular curve discretization.

It also also used for discretizing circular wires,
when you &apos;Explode&apos; the shape for wire operations</source>
      <translation>Допустимое отклонение при дискретизации некруговых кривых.

Также используется при дискретизации круговых контуров,
если форма разделяется командой «Разбить» для операций с контурами.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="181"/>
      <source>Minimum distance for the generated new wires.
Wires maybe broken if the algorithm see fits.

Set zero to disable wire breaking.</source>
      <translation>Минимальное расстояние для сгенерированных новых контуров.
Контуры могут быть разбиты, если алгоритм сочтет это целесообразным.

Установите ноль, чтобы отключить разбиение контуров.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="195"/>
      <source>Enforce loop orientation.

&apos;Normal&apos; means CCW for outer wires when looking against
the positive axis direction and CW for inner wires.

&apos;Reversed&apos; means the other way round.</source>
      <translation>Принудительная ориентация контуров.

&apos;Normal&apos; означает против часовой стрелки для внешних контуров при взгляде против
направления положительной оси и по часовой стрелке для внутренних контуров.

&apos;Reversed&apos; означает наоборот.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="201"/>
      <source>Enforce open path direction</source>
      <translation>Принудительно задавать направление незамкнутой траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="211"/>
      <source>Invert direction on each step down.
Only if &apos;HandleMultipleFeatures&apos; is &apos;Individually&apos;.</source>
      <translation>Менять направление на каждом шаге по глубине.
Только при значении Individually свойства HandleMultipleFeatures.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="222"/>
      <source>If two wire&apos;s end points are separated within this threshold,
they are consider as connected.
You may want to set this to the tool diameter to keep the tool down.</source>
      <translation>Если расстояние между конечными точками двух контуров не превышает этот порог,
контуры считаются соединёнными.
Чтобы не отводить инструмент, можно задать значение, равное его диаметру.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="228"/>
      <source>Add move to Clearanc Height Out in the end</source>
      <translation>Добавить в конце перемещение на высоту отвода</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="234"/>
      <source>Tool retraction axis</source>
      <translation>Ось отвода инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="242"/>
      <source>Choose how to process multiple Base Geometry features</source>
      <translation>Выберите способ обработки нескольких элементов базовой геометрии</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="248"/>
      <source>Parameters of Path.fromShapes(**params)</source>
      <translation>Параметры Path.fromShapes(**params)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="268"/>
      <source>Wire sorting mode to optimize travel distance.

&apos;2D5&apos; explode shapes into wires, and groups the shapes by its plane.
The &apos;start&apos; position chooses the first plane to start.
The algorithm will then sort within the plane and then move on to the next nearest plane.

&apos;3D&apos; makes no assumption of planarity. The sorting is done across 3D space.

&apos;Greedy&apos; like &apos;2D5&apos; but will try to minimize travel by searching for nearest path below the current milling layer.
The path in lower layer is only selected if the moving distance is within the value given in &apos;threshold&apos;.</source>
      <translation>Режим сортировки контуров для оптимизации пути перемещения.

&apos;2D5&apos; разбивает фигуры на контуры и группирует фигуры по их плоскости.
Позиция &apos;start&apos; выбирает первую плоскость для старта.
Затем алгоритм сортирует внутри плоскости и переходит к следующей ближайшей плоскости.

&apos;3D&apos; не предполагает планарности. Сортировка выполняется в трехмерном пространстве.

&apos;Greedy&apos; подобен &apos;2D5&apos;, но пытается минимизировать перемещение, ища ближайший путь ниже текущего слоя фрезерования.
Путь в нижнем слое выбирается только в том случае, если расстояние перемещения находится в пределах значения, заданного в &apos;threshold&apos;.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="278"/>
      <source>Controls vertex sampling on wire for nearest point searching.
The sampling is dong using OCC GCPnts_UniformAbscissa.</source>
      <translation>Управляет дискретизацией контура для поиска ближайшей точки.
Дискретизация выполняется с помощью OCC GCPnts_UniformAbscissa.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="286"/>
      <source>Nearest k sampling vertices are considered during sorting</source>
      <translation>При сортировке рассматриваются k ближайших вершин выборки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="297"/>
      <source>If true, each motion GCode will contain full coordinate and feedrate</source>
      <translation>При значении true каждая команда перемещения G-кода содержит все координаты и значение подачи</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="309"/>
      <source>Emit preambles G90.1 G17 G18 G19

Note that emitting preambles between moves breaks some dressups
and prevents path optimization on some controllers</source>
      <translation>Выводить предварительные команды G90.1 G17 G18 G19

Вывод предварительных команд между перемещениями нарушает работу некоторых модификаторов
и препятствует оптимизации траектории на некоторых контроллерах</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="317"/>
      <source>Start depth with step depth.</source>
      <translation>Начальная глубина с глубиной шага.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="323"/>
      <source>Incremental Step Down of Tool.</source>
      <translation>Шаг заглубления инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="332"/>
      <source>Retraction

Tool retraction absolute coordinate along retraction axis</source>
      <translation>Отвод

Абсолютная координата отвода инструмента вдоль оси отвода</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="341"/>
      <source>Clearance height in the end</source>
      <translation>Высота отвода в конце</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="352"/>
      <source>Resume Height

When return from last retraction,
this gives the pause of the next move</source>
      <translation>Высота возобновления

При возврате после последнего подъема,
это задает паузу перед следующим перемещением</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Comment.py" line="42"/>
      <source>Comment or note for CNC program</source>
      <translation>Комментарий или Примечание для управляющей программы</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="306"/>
      <source>The unique ID of the tool shape (.fcstd)</source>
      <translation>Уникальный идентификатор формы инструмента (.fcstd)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="316"/>
      <source>The tool shape type</source>
      <translation>Тип формы инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="329"/>
      <source>The parametrized body representing the tool bit</source>
      <translation>Параметры, определяющие форму и размеры инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="336"/>
      <source>The unique ID of the toolbit</source>
      <translation>Уникальный идентификатор инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="353"/>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="862"/>
      <source>Measurement units for the tool bit</source>
      <translation>Единицы измерения для режущего инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="371"/>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="898"/>
      <source>Tool material</source>
      <translation>Материал инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="838"/>
      <source>Custom property from shape: {name}</source>
      <translation>Пользовательское свойство из формы: {name}</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="145"/>
      <source>The active tool</source>
      <translation>Установленный инструмент обработки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="152"/>
      <source>The speed of the cutting spindle in RPM</source>
      <translation>Скорость вращения шпинделя в об./мин</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="158"/>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="362"/>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="879"/>
      <source>Direction of spindle rotation</source>
      <translation>Направление вращения шпинделя</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="164"/>
      <source>Feed rate for vertical moves in Z</source>
      <translation>Скорость подачи для вертикальных перемещений по оси Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="170"/>
      <source>Feed rate for horizontal moves</source>
      <translation>Скорость подачи для горизонтальных перемещений</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="176"/>
      <source>Rapid rate for vertical moves in Z</source>
      <translation>Скорость подачи для вертикальных перемещений по оси Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="182"/>
      <source>Rapid rate for horizontal moves</source>
      <translation>Скорость подачи для горизонтальных перемещений</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="189"/>
      <location filename="../../../Path/Tool/Controller.py" line="285"/>
      <source>Feed rate for ramp moves</source>
      <translation>Скорость подачи для наклонных перемещений</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="200"/>
      <location filename="../../../Path/Tool/Controller.py" line="319"/>
      <source>Feed rate used when the tool is not engaged in material, but is also not retracted</source>
      <translation>Рабочая подача при перемещении инструмента вне материала без отвода</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="207"/>
      <location filename="../../../Path/Tool/Controller.py" line="296"/>
      <source>Feed rate for lead-in moves</source>
      <translation>Рабочая подача при подводе инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="215"/>
      <location filename="../../../Path/Tool/Controller.py" line="306"/>
      <source>Feed rate for lead-out moves</source>
      <translation>Рабочая подача при отводе инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="464"/>
      <source>The tool used by this controller</source>
      <translation>Инструмент обработки, используемый этим контроллером</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Copy.py" line="42"/>
      <source>The toolpath to be copied</source>
      <translation>Траектория инструмента, которую нужно скопировать</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="104"/>
      <source>The time to dwell at bottom of tapping cycle</source>
      <translation>Время выдержки в нижней точке цикла нарезания резьбы метчиком</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="125"/>
      <source>Controls how tool retracts Default=G98</source>
      <translation>Определяет способ отвода инструмента. По умолчанию — G98</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="134"/>
      <source>The height where feed starts and height during retract tool when path is finished while in a peck operation</source>
      <translation>Высота начала рабочей подачи и высота отвода инструмента в конце траектории при прерывистом сверлении</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="140"/>
      <source>How far the tap depth is extended</source>
      <translation>Величина дополнительного заглубления метчика</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="74"/>
      <source>An optional comment for this operation</source>
      <translation>Необязательный комментарий для этой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Stop.py" line="41"/>
      <source>Add an optional or mandatory stop to the program</source>
      <translation>Добавить необязательный или обязательный останов в программу</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/mixins/cutting.py" line="40"/>
      <source>Chipload per tooth</source>
      <translation>Подача на зуб</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Workplane.py" line="180"/>
      <source>Work coordinate system (G54-G59.9, G54.1 Pn) selected while operations on this plane run. Empty: the Job&apos;s own fixture.</source>
      <translation>Рабочая система координат (G54-G59.9, G54.1 Pn), выбираемая при выполнении операций в этой плоскости. Пустое значение: система координат самого задания.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="44"/>
      <source>The base path</source>
      <translation>Базовая траектория</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="50"/>
      <source>Distance between passes</source>
      <translation>Расстояние между проходами</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="59"/>
      <source>Use drilling cycles instead of G1 moves</source>
      <translation>Использовать циклы сверления вместо перемещений G1</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="67"/>
      <source>Use chipbreaking
Can be used only if Peck Depth not a zero</source>
      <translation>Использовать дробление стружки
Доступно только при ненулевой глубине шага сверления</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="77"/>
      <source>Incremental Drill depth before retracting to clear chips
Set 0 to disable pecking</source>
      <translation>Глубина шага сверления перед отводом для удаления стружки
Задайте 0, чтобы отключить прерывистое сверление</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="83"/>
      <source>R value: height the tool retracts between pecks</source>
      <translation>Значение R: высота отвода инструмента между шагами сверления</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="94"/>
      <source>The time to dwell between peck cycles
Set 0 to disable dwell
Can be used only if Peck Depth is zero</source>
      <translation>Длительность выдержки между циклами сверления
Задайте 0, чтобы отключить выдержку
Доступно только при нулевой глубине шага сверления</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="42"/>
      <source>The base path for mirroring</source>
      <translation>Базовая траектория для зеркального отражения</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="48"/>
      <source>The mirroring axis</source>
      <translation>Ось зеркального отражения</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="54"/>
      <source>Offset for the mirroring axis </source>
      <translation>Смещение для оси зеркального отражения</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="60"/>
      <source>Mirroring at the center of base model</source>
      <translation>Зеркальное отражение относительно центра базовой модели</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="66"/>
      <source>Add path from base operation</source>
      <translation>Добавить траекторию из базовой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="72"/>
      <source>Center point of selected shape defines offset</source>
      <translation>Смещение определяет центральная точка выбранной фигуры</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="134"/>
      <source>Set the cut mode for the operation.</source>
      <translation>Установить режим резания для операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="143"/>
      <source>Set the clearing pattern for the operation.</source>
      <translation>Установить схему обработки для операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="152"/>
      <source>Set the angle for the operation.</source>
      <translation>Установить угол для операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="161"/>
      <source>Set the stepover percentage of tool diameter.</source>
      <translation>Установить процент поперечного шага от диаметра инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="170"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1920"/>
      <source>Set how much stock to leave on the floor for the operation.</source>
      <translation>Установите, сколько припуска оставить на дне для операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="179"/>
      <source>Distance to extend cuts beyond polygon boundary for tool disengagement.</source>
      <translation>Величина удлинения проходов за границу многоугольника для выхода инструмента из материала.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="188"/>
      <source>Extends the boundary in both direction.</source>
      <translation>Расширяет границу в обоих направлениях.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="197"/>
      <source>Reverse the cutting direction for the selected pattern.</source>
      <translation>Инвертировать направление резания для выбранной схемы.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketShape.py" line="90"/>
      <source>Close open area formed by edges or vertical faces by straight line.</source>
      <translation>Замкнуть открытую область, образованную ребрами или вертикальными гранями, прямой линией.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1438"/>
      <source>Reverse the cut direction (enters at the deep end).</source>
      <translation>Обратить направление резания (врезание с глубокого конца).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1447"/>
      <source>Set the stock to leave in the axial (depth) direction.</source>
      <translation>Задать припуск в осевом направлении (по глубине).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1458"/>
      <source>Pull the path end back by the tool radius when the flute terminates at depth (blind end). Has no effect when the path ramps back up to stock surface.</source>
      <translation>Смещает конец траектории назад на радиус инструмента, если канавка заканчивается на глубине (глухой конец). Не влияет на траекторию, выходящую по наклонному участку на поверхность заготовки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1470"/>
      <source>Merge connected edges that meet tangent-continuously (collinear lines or smoothly-joined curves) into a single flute path. When off, every selected edge is its own independent flute path regardless of tangency.</source>
      <translation>Объединяет соединённые рёбра с непрерывной касательной (коллинеарные отрезки или плавно сопряжённые кривые) в единую траекторию обработки канавки. Если отключено, каждое выбранное ребро имеет независимую траекторию вне зависимости от касания.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1483"/>
      <source>Base geometry entries (stored as &apos;ObjectName.SubName&apos;) whose individual edge direction is force-reversed before path generation, regardless of how it was drawn. Set from the checkboxes on the Base Geometry list. Independent of FlipStart2D, which reverses the whole result at the end.</source>
      <translation>Элементы базовой геометрии (хранятся как &apos;ObjectName.SubName&apos;), направление отдельных рёбер которых принудительно обращается перед построением траектории независимо от их исходного направления. Задаётся флажками списка базовой геометрии. Не зависит от FlipStart2D, обращающего весь результат в конце.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1494"/>
      <source>Z profile applied when a flat (2D) wire is selected: RampFull ramps the full length; RampStart ramps only the entry; RampStartEnd ramps both entry and exit.</source>
      <translation>Профиль по Z для выбранного плоского (2D) контура: RampFull — наклонное врезание по всей длине; RampStart — только на входе; RampStartEnd — на входе и выходе.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1507"/>
      <source>Shape of the Z ramp on 2D wires: Linear is a straight plunge; S-Curve eases at both ends; Smooth is tangent to the floor with an angled entry; Fillet rounds tangentially into the floor.</source>
      <translation>Форма наклонного участка по Z на 2D-контурах: Linear — прямолинейное врезание; S-Curve — плавный переход с обоих концов; Smooth — касательное сопряжение с дном при входе под углом; Fillet — касательное скругление перехода к дну.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1518"/>
      <source>Reverse which end of the flat wire is treated as the entry point for the 2D ramp profile.</source>
      <translation>Меняет конец плоского контура, считающийся точкой входа для 2D-профиля наклонного врезания.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1529"/>
      <source>Whether Ramp Length or Ramp % defines the ramp size on 2D wires. Only the selected one is used; they are independent (not converted into each other).</source>
      <translation>Определяет, задаётся ли размер наклонного участка на 2D-контурах длиной или процентом. Используется только выбранное значение; значения независимы и не преобразуются друг в друга.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1541"/>
      <source>Length of each ramp segment in mm (2D wires only). Used when Ramp Length Type is Length.</source>
      <translation>Длина каждого наклонного участка в мм (только для 2D-контуров). Используется при способе задания длины Length.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1554"/>
      <source>Ramp size as a percentage of each wire&apos;s own length (2D wires only). Used when Ramp Length Type is Percent; applied independently to every selected wire. Capped at 50% for Ramp Start End, since each side already ramps that fraction independently -- beyond 50% the two ramps would overlap.</source>
      <translation>Размер наклонного участка в процентах от длины соответствующего контура (только для 2D-контуров). Используется при способе задания длины Percent; применяется независимо к каждому выбранному контуру. Для Ramp Start End ограничен 50%, поскольку наклонные участки с обоих концов занимают эту долю независимо; при значении более 50% они перекрылись бы.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1568"/>
      <source>How roughing passes are distributed across step-down depths. Constant Angle: same ramp slope every pass — entry point walks, path shortens (lower peak chip load). Variable Angle: full path length every pass — angle steepens each depth (uniform XY engagement, longer cycle time).</source>
      <translation>Способ распределения черновых проходов по глубине. Constant Angle: одинаковый угол врезания во всех проходах — точка входа смещается, траектория сокращается (меньшая пиковая нагрузка на режущую кромку). Variable Angle: полная длина траектории во всех проходах — угол увеличивается с глубиной (равномерное зацепление в XY, более длительный цикл).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="127"/>
      <source>Axial start position along the rotary axis.</source>
      <translation>Осевая начальная позиция вдоль оси вращения.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="135"/>
      <source>Axial stop position along the rotary axis.</source>
      <translation>Осевая конечная позиция вдоль оси вращения.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="141"/>
      <source>Angular start position (degrees).</source>
      <translation>Угловая начальная позиция (градусы).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="147"/>
      <source>Angular stop position (degrees).</source>
      <translation>Угловая конечная позиция (градусы).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="156"/>
      <source>Axial advance per full revolution of the rotary axis (spiral pitch).</source>
      <translation>Осевое перемещение за полный оборот поворотной оси (шаг винтовой линии).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="165"/>
      <source>Angular spacing between sampled toolpath points (degrees).</source>
      <translation>Угловой шаг между точками выборки траектории (градусы).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="181"/>
      <source>Climb or Conventional cutting direction.</source>
      <translation>Направление попутного или встречного резания.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="190"/>
      <source>Toolpath pattern. Supports Spiral, Parallel, Rings.</source>
      <translation>Схема траектории. Поддерживает Спираль, Параллельную, Кольца.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="196"/>
      <source>Feed-rate strategy.</source>
      <translation>Стратегия подачи.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="207"/>
      <source>Effective feed clamp (mm/min); used to handle the centerline singularity as r approaches zero. 0 means fall back to the tool controller rapid rate.</source>
      <translation>Ограничение эффективной подачи (мм/мин) для устранения особенности расчёта на оси вращения при приближении r к нулю. Значение 0 означает использование скорости быстрого хода контроллера инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="217"/>
      <source>If true and Base is populated, restrict the toolpath to the projected (axial, angular) extents of selected faces.</source>
      <translation>Если true и Base заполнен, ограничить траекторию инструмента спроецированными (осевыми, угловыми) границами выбранных граней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="226"/>
      <source>Tessellation linear deflection. Smaller = finer mesh.</source>
      <translation>Линейное отклонение при построении полигональной сетки. Меньшее значение даёт более мелкую сетку.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="235"/>
      <source>Tessellation angular deflection. Smaller = finer mesh.</source>
      <translation>Угловое отклонение при построении полигональной сетки. Меньшее значение даёт более мелкую сетку.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="202"/>
      <source>Select the 3D surfacing strategy: Surface Scan for projection-based finishing, Waterline for constant-Z contours, or Z-Level Hybrid for non-OCL fallback.</source>
      <translation>Выберите стратегию 3D-обработки поверхностей: Surface Scan — чистовая обработка с проецированием; Waterline — контуры на постоянной высоте Z; Z-Level Hybrid — резервный метод без OCL.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="234"/>
      <source>Mesh simplification level (1-7): 1=No reduction, 7=Fastest processing. Aggressively reduces triangle count on flat surfaces to speed up calculation, while safely preserving walls, fillets, and sharp edges. (Note: Requires the &apos;pyvista&apos; Python library to be installed).</source>
      <translation>Степень упрощения сетки (1–7): 1 — без упрощения, 7 — максимальная скорость обработки. Значительно уменьшает число треугольников на плоских поверхностях для ускорения расчёта, сохраняя стенки, скругления и острые рёбра. (Примечание: требуется установить библиотеку Python &apos;pyvista&apos;).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="252"/>
      <source>Set the minimum sampling resolution for Adaptive Sampling.</source>
      <translation>Задать минимальное разрешение адаптивной дискретизации.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="261"/>
      <source>Dynamically adjusts sampling density in high-curvature areas.</source>
      <translation>Динамически изменяет плотность дискретизации в областях с большой кривизной.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="280"/>
      <source>Allows the tool to overlap into the avoided area (For positive values only).</source>
      <translation>Позволяет инструменту заходить в исключаемую область (только для положительных значений).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="398"/>
      <source>Choose the center point for radial patterns.</source>
      <translation>Выберите центр радиальной схемы обработки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="407"/>
      <source>A custom center point for radial patterns.</source>
      <translation>Пользовательская центральная точка радиальной схемы обработки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="416"/>
      <source>Number of sub-slices for 3D tool compensation.</source>
      <translation>Число дополнительных сечений для 3D-коррекции инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="425"/>
      <source>Material to leave on the part in the XY plane.</source>
      <translation>Припуск на детали в плоскости XY.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="434"/>
      <source>Clears only detected horizontal floors.</source>
      <translation>Обрабатывает только обнаруженные горизонтальные донные поверхности.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="440"/>
      <source>Ignore outer waterlines.</source>
      <translation>Игнорировать внешние контуры постоянной высоты.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="449"/>
      <source>Selected vertical face(s) in the &apos;Base Geometry&apos; will be filled/capped.</source>
      <translation>Выбранные вертикальные грани в разделе &apos;Базовая геометрия&apos; будут заполнены или закрыты.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="469"/>
      <source>Can drastically decrease processing time from 5% to 150% based on certain criteria.Still in Beta phase - disable if you experience issues.</source>
      <translation>Может значительно сократить время расчёта на 5–150% в зависимости от условий. Функция всё ещё находится на этапе бета-тестирования — отключите её при возникновении проблем.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="478"/>
      <source>Keep tool down during short transitions instead of retracting to safe height.</source>
      <translation>Не поднимать инструмент при коротких переходах вместо отвода на безопасную высоту.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="488"/>
      <source>Max transition length for keeping the tool down, as a multiple of the tool diameter (e.g. 2.0 = twice the tool diameter).</source>
      <translation>Максимальная длина перехода без подъёма инструмента, кратная его диаметру (например, 2.0 — два диаметра инструмента).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="499"/>
      <source>Enable smart lead-in and lead-out moves for the Surface Scan strategy. Disables Keep Tool Down automatically when  is active.</source>
      <translation>Включить интеллектуальные движения подвода и отвода для стратегии Surface Scan. При активации автоматически отключает режим перехода без подъёма инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="509"/>
      <source>Lead-in and lead-out feed rate as a percentage of the horizontal feed rate. 100% means full feed rate.</source>
      <translation>Подача при подводе и отводе в процентах от горизонтальной подачи. 100% соответствует полной подаче.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="518"/>
      <source>Vertical lift distance applied to the lead-in / lead-out.</source>
      <translation>Расстояние вертикального подъёма при подводе и отводе.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="528"/>
      <source>Increases the horizontal feed rate at the top of the cut as a percentage (0% disables the boost).</source>
      <translation>Увеличивает горизонтальную подачу в верхней части реза на заданный процент (0% отключает увеличение).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="555"/>
      <source>Influences calculation performance vs stability and accuracy.
Larger values will calculate faster; Smaller values will result in more accurate toolpaths.</source>
      <translation>Влияет на соотношение производительности расчёта, устойчивости и точности.
Большие значения ускоряют расчёт; меньшие позволяют получить более точные траектории.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="575"/>
      <source>Max length of a keep-tool-down linking path as a multiple of the direct distance between its end points (e.g. 3.0). Not related to tool diameter. Longer links retract to clearance height.</source>
      <translation>Максимальная длина соединительной траектории без подъёма инструмента, кратная расстоянию по прямой между её концами (например, 3.0). Не зависит от диаметра инструмента. При более длинных переходах выполняется отвод на безопасную высоту.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="622"/>
      <source>WARNING: Disabling this allows the Adaptive2d algorithm to roam outside the stock boundary on open pockets. This can cause erratic plunges, unpredictable toolpaths, and machine crashes! Proceed with extreme caution.</source>
      <translation>ВНИМАНИЕ: отключение позволяет алгоритму Adaptive2d выходить за границы заготовки при обработке открытых карманов. Это может привести к непредсказуемым врезаниям и траекториям, а также к столкновениям на станке! Соблюдайте крайнюю осторожность.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Drilling.py" line="244"/>
      <source>Apply G99 retraction: only retract to StartDepth between holes in this operation</source>
      <translation>Применить отвод G99: между отверстиями этой операции инструмент отводится только до StartDepth</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="74"/>
      <source>Hint indicating which op category this TC is intended for</source>
      <translation>Подсказка, для какой категории операций предназначен этот контроллер инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="86"/>
      <source>Per-field provenance: which source set HorizFeed/VertFeed/SpindleSpeed</source>
      <translation>Источник для каждого поля: какой источник установил HorizFeed/VertFeed/SpindleSpeed</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/FeedsSpeeds/presets.py" line="104"/>
      <source>JSON-encoded list of feeds &amp; speeds presets</source>
      <translation>Список предустановок подач и скоростей в формате JSON</translation>
    </message>
  </context>
  <context>
    <name>PathJob</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary.py" line="162"/>
      <source>Unsupported stock object %s</source>
      <translation>Неподдерживаемый объект заготовки %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary.py" line="178"/>
      <source>Unsupported stock type %s (%d)</source>
      <translation>Неподдерживаемый тип заготовки %s (%d)</translation>
    </message>
  </context>
  <context>
    <name>PathStock</name>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="90"/>
      <source>Invalid base object %s - no shape found</source>
      <translation>Недопустимый базовый объект %s - фигура не найдена</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="106"/>
      <source>Stock Material property is deprecated. Removing the Material property. Please use native material system to assign a ShapeMaterial</source>
      <translation>Свойство Stock Material устарело. Удаление свойства Material. Пожалуйста, используйте собственную систему материалов для назначения ShapeMaterial</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="223"/>
      <source>Stock length can not be zero or negative. Used length %s mm</source>
      <translation>Длина заготовки не может быть нулевой или отрицательной. Использована длина %s мм</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="233"/>
      <source>Stock width can not be zero or negative. Used width %s mm</source>
      <translation>Ширина заготовки не может быть нулевой или отрицательной. Использована ширина %s мм</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="243"/>
      <source>Stock height can not be zero or negative. Used height %s mm</source>
      <translation>Высота заготовки не может быть нулевой или отрицательной. Использована высота %s мм</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="673"/>
      <source>Unsupported stock type named {}</source>
      <translation>Неподдерживаемый тип заготовки {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="677"/>
      <source>Unsupported PathStock template version {}</source>
      <translation>Неподдерживаемая версия шаблона PathStock {}</translation>
    </message>
  </context>
  <context>
    <name>PathAreaOp</name>
    <message>
      <location filename="../../../Path/Op/Area.py" line="114"/>
      <source>job %s has no Base.</source>
      <translation>Задание %s не имеет базового объекта (Base).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Area.py" line="116"/>
      <source>no job for operation %s found.</source>
      <translation>Не найдено задание для операции %s.</translation>
    </message>
  </context>
  <context>
    <name>PathDeburr</name>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="79"/>
      <source>The selected tool has no FlatRadius and no TipDiameter property. Assuming {0}
</source>
      <translation type="unfinished">The selected tool has no FlatRadius and no TipDiameter property. Assuming {0}
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="91"/>
      <source>The selected tool has no CuttingEdgeAngle property. Assuming Endmill
</source>
      <translation>У выбранного инструмента отсутствует свойство CuttingEdgeAngle. Предполагается концевая фреза
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="185"/>
      <source>Round</source>
      <translation>Скругление</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="186"/>
      <source>Miter</source>
      <translation>Угловое сопряжение</translation>
    </message>
  </context>
  <context>
    <name>PathProfile</name>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="276"/>
      <source>Outside</source>
      <translation>Снаружи</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="277"/>
      <source>Inside</source>
      <translation>Внутри</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="268"/>
      <source>CW</source>
      <translation>По часовой стрелке (CW)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="269"/>
      <source>CCW</source>
      <translation>ПРЧ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="272"/>
      <source>Collectively</source>
      <translation>Совместно</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="273"/>
      <source>Individually</source>
      <translation>Индивидуально</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="280"/>
      <source>Automatic</source>
      <translation>Автоматически</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="281"/>
      <source>Manual</source>
      <translation>Руководство</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="284"/>
      <source>Out of edge</source>
      <translation>За пределами ребра</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="285"/>
      <source>Edge</source>
      <translation>Ребро</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="479"/>
      <source>The selected edge(s) are inaccessible. If multiple, re-ordering selection might work.</source>
      <translation>Выбранные рёбра недоступны. При выборе нескольких рёбер может помочь изменение порядка их выбора.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="625"/>
      <source>Unable to create path for face(s).</source>
      <translation>Не удалось построить траекторию для выбранных граней.</translation>
    </message>
  </context>
  <context>
    <name>PathSurface</name>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="43"/>
      <source>This operation requires OpenCamLib to be installed.</source>
      <translation>Эта операция требует установки OpenCamLib.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="547"/>
      <source>The GeometryTolerance for this Job is 0.0.</source>
      <translation>Допуск по геометрии для этого Задания составляет 0.0.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="548"/>
      <source>Initializing LinearDeflection to 0.001 mm.</source>
      <translation>Инициализация LinearDeflection до 0.001 мм.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="784"/>
      <source>No job</source>
      <translation>Нет задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="809"/>
      <source>Canceling 3D Surface operation. Error creating OCL cutter.</source>
      <translation>Отмена операции обработки 3D-поверхности. Ошибка создания фрезы OCL.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1018"/>
      <source>operation time is</source>
      <translation>время операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1023"/>
      <source>Canceled 3D Surface operation.</source>
      <translation>Операция 3D Поверхности отменена.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1123"/>
      <source>No profile geometry shape returned.</source>
      <translation>Не получена геометрическая форма контура.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1130"/>
      <source>No profile path geometry returned.</source>
      <translation>Отсутствует Геометрия траектории обработки профиля.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1145"/>
      <source>No clearing shape returned.</source>
      <translation>Не получена форма области выборки материала.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1151"/>
      <source>No clearing path geometry returned.</source>
      <translation>Не получена геометрия траектории выборки материала.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1171"/>
      <source>No scan data to convert to G-code.</source>
      <translation>Нет данных сканирования для преобразования в G-код.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2693"/>
      <source>Failed to identify tool for operation.</source>
      <translation>Не удалось определить инструмент для операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2703"/>
      <source>Failed to map selected tool to an OCL tool type.</source>
      <translation>Не удалось сопоставить выбранный инструмент с типом инструмента OCL.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2715"/>
      <source>Failed to translate active tool to OCL tool type.</source>
      <translation>Не удалось преобразовать активный инструмент в тип инструмента OCL.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2727"/>
      <source>OCL tool not available. Cannot determine is cutter has tilt available.</source>
      <translation>Инструмент OCL недоступен. Невозможно определить, допускает ли фреза наклон.</translation>
    </message>
  </context>
  <context>
    <name>PathSurfaceSupport</name>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="95"/>
      <source>Shape appears to not be horizontal planar.</source>
      <translation>Форма, по-видимому, не является плоской горизонтальной поверхностью.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="116"/>
      <source>Cannot calculate the Center Of Mass.</source>
      <translation>Невозможно вычислить Центр масс.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="119"/>
      <source>Using Center of Boundbox instead.</source>
      <translation>Вместо этого используется центр габаритного параллелепипеда.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="484"/>
      <source>Face selection is unavailable for Rotational scans.</source>
      <translation>Выбор грани недоступен для сканирования с вращением.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="486"/>
      <source>Ignoring selected faces.</source>
      <translation>Игнорирование выбранных граней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="583"/>
      <source>Failed to pre-process base as a whole.</source>
      <translation>Не удалось выполнить предварительную обработку базового объекта целиком.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2373"/>
      <source>Failed to identify a horizontal cross-section for Face</source>
      <translation>Не удалось определить горизонтальное сечение грани</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2605"/>
      <source>Diameter dimension missing from ToolBit shape.</source>
      <translation>В геометрии ToolBit отсутствует размер диаметра.</translation>
    </message>
  </context>
  <context>
    <name>PathVcarve</name>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="734"/>
      <source>The Job Base Object has no engraveable element. Engraving operation will produce no output.</source>
      <translation>Базовый объект задания не имеет элемента для гравировки. Операция гравировки не производит никакого результата.</translation>
    </message>
  </context>
  <context>
    <name>path_waterline</name>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="43"/>
      <source>This operation requires OpenCamLib to be installed.</source>
      <translation>Эта операция требует установки OpenCamLib.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="97"/>
      <source>OCL Dropcutter</source>
      <translation>Метод Dropcutter (OCL)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="98"/>
      <source>OCL Adaptive</source>
      <translation>OCL Adaptive</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="99"/>
      <source>Experimental</source>
      <translation>Экспериментальная</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="102"/>
      <source>BaseBoundBox</source>
      <translation>БазовыеГабариты</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="103"/>
      <source>Stock</source>
      <translation>Заготовка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="106"/>
      <source>CenterOfMass</source>
      <translation>ЦентрМасс</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="107"/>
      <source>CenterOfBoundBox</source>
      <translation>ЦентрГабаритов</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="108"/>
      <source>XminYmin</source>
      <translation>XminYmin</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="109"/>
      <source>Custom</source>
      <translation>Произвольный</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="112"/>
      <source>Off</source>
      <translation>Выкл</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="113"/>
      <location filename="../../../Path/Op/Waterline.py" line="126"/>
      <source>Circular</source>
      <translation>Круговой</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="114"/>
      <location filename="../../../Path/Op/Waterline.py" line="127"/>
      <source>CircularZigZag</source>
      <translation>Круговой зигзаг</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="115"/>
      <location filename="../../../Path/Op/Waterline.py" line="128"/>
      <source>Line</source>
      <translation>Линия</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="116"/>
      <location filename="../../../Path/Op/Waterline.py" line="129"/>
      <source>Offset</source>
      <translation>Смещение</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="117"/>
      <location filename="../../../Path/Op/Waterline.py" line="130"/>
      <source>Spiral</source>
      <translation>Спираль</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="118"/>
      <location filename="../../../Path/Op/Waterline.py" line="131"/>
      <source>ZigZag</source>
      <translation>Зигзаг</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="121"/>
      <source>Conventional</source>
      <translation>Общепринятый</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="122"/>
      <source>Climb</source>
      <translation>Подъём</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="125"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="134"/>
      <source>Collectively</source>
      <translation>Совместно</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="135"/>
      <source>Individually</source>
      <translation>Индивидуально</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="138"/>
      <source>Single-pass</source>
      <translation>Одноразовый переход</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="139"/>
      <source>Multi-pass</source>
      <translation>Многопроходный</translation>
    </message>
  </context>
  <context>
    <name>PathWaterline</name>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="189"/>
      <source>New property added to</source>
      <translation>Новое свойство добавлено в</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="191"/>
      <source>Check default value(s).</source>
      <translation>Проверьте значение(я) по умолчанию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="511"/>
      <source>The GeometryTolerance for this Job is 0.0.</source>
      <translation>Допуск по геометрии для этого Задания составляет 0.0.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="512"/>
      <source>Initializing LinearDeflection to 0.0001 mm.</source>
      <translation>Инициализация смещения линии на 0.0001 мм.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="667"/>
      <location filename="../../../Path/Op/Waterline.py" line="675"/>
      <source>Sample interval limits are 0.0001 to 25.4 millimeters.</source>
      <translation>Интервал выборки составляет от 0,001 до 25,4 миллиметра.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="685"/>
      <location filename="../../../Path/Op/Waterline.py" line="693"/>
      <source>Min Sample interval limits are 0.0001 to 25.4 millimeters.</source>
      <translation>Допустимые пределы минимального шага дискретизации: от 0,0001 до 25,4 мм.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="700"/>
      <source>Cut pattern angle limits are +-360 degrees.</source>
      <translation>Пределы угла шаблона резки составляют +-360 градусов.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="705"/>
      <source>Cut pattern angle limits are +- 360 degrees.</source>
      <translation>Пределы угла шаблона резки составляют +- 360 градусов.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="721"/>
      <source>AvoidLastX_Faces: Only zero or positive values permitted.</source>
      <translation>AvoidLastX_Faces: допускаются только нулевые или положительные значения.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="729"/>
      <source>AvoidLastX_Faces: Avoid last X faces count limited to 100.</source>
      <translation>AvoidLastX_Faces: число исключаемых последних граней ограничено 100.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="804"/>
      <source>No JOB</source>
      <translation>Нет задания обработки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="829"/>
      <source>Canceling Waterline operation. Error creating OCL cutter.</source>
      <translation>Отмена операции обработки по горизонтальным сечениям (Waterline). Ошибка создания фрезы OCL.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="1046"/>
      <source>operation time is</source>
      <translation>время операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="1289"/>
      <source>The toolpath has exceeded the stock bounding box limits. Consider using a Boundary Dressup.</source>
      <translation>Траектория инструмента вышла за пределы габаритного параллелепипеда заготовки. Рассмотрите применение модификатора ограничения траектории.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="1416"/>
      <source>Step Down above model. Skipping height : </source>
      <translation>Уровень заглубления выше модели. Пропускается высота: </translation>
    </message>
  </context>
  <context>
    <name>PathOp</name>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="49"/>
      <source>Make False, to prevent operation from generating code</source>
      <translation>Установите значение в False, чтобы предотвратить генерацию G-кода для операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="215"/>
      <source>Operation Deleted</source>
      <translation>Операция удалена</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="320"/>
      <source>Edit</source>
      <translation>Редактировать</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="324"/>
      <source>Set Work Plane from Face</source>
      <translation>Задать рабочую плоскость по грани</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="351"/>
      <source>Select a planar face to set a work plane from.</source>
      <translation>Выберите плоскую грань для задания рабочей плоскости.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="365"/>
      <source>Set %s to work plane %s</source>
      <translation>Назначить %s рабочую плоскость %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="378"/>
      <source>Click on a planar face to set the work plane for %s</source>
      <translation>Щёлкните по плоской грани, чтобы задать рабочую плоскость для %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="402"/>
      <source>u26a0 Deprecated: {}</source>
      <translation>u26a0 Устарело: {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="853"/>
      <source>Base Geometry</source>
      <translation>Базовая Геометрия</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="973"/>
      <source>Multiple operations are labeled as</source>
      <translation>Множественные операции обозначены как</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1047"/>
      <source>Base Location</source>
      <translation>Базовая позиция</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1275"/>
      <source>Heights</source>
      <translation>Высоты</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1438"/>
      <source>Tool Controller</source>
      <translation>Контроллер инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1192"/>
      <source>FinalDepth cannot be modified for this operation.
If it is necessary to set the FinalDepth manually please select a different operation.</source>
      <translation>Конечная глубина не может быть изменена для этой операции.
Если необходимо установить конечную глубину вручную, выберите другую операцию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1475"/>
      <source>Diameters</source>
      <translation>Диаметры</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1507"/>
      <source>AreaOp Operation</source>
      <translation>Операция обработки области (AreaOp)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1574"/>
      <source>Operation</source>
      <translation>Операция</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1670"/>
      <source>Uncreate AreaOp Operation</source>
      <translation>Отменить создание операции обработки области (AreaOp)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1885"/>
      <source>No suitable tool controller found.
Aborting op creation</source>
      <translation>Не найден подходящий контроллер инструмента.
Создание операции прервано</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1889"/>
      <source>No tool controller, aborting op creation</source>
      <translation>Нет контроллера инструмента. Создание операции прервано</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="75"/>
      <source>{} has been deleted and no longer generates a toolpath. It is replaced by {}.</source>
      <translation>Операция {} удалена и больше не формирует траекторию инструмента. Вместо неё используется {}.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="81"/>
      <source>{} is deprecated and will be deleted in the next release. It is replaced by {}. Existing operations still work, but new ones cannot be created.</source>
      <translation>Операция {} устарела и будет удалена в следующем выпуске. Вместо неё используется {}. Существующие операции по-прежнему работают, но новые создать нельзя.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="86"/>
      <source>{} is deprecated and will be hidden in the next release. It is replaced by {}.</source>
      <translation>Операция {} устарела и будет скрыта в следующем выпуске. Вместо неё используется {}.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1585"/>
      <source>This operation has been deleted and no longer generates a toolpath.</source>
      <translation>Эта операция удалена и больше не формирует траекторию инструмента.</translation>
    </message>
  </context>
  <context>
    <name>PathArray</name>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="300"/>
      <source>No base objects for PathArray.</source>
      <translation>Нет базовых объектов для PathArray.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="217"/>
      <source>Base is empty or an invalid object.</source>
      <translation>Базовый объект пуст или недопустим.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="405"/>
      <source>Arrays of toolpaths having different tool controllers or tool controller not selected.</source>
      <translation>Траектории в массиве имеют разные контроллеры инструментов либо контроллер не выбран.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="414"/>
      <source>Arrays not compatible with coolant modes.</source>
      <translation>Массивы несовместимы по режимам подачи СОЖ.</translation>
    </message>
  </context>
  <context>
    <name>PathGui</name>
    <message>
      <location filename="../../../Path/Base/Util.py" line="58"/>
      <source>%s has no property %s (%s)</source>
      <translation>%s не имеет свойства %s (%s)</translation>
    </message>
  </context>
  <context>
    <name>PathCustom</name>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="64"/>
      <source>Text</source>
      <translation>Текст</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="65"/>
      <source>File</source>
      <translation>Файл</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="189"/>
      <source>Can not parse expression from line %s: %s</source>
      <translation>Не удается разобрать выражение из строки %s: %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="228"/>
      <source>Pass Custom G-code through Post Processor should be enabled for legacy post processor</source>
      <translation>Для устаревшего постпроцессора следует включить передачу пользовательского G-кода через постпроцессор</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="245"/>
      <source>Total invalid lines in Custom G-code: %s</source>
      <translation>Всего недопустимых строк в пользовательском G-коде: %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="249"/>
      <source>Check lines: %s</source>
      <translation>Проверьте строки: %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="235"/>
      <source>Custom file %s could not be found.</source>
      <translation>Пользовательский файл %s не найден.</translation>
    </message>
  </context>
  <context>
    <name>QObject</name>
    <message>
      <location filename="../../../InitGui.py" line="114"/>
      <location filename="../../../InitGui.py" line="118"/>
      <location filename="../../../InitGui.py" line="122"/>
      <location filename="../../../InitGui.py" line="357"/>
      <location filename="../../AppPathGui.cpp" line="92"/>
      <source>CAM</source>
      <translation>ЧПУ</translation>
    </message>
  </context>
  <context>
    <name>CAM_EngraveTools</name>
    <message>
      <location filename="../../../InitGui.py" line="197"/>
      <source>Engraving Operations</source>
      <translation>Операции гравировки</translation>
    </message>
  </context>
  <context>
    <name>CAM_3dTools</name>
    <message>
      <location filename="../../../InitGui.py" line="262"/>
      <source>3D Operations</source>
      <translation>Трёхмерные операции</translation>
    </message>
  </context>
  <context>
    <name>CAM_SelectLoop</name>
    <message>
      <location filename="../../../PathCommands.py" line="51"/>
      <source>Finish Selecting Loop</source>
      <translation>Завершить выбор замкнутого контура</translation>
    </message>
    <message>
      <location filename="../../../PathCommands.py" line="70"/>
      <source>Completes the selection of edges or faces that forms a loop.
Works in described sequence, but can be forced by modifier key.

Face selection:
    Vertical face: searching loops faces which forms the walls
        or vertical faces with same center height (SHIFT).
    Horizontal face: searching inner edges of the face (CTRL),
        outer edges of the face (CTRL + ALT)
        or horizontal faces at the same height (SHIFT).
    Otherwise select all edges of the face (ALT).

Edge selection:
    One edge: searching loop edges in horizontal plane.
    Two edges: searching loop edges in wires of the shape or tangent edges (CTRL).
    Otherwise searching horizontal wires which contain selected edges (ALT).

Without sub selection:
    Select all edges, faces (ALT) or vertexes (CTRL) of the model.</source>
      <translation>Завершает выбор ребер или граней, образующих замкнутый контур.
Работает в описанной последовательности, но может быть принудительно активировано клавишей-модификатором.

Выбор грани:
    Вертикальная грань: поиск граней, образующих контур стен
        или вертикальных граней с одинаковой высотой центра (SHIFT).
    Горизонтальная грань: поиск внутренних ребер грани (CTRL),
        внешних ребер грани (CTRL + ALT)
        или горизонтальных граней на одной высоте (SHIFT).
    В противном случае выбрать все ребра грани (ALT).

Выбор ребра:
    Одно ребро: поиск ребер контура в горизонтальной плоскости.
    Два ребра: поиск ребер контура в контурах фигуры или касательных ребер (CTRL).
    В противном случае поиск горизонтальных контуров, содержащих выбранные ребра (ALT).

Без выбора подэлементов:
    Выбрать все ребра, грани (ALT) или вершины (CTRL) модели.</translation>
    </message>
    <message>
      <location filename="../../../PathCommands.py" line="162"/>
      <source>Closed loop detection failed in model {0}.
This type of selection did not give result or not supported yet.</source>
      <translation type="unfinished">Closed loop detection failed in model {0}.
This type of selection did not give result or not supported yet.</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupLeadInOut</name>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="37"/>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="123"/>
      <source>Style</source>
      <translation>Стиль</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="26"/>
      <source>Lead In</source>
      <translation>Подвод</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="70"/>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="156"/>
      <source>Angle</source>
      <translation>Угол</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="60"/>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="146"/>
      <source>Radius/length</source>
      <translation>Радиус/длина</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="80"/>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="166"/>
      <source>Extend</source>
      <translation>Расширение</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="90"/>
      <source>Offset Entrance Location</source>
      <translation>Смещение точки подвода</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="100"/>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="186"/>
      <source>Invert Direction</source>
      <translation>Обратное направление</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="112"/>
      <source>Lead Out</source>
      <translation>Отвод</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="176"/>
      <source>Offset Exit Location</source>
      <translation>Смещение точки отвода</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="209"/>
      <source>Rapid plunge</source>
      <translation>Заглубление на быстром ходу</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="216"/>
      <source>Retract Threshold</source>
      <translation>Порог отвода</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="206"/>
      <source>Plunge at rapid speed</source>
      <translation>Выполнять заглубление на быстром ходу</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="51"/>
      <source>Arc</source>
      <translation>Дуга</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="831"/>
      <source>Lead In/Out</source>
      <translation>Подача/Отвод инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="52"/>
      <source>Line</source>
      <translation>Линия</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="53"/>
      <source>Perpendicular</source>
      <translation>Перпендикулярно</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="54"/>
      <source>Tangent</source>
      <translation>Касательная</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="56"/>
      <source>Arc3d</source>
      <translation>Дуга3D</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="57"/>
      <source>ArcZ</source>
      <translation>ДугаZ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="58"/>
      <source>ArcZFollow</source>
      <translation>ArcZFollow</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="59"/>
      <source>Helix</source>
      <translation>Объёмная Спираль</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="60"/>
      <source>Line3d</source>
      <translation>Линия3D</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="61"/>
      <source>LineZ</source>
      <translation>ЛинияZ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="62"/>
      <source>LineZFollow</source>
      <translation>LineZFollow</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="63"/>
      <source>No Retract</source>
      <translation>Без отвода</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="64"/>
      <source>Vertical</source>
      <translation>По вертикали</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="556"/>
      <source>Can not get parameters from base operation and path</source>
      <translation>Не удалось получить параметры базовой операции и траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="835"/>
      <source>Creates entry and exit motions for a selected path</source>
      <translation>Создаёт движения подвода и отвода для выбранной траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="866"/>
      <source>The selected object is not a path</source>
      <translation>Выделенный объект не является траекторией</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="871"/>
      <source>Select a profile object</source>
      <translation>Выберите объект профиля</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupPathBoundary</name>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="415"/>
      <source>The selected object is not a path</source>
      <translation>Выделенный объект не является траекторией</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary.py" line="267"/>
      <source>Boundary</source>
      <translation>Граница</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary.py" line="271"/>
      <source>Creates a boundary dress-up from a selected toolpath</source>
      <translation>Создаёт модификатор ограничения выбранной траектории</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupTag</name>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="1295"/>
      <source>Cannot insert holding tags for this path - select a profile path</source>
      <translation>Невозможно добавить удерживающие перемычки к этой траектории — выберите траекторию обработки контура</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="1344"/>
      <source>The selected object is not a path</source>
      <translation>Выделенный объект не является траекторией</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="1348"/>
      <source>Select a profile object</source>
      <translation>Выберите объект обработки контура</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/TagPreferences.py" line="83"/>
      <source>Holding Tag</source>
      <translation>Технологическая перемычка</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Tags.py" line="580"/>
      <source>Tag</source>
      <translation>Метка</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Tags.py" line="583"/>
      <source>Creates a tag dress-up object from a selected toolpath</source>
      <translation>Создаёт модификатор удерживающих перемычек для выбранной траектории</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupAxisMap</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="284"/>
      <source>Axis Map</source>
      <translation>Соответствие осей</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="286"/>
      <source>Remaps one axis to another</source>
      <translation>Преобразует перемещения по одной оси в перемещения по другой</translation>
    </message>
  </context>
  <context>
    <name>CAM_Dressup</name>
    <message>
      <location filename="../../../Path/Dressup/Utils.py" line="38"/>
      <source>Select one toolpath object
</source>
      <translation>Выберите один объект траектории инструмента
</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Utils.py" line="44"/>
      <source>The selected object is not a toolpath
</source>
      <translation>Выбранный объект не является траекторией инструмента
</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Utils.py" line="50"/>
      <source>The selected object is not an operation or dressup
</source>
      <translation>Выбранный объект не является операцией или модификатором траектории
</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupDogbone</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/DogboneII.py" line="332"/>
      <source>Dogbone</source>
      <translation>Стяжка</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/DogboneII.py" line="336"/>
      <source>Creates a dogbone dress-up object from a selected toolpath</source>
      <translation>Создаёт модификатор разгрузочных вырезов (Dogbone) для выбранной траектории</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupDragKnife</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="599"/>
      <source>Drag Knife</source>
      <translation>Поворотный нож</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="603"/>
      <source>Modifies a toolpath to add dragknife corner actions</source>
      <translation>Модифицирует траекторию инструмента для обработки углов поворотным ножом</translation>
    </message>
  </context>
  <context>
    <name>CAM_PreferencesPathDressup</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Preferences.py" line="40"/>
      <source>Dressups</source>
      <translation>Модификаторы траекторий</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupRampEntry</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="126"/>
      <source>RampMethod1</source>
      <translation>Метод наклонного врезания 1</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="127"/>
      <source>RampMethod2</source>
      <translation>Метод наклонного врезания 2</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="128"/>
      <source>RampMethod3</source>
      <translation>Метод наклонного врезания 3</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="129"/>
      <source>RampMethod4</source>
      <translation>RampMethod4</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="327"/>
      <source>The selected object is not a path</source>
      <translation>Выделенный объект не является траекторией</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="332"/>
      <source>Select a profile object</source>
      <translation>Выберите объект профиля</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="125"/>
      <source>Helix</source>
      <translation>Объёмная Спираль</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="293"/>
      <source>Ramp Entry</source>
      <translation>Наклонное врезание</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="297"/>
      <source>Creates a ramp entry dress-up object from a selected toolpath</source>
      <translation>Создаёт модификатор наклонного врезания для выбранной траектории</translation>
    </message>
  </context>
  <context>
    <name>CAM_Probe</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="350"/>
      <source>Select Probe Point File</source>
      <translation>Выберите файл измеренных точек</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="352"/>
      <source>All Files (*)</source>
      <translation>Все файлы (*)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="114"/>
      <source>All Files (*.*)</source>
      <translation>Все файлы (*.*)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="112"/>
      <source>Select Output File</source>
      <translation>Выберите выходной файл</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="126"/>
      <source>Probe</source>
      <translation>Пробник</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="127"/>
      <source>Create a Probing Grid from a job stock</source>
      <translation>Создаёт сетку измерения по заготовке задания</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupZCorrect</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="115"/>
      <source>Probe file not found: %s</source>
      <translation>Файл данных измерительного щупа не найден: %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="141"/>
      <source>Skipped non-data lines in file: %s (lines %s)</source>
      <translation>Пропущены строки без данных в файле: %s (строки %s)</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="148"/>
      <source>Not enough points (%s) got from file: %s</source>
      <translation>Недостаточно точек (%s) получено из файла: %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="182"/>
      <source>Failed to create surface from probe data: %s</source>
      <translation>Не удалось построить поверхность по данным измерительного щупа: %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="210"/>
      <source>Z correction needs a work plane parallel to the table; path left unchanged</source>
      <translation>Для коррекции по Z требуется рабочая плоскость, параллельная столу; траектория оставлена без изменений</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="263"/>
      <source>Path point %s is outside of the probe area %s, %s</source>
      <translation>Точка траектории %s находится за пределами области измерения %s, %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="413"/>
      <source>Z Depth Correction</source>
      <translation>Коррекция глубины Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="417"/>
      <source>Corrects Z depth using a probe map</source>
      <translation>Корректирует глубину по оси Z с помощью карты измерений поверхности</translation>
    </message>
  </context>
  <context>
    <name>CAM_Job</name>
    <message>
      <location filename="../../../Path/Main/Job.py" line="452"/>
      <source>Fixture</source>
      <translation>Приспособление</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="453"/>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="157"/>
      <source>Tool</source>
      <translation>Инструмент</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="454"/>
      <source>Operation</source>
      <translation>Операция</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="457"/>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="63"/>
      <source>2D</source>
      <translation>двумерный</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="458"/>
      <source>2.5D</source>
      <translation>2.5D</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="459"/>
      <source>Lathe</source>
      <translation>Токарный станок</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="460"/>
      <source>Multiaxis</source>
      <translation>Многоосный</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="368"/>
      <source>Edit</source>
      <translation>Редактировать</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="372"/>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="346"/>
      <source>Update Tools from Library</source>
      <translation>Обновить инструменты из библиотеки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="388"/>
      <source>Assign Stock Material</source>
      <translation>Назначить материал заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="693"/>
      <source>Stock not a cylinder!</source>
      <translation>Заготовка не является цилиндром!</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="929"/>
      <source>(none assigned)</source>
      <translation>(не назначено)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1222"/>
      <source>Select Output File</source>
      <translation>Выберите выходной файл</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1224"/>
      <source>All Files (*)</source>
      <translation>Все файлы (*)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1361"/>
      <source>Tool Number In Use</source>
      <translation>Номер инструмента уже используется</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1362"/>
      <source>Tool number {} is already used by {}.</source>
      <translation>Номер инструмента {} уже используется в {}.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1664"/>
      <source>The models did not move together, so the operations&apos; points and heights were left where they were. Check them.</source>
      <translation>Модели не перемещались совместно, поэтому точки и высоты операций оставлены на прежних местах. Проверьте их.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2121"/>
      <source>Add one.</source>
      <translation>Добавить один.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1755"/>
      <source>Unsupported stock object %s</source>
      <translation>Неподдерживаемый объект заготовки %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1771"/>
      <source>Unsupported stock type %s (%d)</source>
      <translation>Неподдерживаемый тип заготовки %s (%d)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1854"/>
      <source>Model Selection</source>
      <translation>Выбор модели</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1909"/>
      <source>Taking {model} out of the Job unlinks what is made from it: the base geometry of {ops} operations, the attachments of {planes} work planes and {others} other links. They are linked again if {model} is added back to this Job.

Take it out?</source>
      <translation>При исключении модели {model} из задания разрываются связанные с ней ссылки: базовая геометрия операций ({ops}), прикрепления рабочих плоскостей ({planes}) и другие ссылки ({others}). Они восстанавливаются при возврате модели {model} в это задание.

Исключить модель?</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1912"/>
      <source>Take the model out</source>
      <translation>Исключить модель</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2120"/>
      <source>Warning</source>
      <translation>Предупреждения</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2122"/>
      <source>Ok</source>
      <translation>OK</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2124"/>
      <source>Add</source>
      <translation>Добавить</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2135"/>
      <source>This job has no base model.</source>
      <translation>В задании отсутствует базовая модель.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2142"/>
      <source>This job has no tool.</source>
      <translation>В задании отсутствует инструмент.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="62"/>
      <source>Solids</source>
      <translation>Твёрдые тела</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="64"/>
      <source>Jobs</source>
      <translation>Задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="277"/>
      <source>Model</source>
      <translation>Модель</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="278"/>
      <source>Count</source>
      <translation>Количество</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="131"/>
      <source>Velocity expressed per minute (recommended for G-code)</source>
      <translation>Скорость, выраженная в минуту (рекомендуется для G-кода)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="137"/>
      <source>Velocity expressed per second. Unsafe for G-code feed rates.</source>
      <translation>Скорость, выраженная в секунду. Небезопасно для скоростей подачи G-кода.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="391"/>
      <source>(none)</source>
      <translation>(нет)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="485"/>
      <source>Base -/+ %.2f/%.2f %.2f/%.2f %.2f/%.2f</source>
      <translation>База -/+ %.2f/%.2f %.2f/%.2f %.2f/%.2f</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="495"/>
      <source>Box: %.2f x %.2f x %.2f</source>
      <translation>Параллелепипед: %.2f x %.2f x %.2f</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="510"/>
      <source>Unsupported stock type</source>
      <translation>Неподдерживаемый тип заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobCmd.py" line="57"/>
      <source>New Job</source>
      <translation>Новая работа</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobCmd.py" line="59"/>
      <source>Creates a CAM job</source>
      <translation>Создает задание CAM</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="58"/>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="78"/>
      <source>Presets</source>
      <translation>Предустановки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="60"/>
      <source>Geometry</source>
      <translation>Геометрия</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="120"/>
      <source>Tool Updates Available</source>
      <translation>Доступны обновления инструментов</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="144"/>
      <source>&apos;{}&apos; has tools that differ from the library (newer presets, changed dimensions - e.g. a regrind - or both). Updating replaces the whole tool with the current library version and recomputes the document - expand a row to review before applying.</source>
      <translation>&apos;{}&apos; содержит инструменты, отличающиеся от библиотечных (новые предустановки, измененные размеры - например, переточка - или и то, и другое). Обновление заменяет весь инструмент на текущую версию из библиотеки и пересчитывает документ - разверните строку для просмотра перед применением.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="155"/>
      <source>Job</source>
      <translation>Задание</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="156"/>
      <source>Tool #</source>
      <translation>Инструмент #</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="158"/>
      <source>Changes</source>
      <translation>Изменения</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="206"/>
      <source>Select all</source>
      <translation>Выбрать все</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="225"/>
      <source>Update</source>
      <translation>Обновить</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="347"/>
      <source>This job has no tool updates available.</source>
      <translation>Для этого задания нет доступных обновлений инструментов.</translation>
    </message>
  </context>
  <context>
    <name>CAM_Fixture</name>
    <message>
      <location filename="../../../Path/Main/Gui/Fixture.py" line="154"/>
      <source>Fixture</source>
      <translation>Крепление</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Fixture.py" line="155"/>
      <source>Creates a fixture offset</source>
      <translation>Создаёт смещение рабочей системы координат</translation>
    </message>
  </context>
  <context>
    <name>CAM_Inspect</name>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="78"/>
      <source>CAM Inspect - {0}</source>
      <translation type="unfinished">CAM Inspect - {0}</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="120"/>
      <source>Raw</source>
      <translation>Без преобразований</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="130"/>
      <source>Raw shows the commands exactly as the operation stored them: no rounding, no unit conversion, and no Placement applied. An operation on a work plane stores its path in the plane&apos;s own frame.</source>
      <translation>В режиме без преобразований команды отображаются в том виде, в котором их сохранила операция: без округления, преобразования единиц и применения размещения. Операция на рабочей плоскости хранит траекторию в её собственной системе координат.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="137"/>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="184"/>
      <source>Show tool: %s</source>
      <translation>Показать инструмент: %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="143"/>
      <source>Show tool shape
G-code under the cursor defines tool shape placement</source>
      <translation>Показать форму инструмента
G-код под указателем мыши определяет размещение формы инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="326"/>
      <source>&lt;b&gt;Caution&lt;/b&gt;: This windows shows commands generated by operation.&lt;br&gt;The final G-code will be created by post processor.&lt;br&gt;&lt;b&gt;Current units&lt;/b&gt;: %slength - &lt;b&gt;%s&lt;/b&gt;, feed - &lt;b&gt;%s/%s&lt;/b&gt;.</source>
      <translation>&lt;b&gt;Внимание&lt;/b&gt;: в этом окне показаны команды, сформированные операцией.&lt;br&gt;Окончательный G-код будет создан постпроцессором.&lt;br&gt;&lt;b&gt;Текущие единицы&lt;/b&gt;: %sдлина — &lt;b&gt;%s&lt;/b&gt;, подача — &lt;b&gt;%s/%s&lt;/b&gt;.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="339"/>
      <source>&lt;br&gt;&lt;b&gt;Raw&lt;/b&gt;: as stored, in the operation&apos;s own frame; the frame&apos;s origin (%.3f, %.3f, %.3f) and rotation are not applied.</source>
      <translation>&lt;br&gt;&lt;b&gt;Без преобразований&lt;/b&gt;: как сохранено, в собственной системе координат операции; начало координат (%.3f, %.3f, %.3f) и поворот системы не применяются.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="368"/>
      <source>Inspect Toolpath</source>
      <translation>Проверить траекторию инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="372"/>
      <source>Inspects the contents of a toolpath object</source>
      <translation>Проверяет содержимое объекта траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="387"/>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="392"/>
      <source>Select exactly one path object</source>
      <translation>Выберите ровно один объект траектории</translation>
    </message>
  </context>
  <context>
    <name>CAM_ExportTemplate</name>
    <message>
      <location filename="../../../Path/Main/Gui/JobCmd.py" line="101"/>
      <source>Export Template</source>
      <translation>Экспорт шаблона</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobCmd.py" line="105"/>
      <source>Exports the CAM job as a template to be used for other jobs</source>
      <translation>Экспортирует задание CAM в качестве шаблона для других заданий</translation>
    </message>
  </context>
  <context>
    <name>CAM_Job:</name>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="501"/>
      <source>Cylinder: %.2f x %.2f</source>
      <translation>Цилиндр: %.2f x %.2f</translation>
    </message>
  </context>
  <context>
    <name>CAM_Sanity</name>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="104"/>
      <source>Table of Contents</source>
      <translation>Содержание</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="92"/>
      <source>Part Information</source>
      <translation>Информация о детали</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="97"/>
      <source>Run Summary</source>
      <translation>Сводка результатов</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="96"/>
      <source>Rough Stock</source>
      <translation>Исходная заготовка</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="106"/>
      <source>Tool Data</source>
      <translation>Данные инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="76"/>
      <source>Fixtures</source>
      <translation>Арматура</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="100"/>
      <source>Squawks</source>
      <translation>Замечания</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="118"/>
      <source>Job Type</source>
      <translation>Тип задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="121"/>
      <source>Customer</source>
      <translation>Клиент</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="88"/>
      <source>Operation</source>
      <translation>Операция</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="115"/>
      <source>Cycle Time</source>
      <translation>Время цикла</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="107"/>
      <source>Tool Number</source>
      <translation>Инструмент №</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="72"/>
      <source>Description</source>
      <translation>Описание</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="84"/>
      <source>Manufacturer</source>
      <translation>Производитель</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="91"/>
      <source>Output (G-code)</source>
      <translation>Вывод (G-код)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="93"/>
      <source>Part Number</source>
      <translation>Артикул детали</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="103"/>
      <source>Surface Speed HSS</source>
      <translation>Скорость резания (быстрорежущая сталь, HSS)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="108"/>
      <source>URL</source>
      <translation>URL</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="80"/>
      <source>Inspection Notes</source>
      <translation>Примечания по контролю</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="105"/>
      <source>Tool Controller</source>
      <translation>Контроллер инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="74"/>
      <source>Feed Rate</source>
      <translation>Рабочая подача</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="99"/>
      <source>Spindle Speed</source>
      <translation>Частота вращения шпинделя</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="98"/>
      <source>Tool Shape</source>
      <translation>Форма инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="73"/>
      <source>Tool Diameter</source>
      <translation>Диаметр инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="79"/>
      <source>Setup Report for CAM Job</source>
      <translation>Отчёт о наладке задания CAM</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="102"/>
      <source>Surface Speed Carbide</source>
      <translation>Скорость резания (твёрдый сплав)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="109"/>
      <source>X Size</source>
      <translation>Размер по оси X</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="110"/>
      <source>Y Size</source>
      <translation>Размер по оси Y</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="111"/>
      <source>Z Size</source>
      <translation>Размер по оси Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="112"/>
      <source>Minimum Z</source>
      <translation>Минимум Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="113"/>
      <source>Maximum Z</source>
      <translation>Максимум Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="114"/>
      <source>Coolant Mode</source>
      <translation>Режим охлаждения</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="116"/>
      <source>Part</source>
      <translation>Деталь</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="117"/>
      <source>Sequence</source>
      <translation>Последовательность</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="119"/>
      <source>CAD File</source>
      <translation>CAD файл</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="120"/>
      <source>Last Save</source>
      <translation>Последнее сохранение</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="85"/>
      <source>Material</source>
      <translation>Материал</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="87"/>
      <source>Work Offsets</source>
      <translation>Рабочие смещения</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="90"/>
      <source>Order By</source>
      <translation>Упорядочить По</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="71"/>
      <source>Part Datum</source>
      <translation>База детали</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="78"/>
      <source>G-code File</source>
      <translation>Файл G-кода</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="81"/>
      <source>Last Post Process Date</source>
      <translation>Дата последней постобработки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="101"/>
      <source>Stops</source>
      <translation>Остановки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="95"/>
      <source>Programmer</source>
      <translation>Программист</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="83"/>
      <source>Machine</source>
      <translation>Станок</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="94"/>
      <source>Postprocessor</source>
      <translation>Постпроцессор</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="77"/>
      <source>Post Processor Flags</source>
      <translation>Флаги Постпроцессора</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="75"/>
      <source>File Size (kB)</source>
      <translation>Размер файла (кбайт)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="82"/>
      <source>Line Count</source>
      <translation>Количество строк</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="86"/>
      <source>Note</source>
      <translation>Заметка</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="89"/>
      <source>Operator</source>
      <translation>Оператор</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="70"/>
      <source>Date</source>
      <translation>Дата</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="280"/>
      <source>The Job&apos;s last post-processed file is missing</source>
      <translation>Файл, созданный при последней постобработке задания, отсутствует</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="313"/>
      <source>Operation &apos;{}&apos; is missing from the output: {}</source>
      <translation>Операция &apos;{}&apos; отсутствует в выходных данных: {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="321"/>
      <source>Operation &apos;{}&apos; is deprecated: {}</source>
      <translation>Операция &apos;{}&apos; устарела: {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="459"/>
      <source>Tool number {} is a legacy tool. Legacy tools not 
                    supported by Path-Sanity</source>
      <translation>Инструмент № {} относится к устаревшему типу. Устаревшие инструменты не
                    поддерживаются Path-Sanity</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="471"/>
      <source>Tool number {} used by multiple tools</source>
      <translation>Номер {} используется несколькими инструментами</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="505"/>
      <source>Toolbit Shape for TC: {} not found</source>
      <translation>Не найдена геометрия инструмента для контроллера TC: {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="530"/>
      <source>Tool Controller &apos;{}&apos; has no feedrate</source>
      <translation>Контроллер инструмента &apos;{}&apos; не имеет скорости подачи</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="542"/>
      <source>Tool Controller &apos;{}&apos; has no spindlespeed</source>
      <translation>Для контроллера инструмента &apos;{}&apos; не задана частота вращения шпинделя</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="568"/>
      <source>Tool Controller &apos;{}&apos; is not used</source>
      <translation>Контроллер инструмента &apos;{}&apos; не используется</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="733"/>
      <source>No operations found in job</source>
      <translation>В задании не найдено операций</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="743"/>
      <source>No model/base geometry found in job</source>
      <translation>В задании не найдено модели/базовой геометрии</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="430"/>
      <source>Consider Specifying the Stock Material</source>
      <translation>Рассмотрите возможность указания материала заготовки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="72"/>
      <source>output location {0} doesn&apos;t exist</source>
      <translation type="unfinished">output location {0} doesn&apos;t exist</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="207"/>
      <source>Document unit schema &apos;{}&apos; expresses velocity per second. Feed rates will not match what the G-code emits. Use a schema with velocity per minute.</source>
      <translation>В схеме единиц документа &apos;{}&apos; скорость выражается в единицах за секунду. Подача не будет соответствовать значениям, выводимым в G-код. Используйте схему со скоростью в единицах за минуту.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="263"/>
      <source>The Job has not been post-processed</source>
      <translation>Постпроцессор для задания ещё не выполнялся</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="56"/>
      <source>Sanity Check</source>
      <translation>Проверка безопасности</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="58"/>
      <source>Checks the CAM job for common errors</source>
      <translation>Проверяет задание CAM на распространённые ошибки</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="155"/>
      <source>Quick Validate: No issues found.
</source>
      <translation>Быстрая проверка: проблем не обнаружено.
</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="158"/>
      <source>=== Quick Validation Results ===
</source>
      <translation>=== Результаты быстрой проверки ===
</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="166"/>
      <source>=== {0} issue(s) found, {1} critical ===
</source>
      <translation type="unfinished">=== {0} issue(s) found, {1} critical ===
</translation>
    </message>
  </context>
  <context>
    <name>CAM_Simulator</name>
    <message>
      <location filename="../../../Path/Main/Gui/SimulatorGL.py" line="314"/>
      <source>High</source>
      <translation>Высокий</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SimulatorGL.py" line="316"/>
      <source>Low</source>
      <translation>Низкий</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SimulatorGL.py" line="318"/>
      <source>Medium</source>
      <translation>Средний</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Simulator.py" line="628"/>
      <source>Legacy CAM Simulator</source>
      <translation>Устаревший симулятор CAM</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Simulator.py" line="630"/>
      <source>Simulates G-code on stock</source>
      <translation>Имитирует обработку заготовки по G-коду</translation>
    </message>
  </context>
  <context>
    <name>CAM_Adaptive</name>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1563"/>
      <source>Outside</source>
      <translation>Снаружи</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1564"/>
      <source>Inside</source>
      <translation>Внутри</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1567"/>
      <source>Clearing</source>
      <translation>Выборка материала</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1568"/>
      <source>Profiling</source>
      <translation>Обработка контура</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Adaptive.py" line="221"/>
      <source>Adaptive</source>
      <translation>Адаптивный</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Adaptive.py" line="222"/>
      <source>Adaptive clearing and profiling</source>
      <translation>Адаптивная выборка материала и обработка контура</translation>
    </message>
  </context>
  <context>
    <name>CAM_Operation</name>
    <message>
      <location filename="../../../Path/Op/Base.py" line="504"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="505"/>
      <source>Flood</source>
      <translation>Подача СОЖ поливом</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="506"/>
      <source>Mist</source>
      <translation>Подача СОЖ распылением</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1031"/>
      <source>No parent job found for operation</source>
      <translation>Для операции не найдено родительское задание</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1037"/>
      <source>Parent job %s doesn&apos;t have a base object</source>
      <translation>Родительское задание %s не имеет базового объекта</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1181"/>
      <source>%s: Final depth is above start depth</source>
      <translation>%s: конечная глубина выше начальной</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1190"/>
      <source>%s: Start depth is above safe height</source>
      <translation>%s: начальная глубина выше безопасной высоты</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1197"/>
      <source>%s: Safe height is above clearance height</source>
      <translation>%s: безопасная высота выше высоты свободного перемещения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1528"/>
      <source>Base object %s.%s already in the list</source>
      <translation>Базовый объект %s.%s уже есть в списке</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1538"/>
      <source>Base object %s.%s rejected by operation</source>
      <translation>Базовый объект %s.%s отклонён операцией</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="657"/>
      <source>Copy {0}…</source>
      <translation>Копировать {0}…</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="658"/>
      <source>New tool controller…</source>
      <translation>Новый контроллер инструмента…</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="709"/>
      <source>This tool controller is used by 1 other operation.</source>
      <translation>Этот контроллер инструмента используется в 1 другой операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="712"/>
      <source>This tool controller is used by {0} other operations.</source>
      <translation>Этот контроллер используется {0} другими операциями.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1246"/>
      <source>None (Job XY)</source>
      <translation>Нет (XY задания)</translation>
    </message>
  </context>
  <context>
    <name>CAM</name>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1023"/>
      <source>%s: FinalDepth (%.3f) is outside the stock in this work plane (%.3f to %.3f). Heights and depths set before the work plane was assigned do not carry over - use Reset to defaults on the Heights page.</source>
      <translation>%s: FinalDepth (%.3f) находится за пределами заготовки в этой рабочей плоскости (от %.3f до %.3f). Высоты и глубины, заданные до назначения рабочей плоскости, не переносятся — восстановите значения по умолчанию на странице высот.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1370"/>
      <source>No Tool Controller is selected. We need a tool to build a Path.</source>
      <translation>Не выбран контроллер инструментов. Для построения траектории нам нужен инструмент.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1388"/>
      <source>No Tool found or diameter is zero. We need a tool to build a Path.</source>
      <translation>Не найден инструмент или его диаметр 0. Для построения траектории нам нужен инструмент.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="688"/>
      <source>No Tool Controller selected.</source>
      <translation>Контроллер инструмента не выбран.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="691"/>
      <source>Tool Error</source>
      <translation>Ошибка инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="703"/>
      <source>Tool Controller feedrates required to calculate the cycle time.</source>
      <translation>Для расчёта времени цикла необходимы значения рабочей подачи контроллера инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="706"/>
      <source>Tool Feedrate Error</source>
      <translation>Ошибка скорости подачи инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="712"/>
      <source>Add Tool Controller Rapid Speeds on the SetupSheet for more accurate cycle times.</source>
      <translation>Задайте скорости быстрого хода контроллера инструмента в SetupSheet для более точного расчёта времени цикла.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="720"/>
      <source>Cycletime Error</source>
      <translation>Ошибка расчёта времени цикла</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="168"/>
      <source>Hole diameter may be inaccurate due to tessellation on face. Consider selecting hole edge.</source>
      <translation>Диаметр отверстия может быть неточным из-за аппроксимации грани. Попробуйте выбрать ребро отверстия.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="203"/>
      <source>Feature %s.%s cannot be processed as a circular hole - please remove from Base geometry list.</source>
      <translation>Элемент %s.%s не может быть обработан как круглое отверстие — удалите его из списка базовой геометрии.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="188"/>
      <source>Final depth set below ZMin of face(s) selected.</source>
      <translation>Конечная глубина задана ниже ZMin выбранных граней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="318"/>
      <source>A planar adaptive start is unavailable. The non-planar will be attempted.</source>
      <translation>Невозможно начать адаптивную обработку в плоском режиме. Будет предпринята попытка в неплоском режиме.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="332"/>
      <location filename="../../../Path/Op/Pocket.py" line="357"/>
      <source>The non-planar adaptive start is also unavailable.</source>
      <translation>Начало адаптивной обработки в неплоском режиме также недоступно.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="59"/>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="124"/>
      <location filename="../../../Path/Op/Gui/ThreadMilling.py" line="78"/>
      <source>No valid toolcontroller</source>
      <translation>Нет допустимого контроллера инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="128"/>
      <source>This operation requires a tool controller with a v-bit tool</source>
      <translation>Для этой операции необходим контроллер с V-образным гравировальным инструментом</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Engrave.py" line="70"/>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="65"/>
      <source>Base shape %s already in the list</source>
      <translation>Базовая фигура %s уже в списке</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="114"/>
      <source>Edit</source>
      <translation>Редактировать</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_post.py" line="64"/>
      <source>Generic post processor</source>
      <translation>Универсальный постпроцессор</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="63"/>
      <source>This operation requires a tool controller with a probe tool</source>
      <translation>Для этой операции необходим контроллер с измерительным щупом</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/ThreadMilling.py" line="82"/>
      <source>This operation requires a tool controller with a threadmilling tool</source>
      <translation>Для этой операции необходим контроллер с резьбовой фрезой</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/snapmaker_legacy_post.py" line="245"/>
      <source>Snapmaker post processor</source>
      <translation>Постпроцессор Snapmaker </translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/svg_post.py" line="49"/>
      <source>SVG post processor</source>
      <translation>SVG постпроцессор</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/serializers/camotics.py" line="85"/>
      <source>Camotics Tool Library</source>
      <translation>Библиотека инструментов Camotics</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/serializers/fctl.py" line="43"/>
      <source>FreeCAD Tool Library</source>
      <translation>Библиотека инструментов FreeCAD</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/serializers/linuxcnc.py" line="43"/>
      <source>LinuxCNC Tool Table</source>
      <translation>Таблица инструментов LinuxCNC</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/drill.py" line="56"/>
      <source>Drill</source>
      <translation>Сверло</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/custom.py" line="44"/>
      <source>Unknown custom toolbit type</source>
      <translation>Неизвестный тип пользовательского инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/reamer.py" line="47"/>
      <source>{diameter} reamer, {cutting_edge_height} cutting edge</source>
      <translation>{диаметр} развертка, {высота режущей кромки} режущая кромка</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/serializers/camotics.py" line="69"/>
      <source>Camotics Tool</source>
      <translation>Инструмент Camotics</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/serializers/fctb.py" line="47"/>
      <source>FreeCAD Tool</source>
      <translation>Инструмент FreeCAD</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="86"/>
      <source>Toolbit</source>
      <translation>Инструмент</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="88"/>
      <source>Label:</source>
      <translation>Метка:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="89"/>
      <source>Toolbit Type:</source>
      <translation>Тип инструмента:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="436"/>
      <source>Feeds &amp;&amp; Speeds</source>
      <translation>Подачи &amp;&amp; скорости резания</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="96"/>
      <source>Tool Number:</source>
      <translation>Номер инструмента:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="101"/>
      <source>Properties</source>
      <translation>Свойства</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/browser.py" line="544"/>
      <source>Confirm Removal</source>
      <translation>Подтвердить удаление</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/browser.py" line="547"/>
      <source>Are you sure you want to remove the selected toolbit(s) from the library?</source>
      <translation>Удалить выбранные инструменты из библиотеки?</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/browser.py" line="671"/>
      <source>All Tools</source>
      <translation>Все инструменты</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/typefilter.py" line="117"/>
      <source>All Toolbit Types</source>
      <translation>Все типы инструментов</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="291"/>
      <source>All Toolbits</source>
      <translation>Все инструменты</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="386"/>
      <source>New Library</source>
      <translation>Новая библиотека</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="406"/>
      <source>Confirm Library Removal</source>
      <translation>Подтвердить удаление библиотеки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="411"/>
      <source>Are you sure you want to remove the library &apos;{0}&apos;?
This will not delete the toolbits contained within it.</source>
      <translation>Вы уверены, что вы хотите удалить библиотеку &apos;{0}&apos;?
Это не удалит инструменты, содержащиеся в ней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="471"/>
      <source>Failed to import library: {0} {1}</source>
      <translation type="unfinished">Failed to import library: {0} {1}</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="579"/>
      <source>Select a library first.</source>
      <translation>Сначала выберите библиотеку.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="641"/>
      <source>Failed to import toolbit from &apos;{0}&apos; to library &apos;{1}&apos;.</source>
      <translation type="unfinished">Failed to import toolbit from &apos;{0}&apos; to library &apos;{1}&apos;.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="653"/>
      <source>Select a toolbit to export.</source>
      <translation>Выберите инструмент для экспорта.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="662"/>
      <source>Select only one toolbit to export.</source>
      <translation>Выберите только один инструмент для экспорта.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="289"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="430"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="470"/>
      <source>Error</source>
      <translation>Ошибка</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="431"/>
      <source>Failed to delete library &apos;{0}&apos;: {1}</source>
      <translation>Не удалось удалить библиотеку &apos;{0}&apos;: {1}</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="510"/>
      <source>New Toolbit</source>
      <translation>Новый инструмент</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="543"/>
      <source>Error Creating Toolbit</source>
      <translation>Ошибка создания инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="578"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="638"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="652"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="661"/>
      <source>Warning</source>
      <translation>Предупреждения</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="279"/>
      <source>Missing Toolbit</source>
      <translation>Отсутствует инструмент</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="283"/>
      <source>This toolbit is missing from your local store. It may be a placeholder for a toolbit that was not found during library import.</source>
      <translation>Этот инструмент отсутствует в локальном хранилище. Возможно, это запись-заполнитель для инструмента, не найденного при импорте библиотеки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="290"/>
      <source>Failed to load toolbit: {0}</source>
      <translation type="unfinished">Failed to load toolbit: {0}</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="427"/>
      <source>Confirm Deletion</source>
      <translation>Подтвердить удаление</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="431"/>
      <source>Are you sure you want to delete the selected toolbit(s)? This is not reversible. The toolbits will be removed from disk and from all libraries that contain them.</source>
      <translation>Удалить выбранные инструменты? Это действие необратимо. Инструменты будут удалены с диска и из всех библиотек, в которых они содержатся.</translation>
    </message>
    <message>
      <location filename="../../../PathScripts/PathUtils.py" line="266"/>
      <source>Selected faces should be vertical</source>
      <translation>Выбранные грани должны быть вертикальными</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="106"/>
      <source>No Job found to add a work plane to.</source>
      <translation>Не найдено задание для добавления рабочей плоскости.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="137"/>
      <source>Created %s at the Job origin. Select a planar face before the command to derive one from the model.</source>
      <translation>Создана %s в начале координат задания. Чтобы получить рабочую плоскость по модели, выберите плоскую грань перед выполнением команды.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="221"/>
      <source>CAM Export Gcode</source>
      <translation>Экспорт G-кода ЧПУ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="231"/>
      <source>Save With Changes</source>
      <translation>Сохранить с изменениями</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="238"/>
      <location filename="../../../Path/Post/Utils.py" line="241"/>
      <source>Save Without Changes</source>
      <translation>Сохранить без изменений</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="239"/>
      <source>Abort</source>
      <translation>Прервать</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="528"/>
      <source>File Extension</source>
      <extracomment>Scope assumed when a schema entry declares none.  Matches the historical behaviour of postprocessor-specific properties without a &quot;runtime&quot; key.</extracomment>
      <translation>Расширение файла</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="534"/>
      <source>Default file extension for output files (without the dot). Common extensions: nc, gcode, tap, ngc, sbp, etc.</source>
      <translation>Расширение файла по умолчанию для выходных файлов (без точки). Распространенные расширения: nc, gcode, tap, ngc, sbp и т.д.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="540"/>
      <source>Tool Radius Compensation (G41/G42)</source>
      <translation>Коррекция радиуса инструмента (G41/G42)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="546"/>
      <source>Enable if this postprocessor supports G41/G42 tool radius compensation commands. When enabled, the postprocessor can output cutter compensation codes.</source>
      <translation>Включите, если постпроцессор поддерживает команды коррекции радиуса инструмента G41/G42. При включении постпроцессор может выводить коды коррекции радиуса фрезы.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="552"/>
      <source>Supported G-code Commands</source>
      <translation>Поддерживаемые команды G-кода</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="558"/>
      <source>List of G-code commands supported by this postprocessor (one per line). Commands not in this list will be filtered out or cause warnings.</source>
      <translation>Список команд G-кода, поддерживаемых этим постпроцессором (по одной на строку). Команды, отсутствующие в этом списке, будут отфильтрованы или вызовут предупреждения.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="564"/>
      <source>Ignore G-code Commands</source>
      <translation>Игнорировать команды G-кода</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="571"/>
      <source>List of G-code commands, tolerated but ignored by this post-processor (one per line). Commands in this list will be filtered out.</source>
      <translation>Список команд G-кода, допустимых, но игнорируемых этим постпроцессором (по одной на строку). Команды из этого списка исключаются из вывода.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="577"/>
      <source>Drill Cycles to Translate</source>
      <translation>Циклы сверления для преобразования</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="584"/>
      <source>List of drill cycle commands to translate to G0/G1 moves (one per line). Standard drill cycles: {&apos;, &apos;.join(Constants.EXPANDABLE_DRILL_CYCLES)}. Leave empty if postprocessor supports drill cycles natively.</source>
      <translation>Список команд циклов сверления, преобразуемых в перемещения G0/G1 (по одной на строку). Стандартные циклы сверления: {&apos;, &apos;.join(Constants.EXPANDABLE_DRILL_CYCLES)}. Оставьте пустым, если постпроцессор поддерживает циклы сверления напрямую.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="590"/>
      <source>Preamble</source>
      <translation>Преамбула</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="594"/>
      <source>G-code commands inserted at the start of the program after the header.</source>
      <translation>Команды G-кода, вставляемые в начале программы после заголовка.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="600"/>
      <source>Postamble</source>
      <translation>Постамбула</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="602"/>
      <source>G-code commands inserted at the end of the program.</source>
      <translation>Команды G-кода, вставляемые в конце программы.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="608"/>
      <source>Safety Block</source>
      <translation>Кадр безопасности</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="613"/>
      <source>Safety commands to reset machine to known safe condition (e.g., G40, G49, G80).</source>
      <translation>Команды безопасности для приведения станка в известное безопасное состояние (например, G40, G49, G80).</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="619"/>
      <source>Pre-Job</source>
      <translation>Перед заданием</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="621"/>
      <source>G-code commands inserted before each Job.</source>
      <translation>Команды G-кода, вставляемые перед каждым заданием.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="627"/>
      <source>Post-Job</source>
      <translation>После задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="629"/>
      <source>G-code commands inserted after each Job.</source>
      <translation>Команды G-кода, вставляемые после каждого задания.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="635"/>
      <source>Pre-Fixture</source>
      <translation>Перед сменой приспособления</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="637"/>
      <source>G-code commands inserted before fixture change.</source>
      <translation>Команды G-кода, вставляемые перед сменой приспособления.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="643"/>
      <source>Post-Fixture</source>
      <translation>После смены приспособления</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="645"/>
      <source>G-code commands inserted after fixture change.</source>
      <translation>Команды G-кода, вставляемые после смены приспособления.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="651"/>
      <source>Pre-Operation</source>
      <translation>Перед операцией</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="653"/>
      <source>G-code commands inserted before each operation.</source>
      <translation>Команды G-кода, вставляемые перед каждой операцией.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="659"/>
      <source>Post-Operation</source>
      <translation>После операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="661"/>
      <source>G-code commands inserted after each operation.</source>
      <translation>Команды G-кода, вставляемые после каждой операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="667"/>
      <source>Pre-Tool Change</source>
      <translation>Перед сменой инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="669"/>
      <source>G-code commands inserted before tool changes.</source>
      <translation>Команды G-кода, вставляемые перед сменой инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="675"/>
      <source>Post-Tool Change</source>
      <translation>После смены инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="680"/>
      <source>G-code to execute immediately after a tool change (M6), before the spindle is turned on. Use for a custom tool length offset routine, custom cutter compensation, or a return motion before the spindle starts.</source>
      <translation>G-код, выполняемый сразу после смены инструмента (M6), до включения шпинделя. Используется для пользовательской процедуры коррекции длины инструмента, коррекции радиуса фрезы или возвратного перемещения до запуска шпинделя.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="686"/>
      <source>Tool Return after tool changes</source>
      <translation>Возврат инструмента после смены</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="691"/>
      <source>G-code to execute immediately after the spindle is turned on after a tool change.</source>
      <translation>G-код, выполняемый сразу после включения шпинделя при смене инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="697"/>
      <source>Pre-Rotary Move</source>
      <translation>Перед перемещением по поворотной оси</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="707"/>
      <source>G-code commands inserted before the rotary axes move: before a rotary positioning move, and before a tilted work plane is declared when the control positions the axes itself. Put the moves that bring the tool clear of the part here, in machine coordinates (for example G53 G0 Z0); an operation&apos;s clearance height is measured in its own work plane and says nothing about the tool while the table turns.</source>
      <translation>Команды G-кода, вставляемые перед перемещением поворотных осей: перед позиционированием поворотных осей и перед заданием наклонной рабочей плоскости, если система ЧПУ позиционирует оси самостоятельно. Укажите здесь перемещения для отвода инструмента от детали в машинных координатах (например, G53 G0 Z0); высота свободного перемещения операции измеряется в её собственной рабочей плоскости и не определяет положение инструмента во время поворота стола.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="713"/>
      <source>Post-Rotary Move</source>
      <translation>После перемещения по поворотной оси</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="719"/>
      <source>G-code commands inserted after the rotary axes have moved, and after a tilted work plane has been declared and aligned to.</source>
      <translation>Команды G-кода, вставляемые после перемещения поворотных осей и после задания наклонной рабочей плоскости и ориентации по ней.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="725"/>
      <source>Tilted work plane: control positions the rotaries</source>
      <translation>Наклонная рабочая плоскость: позиционирование поворотных осей системой ЧПУ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="731"/>
      <source>The plane command positions the rotary axes itself (G53.1, TURN). Off, the program commands them with a rotary move before declaring the plane.</source>
      <translation>Команда задания плоскости самостоятельно позиционирует поворотные оси (G53.1, TURN). Если выключено, программа перемещает их отдельной командой перед заданием плоскости.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="737"/>
      <source>Tilted work plane: declare</source>
      <translation>Наклонная рабочая плоскость: задание</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="744"/>
      <source>The line that declares a tilted work plane, with {x} {y} {z} the plane&apos;s origin and {a1} {a2} {a3} the plane command&apos;s angles. Empty uses the plane command&apos;s own form.</source>
      <translation>Строка, задающая наклонную рабочую плоскость: {x} {y} {z} — её начало координат, {a1} {a2} {a3} — углы команды задания плоскости. Если пусто, используется штатный формат команды.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="750"/>
      <source>Tilted work plane: align</source>
      <translation>Наклонная рабочая плоскость: ориентация</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="756"/>
      <source>The line that points the tool along a declared plane when the control positions the rotary axes itself. Empty uses the plane command&apos;s own form.</source>
      <translation>Строка, ориентирующая инструмент по заданной плоскости, когда система ЧПУ самостоятельно позиционирует поворотные оси. Если пусто, используется штатный формат команды.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="762"/>
      <source>Tilted work plane: cancel</source>
      <translation>Наклонная рабочая плоскость: отмена</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="768"/>
      <source>The line that cancels a declared plane. Empty uses the plane command&apos;s own form.</source>
      <translation>Строка, отменяющая заданную плоскость. Если пусто, используется штатный формат команды.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="774"/>
      <source>Show Pre-processing Dialogs</source>
      <translation>Показывать диалоги предварительной обработки</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="780"/>
      <source>Show interactive dialogs during post-processing. Disable for automated operation or testing.</source>
      <translation>Показывать интерактивные диалоги во время постобработки. Отключите для автоматической работы или тестирования.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="786"/>
      <source>Generated Parameter Order for GCode</source>
      <translation>Порядок параметров в формируемом G-коде</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="788"/>
      <source>Generated Parameter Order for GCode for output</source>
      <translation>Порядок вывода параметров при формировании G-кода</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="794"/>
      <source>TLO after tool-change</source>
      <translation>Коррекция длины инструмента после смены</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="799"/>
      <source>Output a G43 TLO after tool-change</source>
      <translation>Выводить G43 для коррекции длины инструмента после смены</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="805"/>
      <source>Axis precision in output</source>
      <translation>Точность вывода координат осей</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="810"/>
      <source>Decimals of precision for axis motion</source>
      <translation>Количество десятичных знаков для перемещений по осям</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="816"/>
      <source>Feedrate precision in output</source>
      <translation>Точность вывода рабочей подачи</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="821"/>
      <source>Decimals of precision for feedrate (F)</source>
      <translation>Количество десятичных знаков для скорости подачи (F)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="827"/>
      <source>Spindle-speed precision in output</source>
      <translation>Точность вывода частоты вращения шпинделя</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="832"/>
      <source>Decimals of precision for spindle-speed</source>
      <translation>Число знаков после запятой для частоты вращения шпинделя</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="838"/>
      <source>Output F parameter for G0 (rapid)</source>
      <translation>Выводить параметр F для G0 (быстрое перемещение)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="843"/>
      <source>Whether to output the F parameter for G0 (rapid moves)</source>
      <translation>Выводить ли параметр F для G0 (быстрые перемещения)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="851"/>
      <source>Output non-engaging moves at the no-engagement feed rate</source>
      <translation>Выводить перемещения без резания с заданной подачей без резания</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="856"/>
      <source>Certain G0&apos;s become G1 for operations that have &quot;No-Engagement Feedrate&quot;</source>
      <translation>Некоторые перемещения G0 преобразуются в G1 для операций с параметром &quot;No-Engagement Feedrate&quot;</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2332"/>
      <source>{op} is on a tilted work plane, and {machine} has no rotary axes to point the tool along it. Without rotary axes a work plane must be parallel to the table.</source>
      <translation>Операция {op} выполняется на наклонной рабочей плоскости, но у станка {machine} нет поворотных осей для ориентации инструмента по ней. Без поворотных осей рабочая плоскость должна быть параллельна столу.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2334"/>
      <source>the Job</source>
      <translation>задание</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2353"/>
      <source>{op} is on a tilted work plane, and machine &apos;{machine}&apos; does not say how it handles rotation. Set its Rotation strategy in the Machine Editor: DWO for a control with dynamic work offsets, TWP for one with a tilted work plane command.</source>
      <translation>Операция {op} выполняется на наклонной рабочей плоскости, но для станка &apos;{machine}&apos; не задан способ обработки поворота. Задайте стратегию поворота в редакторе станка: DWO для системы ЧПУ с динамическими смещениями рабочей системы координат или TWP для системы с командой наклонной рабочей плоскости.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2363"/>
      <source>{op} is on a tilted work plane, and this post-processor cannot emit the {strategy} strategy machine &apos;{machine}&apos; declares.</source>
      <translation>Операция {op} выполняется на наклонной рабочей плоскости, а этот постпроцессор не может сформировать код для стратегии {strategy}, заданной станком &apos;{machine}&apos;.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2526"/>
      <source>{op} is on work plane &apos;{plane}&apos;, which machine &apos;{machine}&apos; cannot index to: {reason}. Its rotary limits are {limits}.</source>
      <translation>Операция {op} выполняется на рабочей плоскости &apos;{plane}&apos;, в которую станок &apos;{machine}&apos; не может повернуться: {reason}. Пределы его поворотных осей: {limits}.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2569"/>
      <source>Work plane &apos;{plane}&apos; names &apos;{fixture}&apos; as its fixture, which is not a work coordinate system (G54-G59.9, or G54.1 Pn).</source>
      <translation>Рабочая плоскость &apos;{plane}&apos; использует &apos;{fixture}&apos; в качестве рабочей системы координат, но это не допустимая рабочая система координат (G54-G59.9 или G54.1 Pn).</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3711"/>
      <source>The rotary axes move between operations and the Pre-Rotary Move property of machine &apos;{machine}&apos; is empty. Put the moves that bring the tool clear of the part there, in machine coordinates (for example G53 G0 Z0).</source>
      <translation>Поворотные оси перемещаются между операциями, но свойство Pre-Rotary Move станка &apos;{machine}&apos; пусто. Укажите здесь перемещения для отвода инструмента от детали в машинных координатах (например, G53 G0 Z0).</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3731"/>
      <source>Machine &apos;{machine}&apos; uses the DWO rotation strategy and its Post-Rotary Move property is empty. The control has to be told to recompute the work offset after the rotary axes move: put that command there (G54.2 P1 on a Fanuc, or the call to a macro that does it).</source>
      <translation>Станок &apos;{machine}&apos; использует стратегию поворота DWO, а его свойство Post-Rotary Move пусто. Системе ЧПУ необходимо указать пересчитать смещение рабочей системы координат после перемещения поворотных осей: укажите здесь эту команду (G54.2 P1 для Fanuc или вызов соответствующего макроса).</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3747"/>
      <source>Machine &apos;{machine}&apos; uses the post transform rotation strategy: the path is rotated about the work offset&apos;s zero and the control applies no pivot offset. Set that zero ({fixtures}) on the rotary axis centerline: anywhere else the cuts land off by its distance from the axis.</source>
      <translation>Станок &apos;{machine}&apos; использует стратегию преобразования координат постпроцессором: траектория поворачивается вокруг нуля рабочей системы координат, а система ЧПУ не применяет смещение центра вращения. Установите этот ноль ({fixtures}) на оси вращения: иначе резание будет смещено на величину расстояния от нуля до оси.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3795"/>
      <source>&apos;T# M6&apos; tool change and early tool prep are both enabled. Depending on the machine this may cause the wrong tool to be loaded</source>
      <translation>Одновременно включены смена инструмента &apos;T# M6&apos; и предварительная подготовка инструмента. В зависимости от станка это может привести к загрузке неверного инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3808"/>
      <source>Machine &apos;{machine}&apos; uses Assert Tool Prep without Early Tool Prep. No tool prep commands will be written</source>
      <translation>Станок &apos;{machine}&apos; использует Assert Tool Prep без Early Tool Prep. Команды подготовки инструмента не будут выводиться</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3835"/>
      <source>Work plane &apos;{plane}&apos; names &apos;{fixture}&apos; as its fixture, which is not a work coordinate system (G54-G59.9, or G54.1 Pn). The post will refuse it.</source>
      <translation>Рабочая плоскость &apos;{plane}&apos; использует &apos;{fixture}&apos; в качестве рабочей системы координат, но это не допустимая рабочая система координат (G54-G59.9 или G54.1 Pn). Постпроцессор её отклонит.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3847"/>
      <source>Work plane &apos;{plane}&apos; selects {fixture}, which is also one of the fixtures the Job repeats its program for. Inside each repetition the plane&apos;s selection wins.</source>
      <translation>Рабочая плоскость &apos;{plane}&apos; выбирает {fixture}, которая также входит в список рабочих систем координат, для которых задание повторяет программу. При каждом повторе приоритет имеет выбор плоскости.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3992"/>
      <source> (in the Custom op, uncheck Post Process Output, or put &apos;!&apos; in front of specific command)</source>
      <translation> (в пользовательской операции отключите постобработку вывода или добавьте &apos;!&apos; перед отдельной командой)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="4342"/>
      <source>S parameter is required for a tapping operation</source>
      <translation>Для нарезания резьбы метчиком требуется параметр S</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="4350"/>
      <source>S parameter must be &gt; 0 for a tapping operation</source>
      <translation>Для нарезания резьбы метчиком параметр S должен быть &gt; 0</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="4581"/>
      <source>{op} is on a tilted work plane. Legacy post-processor &apos;{post}&apos; cannot position a rotary machine; select a post-processor of the current kind.</source>
      <translation>Операция {op} выполняется на наклонной рабочей плоскости. Устаревший постпроцессор &apos;{post}&apos; не может позиционировать поворотные оси станка; выберите постпроцессор нового типа.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="126"/>
      <source>G-code inserted before the rotary axes move, and before a tilted work plane is aligned to with G53.1. Put the moves that bring the tool clear of the part here, in machine coordinates: G53 G0 Z0 lifts the tool to machine Z zero; G91 G28 Z0 followed by G90 references it. Left empty, nothing clears the part before the table turns, and the sanity check says so.</source>
      <translation>G-код, вставляемый перед перемещением поворотных осей и перед ориентацией по наклонной рабочей плоскости командой G53.1. Укажите здесь перемещения для отвода инструмента от детали в машинных координатах: G53 G0 Z0 поднимает инструмент до машинного нуля Z; G91 G28 Z0 с последующей G90 возвращает его в референтную точку. Если поле пусто, инструмент не отводится от детали до поворота стола, о чём сообщит проверка корректности.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="134"/>
      <source>G-code inserted after the rotary axes have moved. Under the DWO rotation strategy this is where the control&apos;s dynamic fixture offset is selected: G54.2 P1 on a Fanuc with that option. Under TWP the plane command handles the rotation and this block is usually empty.</source>
      <translation>G-код, вставляемый после перемещения поворотных осей. При стратегии поворота DWO здесь выбирается динамическое смещение рабочей системы координат системы ЧПУ: G54.2 P1 для Fanuc с этой опцией. При TWP поворот обрабатывается командой задания плоскости, поэтому этот блок обычно пуст.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="143"/>
      <source>The line that points the tool along a declared plane&apos;s normal. Empty is G53.1, which positions the rotary axes for the plane declared by G68.2. 30i-class controls with the option accept G53.6 to keep the tool tip in place while the rotaries move.</source>
      <translation>Строка, ориентирующая инструмент по нормали к заданной плоскости. Если пусто, используется G53.1, позиционирующая поворотные оси по плоскости, заданной G68.2. Системы ЧПУ класса 30i с соответствующей опцией поддерживают G53.6 для сохранения положения вершины инструмента при перемещении поворотных осей.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="159"/>
      <source>Write the P word of G4 and of the dwelling canned cycles as an integer number of milliseconds, the Fanuc default (parameter DWL = 0). Off, P is written in seconds with decimals, for a control set to read it that way.</source>
      <translation>Выводить слово P команды G4 и постоянных циклов с выдержкой как целое число миллисекунд — значение по умолчанию Fanuc (параметр DWL = 0). Если отключено, P выводится в секундах с десятичной дробью для систем ЧПУ, настроенных на такой формат.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="161"/>
      <source>Rigid Tapping (M29)</source>
      <translation>Жёсткое нарезание резьбы метчиком (M29)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="169"/>
      <source>Write M29 S&lt;rpm&gt; immediately before every G84 or G74 block, so the control synchronises the spindle with the feed. Off, the cycle runs with a floating tap holder. The feed is pitch times spindle speed in either case.</source>
      <translation>Выводить M29 S&lt;rpm&gt; непосредственно перед каждым кадром G84 или G74 для синхронизации вращения шпинделя с подачей системой ЧПУ. Если отключено, цикл выполняется с компенсирующим патроном для метчика. В обоих случаях подача равна произведению шага резьбы на частоту вращения шпинделя.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="178"/>
      <source>Fanuc post processor</source>
      <translation>Постпроцессор Fanuc</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="132"/>
      <source>Program Number</source>
      <translation>Номер программы</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="141"/>
      <source>The O number written after the leading % mark, zero-padded to four digits. 0 writes no O line. The control files the program under this number when it is loaded.</source>
      <translation>Номер O, выводимый после начального знака %, дополненный нулями до четырёх цифр. Значение 0 отключает вывод строки O. При загрузке система ЧПУ сохраняет программу под этим номером.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="147"/>
      <source>Tape Marks (%)</source>
      <translation>Метки перфоленты (%)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="152"/>
      <source>Write % as the first and last line, as tape-format DNC expects.</source>
      <translation>Выводить % в первой и последней строках, как требуется для DNC в формате перфоленты.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="158"/>
      <source>Upper-Case Output</source>
      <translation>Вывод прописными буквами</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="164"/>
      <source>Write the whole program in upper case, comments included. Older controls read nothing else.</source>
      <translation>Выводить всю программу прописными буквами, включая комментарии. Старые системы ЧПУ не воспринимают строчные буквы.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="170"/>
      <source>Dwell in Milliseconds</source>
      <translation>Выдержка в миллисекундах</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="177"/>
      <source>Write the P word of G4 and of the dwelling canned cycles as an integer number of milliseconds. Off, P is written in seconds with decimals, for a control set to read it that way.</source>
      <translation>Выводить слово P команды G4 и постоянных циклов с выдержкой как целое число миллисекунд. Если отключено, P выводится в секундах с десятичной дробью для систем ЧПУ, настроенных на такой формат.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="183"/>
      <source>Rigid Tapping</source>
      <translation>Жёсткое нарезание резьбы метчиком</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="191"/>
      <source>Write S&lt;rpm&gt; immediately before every G84 or G74 block, so the control synchronises the spindle with the feed.
Off, the cycle runs with a floating tap holder.
The feed is pitch times spindle speed in either case</source>
      <translation>Выводить S&lt;rpm&gt; непосредственно перед каждым кадром G84 или G74 для синхронизации вращения шпинделя с подачей системой ЧПУ.
Если отключено, цикл выполняется с компенсирующим патроном для метчика.
В обоих случаях подача равна произведению шага резьбы на частоту вращения шпинделя</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="197"/>
      <source>Parametric Tool Length Offset</source>
      <translation>Параметрическая коррекция длины инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="204"/>
      <source>After a tool change write G91 G0 G43 G54 Z-[#[2000+#4120]] H#4120 and G90 instead of G43 H&lt;n&gt;. For shops whose offset table keeps the negated length of tool n in #[2000+n]; #4120 is the active T code.</source>
      <translation>После смены инструмента выводить G91 G0 G43 G54 Z-[#[2000+#4120]] H#4120 и G90 вместо G43 H&lt;n&gt;. Для предприятий, где в таблице коррекций хранится длина инструмента n с обратным знаком в #[2000+n]; #4120 — активный код T.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="210"/>
      <source>Park Empty Spindle at End</source>
      <translation>Оставлять шпиндель пустым в конце программы</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="217"/>
      <source>Before the postamble stop the spindle, retract, and write M6 T0 so the last tool goes back to the magazine. Not every control accepts T0; leave this off unless yours does.</source>
      <translation>Перед завершающими командами остановить шпиндель, отвести инструмент и вывести M6 T0, чтобы вернуть последний инструмент в магазин. Не все системы ЧПУ принимают T0; не включайте этот параметр, если ваша система не поддерживает его.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="223"/>
      <source>Empty-Spindle Retract</source>
      <translation>Отвод при освобождении шпинделя</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="229"/>
      <source>The retract written between M05 and M6 T0 when the empty-spindle park is on.</source>
      <translation>Отвод, выводимый между M05 и M6 T0 при включённом освобождении шпинделя в конце программы.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="240"/>
      <source>Generic multi axis industrial post processor</source>
      <translation>Универсальный промышленный многоосевой постпроцессор</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="315"/>
      <source>Rigid tapping needs a spindle speed: {op} taps with {cmd} and no S has been commanded</source>
      <translation>Для жёсткого нарезания резьбы требуется частота вращения шпинделя: операция {op} нарезает резьбу командой {cmd}, но команда S не задана</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="489"/>
      <source>&apos;{op}&apos; taps with {cmd} but commands no spindle speed; rigid tapping{mode} needs one</source>
      <translation>Операция &apos;{op}&apos; нарезает резьбу командой {cmd}, но не задаёт частоту вращения шпинделя; для жёсткого нарезания резьбы{mode} она обязательна</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/smoothie_post.py" line="64"/>
      <source>Refactored SmoothieBoard post processor</source>
      <translation>Рефакторированный постпроцессор SmoothieBoard</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="152"/>
      <source>G-code inserted before the rotary axes move, before G255 and before a feature coordinate system is aligned to with G253. Put the moves that bring the tool clear of the part here, in machine coordinates: G53 G0 Z0 lifts the tool to machine Z zero. Do not use G28 here; the control ignores a dynamic work offset for it.</source>
      <translation>G-код, вставляемый перед перемещением поворотных осей, перед G255 и перед ориентацией по системе координат элемента с помощью G253. Укажите здесь перемещения для отвода инструмента от детали в машинных координатах: G53 G0 Z0 поднимает инструмент до машинного нуля Z. Не используйте здесь G28: система ЧПУ игнорирует для него динамическое смещение рабочей системы координат.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="158"/>
      <source>G-code inserted after the rotary axes have moved. Under the DWO rotation strategy the post writes G254 itself, before this block. Usually empty.</source>
      <translation>G-код, вставляемый после перемещения поворотных осей. При стратегии поворота DWO постпроцессор сам выводит G254 перед этим блоком. Обычно оставляется пустым.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="166"/>
      <source>The line that points the spindle along a declared feature coordinate system. Empty is G253, which moves the rotary axes for the plane declared by G268.</source>
      <translation>Строка, ориентирующая шпиндель по заданной системе координат элемента. Если пусто, используется G253, перемещающая поворотные оси в соответствии с плоскостью, заданной G268.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="183"/>
      <source>The O number written after the leading % mark, zero-padded to 5 digits. 0 writes no O line. The control files the program under this number when it is loaded. O09000 to O09999 are reserved by the control.</source>
      <translation>Номер O, выводимый после начального знака %, дополненный нулями до 5 цифр. Значение 0 отключает вывод строки O. При загрузке система ЧПУ сохраняет программу под этим номером. Номера O09000–O09999 зарезервированы системой ЧПУ.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="191"/>
      <source>Write the P word of G4 and of the dwelling canned cycles as an integer number of milliseconds. A Haas reads a P without a decimal point as milliseconds and one with a decimal point as seconds. Off, P is written in seconds with decimals.</source>
      <translation>Выводить слово P команды G4 и постоянных циклов с выдержкой как целое число миллисекунд. Haas интерпретирует P без десятичной точки как миллисекунды, а с точкой — как секунды. Если отключено, P выводится в секундах с десятичной дробью.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="199"/>
      <source>Write S&lt;rpm&gt; in a block of its own immediately before every G84 or G74 block, so the control synchronises the spindle with the feed. A Haas has no rigid-tap mode word. Off, the speed is written on the cycle block. The feed is pitch times spindle speed in either case.</source>
      <translation>Выводить S&lt;rpm&gt; отдельным кадром непосредственно перед каждым кадром G84 или G74, чтобы система ЧПУ синхронизировала вращение шпинделя с подачей. У Haas нет отдельного слова режима жёсткого нарезания резьбы. Если отключено, частота вращения выводится в кадре цикла. В обоих случаях подача равна произведению шага резьбы на частоту вращения шпинделя.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="211"/>
      <source>Haas post processor</source>
      <translation>Постпроцессор Haas</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="292"/>
      <source>{cmd} needs an offset number P from 1 to {max}; a Haas has G154 P1 to P{max}</source>
      <translation>Для {cmd} требуется номер коррекции P от 1 до {max}; у Haas доступны G154 P1–P{max}</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="325"/>
      <source>The machine declares the tilted work plane strategy, but the program writes no tool length offset. A Haas needs G43 active before G268.</source>
      <translation>Для станка задана стратегия наклонной рабочей плоскости, но программа не выводит коррекцию длины инструмента. На Haas перед G268 должна быть активна G43.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/mach3_mach4_post.py" line="59"/>
      <source>Mach3_Mach4 post processor</source>
      <translation>Постпроцессор Mach3_Mach4</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="180"/>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="156"/>
      <source>Program Name</source>
      <translation>Имя программы</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="187"/>
      <source>Name written in the BEGIN PGM and END PGM blocks. Leave empty to derive it from the job label. Characters other than letters, digits and underscore are replaced.</source>
      <translation>Имя, выводимое в кадрах BEGIN PGM и END PGM. Оставьте пустым, чтобы получить его из метки задания. Символы, кроме букв, цифр и знака подчёркивания, заменяются.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="193"/>
      <source>Tool Axis</source>
      <translation>Ось инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="200"/>
      <source>Spindle axis written in TOOL CALL and BLK FORM. Arcs are always output in the XY plane.</source>
      <translation>Ось шпинделя, выводимая в TOOL CALL и BLK FORM. Дуги всегда выводятся в плоскости XY.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="206"/>
      <source>Rapid Feed Rate (0 = FMAX)</source>
      <translation>Подача быстрого перемещения (0 = FMAX)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="215"/>
      <source>Feed rate in mm/min written on rapid blocks instead of FMAX. Older controls do not accept FMAX. 0 writes FMAX.</source>
      <translation>Подача в мм/мин, выводимая в кадрах быстрого перемещения вместо FMAX. Старые системы ЧПУ не поддерживают FMAX. Значение 0 выводит FMAX.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="221"/>
      <source>Drill Cycle Format</source>
      <translation>Формат цикла сверления</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="230"/>
      <source>q_parameter: CYCL DEF 200/202/203/207 with Q parameters (TNC 4xx and newer). legacy: CYCL DEF 1.x PECKING and 17.x RIGID TAPPING for controls without Q-parameter cycles.</source>
      <translation>q_parameter: CYCL DEF 200/202/203/207 с параметрами Q (TNC 4xx и новее). legacy: CYCL DEF 1.x PECKING и 17.x RIGID TAPPING для систем ЧПУ без циклов с параметрами Q.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="236"/>
      <source>Drill Cycle Set-Up Clearance</source>
      <translation>Безопасный зазор цикла сверления</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="246"/>
      <source>Set-up clearance (Q200) in mm. The cycle&apos;s surface coordinate is placed this far below the operation&apos;s retract height so that feed motion starts at the retract height, as in the G-code cycle.</source>
      <translation>Безопасный зазор (Q200) в мм. Координата поверхности цикла задаётся на эту величину ниже высоты отвода операции, чтобы движение с рабочей подачей начиналось на высоте отвода, как в цикле G-кода.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="252"/>
      <source>Chip Breaking Retract</source>
      <translation>Отвод для дробления стружки</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="261"/>
      <source>Retraction distance (Q256) in mm used for G73 chip breaking in CYCL DEF 203.</source>
      <translation>Расстояние отвода (Q256) в мм для дробления стружки G73 в CYCL DEF 203.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="267"/>
      <source>Fixture Output</source>
      <translation>Вывод рабочей системы координат</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="275"/>
      <source>preset: CYCL DEF 247 PRESETTING selects a preset table entry. datum: CYCL DEF 7 DATUM SHIFT selects a datum table entry. none: fixture commands are not output.</source>
      <translation>preset: CYCL DEF 247 PRESETTING выбирает запись таблицы предустановок. datum: CYCL DEF 7 DATUM SHIFT выбирает запись таблицы нулевых точек. none: команды выбора рабочей системы координат не выводятся.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="281"/>
      <source>Fixture Number for G54</source>
      <translation>Номер рабочей системы координат для G54</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="288"/>
      <source>Preset or datum number selected for G54. G55 selects the next one, and so on.</source>
      <translation>Номер предустановки или нулевой точки, выбираемый для G54. G55 выбирает следующий номер и так далее.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="294"/>
      <source>Output BLK FORM</source>
      <translation>Выводить BLK FORM</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="300"/>
      <source>Write the stock bounding box as BLK FORM 0.1 / 0.2 blocks after BEGIN PGM for graphic simulation on the control.</source>
      <translation>Выводить габаритный параллелепипед заготовки кадрами BLK FORM 0.1 / 0.2 после BEGIN PGM для графической симуляции на системе ЧПУ.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="311"/>
      <source>Heidenhain Klartext post processor</source>
      <translation>Постпроцессор Heidenhain Klartext</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/masso_g3_post.py" line="61"/>
      <source>Masso G3 post processor</source>
      <translation>Постпроцессор Masso G3</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/test_post.py" line="57"/>
      <source>Test post processor</source>
      <translation>Тестовый постпроцессор</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="114"/>
      <source>G-code inserted before the rotary axes move, and before a tilted work plane is aligned to with G53.1. Put the moves that bring the tool clear of the part here, in machine coordinates: G53 G0 Z0 lifts the tool tip to machine Z zero; on the kinematics of LinuxCNC pull request #4374, G53.5 G0 Z0 parks the Z slide whatever the head is doing. Left empty, nothing clears the part before the table turns, and the sanity check says so.</source>
      <translation>G-код, вставляемый перед перемещением поворотных осей и перед ориентацией по наклонной рабочей плоскости командой G53.1. Укажите здесь перемещения для отвода инструмента от детали в машинных координатах: G53 G0 Z0 поднимает вершину инструмента до машинного нуля Z; при кинематике из запроса на слияние LinuxCNC #4374 команда G53.5 G0 Z0 отводит салазки Z независимо от положения головки. Если поле пусто, инструмент не отводится от детали до поворота стола, о чём сообщит проверка корректности.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="122"/>
      <source>G-code inserted after the rotary axes have moved. Under the DWO rotation strategy this is where the work offset is recomputed for the new table angle: the call to the remap or O-word macro that does it. Under TWP and post transform it is usually empty.</source>
      <translation>G-код, вставляемый после перемещения поворотных осей. При стратегии поворота DWO здесь пересчитывается смещение рабочей системы координат для нового угла стола: указывается вызов соответствующей переназначенной команды или макроса со словом O. При TWP и преобразовании постпроцессором поле обычно пусто.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="131"/>
      <source>The line that points the tool along a declared plane&apos;s normal. Empty is G53.1, which moves the rotaries alone and lets the tool tip swing: G53.1 P1 or P2 names which of the two poses, Q1 lets the table take part. G53.6 keeps the tool center point where it is instead.</source>
      <translation>Строка, ориентирующая инструмент по нормали к заданной плоскости. Если пусто, используется G53.1, перемещающая только поворотные оси и допускающая смещение вершины инструмента: G53.1 P1 или P2 выбирает одну из двух конфигураций, Q1 позволяет задействовать стол. G53.6 вместо этого сохраняет положение центральной точки инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="141"/>
      <source>Path Blending Mode</source>
      <translation>Режим сглаживания траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="148"/>
      <source>Path blending mode: EXACT_PATH (G61) stops at each point, EXACT_STOP (G61.1) stops at path ends, BLEND (G64) allows smooth motion</source>
      <translation>Режим сглаживания траектории: EXACT_PATH (G61) обеспечивает точное прохождение заданных точек с остановками при необходимости, EXACT_STOP (G61.1) — остановку в конце каждого перемещения, BLEND (G64) — плавное движение</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="154"/>
      <source>Blend Tolerance</source>
      <translation>Допуск сглаживания</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="163"/>
      <source>Tolerance for BLEND mode (P value): 0 = no tolerance (G64), &gt;0 = tolerance (G64 P-), in current units</source>
      <translation>Допуск для режима BLEND (значение P): 0 = допуск не задан (G64), &gt;0 = допуск задан (G64 P-), в текущих единицах измерения</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="169"/>
      <source>Tilted work plane: kinematics select</source>
      <translation>Наклонная рабочая плоскость: выбор кинематики</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="177"/>
      <source>A line emitted after the preamble when the job has an operation on a tilted work plane. G53.1 needs a kinematics type whose frames describe the machine; on a switchable module that starts in identity kinematics this is where G12.1 P1 goes.</source>
      <translation>Строка, выводимая после начальных команд программы, если задание содержит операцию на наклонной рабочей плоскости. Для G53.1 требуется тип кинематики с системами координат, описывающими станок; для переключаемого модуля, запускающегося с тождественной кинематикой, здесь указывается G12.1 P1.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="184"/>
      <source>LinuxCNC post processor</source>
      <translation>Постпроцессор LinuxCNC</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="139"/>
      <source>Write G43 H&lt;tool&gt; after every tool change. A Delta applies the tool table&apos;s length with the T word; enable this only on a control set up for separate T and H codes.</source>
      <translation>Выводить G43 H&lt;tool&gt; после каждой смены инструмента. Delta применяет длину из таблицы инструментов по слову T; включайте этот параметр только на системе ЧПУ, настроенной на раздельные коды T и H.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="163"/>
      <source>The name written in parentheses on the first line, which the control files the program under. Eight characters at most, letters and digits; empty takes the document&apos;s name.</source>
      <translation>Имя, выводимое в круглых скобках в первой строке, под которым система ЧПУ сохраняет программу. Не более восьми букв и цифр; если пусто, используется имя документа.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="169"/>
      <source>Upper-Case Comments</source>
      <translation>Комментарии прописными буквами</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="175"/>
      <source>Write the program name and every text event in upper case, as the control displays them.</source>
      <translation>Выводить имя программы и все текстовые сообщения прописными буквами, как они отображаются на системе ЧПУ.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="181"/>
      <source>Absolute Arc Centers</source>
      <translation>Абсолютные координаты центров дуг</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="187"/>
      <source>Write I and J as the absolute coordinates of the arc center, which is how a Delta reads them. Off, I and J are offsets from the start point.</source>
      <translation>Выводить I и J как абсолютные координаты центра дуги, как их интерпретирует Delta. Если отключено, I и J задают смещения относительно начальной точки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="193"/>
      <source>Second Reference Plane (O)</source>
      <translation>Вторая опорная плоскость (O)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="201"/>
      <source>Write the operation&apos;s clearance height as the O word of every quill cycle: the absolute Z the tool returns to before the rapid to the next hole, so it clears a clamp the R plane would not. Off, the cycle retracts to R between holes.</source>
      <translation>Выводить высоту свободного перемещения операции как слово O каждого цикла перемещения пиноли: абсолютную координату Z, к которой инструмент возвращается перед быстрым перемещением к следующему отверстию, чтобы не задеть зажим, находящийся выше плоскости R. Если отключено, между отверстиями инструмент отводится до R.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="207"/>
      <source>XYZ Move After Tool Change</source>
      <translation>Перемещение по XYZ после смены инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="214"/>
      <source>A Delta refuses a program whose first move after M6 does not command all three axes. The first rapid with a Z after a tool change gets X0 Y0 when it carries no XY of its own.</source>
      <translation>Delta отклоняет программу, если в первом перемещении после M6 не заданы все три оси. К первому быстрому перемещению с Z после смены инструмента добавляются X0 Y0, если в нём не заданы собственные координаты XY.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="220"/>
      <source>End-of-File Marker (E)</source>
      <translation>Маркер конца файла (E)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="226"/>
      <source>Write E on the last line. The control reads it as end of file when loading from external media and strips it from the stored program.</source>
      <translation>Выводить E в последней строке. При загрузке с внешнего носителя система ЧПУ воспринимает его как конец файла и удаляет из сохраняемой программы.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="237"/>
      <source>Dynapath post processor</source>
      <translation>Постпроцессор Dynapath</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="543"/>
      <source>Sequence numbers would reach N{last}; a Dynapath stops at N{max}. Turn line numbers off, lower the increment, or split the output.</source>
      <translation>Нумерация кадров достигнет N{last}, тогда как Dynapath поддерживает только до N{max}. Отключите нумерацию строк, уменьшите шаг нумерации или разделите вывод.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/marlin_post.py" line="85"/>
      <source>Marlin post processor</source>
      <translation>Постпроцессор Marlin</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/grbl_post.py" line="64"/>
      <source>Grbl post processor</source>
      <translation>Постпроцессор Grbl</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="170"/>
      <source>Automatic Tool Changer</source>
      <translation>Автоматическое устройство смены инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="176"/>
      <source>Enable if machine has automatic tool changer. If disabled, tool changes will pause for manual intervention.</source>
      <translation>Включите, если станок имеет автоматическую смену инструмента. Если отключено, смена инструмента будет приостанавливаться для ручного вмешательства.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="182"/>
      <source>Automatic Spindle Control</source>
      <translation>Автоматическое управление шпинделем</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="188"/>
      <source>Enable if machine has automatic spindle speed control. If disabled, spindle commands will prompt for manual adjustment.</source>
      <translation>Включите, если станок имеет автоматическое управление частотой вращения шпинделя. Иначе при выполнении команд шпинделя будет запрашиваться ручная настройка.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="195"/>
      <source>OpenSBP post processor for ShopBot controllers</source>
      <translation>Постпроцессор OpenSBP для контроллеров ShopBot</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/centroid_post.py" line="87"/>
      <source>Centroid post processor</source>
      <translation>Постпроцессор Centroid</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/estlcam_post.py" line="81"/>
      <source>Use Alternative Tool Change</source>
      <translation>Использовать альтернативную смену инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/estlcam_post.py" line="83"/>
      <source>Use M0 instead of M6 for tool changes</source>
      <translation>Использовать M0 вместо M6 для смены инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/estlcam_post.py" line="90"/>
      <source>Estlcam post processor</source>
      <translation>Постпроцессор Estlcam</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="105"/>
      <source>Pierce Delay</source>
      <translation>Задержка прожига</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="112"/>
      <source>Pierce delay in milliseconds to wait after torch ignites (M3) before starting movement</source>
      <translation>Задержка прожига в миллисекундах после зажигания горелки (M3) перед началом движения</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="118"/>
      <source>Cooling Delay</source>
      <translation>Задержка охлаждения</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="125"/>
      <source>Cooling delay in milliseconds to wait after torch extinguishes (M5) before movement</source>
      <translation>Задержка охлаждения в миллисекундах после гашения горелки (M5) перед движением</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="131"/>
      <source>Marking Delay</source>
      <translation>Задержка маркировки</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="138"/>
      <source>Marking delay in milliseconds to wait after torch ignites (M3) when making a mark</source>
      <translation>Задержка маркировки в миллисекундах после зажигания горелки (M3) при нанесении метки</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="143"/>
      <source>Control Method For Cutter</source>
      <translation>Способ управления резаком</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="151"/>
      <source>Z_Control: Torch ignites (M3) on Z- movement and extinguishes (M5) on Z+ movement.
G0_Control: Torch ignites (M3) on change from G0 to G1 and extinguishes (M5) on G1 to G0.
Spindle_Control: Any M3/M5 commands are output as-is.</source>
      <translation>Z_Control: резак включается (M3) при движении по Z- и выключается (M5) при движении по Z+.
G0_Control: резак включается (M3) при переходе с G0 на G1 и выключается (M5) при переходе с G1 на G0.
Spindle_Control: команды M3/M5 выводятся без изменений.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="157"/>
      <source>Force Rapid Feeds</source>
      <translation>Принудительный быстрый ход</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="163"/>
      <source>Force rapid-feed speeds for all feed specified commands. Useful for dry runs to verify paths without cutting.</source>
      <translation>Принудительно использовать скорости быстрого хода для всех команд с заданной подачей. Полезно при пробных прогонах для проверки траектории без резания.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="169"/>
      <source>Mark Entry Points Only</source>
      <translation>Только маркировка точек входа</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="175"/>
      <source>Mark first entry points only (for drilling prep). Skips cutting moves and only marks where the torch would pierce.</source>
      <translation>Отмечать только начальные точки врезания (для подготовки к сверлению). Перемещения резания пропускаются; отмечаются только точки прожига.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="180"/>
      <source>Strip Z Parameters</source>
      <translation>Удалять параметры Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="184"/>
      <source>Skips Z parameters from output should the machine not support them</source>
      <translation>Исключает параметры Z из вывода, если станок их не поддерживает</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="189"/>
      <source>Strip F Parameters</source>
      <translation>Удалять параметры F</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="193"/>
      <source>Skips F parameters from output should the machine not support them</source>
      <translation>Исключает параметры F из вывода, если станок их не поддерживает</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="200"/>
      <source>Generic Sheet Cutting post processor</source>
      <translation>Универсальный постпроцессор для раскроя листов</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="419"/>
      <source>Adaptive operation couldn&apos;t determine the boundary wire. Did you select base geometry?</source>
      <translation>Не удалось определить ограничивающий контур адаптивной операции. Выбрана ли базовая геометрия?</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/Generator/leadinout.py" line="950"/>
      <source>Exceeded length in cutTravelEnd</source>
      <translation>Превышена длина в cutTravelEnd</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/Generator/leadinout.py" line="971"/>
      <source>Exceeded length in cutTravelBegin</source>
      <translation>Превышена длина в cutTravelBegin</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/ballend.py" line="47"/>
      <source>{0} {1}-flute ballend, {2} cutting edge</source>
      <translation type="unfinished">{0} {1}-flute ballend, {2} cutting edge</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/radius.py" line="47"/>
      <source>R{0} radius mill, {1} shank, {2}-flute</source>
      <translation type="unfinished">R{0} radius mill, {1} shank, {2}-flute</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/endmill.py" line="47"/>
      <source>{0} {1}-flute endmill, {2} cutting edge</source>
      <translation type="unfinished">{0} {1}-flute endmill, {2} cutting edge</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/drill.py" line="47"/>
      <source>{0} drill, {1} tip, {2}-flute</source>
      <translation type="unfinished">{0} drill, {1} tip, {2}-flute</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/chamfer.py" line="47"/>
      <source>{0} {1} chamfer bit, {2}-flute</source>
      <translation type="unfinished">{0} {1} chamfer bit, {2}-flute</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/vbit.py" line="47"/>
      <source>{0} {1} v-bit, {2}-flute</source>
      <translation type="unfinished">{0} {1} v-bit, {2}-flute</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/probe.py" line="47"/>
      <source>{0} probe, {1} length, {2} shaft</source>
      <translation type="unfinished">{0} probe, {1} length, {2} shaft</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/bullnose.py" line="54"/>
      <source>{0} {1}-flute bullnose, {2} cutting edge, {3} corner radius</source>
      <translation type="unfinished">{0} {1}-flute bullnose, {2} cutting edge, {3} corner radius</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/dovetail.py" line="47"/>
      <source>{0} {1} dovetail bit, {2}-flute</source>
      <translation type="unfinished">{0} {1} dovetail bit, {2}-flute</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/tap.py" line="74"/>
      <source>{0} {1} {2} tap, {3}-flute, {4} cutting edge</source>
      <translation type="unfinished">{0} {1} {2} tap, {3}-flute, {4} cutting edge</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/threadmill.py" line="47"/>
      <source>{0} thread mill, {1}-flute, {2} cutting angle</source>
      <translation type="unfinished">{0} thread mill, {1}-flute, {2} cutting angle</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/slittingsaw.py" line="47"/>
      <source>{0} slitting saw, {1} blade, {2}-flute</source>
      <translation type="unfinished">{0} slitting saw, {1} blade, {2}-flute</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/taperedballnose.py" line="51"/>
      <source>{0} tip, {1} taper, {2}-flute tapered ball nose, {3} cutting edge</source>
      <translation type="unfinished">{0} tip, {1} taper, {2}-flute tapered ball nose, {3} cutting edge</translation>
    </message>
  </context>
  <context>
    <name>CAM_Drilling</name>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="69"/>
      <source>Tapping</source>
      <translation>Нажатие Сверления</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="72"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="73"/>
      <source>Tool Tip</source>
      <translation>Вершина инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="74"/>
      <source>2x Tool Tip</source>
      <translation>2× вершина инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="587"/>
      <source>Tapping strategy requires a Tap tool with Pitch</source>
      <translation>Для нарезания резьбы необходим метчик с заданным шагом (Pitch)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="661"/>
      <source>Tapping strategy requires a Tap tool with non-zero Pitch</source>
      <translation>Для нарезания резьбы необходим метчик с ненулевым шагом (Pitch)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="671"/>
      <source>Tapping strategy requires a ToolController with non-zero SpindleSpeed</source>
      <translation>Для нарезания резьбы необходим ToolController с ненулевой частотой вращения шпинделя (SpindleSpeed)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="68"/>
      <location filename="../../../Path/Op/Gui/Drilling.py" line="312"/>
      <source>Drilling</source>
      <translation>Сверление</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Drilling.py" line="316"/>
      <source>Creates a Drilling toolpath from the features of a base object</source>
      <translation>Создает траекторию сверления на основе элементов базового объекта</translation>
    </message>
  </context>
  <context>
    <name>CAM_Helix</name>
    <message>
      <location filename="../../../Path/Op/Gui/Helix.py" line="206"/>
      <source>Helix</source>
      <translation>Объёмная Спираль</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Helix.py" line="207"/>
      <source>Creates a Helical toolpath from the features of a base object</source>
      <translation>Создаёт винтовую траекторию обработки по элементам базового объекта</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="91"/>
      <source>CW</source>
      <translation>ПЧ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="92"/>
      <source>CCW</source>
      <translation>ПРЧ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="95"/>
      <location filename="../../../Path/Op/Helix.py" line="103"/>
      <source>Inside</source>
      <translation>Внутри</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="96"/>
      <location filename="../../../Path/Op/Helix.py" line="104"/>
      <source>Outside</source>
      <translation>Снаружи</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="99"/>
      <source>Climb</source>
      <translation>Подъём</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="100"/>
      <source>Conventional</source>
      <translation>Соглашения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="334"/>
      <source>Faces Cone angle is not identical</source>
      <translation>Углы конусов граней не совпадают</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="341"/>
      <source>Automatic cone angle definition allowed only for cone faces</source>
      <translation>Автоматическое определение угла конуса доступно только для конических граней</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="382"/>
      <source>OverrideProfileDiameter can not be less than tool diameter {0}</source>
      <translation type="unfinished">OverrideProfileDiameter can not be less than tool diameter {0}</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="785"/>
      <source>Skipped hole at position %s</source>
      <translation>Пропущено отверстие в позиции %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="877"/>
      <source>Spiral outer radius {0} is equal or less than inner {1}</source>
      <translation type="unfinished">Spiral outer radius {0} is equal or less than inner {1}</translation>
    </message>
  </context>
  <context>
    <name>CAM_Pocket</name>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="73"/>
      <source>Boundbox</source>
      <translation>Габариты</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="74"/>
      <source>Face Region</source>
      <translation>Область грани</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="75"/>
      <source>Perimeter</source>
      <translation>Периметр</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="76"/>
      <source>Stock</source>
      <translation>Заготовка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="118"/>
      <source>Collectively</source>
      <translation>Совместно</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="119"/>
      <source>Individually</source>
      <translation>Индивидуально</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="63"/>
      <source>Climb</source>
      <translation>Подъём</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="64"/>
      <source>Conventional</source>
      <translation>Соглашения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="67"/>
      <source>Center</source>
      <translation>По центру</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="68"/>
      <source>Edge</source>
      <translation>Ребро</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="71"/>
      <source>ZigZag</source>
      <translation>Зигзаг</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="72"/>
      <source>Offset</source>
      <translation>Смещение</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="75"/>
      <source>No clearing</source>
      <translation>Без выборки материала</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="78"/>
      <source>Automatic</source>
      <translation>Автоматически</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="79"/>
      <source>Manual</source>
      <translation>Руководство</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="73"/>
      <source>Line</source>
      <translation>Линия</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="74"/>
      <source>Grid</source>
      <translation>Сетка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/FeatureExtension.py" line="180"/>
      <source>Normal</source>
      <translation>Основная</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/FeatureExtension.py" line="181"/>
      <source>X</source>
      <translation>X</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/FeatureExtension.py" line="182"/>
      <source>Y</source>
      <translation>Y</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/FeatureExtension.py" line="186"/>
      <source>Extensions</source>
      <translation>Расширения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PocketBase.py" line="239"/>
      <source>Set start point: %s, %s</source>
      <translation>Установить начальную точку: %s, %s</translation>
    </message>
  </context>
  <context>
    <name>CAM_Slot</name>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="103"/>
      <source>New property added to</source>
      <translation>Новое свойство добавлено в</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="105"/>
      <source>Check default value(s).</source>
      <translation>Проверьте значение(я) по умолчанию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="241"/>
      <source>Directional</source>
      <translation>Однонаправленная</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="242"/>
      <source>Bidirectional</source>
      <translation>Двунаправленная</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="245"/>
      <source>Start to End</source>
      <translation>Начать до конца</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="246"/>
      <source>Perpendicular</source>
      <translation>Перпендикулярно</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="249"/>
      <location filename="../../../Path/Op/Slot.py" line="261"/>
      <source>Center of Mass</source>
      <translation>Центр масс</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="251"/>
      <location filename="../../../Path/Op/Slot.py" line="263"/>
      <source>Center of Bounding Box</source>
      <translation>Центр габаритов детали</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="254"/>
      <location filename="../../../Path/Op/Slot.py" line="266"/>
      <source>Lowest Point</source>
      <translation>Низшая точка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="255"/>
      <location filename="../../../Path/Op/Slot.py" line="267"/>
      <source>Highest Point</source>
      <translation>Высшая точка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="256"/>
      <source>Long Edge</source>
      <translation>По длинной стороне</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="257"/>
      <source>Short Edge</source>
      <translation>По короткой стороне</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="258"/>
      <location filename="../../../Path/Op/Slot.py" line="268"/>
      <source>Vertex</source>
      <translation>Вершина</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="595"/>
      <source>No Base Geometry object in the operation.</source>
      <translation>В операции отсутствует объект базовой геометрии.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="606"/>
      <source>Custom points are identical. No slot path will be generated</source>
      <translation>Заданные вручную точки совпадают. Траектория обработки паза не будет создана</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="615"/>
      <source>Custom points not at same Z height. No slot path will be generated</source>
      <translation>Заданные вручную точки имеют разные координаты Z. Траектория обработки паза не будет создана</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="642"/>
      <source>Only one or two shapes should be selected.</source>
      <translation>Должна быть выбрана только одна или две фигуры.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="674"/>
      <source>Current Extend Radius value produces negative arc radius.</source>
      <translation>Текущее значение увеличения радиуса приводит к отрицательному радиусу дуги.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="690"/>
      <source>No path extensions available for full circles.</source>
      <translation>Удлинение траектории для полных окружностей недоступно.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="718"/>
      <location filename="../../../Path/Op/Slot.py" line="853"/>
      <source>operation collides with model.</source>
      <translation>операция вызывает столкновение с моделью.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="817"/>
      <location filename="../../../Path/Op/Slot.py" line="1086"/>
      <source>Verify slot path start and end points.</source>
      <translation>Проверьте начальную и конечную точки траектории обработки паза.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="824"/>
      <source>Shapes should be parallel to create slot between them.</source>
      <translation>Фигуры должны быть параллельны, чтобы создать паз между ними.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="917"/>
      <source>Points not defined.</source>
      <translation>Точки не определены.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="932"/>
      <source>Only one vertex selected. Add another feature to the Base Geometry.</source>
      <translation>Выбрана только одна вершина. Добавьте другой элемент в базовую геометрию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="963"/>
      <source>A single selected face must have four edges.</source>
      <translation>Одна выбранная грань должна иметь четыре ребра.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1128"/>
      <source>Can not create slot from this circle</source>
      <translation>Невозможно создать паз из этой окружности</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1132"/>
      <source>Can not create slot from not horizontal circle</source>
      <translation>Невозможно создать паз из негоризонтальной окружности</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1150"/>
      <location filename="../../../Path/Op/Slot.py" line="1168"/>
      <location filename="../../../Path/Op/Slot.py" line="1177"/>
      <source>Can not create slot from this edge</source>
      <translation>Невозможно создать паз из этого ребра</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1160"/>
      <source>Can not create slot from too small circle</source>
      <translation>Невозможно создать паз из слишком маленькой окружности</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1022"/>
      <source>No parallel edges identified.</source>
      <translation>Параллельных ребер не обнаружено.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1044"/>
      <source>value error.</source>
      <translation>ошибка значения.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1097"/>
      <source>Current tool larger than arc diameter.</source>
      <translation>Диаметр текущего инструмента превышает диаметр дуги.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1195"/>
      <source>Failed to determine point 1 from</source>
      <translation>Не удалось определить точку 1 из</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1205"/>
      <source>Failed to determine point 2 from</source>
      <translation>Не удалось определить точку 2 из</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1218"/>
      <source>Selected geometry not parallel.</source>
      <translation>Выбранная геометрия не параллельна.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1284"/>
      <source>The selected face is not oriented vertically:</source>
      <translation>Выбранная грань не ориентирована по вертикали:</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1665"/>
      <location filename="../../../Path/Op/Slot.py" line="1673"/>
      <source>Current offset value produces negative radius.</source>
      <translation>Текущее значение смещения приводит к отрицательному радиусу.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Slot.py" line="274"/>
      <source>Slot</source>
      <translation>Паз</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Slot.py" line="284"/>
      <source>Create a single horizontal slot between two points.

Points can be specified through selected geometry or custom points.
Allowed selection only from one model:
  - two vertexes,
  - one or two edges,
  - one horizontal or vertical face,
  - one or two vertical faces.</source>
      <translation>Создать один горизонтальный паз между двумя точками.

Точки можно задать через выбранную геометрию или пользовательские точки.
Разрешен выбор только из одной модели:
  - две вершины,
  - одно или два ребра,
  - одна горизонтальная или вертикальная грань,
  - одна или две вертикальные грани.</translation>
    </message>
  </context>
  <context>
    <name>CAM_Surface</name>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="436"/>
      <source>BaseBoundBox</source>
      <translation>БазовыеГабариты</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="437"/>
      <source>Stock</source>
      <translation>Заготовка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="440"/>
      <source>CenterOfMass</source>
      <translation>ЦентрМасс</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="441"/>
      <source>CenterOfBoundBox</source>
      <translation>ЦентрГабаритов</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="442"/>
      <source>XminYmin</source>
      <translation>XminYmin</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="443"/>
      <source>Custom</source>
      <translation>Произвольный</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="446"/>
      <source>Conventional</source>
      <translation>Соглашения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="447"/>
      <source>Climb</source>
      <translation>Подъём</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="450"/>
      <source>Circular</source>
      <translation>Окружность</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="451"/>
      <source>CircularZigZag</source>
      <translation>Круговой зигзаг</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="452"/>
      <source>Line</source>
      <translation>Линия</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="453"/>
      <source>Offset</source>
      <translation>Смещение</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="454"/>
      <source>Spiral</source>
      <translation>Плоская Спираль</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="455"/>
      <source>ZigZag</source>
      <translation>Зигзаг</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="458"/>
      <location filename="../../../Path/Op/Surface.py" line="476"/>
      <source>X</source>
      <translation>X</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="459"/>
      <location filename="../../../Path/Op/Surface.py" line="477"/>
      <source>Y</source>
      <translation>Y</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="462"/>
      <source>Collectively</source>
      <translation>Совместно</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="463"/>
      <source>Individually</source>
      <translation>Индивидуально</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="466"/>
      <source>Single-pass</source>
      <translation>Одноразовый переход</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="467"/>
      <source>Multi-pass</source>
      <translation>Многопроходный</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="470"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="471"/>
      <source>Only</source>
      <translation>Только</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="472"/>
      <source>First</source>
      <translation>ГОСТ/Европа (First-angle projection)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="473"/>
      <source>Last</source>
      <translation>Последний</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="480"/>
      <source>Planar</source>
      <translation>Плоский</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="481"/>
      <source>Rotational</source>
      <translation>Вращательный</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="591"/>
      <source>The Rotational scan type</source>
      <translation>Тип обработки с вращением</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="592"/>
      <source>the Rotary Surface operation</source>
      <translation>операция обработки поверхности с вращением</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Surface.py" line="269"/>
      <source>3D Surface</source>
      <translation>Обработка 3D-поверхности</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Surface.py" line="270"/>
      <source>Create a 3D Surface Operation from a model</source>
      <translation>Создаёт операцию обработки 3D-поверхности по модели</translation>
    </message>
  </context>
  <context>
    <name>CAM_ThreadMilling</name>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="273"/>
      <source>Custom External</source>
      <translation>Произвольная наружная резьба</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="277"/>
      <source>Custom Internal</source>
      <translation>Произвольная внутренняя резьба</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="281"/>
      <source>Imperial External (2A)</source>
      <translation>Дюймовая наружная резьба (2A)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="285"/>
      <source>Imperial External (3A)</source>
      <translation>Дюймовая наружная резьба (3A)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="289"/>
      <source>Imperial Internal (2B)</source>
      <translation>Дюймовая внутренняя резьба (2B)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="293"/>
      <source>Imperial Internal (3B)</source>
      <translation>Дюймовая внутренняя резьба (3B)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="297"/>
      <source>Metric External (4G6G)</source>
      <translation>Наружная метрическая (4G6G)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="301"/>
      <source>Metric External (6G)</source>
      <translation>Наружная метрическая (6G)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="305"/>
      <source>Metric Internal (6H)</source>
      <translation>Внутренняя метрическая (6H)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="311"/>
      <source>LeftHand</source>
      <translation>Левая резьба</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="315"/>
      <source>RightHand</source>
      <translation>Правая резьба</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="321"/>
      <source>Climb</source>
      <translation>Подъём</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="325"/>
      <source>Conventional</source>
      <translation>Соглашения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/ThreadMilling.py" line="258"/>
      <source>Thread Milling</source>
      <translation>Фрезерование резьбы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/ThreadMilling.py" line="262"/>
      <source>Creates a Thread Milling toolpath from features of a base object</source>
      <translation>Создает траекторию резьбофрезерования на основе элементов базового объекта</translation>
    </message>
  </context>
  <context>
    <name>CAM_Vcarve</name>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="693"/>
      <source>VCarve requires an engraving cutter with a cutting edge angle</source>
      <translation>Для V-образного гравирования требуется гравировальная фреза с заданным углом режущей кромки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="699"/>
      <source>Engraver cutting edge angle must be &lt; 180 degrees.</source>
      <translation>Угол режущей кромки гравировального инструмента должен быть &lt; 180 градусов.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="220"/>
      <source>Vcarve</source>
      <translation>V-образное гравирование</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="221"/>
      <source>Creates a medial line engraving toolpath</source>
      <translation>Создаёт траекторию гравирования по срединной линии</translation>
    </message>
  </context>
  <context>
    <name>CAM_Array</name>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="827"/>
      <source>Array</source>
      <translation>Массив</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="828"/>
      <source>Creates an array from selected toolpaths</source>
      <translation>Создает массив из выбранных траекторий инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="861"/>
      <source>Arrays can be created only from toolpath operations.</source>
      <translation>Массивы могут быть созданы только из операций траектории инструмента.</translation>
    </message>
  </context>
  <context>
    <name>CAM_Comment</name>
    <message>
      <location filename="../../../Path/Op/Gui/Comment.py" line="104"/>
      <source>Comment</source>
      <translation>Комментарий</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Comment.py" line="105"/>
      <source>Adds a Comment to the CNC program</source>
      <translation>Добавляет комментарий к программе ЧПУ</translation>
    </message>
  </context>
  <context>
    <name>CAM_Copy</name>
    <message>
      <location filename="../../../Path/Op/Gui/Copy.py" line="94"/>
      <source>Copy</source>
      <translation>Копировать</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Copy.py" line="95"/>
      <source>Creates a linked copy of another toolpath</source>
      <translation>Создает связанную копию другой траектории инструмента</translation>
    </message>
  </context>
  <context>
    <name>CAM_Custom</name>
    <message>
      <location filename="../../../Path/Op/Gui/Custom.py" line="139"/>
      <source>Select file containing the gcode</source>
      <translation>Выберите файл, содержащий G-код</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Custom.py" line="154"/>
      <source>Custom</source>
      <translation>Произвольный</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Custom.py" line="155"/>
      <source>Create custom G-code snippet</source>
      <translation>Создать пользовательский фрагмент G-кода</translation>
    </message>
  </context>
  <context>
    <name>CAM_Deburr</name>
    <message>
      <location filename="../../../Path/Op/Gui/Deburr.py" line="136"/>
      <source>Deburr</source>
      <translation>Удаление заусенцев</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Deburr.py" line="137"/>
      <source>Creates a Deburr toolpath along Edges or around Faces</source>
      <translation>Создает траекторию удаления заусенцев вдоль кромок или вокруг граней</translation>
    </message>
  </context>
  <context>
    <name>CAM_Engrave</name>
    <message>
      <location filename="../../../Path/Op/Gui/Engrave.py" line="193"/>
      <source>Engrave</source>
      <translation>Гравировка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Engrave.py" line="196"/>
      <source>Creates an Engraving toolpath around a Draft ShapeString</source>
      <translation>Создает траекторию гравировки по объекту фигуро-текста из верстака наброска</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="63"/>
      <location filename="../../../Path/Op/Engrave.py" line="194"/>
      <source>Bidirectional</source>
      <translation>Двунаправленная</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="64"/>
      <location filename="../../../Path/Op/Engrave.py" line="193"/>
      <source>Directional</source>
      <translation>Однонаправленная</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="67"/>
      <source>Automatic</source>
      <translation>Автоматически</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="68"/>
      <source>Manual</source>
      <translation>Руководство</translation>
    </message>
  </context>
  <context>
    <name>CAM_MillFace</name>
    <message>
      <location filename="../../../Path/Op/Gui/MillFace.py" line="76"/>
      <source>Face</source>
      <translation>Грань</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/MillFace.py" line="77"/>
      <source>Create a Facing Operation from a model or face</source>
      <translation>Создать операцию торцевого фрезерования по модели или поверхности</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="96"/>
      <source>The Face operation</source>
      <translation>Операция обработки торца</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="97"/>
      <source>the Mill Facing operation</source>
      <translation>операция торцевого фрезерования</translation>
    </message>
  </context>
  <context>
    <name>CAM_Pocket3D</name>
    <message>
      <location filename="../../../Path/Op/Gui/Pocket.py" line="58"/>
      <source>3D Pocket</source>
      <translation>трёхмерный карман</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Pocket.py" line="59"/>
      <source>Creates a 3D Pocket toolpath from a face or faces</source>
      <translation>Создаёт траекторию обработки трёхмерного кармана по выбранным граням</translation>
    </message>
  </context>
  <context>
    <name>CAM_Pocket_Shape</name>
    <message>
      <location filename="../../../Path/Op/Gui/PocketShape.py" line="73"/>
      <source>Pocket Shape</source>
      <translation>Форма кармана</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PocketShape.py" line="74"/>
      <source>Creates a pocket toolpath from a face or faces</source>
      <translation>Создаёт траекторию обработки кармана по одной или нескольким граням</translation>
    </message>
  </context>
  <context>
    <name>CAM_SimpleCopy</name>
    <message>
      <location filename="../../../Path/Op/Gui/SimpleCopy.py" line="59"/>
      <source>Simple Copy</source>
      <translation>Простая копия</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/SimpleCopy.py" line="64"/>
      <source>Creates a non-parametric copy of another toolpath
Several operations can be used with identical tool controller and coolant mode</source>
      <translation>Создаёт непараметрическую копию другой траектории инструмента
Можно использовать несколько операций с одинаковым контроллером инструмента и режимом подачи СОЖ</translation>
    </message>
  </context>
  <context>
    <name>CAM_Stop</name>
    <message>
      <location filename="../../../Path/Op/Gui/Stop.py" line="109"/>
      <source>Stop</source>
      <translation>Остановить</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Stop.py" line="112"/>
      <source>Adds an optional or mandatory stop to the program</source>
      <translation>Добавляет необязательный или обязательный останов в программу</translation>
    </message>
  </context>
  <context>
    <name>CAM_Waterline</name>
    <message>
      <location filename="../../../Path/Op/Gui/Waterline.py" line="199"/>
      <source>Waterline</source>
      <translation>Ватерлиния</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Waterline.py" line="200"/>
      <source>Create a Waterline toolpath from a model</source>
      <translation>Создаёт траекторию обработки по горизонтальным сечениям (Waterline) на основе модели</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="582"/>
      <source>The Waterline operation</source>
      <translation>Операция обработки по контурам постоянной высоты</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="585"/>
      <source>the Planar Surface operation with Strategy set to &apos;Waterline&apos;</source>
      <translation>операция обработки плоской поверхности со стратегией &apos;Waterline&apos;</translation>
    </message>
  </context>
  <context>
    <name>CAM_Post</name>
    <message>
      <location filename="../../../Path/Post/Command.py" line="116"/>
      <source>Post Process</source>
      <translation>Выполнить постобработку</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Command.py" line="118"/>
      <source>Post Processes the selected Job</source>
      <translation>Выполняет постобработку выбранного задания</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Command.py" line="212"/>
      <source>Post process not executed. Job not defined</source>
      <translation type="unfinished">Post process not executed. Job not defined</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1542"/>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="176"/>
      <source>(Legacy post-processor)</source>
      <translation>(Устаревший постпроцессор)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="197"/>
      <source>The %T, %t, %W and %O substitutions name the section of a split output. The job is not splitting its output, so they are ignored.
</source>
      <translation>Подстановки %T, %t, %W и %O задают имя части разделённого вывода. Задание не разделяет вывод, поэтому они игнорируются.
</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3612"/>
      <source>&apos;{}&apos; commands spindle speed {} rpm, below the machine minimum of {} rpm</source>
      <translation>&apos;{}&apos; задаёт частоту вращения шпинделя {} об/мин, ниже минимально допустимой для станка ({} об/мин)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3624"/>
      <source>&apos;{}&apos; commands spindle speed {} rpm, above the machine maximum of {} rpm</source>
      <translation>&apos;{}&apos; задаёт частоту вращения шпинделя {} об/мин, выше максимально допустимой для станка ({} об/мин)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3648"/>
      <source>Machine defines {} toolheads; spindle speed was not checked against their limits</source>
      <translation>Для станка задано {} инструментальных головок; частота вращения шпинделя не проверялась по их предельным значениям</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="127"/>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1076"/>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1089"/>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1103"/>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1113"/>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1152"/>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1190"/>
      <source>Generate Output</source>
      <translation>Сформировать выходные данные</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="169"/>
      <source>Post Processing - Job: {}</source>
      <translation>Постобработка — задание: {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="338"/>
      <source>Postprocessor Properties</source>
      <translation>Свойства постпроцессора</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="560"/>
      <source>(no fixtures defined)</source>
      <translation>(приспособления не определены)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="690"/>
      <source>No issues found.</source>
      <translation>Проблем не найдено.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="723"/>
      <source>{} critical issue(s) — review before machining.</source>
      <translation>{} критических проблем — проверьте перед обработкой.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="730"/>
      <source>{} advisory notice(s) found.</source>
      <translation>Найдено {} предупреждений.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="750"/>
      <source>Operations ({}/{})</source>
      <translation>Операции ({}/{})</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="756"/>
      <source>Warnings (!) {}</source>
      <translation>Предупреждения (!) {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="759"/>
      <source>Warnings {}</source>
      <translation>Предупреждения {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="762"/>
      <source>Warnings</source>
      <translation>Предупреждения</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="817"/>
      <source>Workplan</source>
      <translation>План работы</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1079"/>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1092"/>
      <source>The selected machine has no post-processor configured.</source>
      <translation>Для выбранного станка не настроен постпроцессор.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1104"/>
      <source>No post-processor configured for this job.</source>
      <translation>Для этого задания не настроен постпроцессор.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1114"/>
      <source>Could not load post-processor &apos;{0}&apos;.</source>
      <translation type="unfinished">Could not load post-processor &apos;{0}&apos;.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1153"/>
      <source>Post-processor returned no output.</source>
      <translation>Постпроцессор не вернул выходных данных.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1191"/>
      <source>Error during generation:
{}</source>
      <translation>Ошибка формирования выходных данных:
{}</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1251"/>
      <source>Rename</source>
      <translation>Переименовать</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1339"/>
      <source>Select Output Folder</source>
      <translation>Выберите каталог вывода</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1374"/>
      <source>{} error(s) while saving:
{}</source>
      <translation>{} ошибок при сохранении:
{}</translation>
    </message>
  </context>
  <context>
    <name>CAM_Gcode_pre</name>
    <message>
      <location filename="../../../Path/Post/scripts/gcode_pre.py" line="225"/>
      <source>No active document</source>
      <translation>Нет активного документа</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/gcode_pre.py" line="228"/>
      <source>No job object</source>
      <translation>Нет объекта задания</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolController</name>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="241"/>
      <source>Forward</source>
      <translation>Вперёд</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="242"/>
      <source>Reverse</source>
      <translation>Развернуть</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="243"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="160"/>
      <source>Tool Controller</source>
      <translation>Контроллер инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="163"/>
      <source>Adds a new tool controller to the active job</source>
      <translation>Добавляет новый контроллер инструмента в активное задание</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="259"/>
      <source>Feeds and Speeds Wizard</source>
      <translation>Мастер расчёта режимов резания</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="364"/>
      <source>Tool Number In Use</source>
      <translation>Номер инструмента уже используется</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="365"/>
      <source>Tool number {} is already used by {}.</source>
      <translation>Номер инструмента {} уже используется в {}.</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitSave</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="83"/>
      <source>Save Tool</source>
      <translation>Сохранить инструмент</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="86"/>
      <source>Saves an existing toolbit object to a file</source>
      <translation>Сохранить существующий инструмент в файл</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitLoad</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="129"/>
      <source>Load Tool</source>
      <translation>Загрузить Инструмент</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="132"/>
      <source>Loads an existing toolbit object from a file</source>
      <translation>Загрузить существующий инструмент из файла</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBit</name>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="379"/>
      <source>Error Saving Library</source>
      <translation>Ошибка сохранения библиотеки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="62"/>
      <source>Toolbit Selector</source>
      <translation>Выбор инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="92"/>
      <source>Open Library Editor</source>
      <translation>Открыть редактор библиотеки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="93"/>
      <source>Add to Job</source>
      <translation>Добавить к заданию</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="94"/>
      <source>Close</source>
      <translation>Закрыть</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="180"/>
      <source>Tool number for {}:</source>
      <translation>Номер инструмента для {}:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="184"/>
      <source>Tool number {} is already used by {}.
Tool number for {}:</source>
      <translation>Номер инструмента {} уже используется в {}.
Номер инструмента для {}:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="188"/>
      <source>Tool Number</source>
      <translation>Инструмент №</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="225"/>
      <source>No Job Found</source>
      <translation>Заданий не найдено</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="226"/>
      <source>Create a Job first.</source>
      <translation>Сначала создайте задание.</translation>
    </message>
  </context>
  <context>
    <name>CAM_Profile</name>
    <message>
      <location filename="../../../Path/Op/Gui/Profile.py" line="212"/>
      <source>Set start point: %s, %s</source>
      <translation>Установить начальную точку: %s, %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Profile.py" line="235"/>
      <source>Profile</source>
      <translation>Профиль</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Profile.py" line="236"/>
      <source>Profile entire model, selected face(s) or selected edge(s)</source>
      <translation>Обработать контур всей модели, выбранных граней или выбранных рёбер</translation>
    </message>
  </context>
  <context>
    <name>CAM_Camotics</name>
    <message>
      <location filename="../../../Path/Main/Gui/Camotics.py" line="316"/>
      <source>CAMotics</source>
      <translation>CAMotics</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Camotics.py" line="318"/>
      <source>Simulates using CAMotics</source>
      <translation>Моделирование с использованием CAMotics</translation>
    </message>
  </context>
  <context>
    <name>CAM_DrillingTools</name>
    <message>
      <location filename="../../../InitGui.py" line="206"/>
      <source>Drilling Operations</source>
      <translation>Операции сверления</translation>
    </message>
  </context>
  <context>
    <name>CAM_Tapping</name>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="70"/>
      <source>G98</source>
      <translation>G98</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="71"/>
      <source>G99</source>
      <translation>G99</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="74"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="75"/>
      <source>Drill Tip</source>
      <translation>Наконечник сверла</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="76"/>
      <source>2x Drill Tip</source>
      <translation>Две длины вершины сверла</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="297"/>
      <source>The Tapping operation</source>
      <translation>Операция нарезания резьбы метчиком</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="298"/>
      <source>the Drilling operation with Strategy set to &apos;Tapping&apos;</source>
      <translation>операция сверления со стратегией &apos;Tapping&apos;</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Tapping.py" line="172"/>
      <source>Tapping</source>
      <translation>Нарезание резьбы метчиком</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Tapping.py" line="176"/>
      <source>Creates a Tapping toolpath from the features of a base object</source>
      <translation>Создаёт траекторию нарезания резьбы метчиком по элементам базового объекта</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupTools</name>
    <message>
      <location filename="../../../InitGui.py" line="217"/>
      <source>Dressup Operations</source>
      <translation>Модификаторы траекторий</translation>
    </message>
  </context>
  <context>
    <name>DressupArray</name>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="187"/>
      <source>Removing CoolantMode property from {} as base operation&apos;s CoolantMode is now used.</source>
      <translation>Удаляется свойство CoolantMode из {}, поскольку теперь используется CoolantMode базовой операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="197"/>
      <source>Removing ToolController property from {} as base operation&apos;s ToolController is now used.</source>
      <translation>Удаляется свойство ToolController из {}, поскольку теперь используется ToolController базовой операции.</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupArray</name>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="393"/>
      <source>The selected object is not a path</source>
      <translation>Выделенный объект не является траекторией</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Array.py" line="60"/>
      <source>Array</source>
      <translation>Массив</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Array.py" line="64"/>
      <source>Creates an array from a selected toolpath</source>
      <translation>Создает массив из выбранной траектории инструмента</translation>
    </message>
  </context>
  <context>
    <name>CAM_OpActiveToggle</name>
    <message>
      <location filename="../../../PathCommands.py" line="181"/>
      <source>Toggle Operation</source>
      <translation>Включить/отключить операцию</translation>
    </message>
    <message>
      <location filename="../../../PathCommands.py" line="185"/>
      <source>Toggles the active state of the operation</source>
      <translation>Переключает состояние активности операции</translation>
    </message>
  </context>
  <context>
    <name>CAM_OperationCopy</name>
    <message>
      <location filename="../../../PathCommands.py" line="251"/>
      <source>Copy Operation</source>
      <translation>Копировать операцию</translation>
    </message>
    <message>
      <location filename="../../../PathCommands.py" line="252"/>
      <source>Copies the operation in the job</source>
      <translation>Копирует операцию в задании</translation>
    </message>
  </context>
  <context>
    <name>Param1</name>
    <message>
      <location filename="../../../CAMTests/TestPathToolShapeClasses.py" line="38"/>
      <source>Parameter 1</source>
      <translation>Параметр 1</translation>
    </message>
  </context>
  <context>
    <name>Param2</name>
    <message>
      <location filename="../../../CAMTests/TestPathToolShapeClasses.py" line="42"/>
      <source>Parameter 2</source>
      <translation>Параметр 2</translation>
    </message>
  </context>
  <context>
    <name>CAM_PropertyBag</name>
    <message>
      <location filename="../../../Path/Base/Gui/PropertyBag.py" line="428"/>
      <source>Property Bag</source>
      <translation>Хранилище свойств</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/Gui/PropertyBag.py" line="432"/>
      <source>Creates an object which can be used to store reference properties</source>
      <translation>Создает объект, который можно использовать для хранения ссылочных свойств.</translation>
    </message>
  </context>
  <context>
    <name>CAM_PreferencesAssets</name>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="50"/>
      <source>Assets</source>
      <translation>Ресурсы</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="56"/>
      <source>Asset Location</source>
      <translation>Расположение ресурсов</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="57"/>
      <source>Default path</source>
      <translation>Путь по умолчанию</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="65"/>
      <source>Note: Select the directory that will contain the Tools folder with Bit/, Shape/, and Library/ subfolders and the Machines/ folder.</source>
      <translation>Примечание: Выберите каталог, который будет содержать папку Tools с подпапками Bit/, Shape/ и Library/, а также папку Machines/.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="70"/>
      <source>Reset</source>
      <translation>Сброс</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="88"/>
      <source>Machines</source>
      <translation>Станки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="96"/>
      <source>Add</source>
      <translation>Добавить</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="97"/>
      <source>Import...</source>
      <translation>Импорт...</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="103"/>
      <source>Create a machine from the probe document of an MTConnect agent</source>
      <translation>Создать станок по документу probe агента MTConnect</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="104"/>
      <source>Edit</source>
      <translation>Редактировать</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="105"/>
      <source>Delete</source>
      <translation>Удалить</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="122"/>
      <source>Check for tool updates from the library when opening a document</source>
      <translation>Проверять наличие обновлений инструментов из библиотеки при открытии документа</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="143"/>
      <source>Select Asset Directory</source>
      <translation>Выберите каталог ресурсов</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="162"/>
      <source>Warning</source>
      <translation>Предупреждения</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="163"/>
      <source>The selected asset path is not writable.</source>
      <translation>Выбранный каталог ресурсов недоступен для записи.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="242"/>
      <source>Delete Machine</source>
      <translation>Удалить станок</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="245"/>
      <source>Are you sure you want to delete this machine file?</source>
      <translation>Вы уверены, что хотите удалить этот файл станка?</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitLibraryOpen</name>
    <message>
      <location filename="../../../Path/Tool/library/ui/cmd.py" line="76"/>
      <source>Toolbit Library Manager</source>
      <translation>Менеджер библиотек</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/cmd.py" line="79"/>
      <source>Opens an editor to manage toolbit libraries</source>
      <translation>Открыть редактор для управления библиотеками инструментов</translation>
    </message>
  </context>
  <context>
    <name>ToolBitShape</name>
    <message>
      <location filename="../../../Path/Tool/shape/models/ballend.py" line="36"/>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="36"/>
      <location filename="../../../Path/Tool/shape/models/endmill.py" line="36"/>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="46"/>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="40"/>
      <location filename="../../../Path/Tool/shape/models/bullnose.py" line="44"/>
      <location filename="../../../Path/Tool/shape/models/custom.py" line="42"/>
      <location filename="../../../Path/Tool/shape/models/reamer.py" line="36"/>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="34"/>
      <source>Cutting edge height</source>
      <translation>Высота режущей кромки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/ballend.py" line="40"/>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="40"/>
      <location filename="../../../Path/Tool/shape/models/endmill.py" line="40"/>
      <location filename="../../../Path/Tool/shape/models/drill.py" line="36"/>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="50"/>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="44"/>
      <location filename="../../../Path/Tool/shape/models/bullnose.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/custom.py" line="46"/>
      <location filename="../../../Path/Tool/shape/models/reamer.py" line="40"/>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="38"/>
      <source>Diameter</source>
      <translation>Диаметр</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/ballend.py" line="44"/>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/endmill.py" line="44"/>
      <location filename="../../../Path/Tool/shape/models/drill.py" line="40"/>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="54"/>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/bullnose.py" line="52"/>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="52"/>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="44"/>
      <location filename="../../../Path/Tool/shape/models/custom.py" line="50"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="44"/>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="52"/>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="42"/>
      <source>Flutes</source>
      <translation>Канавки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/ballend.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="52"/>
      <location filename="../../../Path/Tool/shape/models/endmill.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/drill.py" line="44"/>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="58"/>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="52"/>
      <location filename="../../../Path/Tool/shape/models/bullnose.py" line="56"/>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="56"/>
      <location filename="../../../Path/Tool/shape/models/custom.py" line="54"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/reamer.py" line="44"/>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="56"/>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="46"/>
      <source>Overall tool length</source>
      <translation>Общая длина инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/ballend.py" line="52"/>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="56"/>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="62"/>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="56"/>
      <location filename="../../../Path/Tool/shape/models/bullnose.py" line="60"/>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="68"/>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="52"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="60"/>
      <location filename="../../../Path/Tool/shape/models/reamer.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="60"/>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="50"/>
      <source>Shank diameter</source>
      <translation>Диаметр хвостовика</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/ballend.py" line="60"/>
      <source>Ballend</source>
      <translation>Сферическая концевая фреза</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="42"/>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="36"/>
      <source>Cutting edge angle</source>
      <translation>Угол режущей кромки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="60"/>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="66"/>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="60"/>
      <source>Tip diameter</source>
      <translation>Диаметр вершины</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="90"/>
      <source>Chamfer</source>
      <translation>Фаска</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/custom.py" line="66"/>
      <source>Unknown custom shape</source>
      <translation>Неизвестная пользовательская форма инструмента</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="36"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="36"/>
      <source>Crest height</source>
      <translation>Высота гребня</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="40"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="64"/>
      <source>Cutting angle</source>
      <translation>Угол резания</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="44"/>
      <source>Dovetail height</source>
      <translation>Высота ласточкина хвоста</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="48"/>
      <source>Major diameter</source>
      <translation>Основной диаметр</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="60"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="52"/>
      <source>Neck diameter</source>
      <translation>Диаметр шейки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="64"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="56"/>
      <source>Neck length</source>
      <translation>Длина шейки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="76"/>
      <source>Dovetail</source>
      <translation>Фреза «ласточкин хвост»</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/drill.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="56"/>
      <source>Tip angle</source>
      <translation>Угол при вершине</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/endmill.py" line="60"/>
      <source>Endmill</source>
      <translation>Концевая фреза</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/probe.py" line="36"/>
      <source>Ball diameter</source>
      <translation>Диаметр шара</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/probe.py" line="40"/>
      <source>Length of probe</source>
      <translation>Длина измерительного щупа</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/probe.py" line="44"/>
      <source>Shaft diameter</source>
      <translation>Диаметр стержня</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/probe.py" line="52"/>
      <source>Probe</source>
      <translation>Пробник</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/reamer.py" line="56"/>
      <source>Reamer</source>
      <translation>Развёртка</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="36"/>
      <source>Blade thickness</source>
      <translation>Толщина диска</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="40"/>
      <source>Cap diameter</source>
      <translation>Диаметр крышки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="44"/>
      <source>Cap height</source>
      <translation>Высота крышки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="68"/>
      <source>Slitting Saw</source>
      <translation>Дисковая отрезная фреза</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="36"/>
      <source>Cutting edge length</source>
      <translation>Длина режущей части</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="40"/>
      <source>Tap diameter</source>
      <translation>Диаметр метчика</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="48"/>
      <source>Overall length of tap</source>
      <translation>Общая длина метчика</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="60"/>
      <source>Thread pitch</source>
      <translation>Шаг витков</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="68"/>
      <source>Tap</source>
      <translation>Коснуться</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="40"/>
      <source>Cutting diameter</source>
      <translation>Диаметр резания</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="72"/>
      <source>Thread Mill</source>
      <translation>Резьбовая фреза</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="68"/>
      <source>V-Bit</source>
      <translation>V-образная фреза</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/bullnose.py" line="64"/>
      <source>Corner radius</source>
      <translation>Радиус закругления</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/bullnose.py" line="72"/>
      <source>Bullnose</source>
      <translation>Тороидальная концевая фреза</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="44"/>
      <source>Cutting radius</source>
      <translation>Радиус резания</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="68"/>
      <source>Radius Mill</source>
      <translation>Радиусная фреза</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="54"/>
      <source>Included Taper angle</source>
      <translation>Полный угол конуса</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="58"/>
      <source>Diameter at top of Taper</source>
      <translation>Диаметр в верхней части конуса</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="66"/>
      <source>Tapered Ball Nose</source>
      <translation>Коническая сферическая концевая фреза </translation>
    </message>
  </context>
  <context>
    <name>ToolBitToolBitShapeShapeEndMill</name>
    <message>
      <location filename="../../../Path/Tool/shape/models/endmill.py" line="52"/>
      <location filename="../../../Path/Tool/shape/models/custom.py" line="58"/>
      <source>Shank diameter</source>
      <translation>Диаметр хвостовика</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitCreate</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="53"/>
      <source>New Toolbit</source>
      <translation>Новый инструмент</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="54"/>
      <source>Creates a new toolbit object</source>
      <translation>Создает новый объект инструмента</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitSaveAs</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="78"/>
      <source>Save Tool As…</source>
      <translation>Сохранить инструмент как…</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="81"/>
      <source>Saves an existing toolbit object to a file</source>
      <translation>Сохранить существующий инструмент в файл</translation>
    </message>
  </context>
  <context>
    <name>CAM_Toolbit</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/tablecell.py" line="111"/>
      <source>Pocket</source>
      <translation>Вырезание</translation>
    </message>
  </context>
  <context>
    <name>Frame</name>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="30"/>
      <source>Controller Name / Tool Number</source>
      <translation>Название контроллера / Номер инструмента</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="68"/>
      <source>Horizontal feed</source>
      <translation>Горизонтальная подача</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="94"/>
      <source>Vertical feed</source>
      <translation>Вертикальная подача</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="120"/>
      <source>Lead-in feed</source>
      <translation>Подача при подводе</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="146"/>
      <source>Lead-out feed</source>
      <translation>Подача при отводе</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="172"/>
      <source>Ramp feed</source>
      <translation>Подача при наклонном врезании</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="179"/>
      <source>Feed rate for ramp and helical entry moves</source>
      <translation>Подача при наклонном и спиральном врезании</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="201"/>
      <source>No-Engagement feed</source>
      <translation>Подача вне материала</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="227"/>
      <source>Horizontal rapid</source>
      <translation>Горизонтальный быстрый ход</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="253"/>
      <source>Vertical rapid</source>
      <translation>Вертикальный быстрый ход</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="282"/>
      <source>Spindle</source>
      <translation>Обороты</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="295"/>
      <source>Forward</source>
      <translation>Вперёд</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="300"/>
      <source>Reverse</source>
      <translation>Развернуть</translation>
    </message>
  </context>
  <context>
    <name>LibraryProperties</name>
    <message>
      <location filename="../panels/LibraryProperties.ui" line="14"/>
      <source>Library Property Editor</source>
      <translation>Редактор свойств библиотеки</translation>
    </message>
    <message>
      <location filename="../panels/LibraryProperties.ui" line="34"/>
      <source>Name</source>
      <translation>Название</translation>
    </message>
  </context>
  <context>
    <name>ShapeSelector</name>
    <message>
      <location filename="../panels/ShapeSelector.ui" line="14"/>
      <source>Toolbit Shape Selection</source>
      <translation>Выбор формы инструмента</translation>
    </message>
  </context>
  <context>
    <name>Path_Tapping</name>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="157"/>
      <source>Tapping Operation requires a Tap tool with Pitch</source>
      <translation>Для нарезания резьбы необходим метчик с заданным шагом (Pitch)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="237"/>
      <source>Tapping Operation requires a Tap tool with non-zero Pitch</source>
      <translation>Для нарезания резьбы необходим метчик с ненулевым шагом (Pitch)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="247"/>
      <source>Tapping Operation requires a ToolController with non-zero SpindleSpeed</source>
      <translation>Для нарезания резьбы необходим ToolController с ненулевой частотой вращения шпинделя (SpindleSpeed)</translation>
    </message>
  </context>
  <context>
    <name>CAM_PostTools</name>
    <message>
      <location filename="../../../InitGui.py" line="181"/>
      <source>Post process Operations</source>
      <translation>Операции Постобработки</translation>
    </message>
  </context>
  <context>
    <name>CAM_SimTools</name>
    <message>
      <location filename="../../../InitGui.py" line="189"/>
      <source>Simulators</source>
      <translation>Симуляторы</translation>
    </message>
  </context>
  <context>
    <name>FeedsSpeedsPresetEdit</name>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="14"/>
      <source>Edit preset</source>
      <translation>Редактировать предустановку</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="22"/>
      <source>Name:</source>
      <translation>Имя:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="32"/>
      <source>Material:</source>
      <translation>Материал:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="41"/>
      <source>(none)</source>
      <translation>(нет)</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="48"/>
      <source>Browse…</source>
      <translation>Обзор…</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="55"/>
      <source>Generic (any material)</source>
      <translation>Общий (любой материал)</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="64"/>
      <source>Op type:</source>
      <translation>Тип операции:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="74"/>
      <source>Surface speed:</source>
      <translation>Скорость резания:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="91"/>
      <source>Chipload (per tooth):</source>
      <translation>Подача на зуб:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="111"/>
      <source>Vert feed ratio:</source>
      <translation>Отношение вертикальной подачи к горизонтальной:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="136"/>
      <source>Direct feed and speed</source>
      <translation>Прямое задание подачи и частоты вращения</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="142"/>
      <source>Horiz feed:</source>
      <translation>Горизонтальная подача:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="162"/>
      <source>Spindle speed:</source>
      <translation>Частота вращения шпинделя:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="185"/>
      <source>Notes</source>
      <translation>Заметки</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="201"/>
      <source>Tool diameter and/or flute count missing — surface speed and chipload won&apos;t auto-sync with direct feed/speed.</source>
      <translation>Не задан диаметр инструмента и/или число зубьев — автоматическая синхронизация скорости резания и подачи на зуб с непосредственно заданными подачей и частотой вращения невозможна.</translation>
    </message>
  </context>
  <context>
    <name>DlgPostProcess</name>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="14"/>
      <source>Post Processing</source>
      <translation>Пост-обработка</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="29"/>
      <source>Post Processing - Job: (unknown)</source>
      <translation>Постобработка — задание: (неизвестно)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="40"/>
      <source>Overview</source>
      <translation>Обзор</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="46"/>
      <location filename="../panels/DlgPostProcess.ui" line="55"/>
      <source>Machine</source>
      <translation>Станок</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="68"/>
      <source>Machine configuration (.fcm) to use for post-processing</source>
      <translation>Конфигурация станка (.fcm) для использования в постобработке</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="78"/>
      <source>Fixtures</source>
      <translation>Арматура</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="90"/>
      <source>Check fixtures to include in the G-code output</source>
      <translation>Отметьте приспособления для включения в вывод G-кода</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="100"/>
      <source>Job Details</source>
      <translation>Детали задания</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="109"/>
      <source>Author</source>
      <translation>Автор</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="116"/>
      <source>Author name written into the G-code header comment</source>
      <translation>Имя автора, записываемое в комментарий заголовка G-кода</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="119"/>
      <location filename="../panels/DlgPostProcess.ui" line="145"/>
      <source>(optional)</source>
      <translation>(необязательно)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="126"/>
      <source>Comment</source>
      <translation>Закомментировать</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="142"/>
      <source>Arbitrary comment written into the G-code header</source>
      <translation>Произвольный комментарий, записываемый в заголовок G-кода</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="155"/>
      <location filename="../panels/DlgPostProcess.ui" line="310"/>
      <source>Options</source>
      <translation>Параметры</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="161"/>
      <source>Generate a full sanity/setup report alongside the G-code file</source>
      <translation>Создать полный отчёт проверки и наладки вместе с файлом G-кода</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="164"/>
      <source>Generate HTML sanity report</source>
      <translation>Создать HTML-отчет о проверке</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="177"/>
      <source>Post Processor Parameters</source>
      <translation>Параметры постпроцессора</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="186"/>
      <source>(No additional parameters for this post processor)</source>
      <translation>(Нет дополнительных параметров для этого постпроцессора)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="213"/>
      <source>Operations</source>
      <translation>Операции</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="219"/>
      <source>Check operations to include in the G-code output. Uncheck to skip.</source>
      <translation>Отметьте операции для включения в вывод G-кода. Снимите флажок, чтобы пропустить.</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="232"/>
      <source>#</source>
      <translation>#</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="237"/>
      <source>Operation</source>
      <translation>Операция</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="242"/>
      <source>Tool</source>
      <translation>Инструмент</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="250"/>
      <source>Tool Controller</source>
      <translation>Контроллер инструмента</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="255"/>
      <source>Coolant</source>
      <translation>Охлаждающая жидкость</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="260"/>
      <source>Time</source>
      <translation>Время</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="270"/>
      <source>Select All</source>
      <translation>Выделить всё</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="277"/>
      <source>Select None</source>
      <translation>Снять все</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="284"/>
      <source>Show the workplan (postable items structure)</source>
      <translation>Показать план обработки (структуру элементов для постобработки)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="287"/>
      <source>Workplan</source>
      <translation>План работы</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="337"/>
      <source>(Select a machine on the Overview tab to see machine output options)</source>
      <translation>(Выберите станок на вкладке Обзор, чтобы увидеть параметры вывода станка)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="365"/>
      <source>Output</source>
      <translation>Вывод</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="373"/>
      <source>Output folder</source>
      <translation>Каталог вывода</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="380"/>
      <source>Folder where G-code files will be saved</source>
      <translation>Папка, где будут сохраняться файлы G-кода</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="383"/>
      <source>(resolved when output is generated)</source>
      <translation>(определяется при генерации вывода)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="396"/>
      <source>Browse…</source>
      <translation>Обзор…</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="407"/>
      <source>Filename template</source>
      <translation>Шаблон имени файла</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="414"/>
      <source>Filename template. Substitutions: %j=job name, %d=document, %S=sequence number.
%T=tool number, %t=tool controller, %W=fixture and %O=operation name a section of a split output and are ignored when the output is not split.</source>
      <translation>Шаблон имени файла. Подстановки: %j — имя задания, %d — документ, %S — порядковый номер.
%T — номер инструмента, %t — контроллер инструмента, %W — рабочая система координат и %O — имя операции задают имя части разделённого вывода и игнорируются, если вывод не разделён.</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="418"/>
      <source>e.g. %j.nc</source>
      <translation>например, %j.nc</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="434"/>
      <source>Regenerate output filenames using this template</source>
      <translation>Повторно сформировать имена выходных файлов по этому шаблону</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="437"/>
      <source>Apply</source>
      <translation>Применить</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="449"/>
      <source>Press &quot;Generate Output&quot; to preview G-code before saving.</source>
      <translation>Нажмите &quot;Сформировать выходные данные&quot;, чтобы просмотреть G-код перед сохранением.</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="469"/>
      <source>Generated output files. Select a file to view or edit its contents.</source>
      <translation>Сгенерированные выходные файлы. Выберите файл для просмотра или редактирования его содержимого.</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="480"/>
      <source>G-code content for the selected file. You may edit before saving.</source>
      <translation>Содержимое G-кода для выбранного файла. Вы можете редактировать перед сохранением.</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="493"/>
      <source>Save to Disk</source>
      <translation>Сохранить на диск</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="516"/>
      <source>Warnings</source>
      <translation>Предупреждения</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="525"/>
      <source>No issues found</source>
      <translation>Проблем не найдено</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="535"/>
      <source>Validation issues found in the job. WARNING and CAUTION items should be addressed before machining.</source>
      <translation>При проверке задания обнаружены проблемы. Замечания уровней WARNING и CAUTION необходимо устранить до начала обработки.</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="557"/>
      <source>Severity</source>
      <translation>Уровень серьёзности</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="562"/>
      <source>Note</source>
      <translation>Заметка</translation>
    </message>
  </context>
  <context>
    <name>CAM_MachineImport</name>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="77"/>
      <source>Only http and https URLs are supported.</source>
      <translation>Поддерживаются только URL с протоколами http и https.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="88"/>
      <source>Import Machine from MTConnect</source>
      <translation>Импорт станка из MTConnect</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="100"/>
      <source>Enter the URL of the machine&apos;s MTConnect agent (for example http://machine:5000/probe) or select a saved probe XML file.</source>
      <translation>Введите URL агента MTConnect станка (например, http://machine:5000/probe) или выберите сохранённый XML-файл probe.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="110"/>
      <source>Select a probe XML file</source>
      <translation>Выберите XML-файл probe</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="116"/>
      <source>Import</source>
      <translation>Импорт</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="126"/>
      <source>Select Probe XML File</source>
      <translation>Выбор XML-файла probe</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="128"/>
      <source>XML files (*.xml);;All files (*)</source>
      <translation>XML-файлы (*.xml);;Все файлы (*)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="145"/>
      <source>Select Device</source>
      <translation>Выбор устройства</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="146"/>
      <source>This agent describes several machines:</source>
      <translation>Этот агент описывает несколько станков:</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="159"/>
      <source>Import Failed</source>
      <translation>Ошибка импорта</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="174"/>
      <source>Machine Imported</source>
      <translation>Станок импортирован</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="178"/>
      <source>The machine was imported. Review it in the editor.

{summary}</source>
      <translation>Станок импортирован. Проверьте его параметры в редакторе.

{summary}</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="106"/>
      <source>Imported:</source>
      <translation>Импортировано:</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="109"/>
      <source>Assumed (please review):</source>
      <translation>Предположения (проверьте):</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="112"/>
      <source>Not imported:</source>
      <translation>Не импортировано:</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="320"/>
      <source>Rotary axes wired as a {label} configuration; the probe does not describe rotary mounting. Review roles and chain order.</source>
      <translation>Поворотные оси соединены по конфигурации {label}; документ probe не описывает их монтаж. Проверьте назначение осей и порядок кинематической цепи.</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="331"/>
      <source>Rotary axis {letter} assumed to be a table rotary. Review its role.</source>
      <translation>Поворотная ось {letter} предположительно относится к столу. Проверьте её назначение.</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="339"/>
      <source>Rotary axes {letters} have no default chain wiring; assign roles and parents in the editor.</source>
      <translation>Для поворотных осей {letters} нет стандартной схемы соединения кинематической цепи; назначьте роли и родительские элементы в редакторе.</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="387"/>
      <source>Imported from MTConnect probe</source>
      <translation>Импортировано из документа probe MTConnect</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="409"/>
      <source>Linear component &apos;{name}&apos; is not a recognized axis.</source>
      <translation>Линейный компонент &apos;{name}&apos; не распознан как ось.</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="429"/>
      <source>Linear axis {letter}{detail}</source>
      <translation>Линейная ось {letter}{detail}</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="440"/>
      <source>Rotary component &apos;{name}&apos; is neither an A/B/C axis nor a spindle.</source>
      <translation>Вращательный компонент &apos;{name}&apos; не является осью A/B/C или шпинделем.</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="454"/>
      <source>Rotary axis {letter}{detail}</source>
      <translation>Поворотная ось {letter}{detail}</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="484"/>
      <source>Spindle{detail}</source>
      <translation>Шпиндель{detail}</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="491"/>
      <source>Additional spindles found; only the first was imported.</source>
      <translation>Найдены дополнительные шпиндели; импортирован только первый.</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="498"/>
      <source>No spindle described by the probe; a default rotary toolhead was added.</source>
      <translation>В документе probe не описан шпиндель; добавлена вращающаяся инструментальная головка по умолчанию.</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="507"/>
      <source>Axis velocities are not published by this machine; defaults were used.</source>
      <translation>Станок не публикует скорости осей; использованы значения по умолчанию.</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="511"/>
      <source>Import assumptions:</source>
      <translation>Предположения при импорте:</translation>
    </message>
  </context>
  <context>
    <name>CAM_MachineEditor</name>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="63"/>
      <source>Main Options</source>
      <translation>Основные параметры</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="67"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1169"/>
      <source>Metric</source>
      <translation>Метрическая</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="68"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1170"/>
      <source>Imperial</source>
      <translation>Имперская</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="77"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1172"/>
      <source>Units</source>
      <translation>Единицы измерения</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="83"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="163"/>
      <source>Output Header</source>
      <translation>Выводить заголовок</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="86"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="147"/>
      <source>Output Tool Length Offset (G43)</source>
      <translation>Выводить коррекцию длины инструмента (G43)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="88"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="148"/>
      <source>Enable Remote Posting</source>
      <translation>Включить удаленную постобработку</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="105"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="158"/>
      <source>Header Options</source>
      <translation>Параметры заголовка</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="106"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="159"/>
      <source>Comment Options</source>
      <translation>Параметры комментариев</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="107"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="160"/>
      <source>Formatting Options</source>
      <translation>Параметры форматирования</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="108"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="161"/>
      <source>Precision Options</source>
      <translation>Точность числового вывода</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="109"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="162"/>
      <source>Duplicate Output Options</source>
      <translation>Параметры вывода повторяющихся значений</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="133"/>
      <source>Processing Options</source>
      <translation>Параметры обработки</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="118"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="177"/>
      <source>Include Blank Lines</source>
      <translation>Включать пустые строки</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="119"/>
      <source>Path Labels</source>
      <translation>Метки траекторий</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="120"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="168"/>
      <source>Include Machine Name</source>
      <translation>Включать имя станка</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="121"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="122"/>
      <source>Output Duplicate Axis Values</source>
      <translation>Выводить дублирующиеся значения осей</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="123"/>
      <source>Adaptive Output</source>
      <translation>Адаптивный вывод</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="124"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="187"/>
      <source>Axis Precision</source>
      <translation>Точность координат осей</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="125"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="188"/>
      <source>Feed Precision</source>
      <translation>Точность подачи</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="126"/>
      <source>Toolhead Decimals</source>
      <translation>Десятичные знаки для инструментальной головки</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="127"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="175"/>
      <source>Comment Symbol</source>
      <translation>Символ комментария</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="128"/>
      <source>Modal Output (Suppress Repeats)</source>
      <translation>Модальный вывод (подавлять повторения)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="129"/>
      <source>Translate Drill Cycles</source>
      <translation>Преобразовывать циклы сверления</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="130"/>
      <source>Translate Rapid Moves</source>
      <translation>Преобразовывать перемещения на быстром ходу</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="131"/>
      <source>Split Arcs</source>
      <translation>Разбивать дуги</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="134"/>
      <source>XY Before Z After Tool Change</source>
      <translation>XY перед Z после смены инструмента</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="135"/>
      <source>Show Editor After Generation</source>
      <translation>Показывать редактор после генерации</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="136"/>
      <source>List Tools in Preamble</source>
      <translation>Список инструментов в начале программы</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="137"/>
      <source>Show Machine Units</source>
      <translation>Показывать единицы измерения станка</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="138"/>
      <source>Show Operation Labels</source>
      <translation>Показывать метки операций</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="139"/>
      <source>Output T Before M6</source>
      <translation>Выводить T перед M6</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="140"/>
      <source>Chipbreaking Amount (mm)</source>
      <translation>Величина отвода для дробления стружки (мм)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="141"/>
      <source>Toolhead Wait Time (seconds)</source>
      <translation>Время ожидания инструментальной головки (секунды)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="142"/>
      <source>Post Processor</source>
      <translation>Пост-процессор</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="143"/>
      <source>Post Processor Arguments</source>
      <translation>Аргументы постпроцессора</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="144"/>
      <source>Use Tool Length Offset</source>
      <translation>Использовать коррекцию длины инструмента</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="151"/>
      <source>Stop Toolhead for Tool Change</source>
      <translation>Останавливать инструментальную головку для смены инструмента</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="152"/>
      <source>Enable Coolant</source>
      <translation>Включить подачу СОЖ</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="155"/>
      <source>Enable Machine-Specific Commands</source>
      <translation>Включить команды, специфичные для станка</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="157"/>
      <source>Output Units</source>
      <translation>Единицы измерения выходных данных</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="165"/>
      <source>Include Date</source>
      <translation>Включать дату</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="166"/>
      <source>Include Description</source>
      <translation>Включать описание</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="167"/>
      <source>Include Document Name</source>
      <translation>Включать имя документа</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="169"/>
      <source>Include Project File</source>
      <translation>Включать файл проекта</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="170"/>
      <source>Include Units</source>
      <translation>Включать единицы измерения</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="171"/>
      <source>Include Tool List</source>
      <translation>Включать список инструментов</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="172"/>
      <source>Include Fixture List</source>
      <translation>Включать список приспособлений</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="174"/>
      <source>Enable Comments</source>
      <translation>Включить комментарии</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="176"/>
      <source>Include Operation Labels</source>
      <translation>Включать метки операций</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="178"/>
      <source>Output bCNC Comments</source>
      <translation>Выводить комментарии bCNC</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="180"/>
      <source>Line Numbers</source>
      <translation>Номера кадров</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="181"/>
      <source>Line Number Start</source>
      <translation>Начальный номер кадра</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="182"/>
      <source>Line Number Prefix</source>
      <translation>Префикс номера кадра</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="183"/>
      <source>Line Increment</source>
      <translation>Шаг нумерации кадров</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="184"/>
      <source>Command Space</source>
      <translation>Пробел после команды</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="185"/>
      <source>End of Line Chars</source>
      <translation>Символы конца строки</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="189"/>
      <source>Toolhead Precision</source>
      <translation>Точность инструментальной головки</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="191"/>
      <source>Duplicate Commands</source>
      <translation>Дублирующиеся команды</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="192"/>
      <source>Duplicate Parameters</source>
      <translation>Дублирующиеся параметры</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="194"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1181"/>
      <source>Kinematics</source>
      <translation>Кинематика</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="195"/>
      <source>Base Frame</source>
      <translation>Базовая система координат</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="196"/>
      <source>Origin</source>
      <translation>Начало координат</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="197"/>
      <source>Orientation Quaternion</source>
      <translation>Кватернион ориентации</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="198"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1190"/>
      <source>TCP Supported</source>
      <translation>Поддерживается TCP</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="199"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1223"/>
      <source>Rotation Strategy</source>
      <translation>Стратегия поворота</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="200"/>
      <source>Kinematics Notes</source>
      <translation>Примечания по кинематике</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="202"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1377"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1526"/>
      <source>Role</source>
      <translation>Роль</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="203"/>
      <source>Parent Axis</source>
      <translation>Родительская ось</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="204"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1401"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1550"/>
      <source>Sequence</source>
      <translation>Последовательность</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="205"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1488"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1630"/>
      <source>Joint Origin</source>
      <translation>Начало координат сочленения</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="206"/>
      <source>Joint Axis</source>
      <translation>Ось сочленения</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="207"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1643"/>
      <source>Solution Preference</source>
      <translation>Предпочтительный вариант решения</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="208"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1651"/>
      <source>Allow Flip</source>
      <translation>Разрешить переворот</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="209"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1673"/>
      <source>Wrap Strategy</source>
      <translation>Стратегия обхода</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="221"/>
      <source>After a tool change, the first XY rapid goes before the Z rapids, so the tool moves over the part before it comes down. Only rapids are reordered.

This assumes the tool change leaves the tool at a safe height. Leave it off if it does not, such as a manual change that only pauses the program (M0), or a machine that homes Z at the bottom.</source>
      <translation type="unfinished">After a tool change, the first XY rapid goes before the Z rapids, so the tool moves over the part before it comes down. Only rapids are reordered.

This assumes the tool change leaves the tool at a safe height. Leave it off if it does not, such as a manual change that only pauses the program (M0), or a machine that homes Z at the bottom.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="413"/>
      <source>Custom Machine</source>
      <translation>Станок с произвольной конфигурацией</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="418"/>
      <source>2-Axis Lathe (X, Z)</source>
      <translation>2-осевой токарный станок (X, Z)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="423"/>
      <source>3-Axis Mill (XYZ)</source>
      <translation>3-осевой фрезерный станок (XYZ)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="428"/>
      <source>4-Axis Mill (XYZ + A)</source>
      <translation>4-осевой фрезерный станок (XYZ + A)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="433"/>
      <source>4-Axis Mill (XYZ + B)</source>
      <translation>4-осевой фрезерный станок (XYZ + B)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="438"/>
      <source>5-Axis Mill (XYZ + A, C)</source>
      <translation>5-осевой фрезерный станок (XYZ + A, C)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="443"/>
      <source>5-Axis Mill (XYZ + B, C)</source>
      <translation>5-осевой фрезерный станок (XYZ + B, C)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="484"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="699"/>
      <source>Machine Editor</source>
      <translation>Редактор станков</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="500"/>
      <source>Machine</source>
      <translation>Станок</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="505"/>
      <source>Toolheads</source>
      <translation>Инструментальные головки</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="510"/>
      <source>Postprocessor</source>
      <translation>Постпроцессор</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="515"/>
      <source>Options</source>
      <translation>Параметры</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="542"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2470"/>
      <source>Edit as Text</source>
      <translation>Редактировать как текст</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="546"/>
      <source>Validate</source>
      <translation>Проверить</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="553"/>
      <source>Check this machine for problems that would stop it loading or would silently drop settings</source>
      <translation>Проверяет наличие проблем, препятствующих загрузке станка или приводящих к незаметной потере настроек</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="563"/>
      <source>Save</source>
      <translation>Сохранить</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="566"/>
      <source>Close</source>
      <translation>Закрыть</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="868"/>
      <source>Remove Toolhead</source>
      <translation>Удалить инструментальную головку</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="869"/>
      <source>Remove toolhead? This action cannot be undone.</source>
      <translation>Удалить инструментальную головку? Это действие невозможно отменить.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="928"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1062"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1145"/>
      <source>Custom</source>
      <translation>Произвольный</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="976"/>
      <source>Community-maintained machine definitions are available in the Machines addon.</source>
      <translation>Поддерживаемые сообществом описания станков доступны в дополнении Machines.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="977"/>
      <source>Open Addon Manager</source>
      <translation>Открыть менеджер дополнений</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="978"/>
      <source>Do not show again</source>
      <translation>Не показывать снова</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1070"/>
      <source>Template Load Error</source>
      <translation>Ошибка загрузки шаблона</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1071"/>
      <source>Could not load template</source>
      <translation>Не удалось загрузить шаблон</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1128"/>
      <source>Name</source>
      <translation>Название</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1151"/>
      <source>Load settings from an existing machine template</source>
      <translation>Загрузить настройки из существующего шаблона станка</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1152"/>
      <source>Template</source>
      <translation>Шаблон</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1162"/>
      <source>Manufacturer</source>
      <translation>Производитель</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1166"/>
      <source>Description</source>
      <translation>Описание</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1178"/>
      <source>Type</source>
      <translation>Тип</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1196"/>
      <source>Not declared</source>
      <translation>Не задана</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1197"/>
      <source>Dynamic work offset (DWO)</source>
      <translation>Динамическое смещение рабочей системы координат (DWO)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1198"/>
      <source>Tilted work plane (TWP)</source>
      <translation>Наклонная рабочая плоскость (TWP)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1201"/>
      <source>Post transform</source>
      <translation>Преобразование постпроцессором</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1216"/>
      <source>How the control runs an operation on a tilted work plane. DWO: the post commands the rotary axes and the control applies its pivot offsets. TWP: the post declares the plane and the control positions the rotary axes. Post transform: the post commands the rotary axes and rotates the path about the work offset&apos;s zero, which has to lie on the rotary axes. A machine with rotary axes and no strategy cannot post such an operation. The command the plane is declared with comes from the post-processor.</source>
      <translation>Способ выполнения системой ЧПУ операции на наклонной рабочей плоскости. DWO: постпроцессор задаёт поворотные оси, а система ЧПУ учитывает смещения центров вращения. TWP: постпроцессор задаёт плоскость, а система ЧПУ позиционирует поворотные оси. Преобразование постпроцессором: постпроцессор задаёт поворотные оси и поворачивает траекторию вокруг нуля рабочей системы координат, который должен лежать на осях вращения. Для станка с поворотными осями без заданной стратегии постобработка такой операции невозможна. Команда задания плоскости определяется постпроцессором.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1232"/>
      <source>Notes</source>
      <translation>Заметки</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1238"/>
      <source>Axes</source>
      <translation>Оси</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1266"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1267"/>
      <source>Add Toolhead</source>
      <translation>Добавить инструментальную головку</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1392"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1541"/>
      <source>Parent</source>
      <translation>Источник</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1419"/>
      <source>Direction</source>
      <translation>Направление</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1430"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1558"/>
      <source>Min Limit</source>
      <translation>Мин. предел</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1440"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1565"/>
      <source>Max Limit</source>
      <translation>Макс. предел</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1450"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1574"/>
      <source>Max Velocity</source>
      <translation>Макс. скорость</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1592"/>
      <source>Rotation Axis</source>
      <translation>Оси вращения</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1661"/>
      <source>Prefer Positive</source>
      <translation>Предпочитать положительное направление</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2039"/>
      <source>Postprocessor Selection</source>
      <translation>Выбор постпроцессора</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2049"/>
      <source>Select the postprocessor file for this machine</source>
      <translation>Выберите файл постпроцессора для этого станка</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2075"/>
      <source>Post Processor:</source>
      <translation>Постпроцессор:</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2081"/>
      <source>Postprocessor Configuration</source>
      <translation>Конфигурация постпроцессора</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2475"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2637"/>
      <source>JSON Error</source>
      <translation>Ошибка JSON</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2476"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2533"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2638"/>
      <source>Invalid JSON: {}</source>
      <translation>Неверный JSON: {}</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2481"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2500"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2644"/>
      <source>Error</source>
      <translation>Ошибка</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2482"/>
      <source>Failed to parse data: {}</source>
      <translation>Не удалось разобрать данные: {}</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2495"/>
      <source>Edit as Form</source>
      <translation>Редактировать в форме</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2501"/>
      <source>Failed to generate JSON: {}</source>
      <translation>Не удалось сгенерировать JSON: {}</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2532"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2539"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2555"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2571"/>
      <source>Validation</source>
      <translation>Проверка</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2540"/>
      <source>This machine does not load: {}</source>
      <translation>Не удалось загрузить этот станок: {}</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2556"/>
      <source>No problems found.</source>
      <translation>Проблем не обнаружено.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2562"/>
      <source>{} error(s) and {} warning(s) found.</source>
      <translation>Обнаружено ошибок: {}, предупреждений: {}.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2567"/>
      <source>{} warning(s) found.</source>
      <translation>Обнаружено предупреждений: {}.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2611"/>
      <source>Duplicate Machine Name</source>
      <translation>Повторяющееся имя станка</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2615"/>
      <source>A machine with the name &apos;{}&apos; already exists. Please choose a different name.</source>
      <translation>Станок с именем &apos;{}&apos; уже существует. Пожалуйста, выберите другое имя.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2645"/>
      <source>Failed to save: {}</source>
      <translation>Не удалось сохранить: {}</translation>
    </message>
  </context>
  <context>
    <name>CAMSimulator::GuiDisplay</name>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="39"/>
      <source>Play simulation</source>
      <translation>Запустить симуляцию</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="53"/>
      <source>Single step simulation</source>
      <translation>Симуляция - один шаг</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="67"/>
      <source>Decrease simulation speed</source>
      <translation>Уменьшить скорость симуляции</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="81"/>
      <source>Increase simulation speed</source>
      <translation>Увеличить скорость симуляции</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="98"/>
      <source>x1</source>
      <translation>x1</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="105"/>
      <source>Reset camera</source>
      <translation>Сбросить камеру</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="119"/>
      <source>Toggle view simulation/model</source>
      <translation>Переключить отображение имитации обработки и модели</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="136"/>
      <source>Toggle turn table animation</source>
      <translation>Переключить анимацию поворотного стола</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="153"/>
      <source>Show/hide tool path</source>
      <translation>Показать/скрыть траекторию инструмента</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="170"/>
      <source>Toggle ambient occlusion</source>
      <translation>Включить/отключить фоновое затенение (Ambient Occlusion)</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.cpp" line="99"/>
      <source>x%1</source>
      <translation>x%1</translation>
    </message>
  </context>
  <context>
    <name>CAM_Workplane</name>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="80"/>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="121"/>
      <source>Work Plane</source>
      <translation>Рабочая плоскость</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="85"/>
      <source>Create a named work plane on the Job, from a selected planar face or at the Job origin. Operations can share one work plane.</source>
      <translation>Создаёт именованную рабочую плоскость задания по выбранной плоской грани или в начале координат задания. Одну рабочую плоскость могут использовать несколько операций.</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="122"/>
      <source>Name</source>
      <translation>Название</translation>
    </message>
  </context>
  <context>
    <name>CAM_SimulatorGL</name>
    <message>
      <location filename="../../../Path/Main/Gui/SimulatorGL.py" line="366"/>
      <source>CAM Simulator</source>
      <translation>Симулятор CAM</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SimulatorGL.py" line="368"/>
      <source>Simulates G-code on stock</source>
      <translation>Имитирует G-код на складе</translation>
    </message>
  </context>
  <context>
    <name>CAM_QuickValidate</name>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="127"/>
      <source>Quick Validate</source>
      <translation>Быстрая проверка</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="132"/>
      <source>Validates the CAM job for common issues without generating a full report</source>
      <translation>Проверяет задание CAM на типичные проблемы без формирования полного отчёта</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupPathBoundary2</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="118"/>
      <source>Boundary model missing</source>
      <translation>Отсутствует ограничивающая модель</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="122"/>
      <source>Boundary has no shape</source>
      <translation>У границы отсутствует форма</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="126"/>
      <source>Boundary shape is not a solid</source>
      <translation>Ограничивающая форма не является твёрдым телом</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="172"/>
      <source>No path with such boundary</source>
      <translation>Нет траектории с такой границей</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="281"/>
      <source>The selected object is not a path</source>
      <translation>Выделенный объект не является траекторией</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="286"/>
      <source>Select a profile object</source>
      <translation>Выберите объект профиля</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="305"/>
      <source>Boundary2</source>
      <translation>Граница 2</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="309"/>
      <source>Creates a boundary dress-up from a selected toolpath</source>
      <translation>Создает граничную отделку из выбранной траектории инструмента</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupPlungeMilling</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="137"/>
      <source>No base operation</source>
      <translation>Нет базовой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="146"/>
      <source>Base object &apos;%s&apos; is not derived from Path::Feature</source>
      <translation>Базовый объект &apos;%s&apos; не является производным от траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="154"/>
      <source>Base operation &apos;%s&apos; with empty path</source>
      <translation>Базовая операция &apos;%s&apos; с пустой траекторией</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="160"/>
      <source>Negative or zero stepover</source>
      <translation>Отрицательный или нулевой поперечный шаг</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="278"/>
      <source>Plunge Milling</source>
      <translation>Плунжерное фрезерование</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="282"/>
      <source>Creates plunge milling for a selected path</source>
      <translation>Создаёт плунжерное фрезерование по выбранной траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="312"/>
      <source>The selected object is not a path</source>
      <translation>Выделенный объект не является траекторией</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="317"/>
      <source>Select a profile object</source>
      <translation>Выберите объект профиля</translation>
    </message>
  </context>
  <context>
    <name>MirrorDressup</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="118"/>
      <source>No base operation</source>
      <translation>Нет базовой операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="125"/>
      <source>Base object &apos;%s&apos; is not derived from Path::Feature</source>
      <translation>Базовый объект &apos;%s&apos; не является производным от траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="132"/>
      <source>Base operation &apos;%s&apos; with empty path</source>
      <translation>Базовая операция &apos;%s&apos; с пустой траекторией</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupMirror</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="277"/>
      <source>Mirror</source>
      <translation>Отразить</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="279"/>
      <source>Creates mirror of a selected path</source>
      <translation>Создает зеркальное отражение выбранной траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="308"/>
      <source>The selected object is not a path</source>
      <translation>Выделенный объект не является траекторией</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="312"/>
      <source>Select a profile object</source>
      <translation>Выберите объект профиля</translation>
    </message>
  </context>
  <context>
    <name>CAM_PostSelected</name>
    <message>
      <location filename="../../../Path/Post/Command.py" line="360"/>
      <source>Post Process Selected</source>
      <translation>Постобработка выбранных операций</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Command.py" line="364"/>
      <source>Post Processes the selected operations</source>
      <translation>Выполняет постобработку выбранных операций</translation>
    </message>
  </context>
  <context>
    <name>CAM_MillFacing</name>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="98"/>
      <source>New property added to</source>
      <translation>Новое свойство добавлено в</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="100"/>
      <source>Check default value(s).</source>
      <translation>Проверьте значение(я) по умолчанию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="215"/>
      <source>Climb</source>
      <translation>Подъём</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="216"/>
      <source>Conventional</source>
      <translation>Соглашения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="219"/>
      <source>ZigZag</source>
      <translation>Зигзаг</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="220"/>
      <source>Bidirectional</source>
      <translation>Двунаправленная</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="221"/>
      <source>Directional</source>
      <translation>Однонаправленная</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="222"/>
      <source>Spiral Circular</source>
      <translation>Круговая спираль</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="223"/>
      <source>Spiral Rectangular</source>
      <translation>Прямоугольная спираль</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="443"/>
      <source>%s: Generating empty toolpath. Take attention to extensions and tool diameter.</source>
      <translation>%s: формируется пустая траектория. Проверьте величины расширения и диаметр инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/MillFacing.py" line="181"/>
      <source>Mill Facing</source>
      <translation>Торцевое фрезерование</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/MillFacing.py" line="184"/>
      <source>Create a Mill Facing Operation to machine the top surface of stock</source>
      <translation>Создаёт операцию торцевого фрезерования для обработки верхней поверхности заготовки</translation>
    </message>
  </context>
  <context>
    <name>Waterline</name>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="1393"/>
      <source>: Steps below the model&apos;s top Face will be the only ones processed.</source>
      <translation>: Обрабатываются только уровни ниже верхней грани модели.</translation>
    </message>
  </context>
  <context>
    <name>Pocket_Shape</name>
    <message>
      <location filename="../../../Path/Op/PocketShape.py" line="161"/>
      <source>Pocket_Shape can not process open wire.
You can enable feature Close Open Path</source>
      <translation>Pocket_Shape не может обработать незамкнутый контур.
Можно включить функцию замыкания открытой траектории</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketShape.py" line="342"/>
      <source>Processing vertical faces was failed</source>
      <translation>Обработка вертикальных граней не удалась</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketShape.py" line="350"/>
      <source>Processing vertical faces was failed.
You can enable feature Close Open Path</source>
      <translation>Не удалось обработать вертикальные грани.
Можно включить параметр «Замкнуть открытую траекторию»</translation>
    </message>
  </context>
  <context>
    <name>CAM_Flute</name>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="293"/>
      <source>Face appears to be a single wall of a V-groove (its centerline coincides with a face edge). Select both walls of the groove, or select the valley edge directly.
</source>
      <translation>Грань, по-видимому, представляет собой одну стенку V-образной канавки (её осевая линия совпадает с ребром грани). Выберите обе стенки канавки либо непосредственно ребро её дна.
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="601"/>
      <source>CAM_Flute: tool diameter ({}) exceeds groove width ({}) - path may overcut.
</source>
      <translation>CAM_Flute: диаметр инструмента ({}) превышает ширину канавки ({}) — возможно избыточное снятие материала.
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="630"/>
      <source>CAM_Flute: V-bit half-angle ({:.1f}°) exceeds groove half-angle ({:.1f}°) - flanks may contact walls before reaching depth.
</source>
      <translation>CAM_Flute: половина угла V-образной фрезы ({:.1f}°) превышает половину угла канавки ({:.1f}°) — боковые поверхности фрезы могут коснуться стенок до достижения заданной глубины.
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="950"/>
      <source>Selected edges do not form a single connected wire.
</source>
      <translation>Выбранные рёбра не образуют единый связный контур.
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1760"/>
      <location filename="../../../Path/Op/Flute.py" line="1853"/>
      <source>No depth to cut for: {}
</source>
      <translation>Не задана глубина резания для: {}
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1790"/>
      <source>No passes computed for: {}
</source>
      <translation>Не рассчитаны проходы для: {}
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1998"/>
      <source>No base geometry selected for Flute operation.
</source>
      <translation>Не выбрана базовая геометрия для операции обработки канавки.
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="2005"/>
      <source>StepDown must be greater than zero.
</source>
      <translation>StepDown должен быть больше нуля.
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="2038"/>
      <source>No valid faces or edges found in base geometry.
</source>
      <translation>В базовой геометрии не найдено допустимых граней или рёбер.
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="2127"/>
      <source>Could not determine centerline for: {}
</source>
      <translation>Не удалось определить осевую линию для: {}
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Flute.py" line="104"/>
      <source>Force-reverse this segment&apos;s direction (2D wires only).</source>
      <translation>Принудительно обратить направление этого сегмента (только для 2D-контуров).</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Flute.py" line="380"/>
      <source>Flute</source>
      <translation>Обработка канавки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Flute.py" line="389"/>
      <source>Create a ramping flute toolpath from a selected bottom face or flat wire.

For a 3D face (or pair of faces forming a V-bottom), the path follows
the face centerline.  For a flat (2D) wire, the path follows the wire
itself, with its Z ramp shaped by the Fluting/Ramp Type settings.
Both cases step down in multiple passes to final depth.

Supported tool types: flat, bull-nose, V-bit.</source>
      <translation>Создаёт траекторию обработки канавки с наклонным врезанием по выбранной донной грани или плоскому контуру.

Для 3D-грани (или пары граней, образующих V-образное дно) траектория проходит
по осевой линии грани. Для плоского (2D) контура траектория проходит
по самому контуру, а наклонный участок по Z задаётся параметрами типа канавки и врезания.
В обоих случаях обработка выполняется несколькими проходами до конечной глубины.

Поддерживаемые типы инструмента: плоская концевая фреза, фреза с радиусом при вершине, V-образная фреза.</translation>
    </message>
  </context>
  <context>
    <name>CAM_RotarySurface</name>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="113"/>
      <source>New property added to</source>
      <translation>Новое свойство добавлено в</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="115"/>
      <source>Check default value(s).</source>
      <translation>Проверьте значение(я) по умолчанию.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="244"/>
      <source>Climb</source>
      <translation>Подъём</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="245"/>
      <source>Conventional</source>
      <translation>Соглашения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="248"/>
      <source>Spiral</source>
      <translation>Плоская Спираль</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="249"/>
      <source>Parallel</source>
      <translation>Параллельно</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="250"/>
      <source>Rings</source>
      <translation>Кольца</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="253"/>
      <source>Surface Speed</source>
      <translation>Скорость подачи по поверхности</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="254"/>
      <source>Axial Only</source>
      <translation>Только осевая подача</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/RotarySurface.py" line="155"/>
      <source>Rotary Surface</source>
      <translation>Обработка с вращением детали</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/RotarySurface.py" line="159"/>
      <source>Continuous 4-axis rotary surfacing on a part mounted on a single rotary.</source>
      <translation>Непрерывная четырёхосевая обработка поверхности детали, закреплённой на одной поворотной оси.</translation>
    </message>
  </context>
  <context>
    <name>CAM_PlanarSurface</name>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="45"/>
      <source>This operation requires OpenCamLib to be installed.</source>
      <translation>Эта операция требует установки OpenCamLib.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="639"/>
      <source>Surface Scan</source>
      <translation>Сканирование поверхности</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="640"/>
      <source>Waterline</source>
      <translation>Ватерлиния</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="641"/>
      <source>Z-Level Hybrid</source>
      <translation>Гибридная обработка по уровням Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="644"/>
      <source>BaseBoundBox</source>
      <translation>БазовыеГабариты</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="645"/>
      <source>Stock</source>
      <translation>Заготовка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="648"/>
      <source>Center of Boundary</source>
      <translation>Центр границы</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="649"/>
      <source>Custom</source>
      <translation>Произвольный</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="652"/>
      <source>Conventional</source>
      <translation>Соглашения</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="653"/>
      <source>Climb</source>
      <translation>Подъём</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="656"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="665"/>
      <source>Line</source>
      <translation>Линия</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="657"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="666"/>
      <source>ZigZag</source>
      <translation>Зигзаг</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="658"/>
      <source>Circular</source>
      <translation>Окружность</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="659"/>
      <source>CircularZigZag</source>
      <translation>Круговой зигзаг</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="660"/>
      <source>Spiral</source>
      <translation>Плоская Спираль</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="661"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="667"/>
      <source>Offset</source>
      <translation>Смещение</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="664"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="686"/>
      <source>None</source>
      <translation>Ничего</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="668"/>
      <source>Adaptive</source>
      <translation>Адаптивный</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="669"/>
      <source>Grid</source>
      <translation>Сетка</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="672"/>
      <source>Single-pass</source>
      <translation>Одноразовый переход</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="673"/>
      <source>Multi-pass</source>
      <translation>Многопроходный</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="676"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="694"/>
      <source>Standard</source>
      <translation>Стандартно</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="677"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="695"/>
      <source>High</source>
      <translation>Высокий</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="678"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="696"/>
      <source>Very High</source>
      <translation>Очень высокое</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="679"/>
      <source>Ultra</source>
      <translation>Максимальное</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="682"/>
      <source>Collectively</source>
      <translation>Совместно</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="683"/>
      <source>Individually</source>
      <translation>Индивидуально</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="687"/>
      <source>First</source>
      <translation>ГОСТ/Европа (First-angle projection)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="688"/>
      <source>Last</source>
      <translation>Последний</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="689"/>
      <source>Only</source>
      <translation>Только</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="692"/>
      <source>Very Low</source>
      <translation>Очень низкое</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="693"/>
      <source>Low</source>
      <translation>Низкий</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="1604"/>
      <source>Mesh base objects are not supported with a rotated Workplane.</source>
      <translation>Сеточные базовые объекты не поддерживаются при повёрнутой рабочей плоскости.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="1659"/>
      <source>No JOB</source>
      <translation>Нет задания обработки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="1793"/>
      <source>Error creating OCL cutter from tool parameters.</source>
      <translation>Ошибка создания фрезы OCL по параметрам инструмента.</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PlanarSurface.py" line="568"/>
      <source>Planar Surface</source>
      <translation>Обработка плоской поверхности</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PlanarSurface.py" line="569"/>
      <source>Creates a Planar Surface operation from a model</source>
      <translation>Создаёт операцию обработки плоской поверхности по модели</translation>
    </message>
  </context>
  <context>
    <name>PathShape</name>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="417"/>
      <source>Tool controller not selected for operation %s</source>
      <translation>Контроллер инструмента не выбран для операции %s</translation>
    </message>
  </context>
  <context>
    <name>CAM_PathShape</name>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="674"/>
      <source>Path from Shape</source>
      <translation>Траектория по форме</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="677"/>
      <source>Creates path from selected shapes with tool controller</source>
      <translation>Создаёт траекторию по выбранным формам с использованием контроллера инструмента</translation>
    </message>
  </context>
  <context>
    <name>CAM_SetStartPoint</name>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1834"/>
      <source>Start Point Selection</source>
      <translation>Выбор начальной точки</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1835"/>
      <source>Selects the start point</source>
      <translation>Выбирает начальную точку</translation>
    </message>
  </context>
  <context>
    <name>CAM_FeedsSpeeds</name>
    <message>
      <location filename="../../../Path/Tool/Gui/MaterialPicker.py" line="58"/>
      <source>Choose material</source>
      <translation>Выберите материал</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="330"/>
      <source>Suggest Feeds &amp; Speeds</source>
      <translation>Подобрать режимы резания</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="352"/>
      <source>(no tool)</source>
      <translation>(нет инструмента)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="353"/>
      <source>Tool:</source>
      <translation>Инструмент:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="357"/>
      <source>(none — generic resolution)</source>
      <translation>(нет — общий подбор)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="357"/>
      <source>Material:</source>
      <translation>Материал:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="360"/>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="248"/>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="613"/>
      <source>(any)</source>
      <translation>(любой)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="369"/>
      <source>Op type:</source>
      <translation>Тип операции:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="377"/>
      <source>Apply preset:</source>
      <translation>Применить предустановку:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="381"/>
      <source>Suggestion</source>
      <translation>Рекомендация</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="385"/>
      <source>Source:</source>
      <translation>Источник:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="391"/>
      <source>Confidence:</source>
      <translation>Достоверность:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="396"/>
      <source>Current</source>
      <translation>Текущий</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="398"/>
      <source>Suggested</source>
      <translation>Рекомендуемое значение</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="400"/>
      <source>Δ</source>
      <translation>Δ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="436"/>
      <source>Auto (use resolver)</source>
      <translation>Авто (автоматический подбор)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="530"/>
      <source>No suggestion available</source>
      <translation>Нет подходящих рекомендаций</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="541"/>
      <source>No matching preset on this tool. Open the tool from the library to add presets.</source>
      <translation>Нет подходящей предустановки для этого инструмента. Откройте инструмент из библиотеки, чтобы добавить предустановки.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="220"/>
      <source>e.g. &apos;Aluminum aggressive&apos;</source>
      <translation>например, &apos;Алюминий — интенсивная обработка&apos;</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="443"/>
      <source>(none)</source>
      <translation>(нет)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="449"/>
      <source>Name required</source>
      <translation>Требуется имя</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="450"/>
      <source>Give the preset a name.</source>
      <translation>Дайте предустановке имя.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="457"/>
      <source>Duplicate preset</source>
      <translation>Повторяющееся имя набора параметров</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="462"/>
      <source>This tool already has a preset named &apos;%s&apos; for this material and op type.</source>
      <translation>Этот инструмент уже имеет предустановку с именем &apos;%s&apos; для этого материала и типа операции.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="562"/>
      <source>Name</source>
      <translation>Название</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="563"/>
      <source>Material</source>
      <translation>Материал</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="564"/>
      <source>Op type</source>
      <translation>Тип операции</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="565"/>
      <source>Surface speed</source>
      <translation>Скорость резания</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="566"/>
      <source>Chipload</source>
      <translation>Подача на зуб</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="567"/>
      <source>Notes</source>
      <translation>Заметки</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="579"/>
      <source>Add preset</source>
      <translation>Добавить предустановку</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="583"/>
      <source>Edit</source>
      <translation>Редактировать</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="587"/>
      <source>Copy</source>
      <translation>Копировать</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="591"/>
      <source>Delete</source>
      <translation>Удалить</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="610"/>
      <source>(any material)</source>
      <translation>(любой материал)</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitDock</name>
    <message>
      <location filename="../../../Path/Tool/library/ui/cmd.py" line="51"/>
      <source>Add Toolbit…</source>
      <translation>Добавить режущий инструмент…</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/cmd.py" line="52"/>
      <source>Opens the toolbit selection dialog</source>
      <translation>Открывает диалог выбора режущего инструмента</translation>
    </message>
  </context>
  <context>
    <name>LibraryPropertyDialog</name>
    <message>
      <location filename="../../../Path/Tool/library/ui/properties.py" line="77"/>
      <source>Library Properties - {0}</source>
      <translation type="unfinished">Library Properties - {0}</translation>
    </message>
  </context>
  <context>
    <name>CAMSimulator::ViewCAMSimulator</name>
    <message>
      <location filename="../../../PathSimulator/AppGL/ViewCAMSimulator.cpp" line="240"/>
      <source>%1 - New CAM Simulator</source>
      <translation>%1 - Новый симулятор CAM</translation>
    </message>
  </context>
</TS>
