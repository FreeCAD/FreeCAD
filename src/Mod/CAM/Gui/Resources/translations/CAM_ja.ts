<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ja" sourcelanguage="en">
  <context>
    <name>CmdPathArea</name>
    <message>
      <location filename="../../Command.cpp" line="47"/>
      <source>CAM</source>
      <translation>CAM</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="48"/>
      <source>Area</source>
      <translation>面積</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="49"/>
      <source>Creates a feature area from the selected objects</source>
      <translation>選択したオブジェクトからフィーチャー領域を作成</translation>
    </message>
  </context>
  <context>
    <name>CmdPathAreaWorkplane</name>
    <message>
      <location filename="../../Command.cpp" line="146"/>
      <source>CAM</source>
      <translation>CAM</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="147"/>
      <source>Area Workplane</source>
      <translation>作業面領域</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="148"/>
      <source>Selects a workplane for a feature area</source>
      <translation>フィーチャー領域用の作業面を選択</translation>
    </message>
  </context>
  <context>
    <name>CmdPathCompound</name>
    <message>
      <location filename="../../Command.cpp" line="243"/>
      <source>CAM</source>
      <translation>CAM</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="244"/>
      <source>Compound</source>
      <translation>コンパウンド</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="245"/>
      <source>Creates a compound from the selected toolpaths</source>
      <translation>選択したツールパスからコンパウンドを作成</translation>
    </message>
  </context>
  <context>
    <name>CmdPathShape</name>
    <message>
      <location filename="../../Command.cpp" line="306"/>
      <source>CAM</source>
      <translation>CAM</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="307"/>
      <source>From Shape</source>
      <translation>シェイプから</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="308"/>
      <source>Creates a toolpath from a selected shape</source>
      <translation>選択したシェイプからツールパスを作成</translation>
    </message>
  </context>
  <context>
    <name>Command</name>
    <message>
      <location filename="../../Command.cpp" line="101"/>
      <source>Create Path Area View</source>
      <translation>パス領域ビューを作成</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="118"/>
      <source>Create Path Area</source>
      <translation>パス領域を作成</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="213"/>
      <source>Select Workplane for Path Area</source>
      <translation>パス領域用の作業面を選択</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="275"/>
      <source>Create Path Compound</source>
      <translation>パス・コンパウンドを作成</translation>
    </message>
    <message>
      <location filename="../../Command.cpp" line="350"/>
      <source>Create Path Shape</source>
      <translation>パス・シェイプを作成</translation>
    </message>
  </context>
  <context>
    <name>Dialog</name>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="14"/>
      <source>New Job</source>
      <translation>新しいジョブ</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="23"/>
      <source>Template</source>
      <translation>テンプレート</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="32"/>
      <source>Select a template for the job. Templates are creatable from an existing job&apos;s context menu. Template files use the `job_*.json` naming convention and are stored in the macro or path directory (path configurable in preferences).</source>
      <translation>ジョブ用のテンプレートを選択してください。テンプレートは既存のジョブのコンテキストメニューから作成できます。テンプレートファイルは「job_*.json」という命名規則を使用し、マクロまたはパス・ディレクトリ（設定で指定可能なパス）に保存されます。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="42"/>
      <source>Model</source>
      <translation>モデル</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="79"/>
      <source>Document Units</source>
      <translation>ドキュメントの単位</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="82"/>
      <source>Velocity per minute (mm/min, in/min) is required for safe G-code feed rates. Schemas marked in red express velocity per second and may produce unsafe output.</source>
      <translation>安全なGコード送り速度には分速（mm/min、in/min）が必要です。赤いマークのスキーマは秒速を示していて、安全でない出力を生成する可能性があります。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobCreate.ui" line="94"/>
      <source>Unit schema for this document. Green-shaded entries express velocity per minute (recommended). Red-shaded entries express velocity per second and are unsafe for G-code feed rates.</source>
      <translation>このドキュメントの単位スキーマ。緑色のエントリーは分速を表します（推奨）。赤色のエントリーは秒速を表し、Gコードの送り速度として安全ではありません。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobModelSelect.ui" line="14"/>
      <source>Base Model Selection</source>
      <translation>ベースモデル選択</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobModelSelect.ui" line="24"/>
      <source>Solids</source>
      <translation>ソリッド</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobModelSelect.ui" line="34"/>
      <source>2D</source>
      <translation>2D</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobModelSelect.ui" line="44"/>
      <source>Base Models</source>
      <translation>ベースモデル</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="14"/>
      <source>Job Template Export</source>
      <translation>ジョブテンプレートのエクスポート</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="42"/>
      <source>Post Processing</source>
      <translation>ポストプロセス</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="70"/>
      <source>Tools</source>
      <translation>ツール</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="92"/>
      <source>Setup Sheet</source>
      <translation>シートをセットアップ</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="39"/>
      <source>If enabled, include all post processing settings in the template</source>
      <translation>有効な場合、テンプレートにすべてのポストプロセス設定を含めます。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="20"/>
      <source>Description is shown in the tooltip when selecting a template during job creation</source>
      <translation>ジョブ作成時にテンプレートを選択する際に説明がツールチップで表示されます</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="23"/>
      <source>Description</source>
      <translation>説明</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="29"/>
      <source>Optional. e.g. &quot;Metric defaults for 3-axis router with 600x900 work area&quot;</source>
      <translation>オプション。例「600×900の作業領域での3軸ルーター用のデフォルトの測定基準」</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="57"/>
      <source>Hint about the current post processing configuration</source>
      <translation>現在のポストプロセス設定に関するヒント</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="67"/>
      <source>If enabled, tool controller definitions are stored in the template</source>
      <translation>有効な場合、ツールコントローラー定義がテンプレートに保存されます。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="79"/>
      <source>Check all tool controllers which should be included in the template</source>
      <translation>テンプレートに含めるツールコントローラーをすべてチェック</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="89"/>
      <source>Includes SetupSheet values in the template. Any SetupSheet values modified from their default are preselected.</source>
      <translation>SetupSheet値をテンプレートに含めます。デフォルトから変更されたSetupSheetの値は事前選択されます。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="101"/>
      <source>Enable to include the default heights for operations in the template</source>
      <translation>テンプレートにデフォルトの工程高さを含める</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="104"/>
      <source>Operation heights</source>
      <translation>工程の高さ</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="114"/>
      <source>Operation depths</source>
      <translation>工程の深さ</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="124"/>
      <source>Enable to include the default rapid tool speeds in the template</source>
      <translation>テンプレートにデフォルトの高速ツール速度を含める</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="127"/>
      <source>Tool rapid speeds</source>
      <translation>ツールの高速速度</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="137"/>
      <source>Enable to include the default coolant mode in the template</source>
      <translation>テンプレートにデフォルトの冷却モードを含める</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="140"/>
      <source>Coolant Mode</source>
      <translation>冷却モード</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="150"/>
      <source>Enable all operations for which the configuration values should be exported.

Note that only operations which currently have configuration values set are listed.</source>
      <translation>設定値をエクスポートするすべての工程を有効にします。

現在設定値が設定されている工程のみがリストされることに注意してください。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="162"/>
      <source>If enabled, the creation of stock is included in the template. If a template does not include a stock definition the default stock creation algorithm will be used (creation from the Base object&apos;s bounding box).

This option is most useful if stock is a box or cylinder, or if the machine has a standard placement for machining.

Note that this option is disabled if a stock object from an existing solid is used in the job - they cannot be stored in a template.</source>
      <translation>有効な場合、ストック作成がテンプレートに含められます。テンプレートにストック定義が含まれていない場合にはデフォルトのストック作成アルゴリズム（ベースオブジェクトのバウンディングボックスから作成）が使用されます。

この設定はストックが直方体もしくは円筒である場合、また工作機械に加工用の標準配置がある場合に便利です。

ジョブで既存ソリッドによるストックオブジェクトが使用される場合にはこの設定は無効化されることに注意してください。それらはテンプレートに保存できないためです。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="169"/>
      <source>Stock</source>
      <translation>ストック</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="178"/>
      <source>If enabled, the current size settings for the stock object are included in the template.

For box and cylinder stocks this means the actual size of the stock solid being created.

For stock from the base object&apos;s bounding box it means the extra material in all directions. A stock object created from such a template will get its basic size from the new job&apos;s base object and apply the stored extra settings.</source>
      <translation>有効な場合、ストックオブジェクトの現在のサイズ設定がテンプレートに含められます。

直方体や円筒のストックではこれは作成されたストックソリッドの実際のサイズを意味します。

ベースオブジェクトのバウンディングボックスによるストックではすべての方向に対する追加材料を意味します。こうしたテンプレートから作成されたストックオブジェクトでは新しいジョブのベースオブジェクトからその基本サイズを取得し、保存されている追加設定を適用します。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="185"/>
      <source>Extent</source>
      <translation>範囲</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="201"/>
      <source>Hint about the current stock extent setting</source>
      <translation>現在のストック範囲設定に関するヒント</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="208"/>
      <source>If enabled, the current placement of the stock solid is stored in the template</source>
      <translation>有効な場合、ストックソリッドの現在の配置がテンプレートに保存されます。</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="211"/>
      <source>Placement</source>
      <translation>配置</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="227"/>
      <source>Hint about the current stock placement</source>
      <translation>現在のストック配置に関するヒント</translation>
    </message>
    <message>
      <location filename="../panels/DlgJobTemplateExport.ui" line="265"/>
      <source>Export</source>
      <translation>エクスポート</translation>
    </message>
    <message>
      <location filename="../panels/DlgSelectPostProcessor.ui" line="14"/>
      <source>Post Processor</source>
      <translation>ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../panels/DlgSelectPostProcessor.ui" line="42"/>
      <source>Displays available post processors. FreeCAD includes several pre-installed post processors. At least one post processor must be enabled in preferences.</source>
      <translation>利用可能なポストプロセッサーを表示します。FreeCADには複数の事前インストール済みポストプロセッサーが含まれています。ポストプロセッサーの少なくとも1つを設定で有効にする必要があります。</translation>
    </message>
    <message>
      <location filename="../panels/DlgToolControllerEdit.ui" line="14"/>
      <source>Tool Controller Editor</source>
      <translation>ツールコント ローラーエディター</translation>
    </message>
    <message>
      <location filename="../panels/DlgToolEdit.ui" line="14"/>
      <source>Tool Editor</source>
      <translation>ツールエディター</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="14"/>
      <source>Create Property</source>
      <translation>プロパティを作成</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="20"/>
      <source>Name</source>
      <translation>名前</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="27"/>
      <source>Name of the property. Can only contain letters, numbers, and underscores. MixedCase names will display with spaces &quot;Mixed Case&quot;</source>
      <translation>プロパティ名。文字、数字、アンダー スコアのみを含めることができます。MixedCaseの名前はスペースが追加されて「Mixed Case」のように表示されます。</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="34"/>
      <source>The category group the property belongs to</source>
      <translation>プロパティが属するカテゴリーグループ</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="44"/>
      <source>Group</source>
      <translation>グループ</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="51"/>
      <source>The type of the property value</source>
      <translation>プロパティ値の種類</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="58"/>
      <source>Type</source>
      <translation>タイプ</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="65"/>
      <source>val1,val2,val3,…</source>
      <translation>val1、val2、val3、…</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="72"/>
      <source>ToolTip to be displayed when user hovers mouse over property</source>
      <translation>ツールチップは、ユーザーがプロパティ上にマウスを移動した時に表示されます。</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="82"/>
      <source>Enums</source>
      <translation>列挙型</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="89"/>
      <source>ToolTip</source>
      <translation>ツールチップ</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="117"/>
      <source>Check to create several properties in a batch</source>
      <translation>複数のプロパティをバッチ作成する場合はチェック</translation>
    </message>
    <message>
      <location filename="../panels/PropertyCreate.ui" line="120"/>
      <source>Create another</source>
      <translation>もう1つ作成</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="14"/>
      <source>Library Manager</source>
      <translation>ライブラリマネージャー</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="27"/>
      <source>Adds a new library</source>
      <translation>新しいライブラリを追加</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="38"/>
      <source>Removes the library</source>
      <translation>ライブラリを削除</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="49"/>
      <source>Renames the library</source>
      <translation>ライブラリの名前を変更</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="60"/>
      <source>Imports a library</source>
      <translation>ライブラリをインポート</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="71"/>
      <source>Exports the library</source>
      <translation>ライブラリをエクスポート</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="111"/>
      <source>Adds a toolbit</source>
      <translation>ツールビットを追加</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="122"/>
      <source>Imports a toolbit</source>
      <translation>ツールビットをインポート</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="133"/>
      <source>Exports the toolbit</source>
      <translation>ツールビットをエクスポート</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitLibraryEdit.ui" line="203"/>
      <source>Table of toolbits of the library</source>
      <translation>ライブラリのツールビットの表</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="14"/>
      <source>Toolbit Parameter Editor</source>
      <translation>ツールビットパラメータエディター</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="50"/>
      <source>Toolbit</source>
      <translation>ツールビット</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="75"/>
      <source>Notes</source>
      <translation>メモ</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="92"/>
      <source>Coating</source>
      <translation>塗装</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="102"/>
      <source>Hardness</source>
      <translation>硬度</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="112"/>
      <source>Materials</source>
      <translation>材料</translation>
    </message>
    <message>
      <location filename="../panels/ToolBitEditor.ui" line="125"/>
      <source>Supplier</source>
      <translation>サプライヤー</translation>
    </message>
  </context>
  <context>
    <name>DlgJobChooser</name>
    <message>
      <location filename="../panels/DlgToolCopy.ui" line="23"/>
      <source>Copy Selected Tools</source>
      <translation>選択したツールをコピー</translation>
    </message>
    <message>
      <location filename="../panels/DlgToolCopy.ui" line="29"/>
      <source>Destination</source>
      <translation>コピー先</translation>
    </message>
    <message>
      <location filename="../../DlgJobChooser.ui" line="17"/>
      <source>CAM Job Selection</source>
      <translation>CAMジョブの選択</translation>
    </message>
    <message>
      <location filename="../panels/DlgTCChooser.ui" line="23"/>
      <source>Tool Controller Selection</source>
      <translation>ツールコントローラーの選択</translation>
    </message>
    <message>
      <location filename="../panels/DlgTCChooser.ui" line="29"/>
      <source>Tool controller</source>
      <translation>ツールコントローラー</translation>
    </message>
  </context>
  <context>
    <name>DlgProcessorChooser</name>
    <message>
      <location filename="../../DlgProcessorChooser.ui" line="14"/>
      <source>Processor Selection</source>
      <translation>プロセッサーの選択</translation>
    </message>
    <message>
      <location filename="../../DlgProcessorChooser.ui" line="20"/>
      <source>Processor</source>
      <translation>プロセッサー</translation>
    </message>
    <message>
      <location filename="../../DlgProcessorChooser.ui" line="33"/>
      <source>Arguments</source>
      <translation>引数</translation>
    </message>
  </context>
  <context>
    <name>Form</name>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="20"/>
      <source>Boundary Body</source>
      <translation>境界ボディー</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="38"/>
      <source>Select what type of shape to use to constrain the underlying Path.</source>
      <translation>基本パスの制約に使用するシェイプの種類を選択</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="45"/>
      <source>Create box</source>
      <translation>ボックスを作成</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="50"/>
      <source>Create cylinder</source>
      <translation>円筒を作成</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="55"/>
      <source>Extend model&apos;s bounding box</source>
      <translation>モデルのバウンディングボックスを延長</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="60"/>
      <source>Use existing solid</source>
      <translation>既存のソリッドを使用</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="87"/>
      <source>Select the body to be used to constrain the underlying path</source>
      <translation>基本パスの制約に使用されるボディーを選択</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="100"/>
      <source>Ext. X</source>
      <translation>延長量 X</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="107"/>
      <source>Extension of bounding box&apos;s MinX</source>
      <translation>バウンディングボックスの MinX 延長量</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="120"/>
      <source>Extension of bounding box&apos;s MaxX</source>
      <translation>バウンディングボックスの MaxX 延長量</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="127"/>
      <source>Ext. Y</source>
      <translation>延長量 Y</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="134"/>
      <source>Extension of bounding box&apos;s MinY</source>
      <translation>バウンディングボックスの MinY 延長量</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="141"/>
      <source>Extension of bounding box&apos;s MaxY</source>
      <translation>バウンディングボックスの MaxY 延長量</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="148"/>
      <source>Ext. Z</source>
      <translation>延長量 Z</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="155"/>
      <source>Extension of bounding box&apos;s MinZ</source>
      <translation>バウンディングボックスの MinZ 延長量</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="162"/>
      <source>Extension of bounding box&apos;s MaxZ</source>
      <translation>バウンディングボックスの MaxZ 延長量</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="260"/>
      <source>Constrained to inside</source>
      <translation>内側に制約</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="175"/>
      <source>Radius</source>
      <translation>半径</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="182"/>
      <source>Radius of the cylinder</source>
      <translation>円筒の半径</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="189"/>
      <location filename="../panels/DressupPathBoundary.ui" line="237"/>
      <source>Height</source>
      <translation>高さ</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="196"/>
      <source>Height of the cylinder</source>
      <translation>円筒の高さ</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="209"/>
      <source>Length</source>
      <translation>長さ</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="216"/>
      <source>Length of the box</source>
      <translation>ボックスの奥行</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="223"/>
      <source>Width</source>
      <translation>幅</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="230"/>
      <source>Width of the box</source>
      <translation>ボックスの幅</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="244"/>
      <source>Height of the box</source>
      <translation>ボックスの高さ</translation>
    </message>
    <message>
      <location filename="../panels/DressupPathBoundary.ui" line="257"/>
      <source>If checked, the path is constrained by the solid. Otherwise the volume of the solid describes a &apos;keep out&apos; zone</source>
      <translation>チェックされている場合、パスはソリッドによって制約されます。それ以外の場合にはソリッドの体積は「進入禁止」ゾーンを表します。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="43"/>
      <source>Import</source>
      <translation>インポート</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="59"/>
      <source>Select one or more features in the 3D view and press &apos;Add&apos; to add them as the base items for this operation. Selected features can be deleted entirely.</source>
      <translation>3Dビューで1つ以上のフィーチャーを選択し、「追加」を押してこの工程のベースアイテムとして追加してください。選択されたフィーチャーは完全に削除される場合があります。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="69"/>
      <source>Add selected features to the list of base geometries for this operation</source>
      <translation>この工程のベースオブジェクトリストに選択したフィーチャーを追加</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="79"/>
      <source>Remove the selected list items from the list of base geometries. The operation will not be applied to them.</source>
      <translation>選択したリスト項目をベースジオメトリーのリストから削除します。工程は適用されなくなります。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="89"/>
      <source>Clears list of base geometries</source>
      <translation>ベースジオメトリーのリストをクリア</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="99"/>
      <source>All objects will be processed using the same operation properties</source>
      <translation>すべてのオブジェクトが同じ工程プロパティを使用して処理されます。</translation>
    </message>
    <message>
      <location filename="../panels/PropertyBag.ui" line="62"/>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="72"/>
      <location filename="../panels/PageBaseLocationEdit.ui" line="43"/>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="157"/>
      <source>Add</source>
      <translation>追加</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="36"/>
      <source>List of operations with base geometry in the current job</source>
      <translation>現在のジョブのベースジオメトリーに対する工程のリスト</translation>
    </message>
    <message>
      <location filename="../panels/PropertyBag.ui" line="48"/>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="82"/>
      <location filename="../panels/PageBaseLocationEdit.ui" line="53"/>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="167"/>
      <source>Remove</source>
      <translation>削除</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="149"/>
      <location filename="../panels/PageBaseGeometryEdit.ui" line="92"/>
      <source>Clear</source>
      <translation>クリア</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="39"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="52"/>
      <source>Automatic</source>
      <translation>自動</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="44"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="57"/>
      <source>Manual</source>
      <translation>マニュアル</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="62"/>
      <source>Select All</source>
      <translation>全て選択</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="72"/>
      <source>Filter</source>
      <translation>フィルター</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="84"/>
      <source>Table of hole features and the determined radius of the associated hole.

Add features for processing by selecting them and then pressing &apos;Add&apos;. If a feature is accidentally added to the list, it can be removed through &apos;Remove&apos; and will no longer be processed.

Reset deletes all current items from the list and fills the list with all circular holes eligible for the operation from the model. You can again refine the list afterwards by enabling/disabling, removing and adding features.</source>
      <translation>穴フィーチャーと関連する穴の決定された半径の表。

フィーチャーを選択して「追加」を押し、処理するフィーチャーを追加してください。誤ってフィーチャーをリストに追加した場合は「削除」で削除すると処理されなくなります。

「リセット」でリストから現在の全項目を削除でき、モデルの工程に適したすべての円形の穴でリストを埋められます。フィーチャーを有効化/無効化、削除、追加すると後からリストを再調整ができます。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="119"/>
      <source>#</source>
      <translation>#</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="124"/>
      <source>Feature</source>
      <translation>フィーチャー</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="129"/>
      <location filename="../panels/ToolEditor.ui" line="96"/>
      <source>Diameter</source>
      <translation>直径</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="144"/>
      <source>Blind</source>
      <translation>盲目</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="154"/>
      <source>Add selected items from 3D view to the list of base geometries</source>
      <translation>選択したアイテムを3Dビューからベースジオメトリーのリストに追加</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="164"/>
      <source>Remove selected list items from the list of base geometries. The operation is no longer applied to them.</source>
      <translation>選択したリスト項目をベースジオメトリーのリストから削除します。工程は今後適用されません。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="178"/>
      <source>Remove all list items and auto-fill list with all eligible features from the job&apos;s base object.</source>
      <translation>リストにあるすべての項目を削除し、ジョブのベースオブジェクトから取得した適切なすべてのフィーチャーでリストを自動的に埋めます。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="181"/>
      <source>Auto-select</source>
      <translation>自動選択</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="188"/>
      <source>Clear All</source>
      <translation>全てクリア</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="197"/>
      <source>All objects will be processed using the same operation properties.</source>
      <translation>すべてのオブジェクトが同じ工程プロパティを使用して処理されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="20"/>
      <source>List of locations to be processed</source>
      <translation>処理される位置のリスト</translation>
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
      <translation>任意の位置を追加するためのダイアログを開きます。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="60"/>
      <source>Edit selected location</source>
      <translation>選択した位置を編集</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="70"/>
      <source>All locations will be processed using the same operation properties</source>
      <translation>すべての位置が同じ工程プロパティを使用して処理されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="50"/>
      <source>Remove selected location from the list. The operation is no longer applied to them.</source>
      <translation>選択した位置をリストから削除。工程は今後適用されません。</translation>
    </message>
    <message>
      <location filename="../panels/PageBaseLocationEdit.ui" line="63"/>
      <source>Edit</source>
      <translation>編集</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="36"/>
      <location filename="../panels/PageDepthsEdit.ui" line="39"/>
      <source>Start depth</source>
      <translation>開始深さ</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="27"/>
      <location filename="../panels/PageDepthsEdit.ui" line="46"/>
      <source>Start depth of the operation. The highest point in Z-axis the operation needs to process.</source>
      <translation>工程の開始深さ。工程を処理するのに必要なZ軸の最高点。</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="40"/>
      <location filename="../panels/PageDepthsEdit.ui" line="59"/>
      <source>Transfer the Z value of the selected feature as the start depth for the operation</source>
      <translation>選択したフィーチャーのZ値を工程の開始深さとして転送</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="52"/>
      <location filename="../panels/PageDepthsEdit.ui" line="85"/>
      <source>Final depth</source>
      <translation>最終深さ</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="61"/>
      <location filename="../panels/PageDepthsEdit.ui" line="92"/>
      <source>The depth of the operation which corresponds to the lowest value in Z-axis the operation needs to process.</source>
      <translation>この工程で処理する必要のあるZ軸最小値に対応する工程の深さ</translation>
    </message>
    <message>
      <location filename="../panels/PageDepthsEdit.ui" line="105"/>
      <source>Transfer the Z value of the selected feature as the final depth for the operation</source>
      <translation>選択したフィーチャーのZ値を工程の最終深さとして転送</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="26"/>
      <source>Work plane</source>
      <translation>作業平面</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="33"/>
      <source>The frame this operation works in. Heights and depths are measured in it, so changing it makes manually entered values stale.</source>
      <translation>この操作が機能するフレーム。高さと奥行きはフレーム内で測定されるため、これを変更すると手動で入力した値が古くなります。</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="144"/>
      <source>Start</source>
      <translation>開始</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="151"/>
      <source>Start height of the operation. The highest point in Z-axis the operation needs to process.</source>
      <translation>工程の開始高さ。工程を処理するのに必要なZ軸の最高点。</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="164"/>
      <source>Transfer the Z value of the selected feature as the start height for the operation</source>
      <translation>選択したフィーチャーのZ値を工程の開始高さとして転送</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="190"/>
      <location filename="../panels/SetupGlobal.ui" line="68"/>
      <location filename="../panels/PageDepthsEdit.ui" line="131"/>
      <source>Step down</source>
      <translation>ステップダウン</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="197"/>
      <location filename="../panels/PageDepthsEdit.ui" line="138"/>
      <source>The depth in Z-axis the operation moves downwards between layers. This value depends on the tool being used, the material to be cut, available cooling and many other factors. Consult the tool manufacturers data sheets for the proper value.</source>
      <translation>工程がレイヤー間を下向きに移動する時のZ軸方向の深さ。 この値は使用するツール、切削する材料、利用可能な冷却方法など、多くの要因に依存します。 適切な値についてはツールメーカーのデータシートを参照してください。</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="222"/>
      <location filename="../panels/PageDepthsEdit.ui" line="163"/>
      <source>Finish step down</source>
      <translation>仕上げステップダウン</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="229"/>
      <source>Height of the final cut of the operation. Can be used to produce a cleaner finish.</source>
      <translation>工程の最終切削高さ。よりきれいな仕上げを行うために使用されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="254"/>
      <source>Final</source>
      <translation>最終</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="261"/>
      <source>The height of the operation which corresponds to the lowest value in Z-axis the operation needs to process.</source>
      <translation>この工程で処理する必要のあるZ軸最小値に対応する工程の高さ</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="274"/>
      <source>Transfer the Z value of the selected feature as the final height for the operation</source>
      <translation>選択したフィーチャーのZ値を工程の最終高さとして転送</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="320"/>
      <source>Recompute all heights and depths from this operation&apos;s work plane, stock and model. Discards manual edits to these fields.</source>
      <translation>この工程の作業平面、ストック、モデルから全ての高さと深さを再計算します。これらのフィールドに対する手動での編集結果は破棄されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="323"/>
      <source>Reset to defaults</source>
      <translation>デフォルトにリセット</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="332"/>
      <source>Linking</source>
      <translation>リンク</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="338"/>
      <source>Collision Avoidance Strategy</source>
      <translation>衝突回避手法</translation>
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
      <translation>ツールがフィーチャー間を移動する際、どのように衝突検出を行うか。

引き上げ高さ：衝突検出は行わず、領域間の高速移動に「引き上げ高さ」を使用する。
クリアランス高さ：衝突検出は行わず、領域間の高速移動に「クリアランス高さ」を使用する。
見通し線：最速。移動経路の中心線をチェックする。
ツール径：バランス型。ツール径を用いてクリアランスをチェックする。
ツール形状：最も安全。ツール形状の断面を用いてクリアランスをチェックする。</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="359"/>
      <source>Collision Clearance</source>
      <translation>衝突クリアランス</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="366"/>
      <source>Minimum clearance distance between the tool and any solid during linking moves. Applies to all linking modes.</source>
      <translation>リンク移動時のツールとソリッド間の最小クリアランス距離。すべてのリンクモードに適用。</translation>
    </message>
    <message>
      <location filename="../panels/PageDepthsEdit.ui" line="170"/>
      <source>Depth of the final cut of the operation. Can be used to produce a cleaner finish.</source>
      <translation>工程の最終切削深さ。よりきれいな仕上げを行うために使用されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="20"/>
      <source>Min Diameter</source>
      <translation>最小直径</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="318"/>
      <location filename="../panels/PageDiametersEdit.ui" line="54"/>
      <source>Max diameter</source>
      <translation>最大直径</translation>
    </message>
    <message>
      <location filename="../panels/PageDiametersEdit.ui" line="74"/>
      <source>Transfer the Z value of the selected feature as the final depth for the operation.</source>
      <translation>選択したフィーチャーのZ値を工程の最終深さとして転送</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="119"/>
      <source>The height above which it is safe to move the tool bit with rapid movements. Below this height all lateral and downward movements are performed with feed rate speeds.</source>
      <translation>ツールビットを高速な動きで移動させても安全な高さ。 この高さ以下では、すべての横方向・下方向の動きは送り速度で行われます。</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="87"/>
      <source>The height where lateral movement of the toolbit is not obstructed by any fixtures or the part / stock material itself.</source>
      <translation>ツールビットの横移動が治具または部品/ストック材料そのものによって妨げらない高さ。</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="255"/>
      <source>Coolant Mode</source>
      <translation>冷却モード</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="180"/>
      <source>Tool Controller</source>
      <translation>ツールコントローラー</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="249"/>
      <source>Coolant</source>
      <translation>冷却</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="96"/>
      <source>Type of adaptive operation</source>
      <translation>自動工程のタイプ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="45"/>
      <source>Influences calculation performance vs stability and accuracy.

Larger values (further to the right) will calculate faster; smaller values (further to the left) will result in more accurate toolpaths.</source>
      <translation>計算の効率、安定性、精度に影響します。

大きな値（右へ調整）になるほど高速に計算され、小さい値（左へ調整）になるほど正確なツールパスになります。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="82"/>
      <source>Cut inside or outside of the selected shapes</source>
      <translation>選択した形状の内側または外側を切削</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="159"/>
      <source>How much to lift the tool up during the rapid linking moves over cleared regions. If linking path is not clear tool is raised to clearance height.</source>
      <translation>クリア領域上を高速リンク移動する間にどれだけツールを引き上げるか。 リンクパスがクリアでない場合、ツールはクリアランス高さまで上がります。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="176"/>
      <source>Max length of keep-tool-down linking path compared to direct distance between points. If exceeded link will be done by raising the tool to clearance height.</source>
      <translation>点間の直線距離と比較したツール降下維持でのリンク経路の最大長さ。超える場合、リンクはツールをクリアランス高さに上げることで処理されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="308"/>
      <source>Angle of the helix entry cone</source>
      <translation>らせん進入円錐の角度</translation>
    </message>
    <message>
      <location filename="../panels/PageToolControllerEdit.ui" line="33"/>
      <source>Tool controller</source>
      <translation>ツールコントローラー</translation>
    </message>
    <message>
      <location filename="../panels/PageToolControllerEdit.ui" line="54"/>
      <source>The coolant mode to be used for this operation</source>
      <translation>この工程で使用される冷却モード</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="38"/>
      <source>Accuracy vs performance</source>
      <translation>精度 vs 効率</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="103"/>
      <source>Step over (percent)</source>
      <translation>ステップオーバー (パーセント)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="110"/>
      <source>The sideways distance the cutting tool moves between successive passes, as percentage of the tool&apos;s diameter.</source>
      <translation>切削工具が連続するパスの間を移動する際の横方向距離（工具直径に対するパーセンテージ）。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="135"/>
      <source>Step over (distance)</source>
      <translation>ステップオーバー（距離）</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="142"/>
      <source>The sideways distance the cutting tool moves between successive passes.</source>
      <translation>連続するパス間で切削ツールの移動する横方向距離</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="189"/>
      <source>Toggle keep tool down ratio between 0 and tool diameter</source>
      <translation>工具下降率の維持を 0 と工具直径の間で切り替えます</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="204"/>
      <source>How much stock to leave on the walls for this operation</source>
      <translation>この工程で壁上に残すべきストックの量</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="227"/>
      <source>Force clearing inside-out</source>
      <translation>強制的にクリーニング処理を内外反転</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="260"/>
      <source>&lt;b&gt;Helix Parameters&lt;/b&gt;</source>
      <translation>&lt;b&gt;らせんパラメーター&lt;/b&gt;</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="267"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="86"/>
      <source>Max pitch</source>
      <translation>最大ピッチ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="274"/>
      <source>The maximum allowable descent in a single revolution of the helix. Set to zero to disable limitation by pitch.</source>
      <translation>らせんの一回転で許容される最大降下量。ピッチによる制限を無効にするにはゼロに設定してください。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="284"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="100"/>
      <source>Max ramp angle</source>
      <translation>最大傾斜角度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="291"/>
      <source>The maximum allowable angle of the helix ramp entry. Set to zero to disable limitation by ramp angle.</source>
      <translation>らせん傾斜エントリーの最大許容角度。傾斜角度による制限を無効にするにはゼロを設定してください。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="301"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="160"/>
      <source>Cone angle</source>
      <translation>円錐の角度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="325"/>
      <source>Maximum (and nominal) helix entry diameter, as a percentage of the tool diameter.</source>
      <translation>最大（および通常）らせんエントリー直径。工具直径に対するパーセンテージとして指定。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="347"/>
      <source>Min diameter</source>
      <translation>最小直径</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="354"/>
      <source>Minimum acceptable entry diameter, as a percentage of the tool diameter.</source>
      <translation>許容可能な最小エントリー径。工具直径に対するパーセンテージとして指定。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="49"/>
      <source>Cut pattern Z-Level</source>
      <translation>切削パターンのZレベル</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="72"/>
      <source>Performance and Accuracy</source>
      <translation>パフォーマンスと精度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="84"/>
      <source>Controls the smoothness of the mesh generated from the solid model.
Does not affect the toolpath point spacing (Sample Interval).</source>
      <translation>ソリッドモデルから生成されるメッシュの滑らかさを制御します。
ツールパスの点間隔（サンプル間隔）には影響しません。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="109"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="476"/>
      <source>Accuracy</source>
      <translation>精度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="116"/>
      <source>Adjust mesh quality vs processing speed: 1=Fastest (coarse), 7=Ultra (fine)</source>
      <translation>メッシュ品質と処理速度を調整: 1=最速（粗い）、7=ウルトラ（高精度）</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="141"/>
      <source>Description of current mesh accuracy level</source>
      <translation>現在のメッシュ精度レベルの説明</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="144"/>
      <source>Balanced - Good compromise with solid results</source>
      <translation>バランス型 - しっかりした結果とのちょうど良い妥協点</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="174"/>
      <source>Adaptive sampling</source>
      <translation>適応型サンプリング</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="181"/>
      <source>Min sample interval</source>
      <translation>最小サンプル間隔</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="204"/>
      <source>Boundary Control</source>
      <translation>境界制御</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="216"/>
      <source>Boundary box</source>
      <translation>境界ボックス</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="246"/>
      <source>Stock to leave (XY)</source>
      <translation>ストック残量（XY）</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="266"/>
      <source>Depth offset (Z)</source>
      <translation>深さオフセット（Z）</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="296"/>
      <source>Avoid faces overlap</source>
      <translation>面の重なりを回避</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="319"/>
      <source>Clearing Options</source>
      <translation>クリアリング・オプション</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="367"/>
      <source>Pattern angle</source>
      <translation>パターン角度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="387"/>
      <source>Reverse cut pattern</source>
      <translation>切削パターンを反転</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="394"/>
      <source>Clear planar only</source>
      <translation>平面のみをクリア</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="401"/>
      <source>Ignore Outer</source>
      <translation>外側を無視</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="408"/>
      <source>Fill selected holes</source>
      <translation>選択した穴を埋める</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="425"/>
      <source>Optimization</source>
      <translation>最適化</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="470"/>
      <source>Adaptive Pattern Settings</source>
      <translation>適応型パターンの設定</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="506"/>
      <source>Keep tool down threshold</source>
      <translation>ツール降下しきい値を維持</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="526"/>
      <source>Helix max ramp angle</source>
      <translation>らせん最大傾斜角度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="572"/>
      <source>Force inside-out</source>
      <translation>強制インサイドアウト</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="579"/>
      <source>Finishing profile</source>
      <translation>仕上げプロファイル</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="234"/>
      <source>Use outline</source>
      <translation>アウトラインを使用</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="89"/>
      <source>Operation type</source>
      <translation>工程タイプ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="152"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="486"/>
      <source>Lift distance</source>
      <translation>持ち上げ距離</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="75"/>
      <source>Cut region</source>
      <translation>切削領域</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="546"/>
      <source>Helix max diameter</source>
      <translation>らせんの最大直径</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="382"/>
      <source>Stop</source>
      <translation>停止</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="33"/>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="140"/>
      <location filename="../panels/PageOpDeburrEdit.ui" line="49"/>
      <source>Direction</source>
      <translation>方向</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="59"/>
      <location filename="../panels/PageOpDeburrEdit.ui" line="66"/>
      <source>CW</source>
      <translation>時計回り</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="71"/>
      <source>CCW</source>
      <translation>反時計回り</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="200"/>
      <source>Join</source>
      <translation>接合</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="207"/>
      <source>Round joint</source>
      <translation>丸めジョイント</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="226"/>
      <source>Miter joint</source>
      <translation>留め継ぎジョイント</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="37"/>
      <source>Reverse the cut direction (enters at the deep end)</source>
      <translation>切断方向を反転（深い終端から開始）</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="40"/>
      <source>Reverse Direction</source>
      <translation>逆方向</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="48"/>
      <source>Pull the path end back by the tool radius when the flute terminates at depth (blind end). Has no effect when the path ramps back up to stock surface.</source>
      <translation>フルートが深さ (ブラインド エンド) で終了するときに、パスの端を工具半径だけ引き戻します。パスが素材 サーフェスに戻るときは効果がありません。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="51"/>
      <source>Blind End Compensation</source>
      <translation>ブラインドエンド補償</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="59"/>
      <source>Merge connected edges that meet tangent-continuously (collinear lines or smoothly-joined curves) into a single flute path. Uncheck to keep every selected edge as its own independent flute path.</source>
      <translation>接線連続的に交わる接続エッジ(同一直線または滑らかに結合した曲線)を単一のフルート パスにマージします。選択したすべてのエッジを独自の独立したフルート パスとして保持するには、チェックを外します。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="62"/>
      <source>Combine Tangent Segments</source>
      <translation>接線セグメントを結合</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="70"/>
      <source>Axial Stock to Leave</source>
      <translation>軸方向ストック残量</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="77"/>
      <source>Stock to leave in the axial (depth) direction</source>
      <translation>軸方向（深さ方向）に残すストック</translation>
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
      <translation>mm</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="107"/>
      <source>2D Fluting (flat wire selected)</source>
      <translation>2D フルーティング (フラット ワイヤーを選択)</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="110"/>
      <source>font-weight: bold;</source>
      <translation>フォントの太さ: 太字;</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="118"/>
      <source>Fluting Type</source>
      <translation>溝付きタイプ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="125"/>
      <source>Z profile for a flat (2D) wire: RampFull ramps the full length; RampStart ramps only the entry; RampStartEnd ramps entry and exit.</source>
      <translation>フラット (2D) ワイヤの Z プロファイル: RampFull は全長をランプします。 RampStart はエントリのみをランプします。 RampStartEnd は開始と終了をランプします。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="133"/>
      <source>Ramp Type</source>
      <translation>傾斜タイプ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="140"/>
      <source>Shape of the Z ramp: Linear is a constant-rate plunge; S-Curve eases at both ends (smoothstep); Smooth is tangent to the floor with an angled entry; Fillet rolls tangentially into the floor for a rounded bottom.</source>
      <translation>Z ランプの形状: リニアは一定率の急降下です。 S カーブは両端で緩やかになります (スムーズステップ)。 Smooth は床に接しており、入口が斜めになっています。フィレは床に接線方向に転がり、底が丸くなります。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="148"/>
      <source>Ramp Length Type</source>
      <translation>傾斜長さタイプ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="155"/>
      <source>Whether Ramp Length or Ramp % defines the ramp size. They are independent — only the selected one is used, and it applies to every selected wire.</source>
      <translation>ランプ長またはランプ % のどちらによってランプ サイズが定義されます。これらは独立しています。選択されたもののみが使用され、選択されたすべてのワイヤに適用されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="163"/>
      <source>Ramp Length</source>
      <translation>傾斜長さ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="170"/>
      <source>Length of each ramp segment in mm. Used when Ramp Length Type is set to Length.</source>
      <translation>各ランプ区間の長さをミリメートルで指定します。ランプ長の種類が「長さ」の場合に使用されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="181"/>
      <source>Ramp %</source>
      <translation>傾斜 %</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="188"/>
      <source>Ramp size as a percentage of each wire&apos;s own length. Used when Ramp Length Type is set to Percent; applied independently to every selected wire.</source>
      <translation>各ワイヤ&apos;自体の長さのパーセンテージとしてのランプ サイズ。 [ランプ長タイプ] が [パーセント] に設定されている場合に使用されます。選択したすべてのワイヤに個別に適用されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="197"/>
      <source> %</source>
      <translation> %</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="205"/>
      <source>Reverse which end of the flat wire is the ramp entry point.</source>
      <translation>フラット ワイヤーのどちらの端がランプの入口点であるかを逆にします。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpFluteEdit.ui" line="208"/>
      <source>Flip Start</source>
      <translation>フリップスタート</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="113"/>
      <source>Width of chamfer cut</source>
      <translation>面取り切削の幅</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="140"/>
      <source>Extra depth of tool immersion</source>
      <translation>ツールの切削挿入の追加深さ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="299"/>
      <source>TextLabel</source>
      <translation>テキストラベル</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="35"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="20"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="29"/>
      <source>Strategy</source>
      <translation>戦略</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="43"/>
      <source>Drilling</source>
      <translation>穴開け</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="48"/>
      <source>Tapping</source>
      <translation>タッピング</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="56"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="440"/>
      <source>Keep tool down</source>
      <translation>ツール降下を維持</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="68"/>
      <source>Peck</source>
      <translation>ペック</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="85"/>
      <location filename="../panels/PageOpTappingEdit.ui" line="65"/>
      <source>Extend depth</source>
      <translation>深さ拡張</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="112"/>
      <source>Retract</source>
      <translation>引き上げ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="159"/>
      <source>Chip break</source>
      <translation>チップブレーク</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="125"/>
      <location filename="../panels/PageOpTappingEdit.ui" line="32"/>
      <source>Dwell</source>
      <translation>休止</translation>
    </message>
    <message>
      <location filename="../panels/PageOpTappingEdit.ui" line="14"/>
      <source>Form</source>
      <translation>フォーム</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="78"/>
      <location filename="../panels/PageOpTappingEdit.ui" line="25"/>
      <source>Time</source>
      <translation>時刻</translation>
    </message>
    <message>
      <location filename="../panels/PageOpTappingEdit.ui" line="45"/>
      <source>Tap tip</source>
      <translation>タップ先端</translation>
    </message>
    <message>
      <location filename="../panels/PageOpTappingEdit.ui" line="50"/>
      <source>2x tap tip</source>
      <translation>タップチップ×2</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="100"/>
      <location filename="../panels/PageOpTappingEdit.ui" line="40"/>
      <source>None</source>
      <translation>なし</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="105"/>
      <source>Tool tip</source>
      <translation>ツールチップ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="110"/>
      <source>2x tool tip</source>
      <translation>2x ツールチップ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="135"/>
      <source>Peck depth</source>
      <translation>ペックの深さ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="145"/>
      <source>Peck retract</source>
      <translation>ペックの引き上げ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDrillingEdit.ui" line="166"/>
      <source>Feed retract</source>
      <translation>送り速度で引き上げ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="44"/>
      <source>Start from</source>
      <translation>開始位置</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="23"/>
      <source>Side</source>
      <translation>サイド</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="31"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="52"/>
      <source>Inside</source>
      <translation>内側</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="36"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="57"/>
      <source>Outside</source>
      <translation>外側</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="65"/>
      <source>Cut mode</source>
      <translation>切削モード</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="140"/>
      <source>Radial stock to leave (outer)</source>
      <translation>半径方向ストック残量（外側）</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="150"/>
      <source>Radial stock to leave (inner)</source>
      <translation>半径方向ストック残量（内側）</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="173"/>
      <source>Define cone angle if all base geometry is Part.Cone and all surfaces has identical angle</source>
      <translation>すべてのベースジオメトリーがPart.Coneで、すべてのサーフェスが同一角度の場合の円錐角度を定義</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="185"/>
      <source>Starting angle</source>
      <translation>開始角度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="195"/>
      <source>Spiral mill</source>
      <translation>スパイラルミル</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="202"/>
      <source>Single helix</source>
      <translation>単一らせん</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="209"/>
      <source>Override arc feed rate</source>
      <translation>円弧の送り速度を上書き</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="216"/>
      <source>Start from bottom</source>
      <translation>下部から開始</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="223"/>
      <source>Retract from wall</source>
      <translation>壁から引き上げ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="58"/>
      <source>Show All</source>
      <translation>全て表示</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="55"/>
      <source>If selected all potential extensions are visualised. Enabled extensions in purple and not enabled extensions in yellow</source>
      <translation>選択した場合、すべての可能な拡張機能が表示されます。有効な拡張機能は紫色、無効なものは黄色で表示されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="101"/>
      <source>Tree of existing edges and their potential extensions</source>
      <translation>既存のエッジとその可能な拡張のツリー</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="126"/>
      <source>Enable the currently selected pocket extension</source>
      <translation>現在選択されているポケット拡張を有効化</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="136"/>
      <source>Disable the currently selected pocket extension</source>
      <translation>現在選択されているポケット拡張を無効化</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="146"/>
      <source>Remove all currently enabled extensions - leaving the plain pocket operation</source>
      <translation>現在有効になっている拡張をすべて削除 - 単純ポケット操作で終了</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="129"/>
      <source>Enable</source>
      <translation>有効</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="22"/>
      <source>Enable extensions</source>
      <translation>拡張を有効</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="65"/>
      <source>Extend the corner between two edges of a pocket. Selected adjacent edges are combined.</source>
      <translation>ポケットの2エッジの間でコーナーを延長。選択した隣接エッジが結合されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="68"/>
      <source>Extend corners</source>
      <translation>コーナーを拡張</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="78"/>
      <source>Default length</source>
      <translation>デフォルト長さ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="85"/>
      <source>Set the extent of the dimension. The default value is half the tool diameter.</source>
      <translation>寸法の範囲を設定します。デフォルトの値はツール直径の半分です。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketExtEdit.ui" line="139"/>
      <source>Disable</source>
      <translation>無効化</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="23"/>
      <source>Boundary Shape</source>
      <translation>境界形状</translation>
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
      <translation>穴を無視</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="29"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="39"/>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="45"/>
      <source>Cut Mode</source>
      <translation>切削モード</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="36"/>
      <source>Climb: rotary advances in the positive direction. Conventional: rotary advances in the negative direction. Affects the sign of A in cutting moves; pick to match how the cutter engages the material on your machine.</source>
      <translation>クライム：回転が正の方向に進みます。従来型：回転が負の方向に進みます。これらは切削動作におけるAの符号に影響します。使用する機械において、工具がどのように材料に切り込むかに合わせて選択してください。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="43"/>
      <source>Cut Pattern</source>
      <translation>切削パターン</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="50"/>
      <source>Spiral: continuous helical sweep — fastest, best surface continuity. Parallel: axial zig-zag passes stepped over angularly. Rings: full-revolution rings stepped axially. All three produce continuous 4-axis XYZA motion.</source>
      <translation>渦巻：連続的ならせん状の走査。最も高速で、曲面の連続性にも優れています。平行：角度方向にステップ移動する軸方向にジグザグな走査。円環：軸方向にステップ移動する円状の走査。いずれの手法も、4軸（XYZA）の連続的な動作です。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="57"/>
      <source>Feed Mode</source>
      <translation>フィードモード</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="64"/>
      <source>How the tool controller&apos;s HorizFeed is interpreted. Axial Only: emit F=HorizFeed on every cut move; the controller&apos;s own feed math determines how the rotary keeps up — F values in the G-code are constant. Surface Speed: scale F per move so the cutter contact point holds HorizFeed (mm/min) along the surface — F = HorizFeed × 360 / (2π·r). F varies with radius and is capped by Max Feed.</source>
      <translation>ツールコントローラーがHorizFeedをどう解釈するか。軸のみ: 各切削動作ごとにF=HorizFeedを出力。回転軸の追従動作は、コントローラー独自の送り計算によって決定されます。Gコード内のF値は一定のままです。表面速度: 各移動におけるFを、切削工具の接触点が表面上を移動する際のHorizFeed（mm/min）が維持されるようにF = HorizFeed × 360 / (2π·r)で増減させます。Fは半径に応じて変化しますが、最大フィードによって上限が制限されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="71"/>
      <source>Start X</source>
      <translation>開始 X</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="78"/>
      <source>Axial start position along the rotary axis (mm). Defines the lower end of the surfaced region.</source>
      <translation>回転軸に沿った軸の開始位置（mm）。表面領域の下端を定義します。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="85"/>
      <source>Stop X</source>
      <translation>停止 X</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="92"/>
      <source>Axial stop position along the rotary axis (mm). Must be greater than Start X.</source>
      <translation>回転軸に沿った軸の停止位置（mm）。開始Xより大きくなければなりません。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="99"/>
      <source>Start Angle</source>
      <translation>開始角度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="106"/>
      <source>Angular start position (degrees, unwound). Where the rotary begins; allows partial-revolution surfacing.</source>
      <translation>開始角度の位置 (度、巻き戻し)。ロータリーが始まる場所。部分回転サーフェス加工が可能になります。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="113"/>
      <source>Stop Angle</source>
      <translation>停止角度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="120"/>
      <source>Angular stop position (degrees, unwound). 360 covers a full revolution; warns at execute if it exceeds the machine&apos;s rotary axis limits.</source>
      <translation>角度停止位置 (度、巻き戻し)。 360 は完全な回転をカバーします。マシン&apos;の回転軸の制限を超える場合、実行時に警告します。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="127"/>
      <source>Step Over</source>
      <translation>ステップオーバー</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="134"/>
      <source>Axial advance per full revolution (mm). Spiral: pitch. Rings: distance between rings. Parallel: also drives the angular stepover, derived as StepOver / max_radius.</source>
      <translation>1回転あたりの軸方向の進み量（mm）。渦巻：ピッチ、円環：円間の距離、平行：角度方向のステップオーバーも制御され、その値は「StepOver / max_radius」として算出。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="141"/>
      <source>Angular Resolution</source>
      <translation>角度の解像度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="148"/>
      <source>Angular sample density along the cutting direction (degrees). Smaller = smoother surface but more G-code; 5–15° is typical.</source>
      <translation>切削方向に沿った角度のサンプル密度（度）。小さいほど滑らかな表面になるが、Gコード量は多くなります。5°～15°がよく使われます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="162"/>
      <source>How much stock to leave on the walls for this operation. Use a small positive value for a finish allowance; 0 cuts directly to the surface.</source>
      <translation>この工程で壁上に残すべきストックの量。 仕上げができるように小さな正の値を使用してくださ。0とすると直接表面まで切削します。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="169"/>
      <source>Max Feed</source>
      <translation>最大フィード</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="176"/>
      <source>Upper cap on the effective rotary feed rate emitted in cutting moves (mm/min). Prevents the rotary from being asked to spin arbitrarily fast as the cut approaches the centerline. 0 = unset; falls back to max(HorizRapid, VertRapid, 1000). When Feed Mode = Surface Speed, the surface feed is scaled down so the rotary stays at this cap; clamp events are summarized in the log at end of path.</source>
      <translation>切削動作中に放出される有効回転送り速度の上限(mm/min)。カットが中心線に近づくときに、ロータリーが任意の速度で回転するように要求されるのを防ぎます。 0 = 設定解除; max(HorizRapid、VertRapid、1000) に戻ります。送りモード = 表面速度の場合、表面送りはスケールダウンされるため、ロータリーはこのキャップに留まります。クランプ イベントはパスの終わりのログに要約されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="183"/>
      <source>Restrict to Selected Faces</source>
      <translation>選択した面に制限</translation>
    </message>
    <message>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="186"/>
      <source>When checked, restricts the toolpath to the projected (axial, angular) region of the faces selected on the part. When unchecked, the toolpath covers the full Start X…Stop X / Start Angle…Stop Angle window.</source>
      <translation>チェックすると、ツールパスが部品上で選択された面の投影 (軸方向、角度) 領域に制限されます。チェックを外すと、ツールパスは「開始 X…停止 X / 開始角度…停止角度」ウィンドウ全体をカバーします。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="73"/>
      <source>Climb</source>
      <translation>クライム</translation>
    </message>
    <message>
      <location filename="../panels/PageOpHelixEdit.ui" line="78"/>
      <source>Conventional</source>
      <translation>従来型</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="49"/>
      <source>Pattern</source>
      <translation>パターン</translation>
    </message>
    <message>
      <location filename="../panels/PageToolControllerEdit.ui" line="40"/>
      <source>The tool and its settings to be used for this operation</source>
      <translation>この工程で使用されるツールとその設定</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="261"/>
      <location filename="../panels/PageToolControllerEdit.ui" line="47"/>
      <source>Coolant mode</source>
      <translation>冷却モード</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="79"/>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="55"/>
      <source>Angle</source>
      <translation>角度</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="228"/>
      <source>Specify if this operation uses a starting point</source>
      <translation>この工程が開始点を使用するかどうかを指定</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="204"/>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="224"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="231"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="415"/>
      <source>Use start point</source>
      <translation>開始点を使用</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="214"/>
      <source>Clear edges</source>
      <translation>エッジをクリア</translation>
    </message>
    <message>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="241"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="221"/>
      <source>Use rest machining</source>
      <translation>レスト加工を使用</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="20"/>
      <source>Probe grid points</source>
      <translation>プローブ格子点</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="63"/>
      <source>Probe</source>
      <translation>プローブ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="69"/>
      <source>X offset</source>
      <translation>Xオフセット</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="83"/>
      <source>Y offset</source>
      <translation>Yオフセット</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="106"/>
      <source>File name</source>
      <translation>ファイル名</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="100"/>
      <source>Output</source>
      <translation>出力</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="113"/>
      <source>Enter the filename where the probe points should be written</source>
      <translation>プローブ点を書き込むファイルの名前を入力</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProbeEdit.ui" line="116"/>
      <source>ProbePoints.txt</source>
      <translation>ProbePoints.txt</translation>
    </message>
    <message>
      <location filename="../panels/PageOpDeburrEdit.ui" line="56"/>
      <source>The direction in which the profile is performed, clockwise or counterclockwise</source>
      <translation>プロファイルが実行される方向。時計回りまたは反時計回り。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="23"/>
      <source>Cut side</source>
      <translation>切削サイド</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="102"/>
      <source>Number of passes</source>
      <translation>パスの数</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="119"/>
      <source>Pass stepover</source>
      <translation>パスのステップオーバー</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="169"/>
      <source>Process holes</source>
      <translation>穴を処理</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="183"/>
      <source>Process circles</source>
      <translation>円を処理</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="43"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="59"/>
      <source>Start at</source>
      <translation>から開始</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="53"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="69"/>
      <location filename="../panels/PageBaseHoleGeometryEdit.ui" line="31"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="44"/>
      <source>Sorting</source>
      <translation>並べ替え</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="63"/>
      <location filename="../panels/PageOpRotarySurfaceEdit.ui" line="155"/>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="214"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="158"/>
      <source>Radial stock to leave</source>
      <translation>半径方向ストック残量</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="73"/>
      <location filename="../panels/PageOpAdaptiveEdit.ui" line="169"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="168"/>
      <source>Retract threshold</source>
      <translation>引き上げのしきい値</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="87"/>
      <source>Toggle retract threshold between 0 and tool diameter</source>
      <translation>0からツール直径の間で引き上げの閾値を切り替え</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="129"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="131"/>
      <source>Finishing passes</source>
      <translation>終了パス</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="146"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="148"/>
      <source>Finishing offset</source>
      <translation>終了オフセット</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="162"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="200"/>
      <source>Finishing one step down</source>
      <translation>一段階下がって終了</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="176"/>
      <source>Use Compensation</source>
      <translation>補正を使用</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="190"/>
      <source>Process Perimeter</source>
      <translation>外周を処理</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="197"/>
      <source>Use longest edge</source>
      <translation>最長エッジを使用</translation>
    </message>
    <message>
      <location filename="../panels/PageOpProfileFullEdit.ui" line="211"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="238"/>
      <source>Set picked point as start point</source>
      <translation>選択した点を開始点として設定</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="88"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="150"/>
      <source>Vertex</source>
      <translation>頂点</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="102"/>
      <source>End Feature Reference</source>
      <translation>フィーチャー参照を終了</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="51"/>
      <source>Choose what point to use on the first selected feature</source>
      <translation>1番目に選択したフィーチャーでどのポイントを使用するか選択</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="32"/>
      <source>Start feature reference</source>
      <translation>フィーチャー参照を開始</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="58"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="130"/>
      <source>Center of mass</source>
      <translation>重心</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="63"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="135"/>
      <source>Center of bounding box</source>
      <translation>バウンディングボックスの中心</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="68"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="140"/>
      <source>Lowest point</source>
      <translation>最下点</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="73"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="145"/>
      <source>Highest point</source>
      <translation>最上点</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="78"/>
      <source>Long edge</source>
      <translation>長いエッジ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="83"/>
      <source>Short edge</source>
      <translation>短いエッジ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="123"/>
      <source>Choose what point to use on the second selected feature</source>
      <translation>2番目に選択したフィーチャーでどのポイントを使用するか選択</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="183"/>
      <source>No base geometry Selected</source>
      <translation>ベースジオメトリーが選択されていません。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="189"/>
      <source>No base geometry selected</source>
      <translation>ベースジオメトリーが選択されていません。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="202"/>
      <source>Currently using custom point inputs in the property view of the data tab</source>
      <translation>データタブのプロパティビューで現在使用しているカスタム点の入力</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="205"/>
      <source>Currently using custom point inputs available in the property view of the data tab</source>
      <translation>データタブのプロパティビューで利用可能な現在使用しているカスタム点の入力</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="236"/>
      <source>Extend path start</source>
      <translation>開始パスを延長</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="313"/>
      <source>Set the cut pattern for the operation</source>
      <translation>工程の切削パターンを設定</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="51"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="59"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="62"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="306"/>
      <source>Layer mode</source>
      <translation>レイヤーモード</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="330"/>
      <source>Path orientation</source>
      <translation>パスの方向</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="337"/>
      <source>Choose the path orientation with regard to the features selected</source>
      <translation>選択されたフィーチャーに関するパスの方向を選択</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="341"/>
      <source>Start to end</source>
      <translation>最初～最後</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="252"/>
      <source>Positive extends the beginning of the path, negative shortens</source>
      <translation>正の値でパス始端を延長、負の値で短縮</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="262"/>
      <source>Extend Path End</source>
      <translation>パス延長の終了</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="278"/>
      <source>Positive extends the end of the path, negative shortens</source>
      <translation>正の値でパス終端を延長、負の値で短縮</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="58"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="74"/>
      <source>Complete the operation in a single pass at depth, or multiple passes to final depth</source>
      <translation>工程をある深さでの単一パスで完了するか、最終深さまで複数パスで完了するか</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="346"/>
      <source>Perpendicular</source>
      <translation>直交する|鉛直な</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="354"/>
      <source>Enable to reverse the cut direction of the slot path</source>
      <translation>スロットパスの切削方向反転を有効化</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSlotEdit.ui" line="357"/>
      <source>Reverse cut direction</source>
      <translation>切削方向を反転</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="23"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="43"/>
      <source>Bounding box</source>
      <translation>バウンディングボックス</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="30"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="55"/>
      <source>Select the overall boundary for the operation</source>
      <translation>工程の境界全体を選択</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="37"/>
      <source>Scan type</source>
      <translation>スキャンのタイプ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="44"/>
      <source>Planar: flat, 3D surface scan. Rotational: 4th-axis rotational scan.</source>
      <translation>平面: 平面、3D表面スキャン。 回転: 4軸回転スキャン。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="65"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="39"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="81"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="23"/>
      <source>Cut pattern</source>
      <translation>切削パターン</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="72"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="93"/>
      <source>Set the geometric clearing pattern to use for the operation</source>
      <translation>工程に使用する幾何クリアパターンを設定</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="79"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="357"/>
      <source>Profile edges</source>
      <translation>エッジをプロファイル</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="86"/>
      <source>Profile the edges of the selection</source>
      <translation>選択したエッジをプロファイル</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="93"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="286"/>
      <source>Avoid last X faces</source>
      <translation>最後のX面を回避</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="100"/>
      <source>Avoid cutting the last &apos;n&apos; faces in the base geometry list of selected faces</source>
      <translation>選択面のベースジオメトリーリストの最後の「n」面を切削しない。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="107"/>
      <source>Bounding box extra offset X, Y</source>
      <translation>バウンディングボックス追加オフセット X, Y</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="122"/>
      <source>Additional offset to the selected bounding box along the X axis</source>
      <translation>X軸に沿った選択バウンディングボックスへの追加オフセット</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="132"/>
      <source>Additional offset to the selected bounding box along the Y axis</source>
      <translation>Y軸に沿った選択バウンディングボックスへの追加オフセット</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="144"/>
      <source>Drop cutter direction</source>
      <translation>ドロップカッターの方向</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="151"/>
      <source>Dropcutter lines are created parallel to this axis.</source>
      <translation>ドロップカッターラインは、この軸と平行に作成されます。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="165"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="113"/>
      <source>Set the Z-axis depth offset from the target surface</source>
      <translation>対象表面からのZ軸深さオフセットを設定</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="221"/>
      <source>Set to true if specifying a start point</source>
      <translation>開始点を指定する場合はTrueを設定</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="234"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="447"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="188"/>
      <source>Optimize linear paths</source>
      <translation>直線パスを最適化</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="241"/>
      <source>If true, the cutter will remain inside the boundaries of the model or selected faces</source>
      <translation>Trueの場合、カッターはモデルまたは選択された面の境界内に残ります。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="244"/>
      <source>Boundary enforcement</source>
      <translation>境界制約</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="257"/>
      <source>Optimize stepover transitions</source>
      <translation>ステップオーバー遷移を最適化</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="211"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="158"/>
      <source>Set the sampling resolution. Smaller values quickly increase processing time.</source>
      <translation>サンプリング分解能を設定します。小さい値ほど処理時間が急激に増加します。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="182"/>
      <source>The sideways distance* the cutting tool moves between successive passes (*percentage of the tool&apos;s diameter).</source>
      <translation>切削工具が連続するパスの間を移動する際の横方向距離（工具直径に対するパーセンテージ）。</translation>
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
      <translation>直線パス (同一直線上の点) の最適化を有効化。Gコード出力から不要な同一直線上の点を削除。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="254"/>
      <source>Enable separate optimization of transitions between, and breaks within, each step over path.</source>
      <translation>各ステップオーバーのパス間の遷移と中断の最適化を有効にします。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="158"/>
      <source>Depth offset</source>
      <translation>深さオフセット</translation>
    </message>
    <message>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="226"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="106"/>
      <source>Boundary adjustment</source>
      <translation>境界の調整</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="175"/>
      <location filename="../panels/PageOpPocketFullEdit.ui" line="105"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="331"/>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="88"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="123"/>
      <location filename="../panels/PageOpHelixEdit.ui" line="114"/>
      <source>Step over</source>
      <translation>ステップオーバー</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="30"/>
      <source>Select the algorithm to use: &apos;OCL Dropcutter*&apos;, &apos;OCL Adaptive*&apos; or &apos;Experimental&apos; (not OCL based).</source>
      <translation>使用するアルゴリズムを選択: 「OCLドロップカッター*」「OCL適応型*」または「実験的機能」（非OCLベース）。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="136"/>
      <source>The amount by which the tool is laterally displaced on each cycle of the pattern, specified in percent of the tool diameter.

A step over of 100% results in no overlap between two different cycles.</source>
      <translation>パターンの各サイクルにおける、工具の横方向移動距離。工具径に対するパーセンテージで指定。

ステップオーバーを100%に設定すると、連続するサイクル間で重なりが生じません。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="168"/>
      <source>Min Sample interval</source>
      <translation>最小サンプル間隔</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="175"/>
      <source>Set the minimum sampling resolution. Smaller values quickly increase processing time.</source>
      <translation>最小サンプリング分解能を設定します。小さい値ほど処理時間が急激に増加します。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpSurfaceEdit.ui" line="204"/>
      <location filename="../panels/PageOpPlanarSurfaceEdit.ui" line="154"/>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="151"/>
      <source>Sample interval</source>
      <translation>サンプル間隔</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="14"/>
      <source>Setup Global</source>
      <translation>グローバル設定</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="30"/>
      <source>Depths</source>
      <translation>深さ</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="43"/>
      <source>Expression set as the StartDepth of a newly created operation.

Default: OpStartDepth</source>
      <translation>新しく作成された工程の StartDepth として設定された式。

デフォルト: OpStartDepth</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="59"/>
      <source>Expression set as the FinalDepth for a newly created operation.

Default: OpFinalDepth</source>
      <translation>新しく作成された工程の FinalDepth として設定された式。

デフォルト: OpFinalDepth</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="75"/>
      <source>Expression set as the StepDown of a newly created operation.

Default: OpToolDiameter</source>
      <translation>新しく作成された工程の StepDown として設定された式。

デフォルト: OpToolDiameter</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="87"/>
      <source>Heights</source>
      <translation>高さ</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="93"/>
      <source>Expression</source>
      <translation>式</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="103"/>
      <source>Offset</source>
      <translation>オフセット</translation>
    </message>
    <message>
      <location filename="../panels/PageHeightsEdit.ui" line="80"/>
      <location filename="../panels/SetupGlobal.ui" line="113"/>
      <source>Clearance</source>
      <translation>クリアランス</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="120"/>
      <source>Expression set as ClearanceHeight for new operations.

Default: &quot;OpStockZMax+SetupSheet.ClearanceHeightOffset&quot;</source>
      <translation>新しい工程の ClearanceHeight として設定された式。

デフォルト: &quot;OpStockZMax+SetupSheet.ClearanceHeightOffset&quot;</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="145"/>
      <source>Expression set as SafeHeight for new operations.

Default: &quot;OpStockZMax+SetupSheet.SafeHeightOffset&quot;</source>
      <translation>新しい工程の SafeHeight として設定された式。

デフォルト: &quot;OpStockZMax+SetupSheet.SafeHeightOffset&quot;</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="154"/>
      <source>SafeHeightOffset can be for expressions to set the SafeHeight for new operations.

Default: &quot;5mm&quot;</source>
      <translation>SafeHeightOffset には式で新しい工程の SafeHeight を設定できます。

デフォルト: &quot;5mm&quot;</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="225"/>
      <source>Rapid vertical speed assigned to VertRapid of new ToolController.</source>
      <translation>新しいツールコントローラーにVertRapidとして割り当てられる高速垂直速度。</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="138"/>
      <source>Safe</source>
      <translation>安全</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="129"/>
      <source>ClearanceHeightOffset - can be used by expressions to set the default ClearanceHeight for new operations.

Default: 3 mm</source>
      <translation>ClearanceHeightOffset - 新しい工程のデフォルトの ClearanceHeight の設定式で使用されることがあります。

デフォルト: 3 mm</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="186"/>
      <source>Rapid Speeds</source>
      <translation>高速速度</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="192"/>
      <source>Horizontal</source>
      <translation>水平方向</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="205"/>
      <source>Rapid horizontal speed assigned as HorizRapid to new ToolController</source>
      <translation>新しいツールコントローラーにHorizeRapidとして割り当てられる高速水平速度</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="212"/>
      <source>Vertical</source>
      <translation>垂直方向</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="20"/>
      <source>Thread</source>
      <translation>ねじ山</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="26"/>
      <source>Orientation</source>
      <translation>向き</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="40"/>
      <location filename="../panels/ToolEditor.ui" line="43"/>
      <source>Type</source>
      <translation>タイプ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="53"/>
      <source>Fit</source>
      <translation>フィット|ぴったり合う|一致する|適合する</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="73"/>
      <source>Major diameter</source>
      <translation>主直径</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="84"/>
      <source>Minor diameter</source>
      <translation>従直径</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="150"/>
      <source>Lead in/out</source>
      <translation>リードイン/アウト</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="95"/>
      <source>Pitch</source>
      <translation>ピッチ</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="110"/>
      <source>TPI</source>
      <translation>1インチあたりの山数</translation>
    </message>
    <message>
      <location filename="../panels/SetupGlobal.ui" line="24"/>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="120"/>
      <source>Operation</source>
      <translation>工程</translation>
    </message>
    <message>
      <location filename="../panels/PageOpThreadMillingEdit.ui" line="126"/>
      <source>Passes</source>
      <translation>パス</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="25"/>
      <source>Discretization Deflection</source>
      <translation>離散化の偏差</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="32"/>
      <source>This value is used in discretizing arcs into segments. Smaller values will result in larger G-code. Larger values may cause unwanted segments in the medial line path.</source>
      <translation>この値は円弧を線分に離散化する際に使用されます。値を小さくするほどGコードは大きくなります。 値を大きくすると内部線パスで望ましくない線分が生じることがあります。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="57"/>
      <source>Filter colinear lines</source>
      <translation>同一直線上の直線をフィルター</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="64"/>
      <source>Sets how aggressively colinear segments are filtered from the voronoi diagram. Valid values are 0 - 90 degrees (larger numbers filter more). Default = 10</source>
      <translation>ボロノイ図からどの程度、積極的に同一直線上の分線をフィルタリングするかを設定します。有効な値は 0 - 90 °（大きい数値ほどよりフィルタリング）です。デフォルトの値 = 10</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="77"/>
      <source>Finishing pass Z offset</source>
      <translation>仕上げパスのZオフセット</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="84"/>
      <source>Endmill offset for the finishing pass run. Use small value like -0.2 mm to help clean &quot;fuzzy skin&quot; or other artefacts.</source>
      <translation>仕上げパス実行時のエンドミルのオフセット。「ファジースキン」やその他の加工をきれいにする場合は -0.2 mmといった小さな値を使用してください。</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="100"/>
      <source>After carving, travel again the path to remove artifacts and imperfections</source>
      <translation>彫刻後、アーティファクトと欠陥を取り除くためにパスを再度移動</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="106"/>
      <source>Finishing pass</source>
      <translation>仕上げパス</translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="113"/>
      <source>Optimize path to avoid raising endmill when moving to adjacent edges. May result in sub-millimeter inaccuracies.</source>
      <translation>隣接するエッジに移動する際にエンドミルを引き上げないようパスを最適化します。ミリメートル以下の誤差が生じる可能性があります。 </translation>
    </message>
    <message>
      <location filename="../panels/PageOpVcarveEdit.ui" line="116"/>
      <source>Optimize movements</source>
      <translation>動作を最適化</translation>
    </message>
    <message>
      <location filename="../panels/PageOpWaterlineEdit.ui" line="23"/>
      <source>Algorithm</source>
      <translation>アルゴリズム</translation>
    </message>
    <message>
      <location filename="../panels/PointEdit.ui" line="14"/>
      <source>Point Edit</source>
      <translation>点の編集</translation>
    </message>
    <message>
      <location filename="../panels/PointEdit.ui" line="22"/>
      <source>Global X</source>
      <translation>グローバル座標 X</translation>
    </message>
    <message>
      <location filename="../panels/PointEdit.ui" line="29"/>
      <source>Global Y</source>
      <translation>グローバル座標 Y</translation>
    </message>
    <message>
      <location filename="../panels/PointEdit.ui" line="39"/>
      <source>Global Z</source>
      <translation>グローバル座標 Z</translation>
    </message>
    <message>
      <location filename="../panels/PropertyBag.ui" line="14"/>
      <source>Property Bag</source>
      <translation>プロパティ・バッグ</translation>
    </message>
    <message>
      <location filename="../panels/PropertyBag.ui" line="55"/>
      <source>Modify</source>
      <translation>変更</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="20"/>
      <source>Tool</source>
      <translation>ツール</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="26"/>
      <source>Name</source>
      <translation>名前</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="36"/>
      <source>Display Name</source>
      <translation>表示名</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="57"/>
      <source>Material</source>
      <translation>マテリアル</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="67"/>
      <source>Length offset</source>
      <translation>長さオフセット</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="103"/>
      <source>Flat radius</source>
      <translation>フラット半径</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="110"/>
      <source>Corner radius</source>
      <translation>角の半径</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="117"/>
      <source>Point/tip angle</source>
      <translation>点/先端の角度</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="124"/>
      <source>Cutting edge height</source>
      <translation>切れ刃高さ</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="87"/>
      <location filename="../panels/ToolEditor.ui" line="184"/>
      <source>Tool Parameter</source>
      <translation>ツールパラメーター</translation>
    </message>
    <message>
      <location filename="../panels/ToolEditor.ui" line="308"/>
      <source>Image</source>
      <translation>画像</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="20"/>
      <source>Tag Parameters</source>
      <translation>タグのパラメーター</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="26"/>
      <source>Default width</source>
      <translation>デフォルトの幅</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="33"/>
      <source>Set the default width of holding tags.

If the width is set to 0 the dressup will try to guess a reasonable value based on the path itself.</source>
      <translation>保持タグのデフォルト幅を設定します。

幅が 0 に設定されている場合、ドレスアップはパスそのものに基づいて妥当な値の推定を試みます。</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="42"/>
      <source>Default height</source>
      <translation>デフォルトの高さ</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="49"/>
      <source>Default height of holding tags.

If the specified height is 0 the dressup will use half the height of the part. Should the height be bigger than the height of the part the dressup will reduce the height to the height of the part.</source>
      <translation>保持タグのデフォルトの高さ。

指定された高さが 0 の場合、ドレスアップはパーツの半分の高さを使用します。 部品の高さよりも大きい場合、ドレスアップは部品の高さにまで減らします。</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="58"/>
      <source>Default angle</source>
      <translation>デフォルトの角度</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="65"/>
      <source>Plunge angle for ascent and descent of holding tag</source>
      <translation>保持タグの上昇/下降の挿入角度</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="87"/>
      <source>Default radius</source>
      <translation>デフォルトの半径</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="112"/>
      <source>Initial # tags</source>
      <translation>初期タグ数</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="119"/>
      <source>Specify the number of tags generated when a new dressup is created</source>
      <translation>新しいドレスアップの作成時に生成されるタグの数を指定</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="94"/>
      <source>Radius of the fillet on the tag&apos;s top edge.

If the radius is bigger than that which the tag shape itself supports, the resulting shape will be that of a dome.</source>
      <translation>タグの上部エッジのフィレット半径。

それ自体が支持するタグ形状よりも半径が大きい場合、結果形状はドーム型の半径となります。</translation>
    </message>
    <message>
      <location filename="../preferences/PathDressupHoldingTags.ui" line="106"/>
      <source>Tag Generation</source>
      <translation>タグの生成</translation>
    </message>
    <message>
      <location filename="../panels/PageOpEngraveEdit.ui" line="31"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="322"/>
      <source>Bidirectional</source>
      <translation>双方向</translation>
    </message>
    <message>
      <location filename="../panels/PageOpEngraveEdit.ui" line="36"/>
      <location filename="../panels/PageOpSlotEdit.ui" line="317"/>
      <source>Directional</source>
      <translation>一方向</translation>
    </message>
    <message>
      <location filename="../panels/PageOpEngraveEdit.ui" line="65"/>
      <source>Start at vertex</source>
      <translation>頂点から開始</translation>
    </message>
    <message>
      <location filename="../panels/PageOpEngraveEdit.ui" line="86"/>
      <source>Approximation</source>
      <translation>近似</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="20"/>
      <source>Post Process Output</source>
      <translation>ポストプロセスの出力</translation>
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
      <translation>後処理では、カスタム操作で追加された G コードを再フォーマットできます。
これには、パラメータの並べ替え、サポートされていないパラメータの削除、
数値の小数点以下の桁数を変更する
内部システムからの送り速度を現在の単位に変換します。

コマンドの後処理は、freecad マクロや複数のマシンで同様のコードを使用する場合に便利です。
使用 ！行の先頭で、特定の行の後処理を個別に無効にします。例えば。
!#101 = 2</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="40"/>
      <source>G-code source</source>
      <translation>Gコードソース</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="47"/>
      <source>Select source of the G-code</source>
      <translation>Gコードのソースを選択</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="51"/>
      <source>Text</source>
      <translation>テキスト</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="56"/>
      <source>File</source>
      <translation>ファイル</translation>
    </message>
    <message>
      <location filename="../panels/PageOpCustomEdit.ui" line="86"/>
      <source>Enter the filename containing the G-code</source>
      <translation>Gコードを含むファイル名を入力してください</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="35"/>
      <source>Clearing Pattern</source>
      <translation>クリアリング・パターン</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="81"/>
      <location filename="../panels/PageOpEngraveEdit.ui" line="79"/>
      <source>Reverse</source>
      <translation>反転</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="117"/>
      <source>Pass Extension</source>
      <translation>パスの延長</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="134"/>
      <source>Stock Extension</source>
      <translation>ストックの延長</translation>
    </message>
    <message>
      <location filename="../panels/PageOpMillFacingEdit.ui" line="151"/>
      <source>Axial stock to leave</source>
      <translation>軸方向ストック残量</translation>
    </message>
  </context>
  <context>
    <name>Gui::Dialog::DlgSettingsPath</name>
    <message>
      <location filename="../preferences/PathJob.ui" line="14"/>
      <source>Job Preferences</source>
      <translation>ジョブ設定</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="24"/>
      <source>General</source>
      <translation>標準</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="30"/>
      <source>Defaults</source>
      <translation>既定の値</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="47"/>
      <source>Template</source>
      <translation>テンプレート</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="36"/>
      <source>The default template to be selected when creating a new job.

This can be helpful when almost all jobs will be processed by the same machine with a similar setup.

If left empty no template will be preselected.</source>
      <translation>新規ジョブ作成時に選択されるデフォルトのテンプレート。

ほとんどすべてのジョブを、同じ様な設定の同じマシンで処理する場合に便利です。

空のままにすると、テンプレートは事前に選択されません。</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="81"/>
      <source>Geometry</source>
      <translation>ジオメトリ</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="273"/>
      <source>Post Processor</source>
      <translation>ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="160"/>
      <source>Output File</source>
      <translation>出力ファイル</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="255"/>
      <source>Overwrite existing file</source>
      <translation>既存ファイルを上書き</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="260"/>
      <source>Append Unique ID on conflict</source>
      <translation>競合時に一意のIDを追加</translation>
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
      <translation>ポストプロセッサエクスポートの既定として使用するパスと、オプションでファイル名 (下記を参照) を入力します。
次の置換は、後処理時に名前が解決される前に実行されます。
置換により次のことが可能になります。
%D ... アクティブなドキュメントのディレクトリ
%d... アクティブなドキュメントの名前 (拡張子付き)
%M ... ユーザーマクロディレクトリ
%j ... アクティブなジョブ オブジェクトの名前

出力が分割されている場合は、以下を使用できます。出力が分割されていない場合
これらは無視されます。
%T ... 工具番号
%t ... ツール コントローラのラベル

%W ... ワーク座標系
%O ... 操作ラベル

出力を分割する場合、シーケンス番号が常に追加されます。

%S が含まれる場合は、その番号が発生する場所を指定できます。  これがないと、数値は文字列の末尾に追加されます。

%S ... シーケンス番号

次の例では、ドキュメントと同じ名前のすべてのファイルをディレクトリ /home/freecad に保存します (引用符を削除してください)。
&amp;quot;/home/cnc/%d.g-code&amp;quot;
名前の競合に対処する方法については、以下のファイル保存ポリシーを参照してください。</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="241"/>
      <source>Choose how to deal with potential file name conflicts. Always open a dialog, only open a dialog if the output file already exists, overwrite any existing file or add a unique (3 digit) sequential ID to the file name.</source>
      <translation>可能なファイル名が競合した場合の対処方を選択。 常にダイアログを開く、出力ファイルがすでに存在する場合にのみダイアログを開く、既存ファイルを上書きする、ファイル名に一意の通しID(3桁)を追加するのいずれか。</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="292"/>
      <source>It doesn&apos;t seem there are any post processor scripts installed. Please add some into your macro directory and make sure the file name ends with &amp;quot;_post.py&amp;quot;.</source>
      <translation>ポストプロセッサー用スクリプトがインストールされていないようです。マクロ・ディレクトリに追加されていること、ファイル名が「_post.py」で終わっていることを確認してください。</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="356"/>
      <source>Setup</source>
      <translation>セットアップ</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="362"/>
      <source>Stock</source>
      <translation>ストック</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="89"/>
      <source>Default geometry tolerance</source>
      <translation>デフォルトの幾何公差</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="61"/>
      <source>Sanity report output file</source>
      <translation>正常確認レポートの出力ファイル</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="96"/>
      <source>Default value for new jobs, used for computing Paths. Smaller increases accuracy, but slows down computation</source>
      <translation>新しいジョブのデフォルト値で、パスの計算に使用されます。小さくすると精度が向上しますが計算が遅くなります。</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="109"/>
      <source>Default curve accuracy</source>
      <translation>デフォルトの曲線精度</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="116"/>
      <source>Uses while calculates arcs. Smaller increases accuracy, but slows down computation</source>
      <translation>円弧の計算で使用されます。小さくすると精度が上がりますが、計算が遅くなります。</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="148"/>
      <source>Post processor</source>
      <translation>ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="171"/>
      <source>Default path</source>
      <translation>デフォルトパス</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="224"/>
      <source>File save policy</source>
      <translation>ファイル保存ポリシー</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="245"/>
      <source>Open file dialog</source>
      <translation>ファイルダイアログを開く</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="250"/>
      <source>Open file dialog on conflict</source>
      <translation>競合時にファイルダイアログを開く</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="282"/>
      <source>Post processors selection</source>
      <translation>ポストプロセッサーの選択</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="299"/>
      <source>Default post processor</source>
      <translation>デフォルトのポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="306"/>
      <source>Select one of the post processors as the default</source>
      <translation>ポストプロセッサーのいずれかをデフォルトとして選択してください</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="319"/>
      <source>Default arguments</source>
      <translation>デフォルト引数</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="326"/>
      <source>Optional arguments passed to the default post processor specified above. See the post processor&apos;s documentation for supported arguments.</source>
      <translation>上で指定したデフォルトのポストプロセッサーに渡されるオプション引数。サポートされている引数についてはポストプロセッサーのドキュメントを参照してください。</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="381"/>
      <source>Create box</source>
      <translation>ボックスを作成</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="386"/>
      <source>Create cylinder</source>
      <translation>円筒を作成</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="391"/>
      <source>Extend model&apos;s bounding box</source>
      <translation>モデルのバウンディングボックスを延長</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="415"/>
      <source>Ext. X</source>
      <translation>延長量 X</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="435"/>
      <source>Ext. Y</source>
      <translation>延長量 Y</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="448"/>
      <source>Ext. Z</source>
      <translation>延長量 Z</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="467"/>
      <source>Radius</source>
      <translation>半径</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="477"/>
      <location filename="../preferences/PathJob.ui" line="513"/>
      <source>Height</source>
      <translation>高さ</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="493"/>
      <source>Length</source>
      <translation>長さ</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="503"/>
      <source>Width</source>
      <translation>幅</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="539"/>
      <source>Placement</source>
      <translation>配置</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="551"/>
      <source>Angle</source>
      <translation>角度</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="561"/>
      <source>Axis</source>
      <translation>軸</translation>
    </message>
    <message>
      <location filename="../preferences/PathJob.ui" line="589"/>
      <source>Position</source>
      <translation>位置</translation>
    </message>
  </context>
  <context>
    <name>PathGui::DlgProcessorChooser</name>
    <message>
      <location filename="../../DlgProcessorChooser.cpp" line="43"/>
      <location filename="../../DlgProcessorChooser.cpp" line="72"/>
      <source>None</source>
      <translation>なし</translation>
    </message>
  </context>
  <context>
    <name>PathGui::DlgSettingsPathColor</name>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="14"/>
      <source>GUI</source>
      <translation>GUI</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="36"/>
      <source>Tool Bit Shape Drawing</source>
      <translation>ツールビット形状の描画</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="48"/>
      <source>Dimension color (light theme)</source>
      <translation>寸法の色（ライトテーマ）</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="55"/>
      <source>Color of the dimension lines and labels on a light theme</source>
      <translation>ライトテーマでの寸法線とラベルの色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="81"/>
      <source>Dimension color (dark theme)</source>
      <translation>寸法の色（ダークテーマ）</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="88"/>
      <source>Color of the dimension lines and labels on a dark theme</source>
      <translation>ダークテーマでの寸法線とラベルの色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="114"/>
      <source>Dimension highlight color</source>
      <translation>寸法ハイライトの色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="121"/>
      <source>Color of the dimension the mouse is pointing at</source>
      <translation>マウスが指している寸法の色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="147"/>
      <source>Tool artwork brightness (dark theme)</source>
      <translation>ツール図柄の明るさ（ダークテーマ）</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="154"/>
      <source>How brightly the tool itself is drawn on a dark theme. The artwork is drawn for a white page, so it is dimmed to keep it from glaring.</source>
      <translation>ダークテーマでツール自体がどれだけ鮮やかに描かれるか。図柄は白いページ用に描かれているので、ちらつきを防ぐために薄暗くされます。</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="216"/>
      <source>Path highlight color</source>
      <translation>パスのハイライト色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="229"/>
      <source>Default normal path color</source>
      <translation>デフォルトの通常パス色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="262"/>
      <source>Bounding box normal color</source>
      <translation>バウンディングボックスの通常色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="269"/>
      <source>The default color for new shapes</source>
      <translation>新規図形の既定色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="315"/>
      <source>Probe path color</source>
      <translation>プローブパスの色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="361"/>
      <source>Bounding box selection color</source>
      <translation>バウンディングボックスの選択色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="407"/>
      <source>Default pathline width</source>
      <translation>既定のパスライン幅</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="472"/>
      <source>Path selection style</source>
      <translation>パスの選択スタイル</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="500"/>
      <source>Bounding box</source>
      <translation>バウンディングボックス</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="513"/>
      <source>Task panel layout</source>
      <translation>タスクパネルのレイアウト</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="537"/>
      <source>Multi-panel</source>
      <translation>マルチパネル</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="542"/>
      <source>Multi-panel - reversed</source>
      <translation>マルチパネル - 反転</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="550"/>
      <source>Hide the initial rapid move in path visualization by setting the start index to the first feed move</source>
      <translation>開始インデックスを最初のフィード移動に設定することで、パス視覚化の最初の急速な移動を非表示にします</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="553"/>
      <source>Hide first rapid move</source>
      <translation>最初の急速な動きを隠す</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="566"/>
      <source>Pop up the G-code editor for review and editing before writing the output file</source>
      <translation>出力ファイルを書き出す前に、レビューと編集のためのGコード用エディターをポップアップ表示</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="569"/>
      <source>Show editor before writing G-code</source>
      <translation>Gコードを書き出す前にエディターを表示</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="582"/>
      <source>Maximum lines of G-code to use highlighter</source>
      <translation>ハイライト表示を使用するGコードの最大行数</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="589"/>
      <source>Limits lines of G-code which will allow to use highlighter.
Decrease value if gets perfomance problem in Inspect or export G-code windows.
Set to zero to disable G-code highlighter.</source>
      <translation>ハイライト表示を使用するGコードの行数を制限します。
Gコードのウィンドウを検査またはエクスポートする際に動作速度の問題が発生した場合は値を減らしてください。
Gコードのハイライト表示を無効にするにはゼロに設定します。</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="188"/>
      <source>The default line thickness for new shapes</source>
      <translation>新規シェイプでの既定の線幅</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="374"/>
      <source>Default path marker color</source>
      <translation>デフォルトのパスマーカー色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="236"/>
      <location filename="../../DlgSettingsPathColor.ui" line="289"/>
      <location filename="../../DlgSettingsPathColor.ui" line="335"/>
      <location filename="../../DlgSettingsPathColor.ui" line="381"/>
      <location filename="../../DlgSettingsPathColor.ui" line="414"/>
      <location filename="../../DlgSettingsPathColor.ui" line="434"/>
      <source>The default line color for new shapes</source>
      <translation>新規シェイプでの既定の線の色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="182"/>
      <source>Default Path Colors</source>
      <translation>デフォルトのパスの色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="328"/>
      <source>Rapid path color</source>
      <translation>高速パス色</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="463"/>
      <source>UI Settings</source>
      <translation>UI 設定</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="485"/>
      <source>Default path shape selection behavior in 3D viewer</source>
      <translation>3Dビューアーでのデフォルトのパス形状選択動作</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="495"/>
      <source>Shape</source>
      <translation>シェイプ</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="505"/>
      <source>None</source>
      <translation>なし</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="527"/>
      <source>Classic</source>
      <translation>クラシック</translation>
    </message>
    <message>
      <location filename="../../DlgSettingsPathColor.ui" line="532"/>
      <source>Classic - reversed</source>
      <translation>クラシック - 反転</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="14"/>
      <source>Advanced</source>
      <translation>高度な設定</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="20"/>
      <source>Warnings</source>
      <translation>警告</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="26"/>
      <source>Suppress all warnings about setting speed rates for accurate cycle time calculation</source>
      <translation>正確なサイクルタイムを計算するために速度率設定に関する全ての警告を抑制。</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="29"/>
      <source>Suppress all missing speeds warning</source>
      <translation>不足している速度に対する警告を抑制</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="45"/>
      <source>Suppress warning about setting the rapid speed rates for accurate cycle time calculation. Ignored if all speed warnings are already suppressed.</source>
      <translation>正確なサイクルタイムを計算するために高速速度設定に関する警告を抑制。全ての速度警告がすでに抑制されている場合は無視されます。</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="48"/>
      <source>Suppress missing rapid speeds warning</source>
      <translation>不足している高速速度に対する警告を抑制</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="64"/>
      <source>Suppress warning whenever a path selection mode is activated</source>
      <translation>パス選択モードが有効な時は警告を抑制</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="92"/>
      <source>OpenCAMLib</source>
      <translation>OpenCAMLib</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="67"/>
      <source>Suppress selection mode warning</source>
      <translation>選択モードの警告を抑制</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="98"/>
      <source>If OpenCAMLib is installed with Python bindings, it can be used by some additional 3D operations. NOTE: Enabling OpenCAMLib here requires a restart of FreeCAD to take effect.</source>
      <translation>PythonバインディングのOpenCAMLibがインストールされている場合、追加の3D操作で使用できます。 注意: OpenCAMLibを有効にするにはFreeCADの再起動が必要です。</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="108"/>
      <source>Enable OCL dependent features</source>
      <translation>OCL依存フィーチャーを有効化</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="121"/>
      <source>Suppress warning if openCAMlib cannot be found</source>
      <translation>openCAMlib が見つからない場合は警告を抑制</translation>
    </message>
    <message>
      <location filename="../preferences/Advanced.ui" line="124"/>
      <source>Suppress openCAMlib warning</source>
      <translation>openCAMlib の警告を抑制</translation>
    </message>
  </context>
  <context>
    <name>PathGui::TaskWidgetPathCompound</name>
    <message>
      <location filename="../../TaskDlgPathCompound.cpp" line="49"/>
      <source>Compound paths</source>
      <translation>複合パス</translation>
    </message>
  </context>
  <context>
    <name>TaskDlgPathCompound</name>
    <message>
      <location filename="../../TaskDlgPathCompound.ui" line="14"/>
      <source>Paths List</source>
      <translation>パスのリスト</translation>
    </message>
    <message>
      <location filename="../../TaskDlgPathCompound.ui" line="20"/>
      <source>Reorder children by dragging and dropping them to their correct location</source>
      <translation>正しい位置にドラッグアンドドロップして子を並び替え</translation>
    </message>
  </context>
  <context>
    <name>TaskPanel</name>
    <message>
      <location filename="../panels/AxisMapEdit.ui" line="14"/>
      <source>AxisMap Dressup</source>
      <translation>軸マッピングのドレスアップ</translation>
    </message>
    <message>
      <location filename="../panels/AxisMapEdit.ui" line="40"/>
      <source>Invert Direction</source>
      <translation>方向を反転</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="288"/>
      <location filename="../panels/AxisMapEdit.ui" line="20"/>
      <source>Radius</source>
      <translation>半径</translation>
    </message>
    <message>
      <location filename="../panels/AxisMapEdit.ui" line="30"/>
      <source>Axis mapping</source>
      <translation>軸マッピング</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="14"/>
      <source>Dogbones</source>
      <translation>ドッグボーン</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="35"/>
      <location filename="../panels/ZCorrectEdit.ui" line="35"/>
      <source>Dressup</source>
      <translation>ドレスアップ</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="41"/>
      <source>Style</source>
      <translation>スタイル</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="48"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Select desired style of the bone dressup:&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;Dogbone&lt;/span&gt; … take the shortest path to cover the corner,&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;T-bone&lt;/span&gt; … extend a certain direction until corner is covered&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;希望のボーン ドレスアップ スタイルを選択します:&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;ドッグボーン&lt;/span&gt;… コーナーをカバーする最短パスを選択します。&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;T ボーン&lt;/span&gt;… コーナーまで特定の方向に延長します。カバーされています&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="52"/>
      <source>Dogbone</source>
      <translation>ドッグボーン</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="57"/>
      <source>T-bone horizontal</source>
      <translation>T-ボーン水平方向</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="62"/>
      <source>T-bone vertical</source>
      <translation>T-ボーンの垂直方向</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="67"/>
      <source>T-bone long edge</source>
      <translation>T-ボーンの長辺エッジ</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="72"/>
      <source>T-bone short edge</source>
      <translation>T-ボーンの短辺エッジ</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="80"/>
      <source>Side</source>
      <translation>サイド</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="87"/>
      <source>On which side of the profile bones are inserted - this also determines which corners are dressed up. The default value is determined based on the profile being dressed up.</source>
      <translation>プロファイルのどちらの側にボーンが挿入されるか - これはまた、どちらのコーナーがドレスアップされるかを決定します。 デフォルト値はドレスアップされてるプロファイルに基づいて決定されます。</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="94"/>
      <source>Left</source>
      <translation>左面図</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="99"/>
      <source>Right</source>
      <translation>右面図</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="107"/>
      <source>Incision</source>
      <translation>彫り込み</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="114"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Determines the incision length of the bone to be inserted into the profile.&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;adaptive&lt;/span&gt; … the length is adapted to cover the corner based on the angle of its edges, taking the current tool radius into account (default)&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;fixed&lt;/span&gt; … is the same as adaptive for straight angles. For T-bones it&apos;s the radius of the tool (R) and for dogbones it&apos;s R * (2/√2 - 1).&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;custom&lt;/span&gt; … lets you specify a custom (fixed) length below&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;プロファイルに挿入する骨の切開長さを決定します。&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;適応&lt;/span&gt;… 現在の工具半径を考慮して、エッジの角度に基づいてコーナーをカバーするように長さが適応されます (既定)&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;固定&lt;/span&gt;… 直角の適応と同じです。 T ボーンの場合は&apos;s がツールの半径 (R)、ドッグボーンの場合は&apos;s R * (2/√2 - 1) になります。&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600; font-style:italic;&quot;&gt;カスタム&lt;/span&gt;…&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;の下にカスタム (固定) 長さを指定できます</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="121"/>
      <source>Adaptive</source>
      <translation>自動</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="126"/>
      <source>Custom</source>
      <translation>カスタム</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="131"/>
      <source>Fixed</source>
      <translation>固定</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="142"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;Enter length for each bone if &lt;span style=&quot; font-weight:600;&quot;&gt;Incision&lt;/span&gt; is set to &lt;span style=&quot; font-weight:600;&quot;&gt;custom&lt;/span&gt;, ignored otherwise.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600;&quot;&gt;切開&lt;/span&gt;が&lt;span style=&quot; font-weight:600;&quot;&gt;カスタム&lt;/span&gt;に設定されている場合は、各ボーンの長さを入力します。それ以外の場合は無視されます。&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="155"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;List of bone locations (with all bones at that location) that are part of this dressup. The list is determined by the corners in the profile and the selected &lt;span style=&quot; font-weight:600;&quot;&gt;Side&lt;/span&gt; for the bones. &lt;/p&gt;&lt;p&gt;You can &lt;span style=&quot; font-weight:600;&quot;&gt;un-check&lt;/span&gt; the bones you don&apos;t want to be dressed up.&lt;/p&gt;&lt;p&gt;If a bone is &lt;span style=&quot; font-weight:600;&quot;&gt;grayed out&lt;/span&gt; it means that it is already dressed up by a previous dressup. Or put another way, if you dress up this dogbone dressup again you will only be able to select the bones that are un-checked here.&lt;/p&gt;&lt;p&gt;If this list is empty it probably means you&apos;re trying to create bones on the wrong side of the profile.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;このドレスアップに含まれるドッグボーンの位置の一覧（各位置にあるすべてのドッグボーンを含む）です。一覧はプロファイルの角と、ドッグボーンを配置する&lt;span style=&quot; font-weight:600;&quot;&gt;&apos;側&apos;&lt;/span&gt;によって決まります。&lt;/p&gt;&lt;p&gt;加工しないドッグボーンは&lt;span style=&quot; font-weight:600;&quot;&gt;チェックを外せます&lt;/span&gt;。&lt;/p&gt;&lt;p&gt;&lt;span style=&quot; font-weight:600;&quot;&gt;グレー表示&lt;/span&gt;のドッグボーンには、すでに別のドレスアップが適用されています。このドッグボーンのドレスアップにさらにドレスアップを追加すると、ここでチェックを外したものだけが選択できます。&lt;/p&gt;&lt;p&gt;一覧が空の場合は、プロファイルの反対側を指定している可能性があります。&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/DogboneEdit.ui" line="165"/>
      <source>Length</source>
      <translation>長さ</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="14"/>
      <source>Dragknife Dressup</source>
      <translation>ドラッグナイフ・ドレスアップ</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="20"/>
      <source>Filter Angle</source>
      <translation>角度をフィルター</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="27"/>
      <source>Angles less than filter angle will not receive corner actions</source>
      <translation>フィルター角度より小さい角度はコーナーアクションを受け付けません</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="37"/>
      <source>Offset distance</source>
      <translation>オフセットの距離</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="44"/>
      <source>Distance the point trails behind the spindle</source>
      <translation>スピンドルの背後のポイント軌跡距離</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="63"/>
      <source>Pivot height</source>
      <translation>ピボット高さ</translation>
    </message>
    <message>
      <location filename="../panels/DragKnifeEdit.ui" line="70"/>
      <source>Height to raise during corner action</source>
      <translation>コーナーアクション中の上昇高さ</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="14"/>
      <source>Holding Tags</source>
      <translation>保持タグ</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="224"/>
      <source>Width</source>
      <translation>幅</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="274"/>
      <source>Height</source>
      <translation>高さ</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="238"/>
      <source>Angle</source>
      <translation>角度</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="231"/>
      <source>Width of the resulting holding tag</source>
      <translation>結果保持タグの幅</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="245"/>
      <source>Plunge angle for ascent and descent of holding tag</source>
      <translation>保持タグの上昇/下降の挿入角度</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="124"/>
      <source>Edit</source>
      <translation>編集</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="101"/>
      <source>Remove all tags from list</source>
      <translation>リストからすべてのタグを削除</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="104"/>
      <source>Clear</source>
      <translation>クリア</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="111"/>
      <source>Remove selected tag from list</source>
      <translation>リストから選択したタグを削除</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="114"/>
      <source>Remove</source>
      <translation>削除</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="121"/>
      <source>Edit position of selected tag</source>
      <translation>選択したタグの位置を編集</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="131"/>
      <source>Replace all tags by tags from another DressupTag</source>
      <translation>別のDressupTagのタグですべてのタグを置き換え</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="134"/>
      <source>Copy</source>
      <translation>コピー</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="141"/>
      <source>Enable/disable all tags</source>
      <translation>すべてのタグを有効化/無効化</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="144"/>
      <source>Enable All</source>
      <translation>すべて有効</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="177"/>
      <source>Add new tags</source>
      <translation>新しいタグを追加</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="180"/>
      <source>Add</source>
      <translation>追加</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="248"/>
      <source> °</source>
      <translation> °</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="281"/>
      <source>Height of holding tag. Note that resulting tag might be smaller if the tag&apos;s width and angle result in a triangular shape.</source>
      <translation>保持タグの高さ。タグの幅と角度によって三角形になると、結果タグが小さくなることに注意してください。</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="295"/>
      <source>Radius of the fillet at the top. If the radius is too big for the tag shape it gets reduced to the maximum possible radius - resulting in a spherical shape.</source>
      <translation>上部フィレットの半径。 タグ形状に対して半径が大きすぎる場合、可能な最大半径に縮小します。結果が丸みを帯びた形になります。</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="312"/>
      <source>Min</source>
      <translation>最小</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="325"/>
      <source>Minimum number of tags per short wire</source>
      <translation>短いワイヤーあたりのタグの最小数</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="335"/>
      <source>Max</source>
      <translation>最大</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="348"/>
      <source>Maximum number of tags per long wire</source>
      <translation>長いワイヤーあたりのタグの最大数</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="358"/>
      <source>Create the specified number of tags for each bottom wire</source>
      <translation>下部ワイヤーごとに指定された数のタグを作成</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="361"/>
      <source>Replace Existing Tags</source>
      <translation>既存のタグを置き換え</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="34"/>
      <source>List of current tags. Edit coordinates by double click or Edit button. Tags are automatically disabled if they overlap with the previous tag, or don&apos;t lie on the base wire.</source>
      <translation>現在のタグの一覧。ダブルクリックまたは編集ボタンで座標を編集します。 タグが前のタグと重複している場合、またベースワイヤー上にない場合は自動的に無効化されます。</translation>
    </message>
    <message>
      <location filename="../panels/HoldingTagsEdit.ui" line="306"/>
      <source>Auto Generate</source>
      <translation>自動生成</translation>
    </message>
    <message>
      <location filename="../panels/ZCorrectEdit.ui" line="14"/>
      <source>Z Depth Correction</source>
      <translation>Z深さ補正</translation>
    </message>
    <message>
      <location filename="../panels/ZCorrectEdit.ui" line="41"/>
      <source>Probe Points File</source>
      <translation>プローブ点ファイル</translation>
    </message>
    <message>
      <location filename="../panels/ZCorrectEdit.ui" line="47"/>
      <source>File Name</source>
      <translation>ファイル名</translation>
    </message>
    <message>
      <location filename="../panels/ZCorrectEdit.ui" line="54"/>
      <source>Enter the filename containing the probe data</source>
      <translation>プローブデータを含むファイル名を入力してください</translation>
    </message>
  </context>
  <context>
    <name>TaskPathSimulator</name>
    <message>
      <location filename="../panels/TaskPathCamoticsSim.ui" line="14"/>
      <location filename="../panels/TaskCAMSimulator.ui" line="14"/>
      <location filename="../panels/TaskPathSimulator.ui" line="14"/>
      <source>Path Simulator</source>
      <translation>パスシミュレーター</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="31"/>
      <location filename="../panels/TaskPathSimulator.ui" line="229"/>
      <source>Accuracy</source>
      <translation>精度</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="86"/>
      <location filename="../panels/TaskPathSimulator.ui" line="278"/>
      <source>Job</source>
      <translation>ジョブ</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="103"/>
      <location filename="../panels/TaskPathSimulator.ui" line="55"/>
      <source>Activate/resume simulation</source>
      <translation>シミュレーションを実行/再開</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="127"/>
      <source>Set default state in accordance with operations visibility</source>
      <translation>工程の表示に合わせてデフォルト状態を設定</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="130"/>
      <source>Follow operations visibility</source>
      <translation>工程の表示に追従</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="35"/>
      <source>Stop running simulation</source>
      <translation>実行中のシミュレーションを停止</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="38"/>
      <source>Stop</source>
      <translation>停止</translation>
    </message>
    <message>
      <location filename="../panels/TaskCAMSimulator.ui" line="106"/>
      <location filename="../panels/TaskPathSimulator.ui" line="58"/>
      <source>Play</source>
      <translation>再生</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="75"/>
      <source>Pause simulation</source>
      <translation>シミュレーションを一時停止</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="78"/>
      <source>Pause</source>
      <translation>一時停止</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="95"/>
      <source>Single step simulation</source>
      <translation>1ステップだけシミュレーション</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="98"/>
      <source>Step</source>
      <translation>ステップ</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="115"/>
      <source>Run the simulation until it ends without an animation</source>
      <translation>アニメーションなしで最後までシミュレーションを実行</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="180"/>
      <source>Speed</source>
      <translation>スピード</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="300"/>
      <source>* Note: Volumetric simulation, inaccuracies are inherent</source>
      <translation>* 注意: 体積シミュレーションでは固有の精度不足が生じます。</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="118"/>
      <source>Fast Forward</source>
      <translation>早送り</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathSimulator.ui" line="209"/>
      <source>G/s</source>
      <translation>G/s</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathCamoticsSim.ui" line="29"/>
      <source>TextLabel</source>
      <translation>テキストラベル</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathCamoticsSim.ui" line="68"/>
      <source>Launch CAMotics</source>
      <translation>CAMoticsを起動</translation>
    </message>
    <message>
      <location filename="../panels/TaskPathCamoticsSim.ui" line="75"/>
      <source>New CAMotics File</source>
      <translation>新しいCAMoticsファイル</translation>
    </message>
  </context>
  <context>
    <name>pathEdit</name>
    <message>
      <location filename="../panels/PathEdit.ui" line="14"/>
      <source>Job Edit</source>
      <translation>ジョブ編集</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1326"/>
      <source>General</source>
      <translation>標準</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1344"/>
      <source>Job</source>
      <translation>ジョブ</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1350"/>
      <source>Label</source>
      <translation>ラベル</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="354"/>
      <location filename="../panels/PathEdit.ui" line="1362"/>
      <source>Model</source>
      <translation>モデル</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1390"/>
      <location filename="../panels/PathEdit.ui" line="1840"/>
      <location filename="../panels/PathEdit.ui" line="2091"/>
      <source>Edit</source>
      <translation>編集</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1402"/>
      <source>Description</source>
      <translation>説明</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1419"/>
      <source>Output</source>
      <translation>出力</translation>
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
      <translation>ポストプロセッサエクスポートの既定として使用するパスと、オプションでファイル名 (下記を参照) を入力します。
次の置換は、後処理時に名前が解決される前に実行されます。
置換により次のことが可能になります。
%D ... アクティブなドキュメントのディレクトリ
%d... アクティブなドキュメントの名前 (拡張子付き)
%M ... ユーザーマクロディレクトリ
%j ... アクティブなジョブ オブジェクトの名前

出力が分割されている場合は、以下を使用できます。出力が分割されていない場合
これらは無視されます。
%T ... 工具番号
%t ... ツール コントローラのラベル

%W ... ワーク座標系
%O ... 操作ラベル

出力を分割する場合、シーケンス番号が常に追加されます。

%S が含まれる場合は、その番号が発生する場所を指定できます。  これがない場合、数値は文字列の末尾に追加されます。

%S ... シーケンス番号

次の例では、ドキュメントと同じ名前のすべてのファイルをディレクトリ /home/freecad に保存します (引用符を削除してください)。
&quot;/home/cnc/%d.g-code&quot;
名前の競合に対処する方法については、以下のファイル保存ポリシーを参照してください。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1500"/>
      <source>Processor</source>
      <translation>プロセッサー</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1510"/>
      <source>Arguments</source>
      <translation>引数</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1530"/>
      <source>Work Coordinate Systems</source>
      <translation>作業座標系</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1549"/>
      <source>Systems</source>
      <translation>システム</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1536"/>
      <source>Ordering by Fixture, will cause all operations to be performed in the first coordinate system before switching to the second. Then all operations will be performed there in the same order.

This is useful if the operator can safely load work into one coordinate system while the machine is doing work in another.

Ordering by Tool, will minimize the Tool Changes. A tool change will be done, then all operations in all coordinate systems before changing tools.

Ordering by operation will do each operation in all coordinate systems before moving to the next operation. This is especially useful in conjunction with the &apos;split output&apos; even with only a single work coordinate system since it will put each operation into a separate file.</source>
      <translation>フィクスチャ順では、最初の座標系ですべての加工工程を実行してから次の座標系に移り、同じ順序で加工します。

機械が別の座標系で加工している間に、作業者が一方の座標系でワークを安全に取り付けられる場合に便利です。

工具順では、工具交換を最小限に抑えます。工具を交換してから、その工具で全座標系の対象工程を実行し、次の工具に交換します。

加工工程順では、一つの工程をすべての座標系で実行してから次の工程に進みます。ワーク座標系が一つだけでも、&apos;出力を分割&apos;と併用すると、工程ごとに別のファイルに出力できて便利です。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1575"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;&lt;span style=&quot; font-style:italic;&quot;&gt;Work Coordinate Systems&lt;/span&gt; also called &lt;span style=&quot; font-style:italic;&quot;&gt;Work Offsets&lt;/span&gt;, &lt;span style=&quot; font-style:italic;&quot;&gt;Fixture Offsets&lt;/span&gt;, or &lt;span style=&quot; font-style:italic;&quot;&gt;Fixtures &lt;/span&gt;are useful for building efficient production jobs where the same part is done many times on the machine.
FreeCAD has no knowledge of where a particular coordinate system exists within the machine coordinate system so adding additional coordinate systems to your job will have no visual change within your job. It will, however, change your G-code output. The exact way in which the output is affected is controlled by the &apos;order by&apos; setting.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;&lt;span style=&quot; font-style:italic;&quot;&gt;作業座標系&lt;/span&gt;&lt;span style=&quot; font-style:italic;&quot;&gt;とも呼ばれます 作業オフセット&lt;/span&gt;、&lt;span style=&quot; font-style:italic;&quot;&gt;器具オフセット&lt;/span&gt;、または&lt;span style=&quot; font-style:italic;&quot;&gt;器具&lt;/span&gt;は効率的な構築に役立ちます同じ部品がマシン上で何度も実行される生産ジョブ。
FreeCAD は、特定の座標系が機械座標系内のどこに存在するかを認識していないため、ジョブに座標系を追加してもジョブ内に視覚的な変化はありません。ただし、G コードの出力は変わります。出力がどのように影響を受けるかは、&apos;設定による&apos;順序によって制御されます。&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1730"/>
      <source>Split Output</source>
      <translation>出力を分割</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="21"/>
      <source>Setup</source>
      <translation>セットアップ</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="39"/>
      <source>Layout</source>
      <translation>レイアウト</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="45"/>
      <location filename="../panels/PathEdit.ui" line="375"/>
      <source>Stock</source>
      <translation>ストック</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="92"/>
      <source>Refresh</source>
      <translation>更新</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1455"/>
      <source>Output file</source>
      <translation>出力ファイル</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1517"/>
      <source>Optional arguments passed to the post processor. The arguments are specific for each post processor, please see its documentation for details.</source>
      <translation>ポストプロセッサーに渡されるオプション引数。引数はポストプロセッサーごとに固有です。詳細についてはそのポストプロセッサーのドキュメントを参照してください。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1556"/>
      <source>Order by</source>
      <translation>並べ替え</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1718"/>
      <source>If multiple coordinate systems are in use, setting this to TRUE will cause the G-code to be written to multiple output files as controlled by the &apos;order by&apos; property. For example, if ordering by fixture, the first output file will be for the first fixture and separate file for the second.</source>
      <translation>複数の座標系が使用されている場合、これを TRUE に設定するとGコードが「order by」プロパティに従って複数の出力ファイルに書き込まれます。 例えばFixtureで並べ替えている場合には最初の出力ファイルは最初のフィクスチャー用、次の別ファイルは2番目のもの用となります。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="69"/>
      <source>Create box</source>
      <translation>ボックスを作成</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="74"/>
      <source>Create cylinder</source>
      <translation>円筒を作成</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="79"/>
      <source>Extend model&apos;s bounding box</source>
      <translation>モデルのバウンディングボックスを延長</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="84"/>
      <source>Use existing solid</source>
      <translation>既存のソリッドを使用</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="296"/>
      <source>Assign stock material</source>
      <translation>ストック材料を割り当て</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="132"/>
      <source>Ext. X</source>
      <translation>延長量 X</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="159"/>
      <source>Ext. Y</source>
      <translation>延長量 Y</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="186"/>
      <source>Ext. Z</source>
      <translation>延長量 Z</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="229"/>
      <source>Radius</source>
      <translation>半径</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="239"/>
      <location filename="../panels/PathEdit.ui" line="275"/>
      <source>Height</source>
      <translation>高さ</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="255"/>
      <source>Length</source>
      <translation>長さ</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="265"/>
      <source>Width</source>
      <translation>幅</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="415"/>
      <source>Move to Origin</source>
      <translation>原点へ移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="436"/>
      <source>Set Origin</source>
      <translation>原点を設定</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="502"/>
      <source>X-Axis</source>
      <translation>X 軸</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="523"/>
      <source>Y-Axis</source>
      <translation>Y軸</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="544"/>
      <source>Z-Axis</source>
      <translation>Z軸</translation>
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
      <translation>コンパウンド</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1147"/>
      <source>Default values</source>
      <translation>デフォルト値</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1159"/>
      <source>Start depth</source>
      <translation>開始深さ</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1175"/>
      <source>Final depth</source>
      <translation>最終深さ</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1191"/>
      <source>Step down</source>
      <translation>ステップダウン</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1295"/>
      <source>Coolant mode</source>
      <translation>冷却モード</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1878"/>
      <source>Default Values</source>
      <translation>デフォルト値</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1153"/>
      <source>Depths</source>
      <translation>深さ</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1243"/>
      <source>Expression set as ClearanceHeight for new operations.

Default: &quot;OpStockZMax+SetupSheet.ClearanceHeightOffset&quot;</source>
      <translation>新しい工程の ClearanceHeight として設定された式。

デフォルト: &quot;OpStockZMax+SetupSheet.ClearanceHeightOffset&quot;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1268"/>
      <source>Expression set as SafeHeight for new operations.

Default: &quot;OpStockZMax+SetupSheet.SafeHeightOffset&quot;</source>
      <translation>新しい工程の SafeHeight として設定された式。

デフォルト: &quot;OpStockZMax+SetupSheet.SafeHeightOffset&quot;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1277"/>
      <source>SafeHeightOffset can be for expressions to set the SafeHeight for new operations.

Default: &quot;5mm&quot;</source>
      <translation>SafeHeightOffset には式で新しい工程の SafeHeight を設定できます。

デフォルト: &quot;5mm&quot;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1966"/>
      <source>Active Tool</source>
      <translation>アクティブツール</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1721"/>
      <source>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;If True, post processing will create multiple output files based on the &lt;span style=&quot; font-style:italic;&quot;&gt;order by&lt;/span&gt; setting.


For example, if &lt;span style=&quot; font-style:italic;&quot;&gt;order by&lt;/span&gt; is set to Tool, the first output file will contain the first tool change and all operations, in all coordinate systems, that can be done with that tool before the next tool change is called.


If &lt;span style=&quot; font-style:italic;&quot;&gt;order by&lt;/span&gt; is set to &lt;span style=&quot; font-style:italic;&quot;&gt;operation&lt;/span&gt; and &lt;span style=&quot; font-style:italic;&quot;&gt;split output&lt;/span&gt; is true, each operation will be written to a separate file.&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</source>
      <translation>&lt;html&gt;&lt;head/&gt;&lt;body&gt;&lt;p&gt;有効にすると、ポスト処理で&lt;span style=&quot; font-style:italic;&quot;&gt;並べ替え順&lt;/span&gt;に従って複数の出力ファイルを作成します。例えば、&lt;span style=&quot; font-style:italic;&quot;&gt;並べ替え順&lt;/span&gt;が「工具」の場合、最初の出力ファイルには、最初の工具交換と、次の工具交換までにその工具で実行できる全座標系の加工工程が含まれます。&lt;span style=&quot; font-style:italic;&quot;&gt;並べ替え順&lt;/span&gt;が&lt;span style=&quot; font-style:italic;&quot;&gt;加工工程&lt;/span&gt;で、&lt;span style=&quot; font-style:italic;&quot;&gt;出力を分割&lt;/span&gt;が有効な場合は、加工工程ごとに別のファイルへ出力します。&lt;/p&gt;&lt;/body&gt;&lt;/html&gt;</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="62"/>
      <source>Sets the stock creation method: box (explicit dimensions), cylinder, bounding box extension of the model (default), or an existing solid from the document.</source>
      <translation>素材の作成方法を設定します: ボックス (明示的な寸法)、円柱、モデルの境界ボックスの延長 (既定)、またはドキュメントの既存のソリッド。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="95"/>
      <source>Recreates the stock from the current settings. Useful after changing the model bounding box or stock parameters.</source>
      <translation>現在の設定から素材を再作成します。モデルの境界ボックスまたは素材 パラメーターを変更した後に役立ちます。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="219"/>
      <source>Axis</source>
      <translation>軸</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="299"/>
      <source>Assign Material</source>
      <translation>材料を割り当て</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="330"/>
      <source>Stock material currently assigned. Click the material button to change.</source>
      <translation>現在、ストック材料が割り当てられています。変更するには材料ボタンをクリックしてください。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="348"/>
      <source>Selection Target</source>
      <translation>選択対象</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="357"/>
      <source>Set selection target to Model; stock becomes unselectable</source>
      <translation>選択対象をモデルに設定します。ストックは選択できなくなります。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="378"/>
      <source>Set selection target to Stock; model becomes unselectable</source>
      <translation>選択対象をストックに設定します。モデルは選択できなくなります。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="409"/>
      <source>Origin &amp;&amp; Alignment</source>
      <translation>原点と配置</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="418"/>
      <source>Moves the selection to the origin point</source>
      <translation>選択対象を原点に移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="439"/>
      <source>Sets the origin point to a selected point: a vertex, the center
of an edge (or arc center), or the center of the selected face.
The Selection Target buttons control whether the selection comes
from the model or the stock.</source>
      <translation>原点を選択点に設定: 頂点、エッジの中点（または円弧の中心）、または選択面の中心。
「選択対象」ボタンを使用すると、モデルから選択するか、ストックから選択するかを切り替えられます。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="460"/>
      <source>Center XYZ in Stock</source>
      <translation>ストックのXYZ中心に配置</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="463"/>
      <source>Centers the model in the stock in X, Y and Z</source>
      <translation>ストックのX、Y、Zの中心にモデルを配置</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="481"/>
      <source>Center XY in Stock</source>
      <translation>ストックのXY中心に配置</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="484"/>
      <source>Centers the model in the stock in X and Y; Z is unchanged</source>
      <translation>ストックのX、Yの中心にモデルを配置。Zは変更されません。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="505"/>
      <source>Rotates the model so a picked edge becomes the X-axis</source>
      <translation>選択エッジがX軸になるようにモデルを回転</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="526"/>
      <source>Rotates the model so a picked edge becomes the Y-axis</source>
      <translation>選択エッジがY軸になるようにモデルを回転</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="547"/>
      <source>Rotates the model so a picked edge becomes the Z-axis</source>
      <translation>選択エッジがZ軸になるようにモデルを回転</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="568"/>
      <source>Translates the model so the picked vertex has X = 0</source>
      <translation>選択頂点が X = 0 になるようにモデルを平行移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="578"/>
      <source>Translates the model so the picked vertex has Y = 0</source>
      <translation>選択頂点が Y = 0 になるようにモデルを平行移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="588"/>
      <source>Translates the model so the picked vertex has Z = 0</source>
      <translation>選択頂点が Z = 0 になるようにモデルを平行移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="595"/>
      <source>Link stock and model</source>
      <translation>ストックとモデルをリンク</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="598"/>
      <source>When checked, stock follows model translations and rotations
performed in this dialog. When unchecked, stock can be
positioned independently of the model.</source>
      <translation>チェックされている場合、ストックはこのダイアログで実行されるモデルの平行移動と回転に従います。
チェックされていない場合、ストックをモデルとは独立に配置できます。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="610"/>
      <source>Transform</source>
      <translation>変換</translation>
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
      <translation>選択対象を+Z軸に沿ってステップ距離だけ移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="742"/>
      <source>Moves the selection along the -Z axis by the step distance</source>
      <translation>選択対象を-Z軸に沿ってステップ距離だけ移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="790"/>
      <source>Moves the selection along the +Y axis by the step distance</source>
      <translation>選択対象を+Y軸に沿ってステップ距離だけ移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="823"/>
      <source>Moves the selection along the -X axis by the step distance</source>
      <translation>選択対象を-X軸に沿ってステップ距離だけ移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="850"/>
      <source>Step distance for model move buttons (in document units)</source>
      <translation>モデル移動ボタン用のステップ距離（ドキュメントの単位）</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="869"/>
      <source>Moves the selection along the +X axis by the step distance</source>
      <translation>選択対象を+X軸に沿ってステップ距離だけ移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="902"/>
      <source>Moves the selection along the -Y axis by the step distance</source>
      <translation>選択対象を-Y軸に沿ってステップ距離だけ移動</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="941"/>
      <source>Rotate</source>
      <translation>回転</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="971"/>
      <source>Rotates the selection counter-clockwise around the selected axis</source>
      <translation>選択軸を中心に選択対象を反時計回りに回転</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1004"/>
      <source>Axis the model is rotated around</source>
      <translation>モデルを回転させる軸</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1008"/>
      <source>X Axis</source>
      <translation>X軸</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1013"/>
      <source>Y Axis</source>
      <translation>Y軸</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1018"/>
      <source>Z Axis</source>
      <translation>Z軸</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1035"/>
      <source>Rotation angle applied by each press of the rotate buttons</source>
      <translation>回転ボタンを押すたびに適用される回転角度</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1038"/>
      <source>°</source>
      <translation>°</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1066"/>
      <source>Rotates the selection clockwise around the selected axis</source>
      <translation>選択軸を中心に選択対象を時計回りに回転</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1090"/>
      <source>Only has an effect when more than one object is selected.
When checked, all selected objects rotate together around
the center of their combined bounding box. When unchecked,
each object rotates around its own center.</source>
      <translation>1つ以上のオブジェクトが選択されている場合に有効。
チェックすると選択されているすべてのオブジェクトがそれら全体のバウンディングボックスの中心を軸に回転します。
チェックを外すとそれぞれのオブジェクトが自身の中心を軸に回転します。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1166"/>
      <source>Expression set as the StartDepth of a newly created operation.

Default: OpStartDepth</source>
      <translation>新しく作成された工程の StartDepth として設定された式。

デフォルト: OpStartDepth</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1182"/>
      <source>Expression set as the FinalDepth for a newly created operation.

Default: OpFinalDepth</source>
      <translation>新しく作成された工程の FinalDepth として設定された式。

デフォルト: OpFinalDepth</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1198"/>
      <source>Expression set as the StepDown of a newly created operation.

Default: OpToolDiameter</source>
      <translation>新しく作成された工程の StepDown として設定された式。

デフォルト: OpToolDiameter</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1210"/>
      <source>Heights</source>
      <translation>高さ</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1216"/>
      <source>Expression</source>
      <translation>式</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1226"/>
      <source>Offset</source>
      <translation>オフセット</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1236"/>
      <source>Clearance</source>
      <translation>クリアランス</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1252"/>
      <source>ClearanceHeightOffset - can be used by expressions to set the default ClearanceHeight for new operations.

Default: 3 mm</source>
      <translation>ClearanceHeightOffset - 新しい工程のデフォルトの ClearanceHeight の設定式で使用されることがあります。

デフォルト: 3 mm</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1261"/>
      <source>Safe</source>
      <translation>安全</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1289"/>
      <location filename="../panels/PathEdit.ui" line="2005"/>
      <source>Coolant</source>
      <translation>冷却</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1425"/>
      <source>Machine</source>
      <translation>マシン</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1438"/>
      <source>Machine configuration for this job, drawn from machines available in the asset path. New machines can be added with the New Machine button.</source>
      <translation>アセット パスで利用可能なマシンから抽出された、このジョブのマシン構成。新しいマシンは、[新しいマシン] ボタンを使用して追加できます。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1445"/>
      <source>New Machine</source>
      <translation>新しいマシン</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1448"/>
      <source>Opens the Machine Editor to create a new machine. The new machine will be available for selection once saved.</source>
      <translation>マシン エディタを開いて新しいマシンを作成します。新しいマシンを保存すると、選択できるようになります。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1754"/>
      <location filename="../panels/PathEdit.ui" line="1772"/>
      <source>Tools</source>
      <translation>ツール</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1791"/>
      <source>Name</source>
      <translation>名前</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1796"/>
      <source>Nr.</source>
      <translation>番号。</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1801"/>
      <location filename="../panels/PathEdit.ui" line="1814"/>
      <source>Feed</source>
      <translation>フィード</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1804"/>
      <source>Horizontal feed</source>
      <translation>水平方向のフィード</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1817"/>
      <source>Vertical feed</source>
      <translation>垂直方向のフィード</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1827"/>
      <source>Spindle</source>
      <translation>スピンドル</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1847"/>
      <source>Add</source>
      <translation>追加</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1857"/>
      <source>Remove</source>
      <translation>削除</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1884"/>
      <source>Rapid Speeds</source>
      <translation>高速速度</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1893"/>
      <source>Horizontal</source>
      <translation>水平方向</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1906"/>
      <source>Rapid horizontal speed assigned as HorizRapid to new ToolController</source>
      <translation>新しいツールコントローラーにHorizeRapidとして割り当てられる高速水平速度</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1913"/>
      <source>Vertical</source>
      <translation>垂直方向</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1926"/>
      <source>Rapid vertical speed assigned to VertRapid of new ToolController</source>
      <translation>新しいツールコントローラーにVertRapidとして割り当てられる高速垂直速度</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1954"/>
      <source>Workplan</source>
      <translation>ワークプラン</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1982"/>
      <source>#</source>
      <translation>#</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1987"/>
      <source>Operation</source>
      <translation>工程</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="1992"/>
      <source>Tool</source>
      <translation>ツール</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2000"/>
      <source>Tool Controller</source>
      <translation>ツールコントローラー</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2010"/>
      <source>Time</source>
      <translation>時刻</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2111"/>
      <source>Delete</source>
      <translation>削除</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2122"/>
      <source>Advanced</source>
      <translation>高度な設定</translation>
    </message>
    <message>
      <location filename="../panels/PathEdit.ui" line="2132"/>
      <source>Operation Defaults</source>
      <translation>動作の既定</translation>
    </message>
  </context>
  <context>
    <name>Workbench</name>
    <message>
      <location filename="../../../InitGui.py" line="270"/>
      <source>Project Setup</source>
      <translation>プロジェクトのセットアップ</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="274"/>
      <source>Tool Commands</source>
      <translation>ツールコマンド</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="278"/>
      <source>New Operations</source>
      <translation>新しい工程</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="282"/>
      <location filename="../../../InitGui.py" line="321"/>
      <source>Path Modification</source>
      <translation>パス変更</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="285"/>
      <source>Helpful Tools</source>
      <translation>便利なツール</translation>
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
      <translation>CAM(&amp;C)</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="307"/>
      <source>Path Dressup</source>
      <translation>パス・ドレスアップ</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="314"/>
      <source>Supplemental Commands</source>
      <translation>補足コマンド</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="329"/>
      <source>Specialty Operations</source>
      <translation>特殊工程</translation>
    </message>
    <message>
      <location filename="../../../InitGui.py" line="340"/>
      <source>Utils</source>
      <translation>ユーティリティ</translation>
    </message>
  </context>
  <context>
    <name>Path</name>
    <message>
      <location filename="../../../Path/Base/Gui/IconViewProvider.py" line="101"/>
      <source>Edit</source>
      <translation>編集</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Camotics.py" line="75"/>
      <source>Drag Slider to Simulate</source>
      <translation>スライダーをドラッグしてシミュレート</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Camotics.py" line="85"/>
      <source>Save Project As</source>
      <translation>名前を付けてプロジェクトを保存</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Camotics.py" line="87"/>
      <source>CAMotics Project (*.camotics)</source>
      <translation>CAMoticsプロジェクト (*.camotics)</translation>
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
      <translation>ツール番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="848"/>
      <source>Horizontal feedrate</source>
      <translation>水平方向の送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="851"/>
      <source>Vertical feedrate</source>
      <translation>垂直方向の送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="854"/>
      <source>Spindle RPM</source>
      <translation>スピンドルのRPM</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="732"/>
      <source>Selected tool has no TipAngle, treating as 0</source>
      <translation>選択したツールには TipAngle がありません。0 として扱われます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="739"/>
      <source>Invalid Cutting Edge Angle %.2f, must be &gt;0° and &lt;=180°</source>
      <translation>%.2f は無効な切込み角です。0°より大きく、かつ180°以下でなければいけません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="749"/>
      <source>Cutting Edge Angle (%.2f) results in negative tool tip length</source>
      <translation>切込み角 (%.2f) では刃先距離がマイナスになります</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="99"/>
      <source>Save Sanity Check Report</source>
      <translation>正常性検査レポートを保存</translation>
    </message>
    <message>
      <location filename="../../../PathScripts/PathUtilsGui.py" line="89"/>
      <source>Choose a CAM Job</source>
      <translation>CAMジョブを選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="181"/>
      <source>CW</source>
      <translation>時計回り</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="182"/>
      <source>CCW</source>
      <translation>反時計回り</translation>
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
      <translation>面 %s は垂直でないため処理されません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="249"/>
      <source>edge %s not handled, assuming not vertical</source>
      <translation>エッジ %s は垂直でないため処理されません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="253"/>
      <source>isVertical(%s) not supported</source>
      <translation>isVertical (%s) はサポートされていません</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="283"/>
      <source>isHorizontal(%s) not supported</source>
      <translation>isHorizontal (%s) はサポートされていません</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="868"/>
      <source>%s not supported for flipping</source>
      <translation>%s は反転をサポートしていません</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="938"/>
      <source>combineHorizontalFaces: Zero working area to process</source>
      <translation>combinehorizontalFaces: 処理する作業領域がゼロ</translation>
    </message>
    <message>
      <location filename="../../../Path/Geom.py" line="961"/>
      <source>Can not restore order of faces.</source>
      <translation>面の順序を復元できません。</translation>
    </message>
  </context>
  <context>
    <name>App::Property</name>
    <message>
      <location filename="../../../Path/Base/PropertyBag.py" line="77"/>
      <location filename="../../../Path/Base/PropertyBag.py" line="114"/>
      <source>List of custom property groups</source>
      <extracomment>float = field(default=0) float = field(default=0) float = field(default=0) float = field(default=0) float = field(default=0) float = field(default=0) float = field(default=None) bool = field(default=False) str = field(default=&quot;G54&quot;) str = field(default=&quot;off&quot;) str = Z|R for G98/G99, for drill cycles float = field(default=None) int = field(default=0) int = field(default=None)</extracomment>
      <translation>カスタムプロパティグループのリスト</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="125"/>
      <source>Default speed for horizontal rapid moves.</source>
      <translation>水平方向のデフォルト高速移動速度。</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="131"/>
      <source>Default speed for vertical rapid moves.</source>
      <translation>垂直方向のデフォルト高速移動速度。</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="137"/>
      <location filename="../../../Path/Base/SetupSheet.py" line="414"/>
      <source>Coolant Modes</source>
      <translation>冷却モード</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="143"/>
      <location filename="../../../Path/Base/SetupSheet.py" line="423"/>
      <source>Default coolant mode.</source>
      <translation>デフォルトの冷却モード</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="152"/>
      <source>The usage of this field depends on SafeHeightExpression - by default its value is added to the start depth and used for the safe height of an operation.</source>
      <translation>この入力欄の使用方法は SafeHeightExpression によって異なります - デフォルトでは値は開始深さに加えられ、また工程の安全高さとして使用されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="158"/>
      <source>Expression for the safe height of new operations.</source>
      <translation>新しい工程の安全高さを求める式。</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="167"/>
      <source>The usage of this field depends on ClearanceHeightExpression - by default is value is added to the start depth and used for the clearance height of an operation.</source>
      <translation>この入力欄の使用方法は ClearanceHeightExpression によって異なります - デフォルトでは値は開始深さに加えられ、また工程のクリアランス高さとして使用されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="176"/>
      <source>Expression for the clearance height of new operations.</source>
      <translation>新しい工程のクリアランス高さを求める式。</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="184"/>
      <source>Expression used for the start depth of new operations.</source>
      <translation>新しい工程の開始深さに使用される式。</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="192"/>
      <source>Expression used for the final depth of new operations.</source>
      <translation>新しい工程の最終深さに使用される式。</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="198"/>
      <source>Expression used for step down of new operations.</source>
      <translation>新しい工程のステップダウンに使用される式。</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/SetupSheet.py" line="222"/>
      <location filename="../../../Path/Base/SetupSheet.py" line="435"/>
      <source>Default collision avoidance strategy for new operations.</source>
      <translation>新規工程でのデフォルトの衝突回避方式</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="63"/>
      <location filename="../../../Path/Dressup/Tags.py" line="912"/>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="56"/>
      <source>The base path to modify</source>
      <translation>変更するベースパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="73"/>
      <source>Solid object to be used to limit the generated Path.</source>
      <translation>生成パスを制限するために使用するソリッドオブジェクト</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="84"/>
      <source>Determines if Boundary describes an inclusion or exclusion mask.</source>
      <translation>境界が包含マスク、除外マスクのどちらを記述するかを決定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="94"/>
      <location filename="../../../Path/Dressup/Boundary.py" line="145"/>
      <location filename="../../../Path/Op/PocketBase.py" line="192"/>
      <location filename="../../../Path/Op/PocketBase.py" line="347"/>
      <source>Set distance which will attempts to avoid unnecessary retractions.</source>
      <translation>不必要な後退を回避する距離を設定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="103"/>
      <location filename="../../../Path/Dressup/Boundary.py" line="159"/>
      <source>Apply boundary to Rest Machining.</source>
      <translation>残材加工に境界を適用</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="112"/>
      <location filename="../../../Path/Dressup/Boundary.py" line="169"/>
      <source>Apply offset to stock shape.</source>
      <translation>ストック形状にオフセットを適用</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="203"/>
      <source>The base path to dress up</source>
      <translation>ドレスアップするベースパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="211"/>
      <source>The side of path to insert bones</source>
      <translation>ボーン挿入のためのパスの側面</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="228"/>
      <source>The style of bones</source>
      <translation>ボーンのスタイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="243"/>
      <source>The algorithm to determine the bone length

Adaptive: length depend from shape
Fixed: length equal tool radius
Custom: length from Custom property</source>
      <translation>骨の長さを決定するアルゴリズム

適応性: 長さは形状に依存します
固定: 長さが工具半径と等しい
カスタム: カスタム プロパティからの長さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="256"/>
      <source>Dressup length if incision is set to &apos;custom&apos;
Also non zero value limit max &apos;adaptive&apos; length</source>
      <translation>切込みを&apos;に設定した場合のドレスアップ長さ カスタム&apos;
また、ゼロ以外の値制限最大&apos;適応&apos;長さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="264"/>
      <source>Bones that aren&apos;t dressed up</source>
      <translation>ドレスアップされていないボーン</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/DogboneII.py" line="275"/>
      <source>Create bones only for outer closed profiles
Can be useful for multi profile operations, e.g. Pocket with ZigZagOffset pattern</source>
      <translation>外側の閉じたプロファイルのみにボーンを作成する
マルチプロファイル操作に役立ちます。 ZigZagOffsetパターンのポケット</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="918"/>
      <source>Width of tags.</source>
      <translation>タグの幅。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="924"/>
      <source>Height of tags.</source>
      <translation>タグの高さ。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="930"/>
      <source>Angle of tag plunge and ascent.</source>
      <translation>タグの下降と上昇の角度。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="936"/>
      <source>Radius of the fillet for the tag.</source>
      <translation>タグのフィレットの半径。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="942"/>
      <source>Locations of inserted holding tags</source>
      <translation>挿入された保持タグの位置</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="948"/>
      <source>IDs of disabled holding tags</source>
      <translation>無効化された保持タグのID</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="957"/>
      <location filename="../../../Path/Dressup/Tags.py" line="1006"/>
      <source>Split B-Spline by arcs and ignore not vertical arcs axis (experimental).</source>
      <translation>B スプラインを円弧ごとに分割し、垂直円弧軸を無視します (実験的)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="62"/>
      <source>The input mapping axis</source>
      <translation>入力マッピング軸</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="68"/>
      <source>The radius of the wrapped axis</source>
      <translation>ラップされた軸の半径</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="74"/>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="132"/>
      <source>Reverse rotary axis direction</source>
      <translation>回転軸方向を反転</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="83"/>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="142"/>
      <source>The centre of rotation.
Affects only to Path repesentation in 3d view.</source>
      <translation>回転の中心。
3Dビューでのパス描画にのみ影響します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="43"/>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="49"/>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="62"/>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="60"/>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="49"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="74"/>
      <source>The base toolpath to modify</source>
      <translation>変更するベースツールパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="69"/>
      <source>Angles less than filter angle will not receive corner actions</source>
      <translation>フィルター角度より小さい角度はコーナーアクションを受け付けません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="75"/>
      <source>Distance the point trails behind the spindle</source>
      <translation>スピンドルの背後のポイント軌跡距離</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="81"/>
      <source>Height to raise during corner action</source>
      <translation>コーナーアクション中の上昇高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="80"/>
      <source>Modify lead in to toolpath</source>
      <translation>ツールパスへのリードインを変更</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="86"/>
      <source>Modify lead out from toolpath</source>
      <translation>ツールパスからのリードアウトを変更</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="55"/>
      <source>Shape to limit toolpath</source>
      <translation>ツールパスを制限する形状</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="61"/>
      <source>Keep path inside or outside the shape</source>
      <translation>パスをシェイプの内側または外側に維持する</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="70"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="94"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="358"/>
      <location filename="../../../Path/Op/Profile.py" line="202"/>
      <source>Set distance which will attempts to avoid unnecessary retractions</source>
      <translation>不要な引き上げを回避するための距離を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="81"/>
      <source>Apply boundary to Rest Machining
Does not affects to current path, but can be used by other operations with Rest Machining feature</source>
      <translation>残りの加工に境界を適用する
現在のパスには影響しませんが、残りの加工機能を使用して他の操作で使用できます</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="87"/>
      <source>Apply offset to boundary shape</source>
      <translation>境界形状にオフセットを適用する</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="100"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="226"/>
      <source>The style of motion into the toolpath</source>
      <translation>ツールパス内への動作スタイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="107"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="243"/>
      <source>The style of motion out of the toolpath</source>
      <translation>ツールパス外の動作スタイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="171"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="375"/>
      <source>Extends Lead-in distance
Only for styles: Arc, Line, Perpendicular and Tangent</source>
      <translation>リードイン距離の延長
スタイルのみ: 円弧、線、垂直、接線</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="180"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="388"/>
      <source>Extends Lead-out distance
Only for styles: Arc, Line, Perpendicular and Tangent</source>
      <translation>リードアウト距離の延長
スタイルのみ: 円弧、線、垂直、接線</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="259"/>
      <source>Angle of the Lead-In (1..90)</source>
      <translation>リードインの角度（1..90）</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="267"/>
      <source>Angle of the Lead-Out (1..90)</source>
      <translation>リードアウトの角度（1..90）</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="132"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="294"/>
      <source>Determine length of the Lead-In</source>
      <translation>リードインの長さを決定</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="120"/>
      <source>Angle of the Lead-In</source>
      <translation>リードインの角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="126"/>
      <source>Angle of the Lead-Out</source>
      <translation>リードアウトの角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="138"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="309"/>
      <source>Determine length of the Lead-Out</source>
      <translation>リードアウトの長さを決定</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="144"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="327"/>
      <source>Invert Lead-In direction</source>
      <translation>リードイン方向を反転</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="150"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="334"/>
      <source>Invert Lead-Out direction</source>
      <translation>リードアウト方向を反転</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="156"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="341"/>
      <source>Move start point</source>
      <translation>開始点を移動</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="162"/>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="348"/>
      <source>Move end point</source>
      <translation>終了点を移動</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="114"/>
      <source>Perform plunges with G0</source>
      <translation>G0でプランジ加工を実行</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="55"/>
      <source>Angle of ramp</source>
      <translation>斜面の角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="73"/>
      <source>Select ramping method.

Ramp Method 0: Helix like path.
Ramp Method 1: Ramp down at rampangle along the path and move backwards to the original plunge end point.
Ramp Method 2: Travel at start depth along the path and Ramp backwards at rampangle along the path to the original plunge end point.
Ramp Method 3: Ramp down along the path until traveled half of the Z distance, change direction and ramp backwards to the original plunge end point.
Ramp Method 4: Ramp down at rampangle along the path, continue with the original path, extend and close the path on the final loop</source>
      <translation>ランピング方法を選択します。

ランプ方法 0: らせん状のパス。
ランプ方法 1: パスに沿ってランアングルでランプダウンし、元のプランジ終了点まで後方に移動します。
ランプ方法 2: パスに沿って開始深度で移動し、元のプランジ終了点までパスに沿ってランアングルで後方にランプします。
ランプ方法 3: Z 距離の半分を移動するまでパスに沿ってランプダウンし、方向を変えて元のプランジ終了点まで後方にランプします。
ランプ方法 4: パスに沿ってランアングルでランプダウンし、元のパスを続行し、最終ループでパスを延長して閉じます</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="93"/>
      <source>The depth where the ramp dressup is enabled.
Above this depth ramps are not generated, but motion commands are passed through as is.</source>
      <translation>ランプ ドレスアップが有効になる深さ。
この深度を超えるとランプは生成されませんが、モーション コマンドはそのまま渡されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="99"/>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="185"/>
      <source>Calculate ramp angle from vertical plane</source>
      <translation>垂直平面から傾斜角度を計算</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="82"/>
      <source>Should the dressup ignore motion commands above DressupStartDepth</source>
      <translation>DressupStartDepth の上ではドレスアップはモーションコマンドを無視します</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="68"/>
      <source>The point file from the surface probing.</source>
      <translation>表面プローブによる点ファイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="75"/>
      <source>Deflection distance for arc interpolation</source>
      <translation>円弧補間の偏差距離</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="84"/>
      <source>break segments into smaller segments of this length.</source>
      <translation>この長さの小さなセグメントにセグメントを分割します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="296"/>
      <source>The G-code output file for this project</source>
      <translation>このプロジェクトのGコード出力ファイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="302"/>
      <source>Select the Post Processor</source>
      <translation>ポストプロセッサーを選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="311"/>
      <source>Arguments for the Post Processor (specific to the script)</source>
      <translation>ポストプロセッサーの引数（スクリプトに固有）</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="317"/>
      <location filename="../../../Path/Main/Job.py" line="324"/>
      <source>Last Time the Job was post processed</source>
      <translation>ジョブがポスト処理された最終時間</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="332"/>
      <source>An optional description for this job</source>
      <translation>このジョブのオプション説明</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="338"/>
      <source>Job Cycle Time Estimation</source>
      <translation>ジョブサイクルの推定時間</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="348"/>
      <source>For computing Paths; smaller increases accuracy, but slows down computation</source>
      <translation>パスの計算用。小さいと精度が上がりますが計算が遅くなります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="355"/>
      <source>Solid object to be used as stock.</source>
      <translation>ストックとして使用されるソリッドオブジェクト。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="364"/>
      <source>Compound path of all operations in the order they are processed.</source>
      <translation>処理される順序でのすべての工程の複合パス。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="371"/>
      <source>Select the Type of Job</source>
      <translation>ジョブの種類を選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="379"/>
      <location filename="../../../Path/Main/Job.py" line="848"/>
      <source>Split output into multiple G-code files</source>
      <translation>出力を複数のGコードファイルに分割</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="385"/>
      <location filename="../../../Path/Main/Job.py" line="839"/>
      <source>If multiple WCS, order the output this way</source>
      <translation>WCSが複数ある場合、この方法で出力を指示</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="391"/>
      <location filename="../../../Path/Main/Job.py" line="830"/>
      <source>The Work Coordinate Systems for the Job</source>
      <translation>ジョブの作業座標系</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="397"/>
      <location filename="../../../Path/Main/Job.py" line="769"/>
      <location filename="../../../Path/Main/Job.py" line="778"/>
      <location filename="../../../Path/Main/Job.py" line="866"/>
      <source>The Machine for the Job</source>
      <translation>ジョブ用のマシン</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="406"/>
      <location filename="../../../Path/Main/Job.py" line="876"/>
      <source>JSON dict of postprocessor properties that override machine defaults for this job</source>
      <translation>このジョブのマシンの既定をオーバーライドするポストプロセッサ プロパティの JSON 辞書</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="508"/>
      <source>Group of named work planes the Operations can share</source>
      <translation>オペレーションが共有できる名前付き作業平面のグループ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="544"/>
      <source>SetupSheet holding the settings for this job</source>
      <translation>このジョブの設定を保持しているセットアップシート</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="563"/>
      <source>The base objects for all operations</source>
      <translation>すべての工程のベースオブジェクト</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="593"/>
      <source>Collection of all tool controllers for the job</source>
      <translation>ジョブ用のすべてのツールコントローラーの集合</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="653"/>
      <source>The links to models taken out of the Job, for when they are added back</source>
      <translation>ジョブから取り出されたモデルへのリンク：モデルが再度追加されたとき用</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="811"/>
      <location filename="../../../Path/Op/Base.py" line="313"/>
      <location filename="../../../Path/Op/Base.py" line="672"/>
      <source>Operations Cycle Time Estimation</source>
      <translation>工程サイクルの推定時間</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="857"/>
      <source>Select the type of Job</source>
      <translation>ジョブの種類を選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="118"/>
      <source>The base object this stock is derived from</source>
      <translation>このストックが由来するベースオブジェクト</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="127"/>
      <source>Extra allowance from part bound box in negative X-direction</source>
      <translation>部品バウンディングボックスからのX負方向の追加遊び</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="136"/>
      <source>Extra allowance from part bound box in positive X-direction</source>
      <translation>部品バウンディングボックスからのX正方向の追加遊び</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="145"/>
      <source>Extra allowance from part bound box in negative Y-direction</source>
      <translation>部品バウンディングボックスからのY負方向の追加遊び</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="154"/>
      <source>Extra allowance from part bound box in positive Y-direction</source>
      <translation>部品バウンディングボックスからのY正方向の追加遊び</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="163"/>
      <source>Extra allowance from part bound box in negative Z-direction</source>
      <translation>部品バウンディングボックスからのZ負方向の追加遊び</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="172"/>
      <source>Extra allowance from part bound box in positive Z-direction</source>
      <translation>部品バウンディングボックスからのZ正方向の追加遊び</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="266"/>
      <source>Length of this stock box</source>
      <translation>このストック直方体の奥行</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="272"/>
      <source>Width of this stock box</source>
      <translation>このストック直方体の幅</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="278"/>
      <source>Height of this stock box</source>
      <translation>このストック直方体の高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="318"/>
      <source>Radius of this stock cylinder</source>
      <translation>このストック円筒の半径</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="324"/>
      <source>Height of this stock cylinder</source>
      <translation>このストック円筒の高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="330"/>
      <location filename="../../../Path/Main/Stock.py" line="374"/>
      <source>Axis of this stock cylinder</source>
      <translation>このストック円筒の軸</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="387"/>
      <source>Internal representation of stock type</source>
      <translation>ストックタイプの内部表現</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Fixture.py" line="39"/>
      <source>Fixture Offset Number</source>
      <translation>フィクスチャーオフセット番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Fixture.py" line="64"/>
      <location filename="../../../Path/Op/Base.py" line="287"/>
      <source>Make False, to prevent operation from generating code</source>
      <translation>生成されたコードの工程を止めるにはFalseにします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1597"/>
      <source>Side of selected faces that tool should cut</source>
      <translation>ツールが切断する選択面の両端</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1606"/>
      <source>Type of adaptive operation</source>
      <translation>自動工程のタイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="171"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1624"/>
      <location filename="../../../Path/Op/Adaptive.py" line="2011"/>
      <location filename="../../../Path/Op/Helix.py" line="162"/>
      <source>Percent of cutter diameter to step over on each pass</source>
      <translation>カッター直径に対する各パスの重なり率（％）</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1633"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="564"/>
      <source>Lift distance for rapid moves</source>
      <translation>高速移動時の持ち上げ距離</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1642"/>
      <source>Max length of keep tool down path compared to direct distance between points</source>
      <translation>点間の直線距離と比較したツール降下維持でのリンク経路の最大長さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1615"/>
      <source>Influences calculation performance vs stability and accuracy.

Larger values (further to the right) will calculate faster; smaller values (further to the left) will result in more accurate toolpaths.</source>
      <translation>計算の効率、安定性、精度に影響します。

大きな値（右へ調整）になるほど高速に計算され、小さい値（左へ調整）になるほど正確なツールパスになります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1660"/>
      <source>Set how much stock to leave on the floor for the operation. This property is only used if the ModelAwareExperiment is enabled.</source>
      <translation>この工程で床面上に残すべきストックの量を設定。このプロパティはModelAwareExperimentが有効な場合にのみ使用されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1669"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="584"/>
      <source>Force plunging into material inside and clearing towards the edges</source>
      <translation>強制的に内側材料に差し込み、エッジに向かってクリアリング</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1678"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="593"/>
      <source>To take a finishing profile path at the end</source>
      <translation>最後に仕上げプロファイルのパスを取得</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1685"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1695"/>
      <source>Stop processing</source>
      <translation>処理を停止</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1726"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="603"/>
      <source>The maximum allowable helix ramp entry angle (degrees)
Set to zero to disable limitation by ramp angle</source>
      <translation>最大許容螺旋ランプ進入角度 (度)
ランプ角度による制限を無効にするには、ゼロに設定します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1736"/>
      <location filename="../../../Path/Op/Helix.py" line="286"/>
      <location filename="../../../Path/Op/Helix.py" line="544"/>
      <source>The maximum allowable descent in a single revolution of the helix
Set to zero to disable limitation by pitch</source>
      <translation>らせんの一回転で許容される最大降下量。
ピッチによる制限を無効にするにはゼロに設定してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1754"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1950"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="612"/>
      <source>Maximum (and nominal) helix entry diameter, as a percentage of the tool diameter</source>
      <translation>工具径に対する割合で指定する、らせん進入の最大径（公称径）</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1763"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1959"/>
      <source>Minimum acceptable helix entry diameter, as a percentage of the tool diameter</source>
      <translation>らせんの許容可能な最小エントリー径。工具直径に対するパーセンテージとして指定。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1981"/>
      <source>The maximum allowable descent in a single revolution of the helix. Set to 0 to disable the pitch limit.</source>
      <translation>らせんの 一回転における最大許容下降量。ピッチ制限を無効にするには、0 に設定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1705"/>
      <source>Internal input state</source>
      <translation>内部入力状態</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1714"/>
      <source>Internal output state</source>
      <translation>内部出力状態</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1745"/>
      <source>Helix cone angle (degrees)</source>
      <translation>らせん円錐角度 （度）</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1772"/>
      <location filename="../../../Path/Op/PocketShape.py" line="78"/>
      <source>Uses the outline of the base geometry.</source>
      <translation>ベースジオメトリーの輪郭を使用</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1790"/>
      <source>Orders cuts by region instead of depth. This property is only used if the ModelAwareExperiment is enabled.</source>
      <translation>深さではなく領域ごとにカットを注文します。このプロパティは、ModelAwareExperiment が有効な場合にのみ使用されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1805"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1931"/>
      <source>Enable the experimental model awareness feature to respect 3D geometry and prevent cutting under overhangs</source>
      <translation>実験モデル認識機能を有効にして、3D ジオメトリを尊重し、オーバーハングの下での切断を防止します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1909"/>
      <source>Orders cuts by region instead of depth.</source>
      <translation>深さではなく領域ごとにカットを注文します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Area.py" line="93"/>
      <location filename="../../../Path/Op/Area.py" line="144"/>
      <source>Split Arcs into discrete segments</source>
      <translation>円弧を離散セグメントに分割</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="205"/>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="68"/>
      <source>The base geometry for this operation</source>
      <translation>この工程のベースジオメトリー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="214"/>
      <source>Holds the calculated value for the StartDepth</source>
      <translation>StartDepthの計算値を保持</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="222"/>
      <source>Holds the calculated value for the FinalDepth</source>
      <translation>FinalDepthの計算値を保持</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="230"/>
      <source>Holds the diameter of the tool</source>
      <translation>ツールの直径を保持</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="238"/>
      <source>Holds the max Z value of Stock</source>
      <translation>ストックの最大Z値を保持</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="245"/>
      <source>Holds the min Z value of Stock</source>
      <translation>ストックの最小Z値を保持</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="262"/>
      <source>Method collision detection to create optimal path between areas

Clearance Height: no collision detection, uses clearance height for rapid moves between areas
Retract Height: no collision detection, uses safe height for rapid moves between areas
Line of Sight: fastest - checks the path centerline
Tool Diameter: balanced - checks clearance using the tool diameter
Tool Shape: safest - checks clearance using the cross section of the tool shape</source>
      <translation>エリア間の最適なパスを作成するメソッド衝突検出

クリアランスの高さ: 衝突検出なし。エリア間の素早い移動にはクリアランスの高さを使用します。
リトラクト高さ: 衝突検出なし。エリア間の素早い移動には安全な高さを使用します。
見通し線: 最速 - パスの中心線を確認します
工具直径: バランス済み - 工具直径を使用してクリアランスをチェックします
工具形状: 最も安全 - 工具形状の断面を使用してクリアランスをチェックします</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="275"/>
      <source>Distance for collision detection</source>
      <translation>衝突検出用の距離</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="295"/>
      <location filename="../../../Path/Op/Base.py" line="681"/>
      <source>Enable post processor to add block delete commands</source>
      <translation>ポストプロセッサを有効にしてブロック削除コマンドを追加</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="301"/>
      <source>An optional comment for this Operation</source>
      <translation>この工程のオプションコメント</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="307"/>
      <source>User Assigned Label</source>
      <translation>ユーザー割り当てラベル</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="335"/>
      <source>Base locations for this operation</source>
      <translation>この工程のベース位置</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="346"/>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="90"/>
      <source>The tool controller that will be used to calculate the path</source>
      <translation>パスの計算に使用するツールコント ローラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="355"/>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="96"/>
      <source>Coolant mode for this operation</source>
      <translation>この工程の冷却モード</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="363"/>
      <source>Starting Depth of Tool- first cut depth in Z</source>
      <translation>ツールの開始深さ - Z方向の最初の切削量</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="369"/>
      <source>Final Depth of Tool- lowest value in Z</source>
      <translation>ツールの最終深さ - Z方向の最小値</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="383"/>
      <source>Starting Depth internal use only for derived values</source>
      <translation>派生値にのみ使用される内部的な開始深さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="394"/>
      <location filename="../../../Path/Op/Base.py" line="689"/>
      <source>Incremental Step Down of Tool</source>
      <translation>ツールの増分ステップダウン</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="402"/>
      <source>Maximum material removed on final pass.</source>
      <translation>最終パスで取り除かれる最大マテリアル。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="413"/>
      <source>The height needed to clear clamps and obstructions</source>
      <translation>クランプ治具や障害物をかわすために必要な高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="419"/>
      <source>Rapid Safety Height between locations.</source>
      <translation>位置間の高速安全高さ。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="427"/>
      <source>The start point of this path</source>
      <translation>このパスの開始点</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="538"/>
      <source>The named work plane this operation works in, shared with other operations of the Job. Its local +Z is the tool axis. Empty means the Job&apos;s own XY, which is ordinary Z-up milling.</source>
      <translation>このオペレーションが動作する名前付き作業プレーン。ジョブの他のオペレーションと共有されます。そのローカル +Z は工具軸です。空とは、ジョブ&apos;自身の XY、つまり通常の Z-up フライス加工を意味します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="223"/>
      <location filename="../../../Path/Op/Surface.py" line="418"/>
      <location filename="../../../Path/Op/Waterline.py" line="463"/>
      <location filename="../../../Path/Op/Base.py" line="433"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="544"/>
      <source>Make True, if specifying a Start Point</source>
      <translation>開始点を指定する場合は True</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="441"/>
      <source>Lower limit of the turning diameter</source>
      <translation>回転直径の下限値</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="447"/>
      <source>Upper limit of the turning diameter.</source>
      <translation>回転直径の上限値</translation>
    </message>
    <message>
      <location filename="../../../CAMTests/TestTestPost.py" line="657"/>
      <location filename="../../../Path/Op/Base.py" line="652"/>
      <source>Coolant option for this operation</source>
      <translation>この工程の冷却オプション</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="87"/>
      <source>List of disabled features</source>
      <translation>無効なフィーチャーのリスト</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="94"/>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="312"/>
      <source>Manual or Automatic mode sorting of holes</source>
      <translation>穴の手動または自動モードの分類</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="105"/>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="326"/>
      <source>Start point for automatic sorting (x,y used, z ignored)</source>
      <translation>自動ソートの開始点 (x、y が使用され、z は無視されます)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="112"/>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="335"/>
      <source>Enable to use end point for automatic sorting</source>
      <translation>自動ソートにエンドポイントを使用できるようにする</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="121"/>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="347"/>
      <source>End point for automatic sorting (x,y used, z ignored)</source>
      <translation>自動ソートのエンドポイント (x、y が使用され、z は無視されます)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="105"/>
      <source>The G-code to be inserted</source>
      <translation>挿入するGコード</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="112"/>
      <location filename="../../../Path/Op/Custom.py" line="151"/>
      <source>Pass Custom G-code through Post Processor</source>
      <translation>カスタム G コードをポストプロセッサーに渡す</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="125"/>
      <source>The desired width of the chamfer</source>
      <translation>望ましい面取り幅</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="131"/>
      <source>The additional depth of the toolpath</source>
      <translation>ツールパスの追加深さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="145"/>
      <source>Direction of toolpath</source>
      <translation>ツールパスの方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="152"/>
      <source>Side of base object</source>
      <translation>ベース オブジェクトの側面</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="160"/>
      <source>The segment where the toolpath starts</source>
      <translation>ツールパスが開始されるセグメント</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="137"/>
      <source>How to join chamfer segments</source>
      <translation>面取りセグメントの結合方法</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="108"/>
      <location filename="../../../Path/Op/Drilling.py" line="259"/>
      <source>Hole-making strategy (Drilling, Tapping, etc.)</source>
      <translation>穴あけ戦略（ドリリング、タッピングなど）</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="148"/>
      <location filename="../../../Path/Op/Drilling.py" line="288"/>
      <source>G73: small retracts to break the chip, instead of G83&apos;s full retract to clear it</source>
      <translation>G73: G83&apos;の完全な後退でチップを除去するのではなく、小さく後退してチップを破壊します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="158"/>
      <location filename="../../../Path/Op/Drilling.py" line="345"/>
      <source>Use G85 boring cycle with feed out</source>
      <translation>フィードアウトでG85ボーリングサイクルを使用</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="181"/>
      <location filename="../../../Path/Op/Drilling.py" line="316"/>
      <source>R value: height the tool retracts to between pecks and at the end of each canned cycle.
Not the same as the job&apos;s Retract Height.</source>
      <translation>R 値: ペック間および各固定サイクルの終了時に工具が後退する高さ。
ジョブ&apos;のリトラクト高さとは同じではありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="206"/>
      <location filename="../../../Path/Op/Drilling.py" line="339"/>
      <source>G99: Between holes, retract only to Peck Retract
(or the operation Retract Height if not pecking)
instead of fully retracting like G98.
With Clearance Height or Retract Height collision avoidance, a Peck Retract
below Retract Height is overridden by a climb to Retract Height.</source>
      <translation>G99: 穴の間、ペックリトラクトまでのみリトラクト
(または、つついていない場合は、高さをリトラクトする操作)
G98 のように完全に格納するのではなく、
クリアランスハイトまたはリトラクトハイト衝突回避機能を使用すると、ペックリトラクト
格納高さを下回ると、格納高さまで上昇すると上書きされます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="268"/>
      <source>Q value: incremental drill depth per peck before retracting to clear chips</source>
      <translation>Q 値: 切りくずを除去するために後退する前の、ペックごとの増分ドリル深さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="278"/>
      <source>G73/G83: retract partially between passes to clear chips,
instead of drilling the full depth in one pass</source>
      <translation>G73/G83: チップを除去するためにパス間で部分的に後退します。
一回のパスで全深度を穴あけするのではなく</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="297"/>
      <source>P paramter: how long to pause at the bottom of each hole</source>
      <translation>P パラメータ: 各穴の底で停止する時間</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="306"/>
      <source>G82: pause at the bottom of each hole before retracting</source>
      <translation>G82: 後退する前に各穴の底で一時停止します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="326"/>
      <source>How far past Final Depth to extend the cut, to fully clear the drill/tap tip&apos;s cone at the target depth</source>
      <translation>目標の深さでドリル/タップの先端&apos;の円錐を完全にクリアするために、最終深さをどのくらい超えて切断を延長するか</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="110"/>
      <source>Enable dwell</source>
      <translation>休止を有効化</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="119"/>
      <source>Calculate the tip length and subtract from final depth</source>
      <translation>チップの長さを計算し、最終的な深さから減算</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="108"/>
      <location filename="../../../Path/Op/Vcarve.py" line="409"/>
      <source>Additional base objects to be engraved</source>
      <translation>追加の彫刻されるベースオブジェクト</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="118"/>
      <source>The vertex index to start the toolpath from</source>
      <translation>ツーツパスを開始する頂点インデックス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="125"/>
      <location filename="../../../Path/Op/Engrave.py" line="183"/>
      <source>Reverse milling direction</source>
      <translation>フライス加工方向を反転</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="131"/>
      <location filename="../../../Path/Op/Engrave.py" line="190"/>
      <source>Set the cut pattern for the operation</source>
      <translation>工程の切削パターンを設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="137"/>
      <location filename="../../../Path/Op/Engrave.py" line="201"/>
      <source>Approximate complex curves to arcs and lines</source>
      <translation>複雑な曲線を円弧や直線に近似します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="148"/>
      <location filename="../../../Path/Op/Engrave.py" line="213"/>
      <source>Order processing of the wires

Manual - Using order from selection without sorting
Automatic - Sorting wires by the nearest neighbour method, further improved with 2-opt</source>
      <translation>ワイヤーの注文処理

マニュアル - 並べ替えずに選択範囲からの順序を使用する
自動 - 最近傍法によるワイヤの並べ替え、2-opt でさらに改善</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="155"/>
      <location filename="../../../Path/Op/Engrave.py" line="221"/>
      <source>The start point for sorting</source>
      <translation>並べ替えの開始点</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="161"/>
      <location filename="../../../Path/Op/Engrave.py" line="229"/>
      <source>The end point for sorting</source>
      <translation>並べ替えの終了点</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="167"/>
      <location filename="../../../Path/Op/Engrave.py" line="237"/>
      <source>Use end point for sorting</source>
      <translation>並べ替えの終了点を使用</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/FeatureExtension.py" line="478"/>
      <source>Default length of extensions.</source>
      <translation>延長のデフォルト長さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/FeatureExtension.py" line="485"/>
      <source>List of features to extend.</source>
      <translation>延長するフィーチャーのリスト。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/FeatureExtension.py" line="495"/>
      <source>When enabled connected extension edges are combined to wires.</source>
      <translation>有効な場合、つながった延長エッジがワイヤーと組み合わされます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="135"/>
      <source>The direction of the circular cuts, ClockWise (CW) or CounterClockWise (CCW)</source>
      <translation>円形カットの方向、時計回り (CW) または反時計回り (CCW)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="144"/>
      <source>Start cutting from the inside or outside</source>
      <translation>内側または外側から切削を開始</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="153"/>
      <location filename="../../../Path/Op/Helix.py" line="571"/>
      <source>The direction of the circular cuts</source>
      <translation>円形切削の方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="174"/>
      <source>Set how much stock to leave on the inner wall for the operation.
Default inner radius for Internal profile is Tool radius, and can not be less than (-ToolRadius)
For External profile - profile radius</source>
      <translation>この工程で内側の壁上に残すべきストックの量を設定。
内部プロファイル用の内側半径のデフォルトは工具半径で、それより小さくすることはできません（-ToolRadius）。
外部プロファイル用 - プロファイル半径</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="183"/>
      <location filename="../../../Path/Op/Helix.py" line="420"/>
      <source>Set how much stock to leave on the outer wall for the operation.</source>
      <translation>この工程で外側の壁上に残すべきストックの量を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="192"/>
      <location filename="../../../Path/Op/Helix.py" line="475"/>
      <source>Cone angle of the Helix</source>
      <translation>らせんの円錐角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="201"/>
      <location filename="../../../Path/Op/Helix.py" line="433"/>
      <source>Create only one Helix</source>
      <translation>らせんを1つだけ作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="210"/>
      <location filename="../../../Path/Op/Helix.py" line="443"/>
      <source>Create spiral mill</source>
      <translation>スパイラルミルを作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="219"/>
      <location filename="../../../Path/Op/Helix.py" line="453"/>
      <source>Create finish full circle for helix</source>
      <translation>らせん用に真円を作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="228"/>
      <location filename="../../../Path/Op/Helix.py" line="464"/>
      <source>Create finish full circle for spiral</source>
      <translation>2次元らせん用に真円を作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="237"/>
      <location filename="../../../Path/Op/Helix.py" line="485"/>
      <source>Side of profile on which create Path</source>
      <translation>パスを作成するプロファイルの側面</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="246"/>
      <location filename="../../../Path/Op/Helix.py" line="496"/>
      <source>Move from wall while retract if there is free space</source>
      <translation>壁から移動し、空きスペースがある場合は引っ込みます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="255"/>
      <location filename="../../../Path/Op/Helix.py" line="507"/>
      <source>Override arcs feed rate to get constant tool cutting speed</source>
      <translation>円弧送り速度をオーバーライドして、一定の工具切削速度を実現します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="265"/>
      <location filename="../../../Path/Op/Helix.py" line="518"/>
      <source>Replace profiles diameter to get identical size of the holes
This value can not be less than tool diameter</source>
      <translation>プロファイルの直径を置き換えて同じサイズの穴を取得します
この値は工具直径より小さくすることはできません</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="276"/>
      <location filename="../../../Path/Op/Helix.py" line="530"/>
      <source>Determine position of the start and end point
Angle 0 means start and end points located along axis X
Set -1 to calculate optimal angle automatically</source>
      <translation>開始点と終了点の位置を決定する
角度 0 は、X 軸に沿った開始点と終了点を意味します。
-1 を設定すると、最適な角度が自動的に計算されます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="296"/>
      <location filename="../../../Path/Op/Helix.py" line="561"/>
      <source>The maximum allowable ramp entry angle
Set to zero to disable limitation by ramp angle</source>
      <translation>傾斜エントリー角度の最大許容値
傾斜角度による制限を無効にするにはゼロを設定してください</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="305"/>
      <location filename="../../../Path/Op/Helix.py" line="589"/>
      <source>Allows to process cone helix from bottom to top</source>
      <translation>底部から上部へ向かう円錐らせん処理を許可</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="407"/>
      <source>Set how much stock to leave on the inner wall for the operation.
Default inner radius is Tool radius and can not be less than (-ToolRadius)
For External profile - profile radius</source>
      <translation>この工程で内側の壁上に残すべきストックの量を設定。
内側半径のデフォルトは工具半径で、それより小さくすることはできません（-ToolRadius）。
外部プロファイル用 - プロファイル半径</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="108"/>
      <source>Shape to use for calculating Boundary</source>
      <translation>境界の計算に使用するシェイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="116"/>
      <source>Clear edges of surface (Only applicable to BoundBox)</source>
      <translation>表面のエッジをクリア（BoundBoxのみに適用）</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="123"/>
      <source>Exclude milling raised areas inside the face.</source>
      <translation>面の内側のフライス加工領域を除外</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="114"/>
      <location filename="../../../Path/Op/Pocket.py" line="67"/>
      <location filename="../../../Path/Op/Surface.py" line="240"/>
      <location filename="../../../Path/Op/Waterline.py" line="267"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="289"/>
      <source>Choose how to process multiple Base Geometry features.</source>
      <translation>複数のベースジオメトリーフィーチャーを処理する方法を選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="78"/>
      <source>Use adaptive algorithm to eliminate excessive air milling above planar pocket top.</source>
      <translation>平面ポケット上部より上の余計な空転フライス加工を取り除くために最適化アルゴリズムを使用</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="88"/>
      <source>Use adaptive algorithm to eliminate excessive air milling below planar pocket bottom.</source>
      <translation>平面ポケット底部より下の余計な空転フライス加工を取り除くために最適化アルゴリズムを使用</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="98"/>
      <source>Process the model and stock in an operation with no Base Geometry selected.</source>
      <translation>ベースジオメトリーが選択されていない工程でモデルとストックを処理</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="157"/>
      <source>Extra offset to apply to the operation. Direction is operation dependent.</source>
      <translation>工程に適用する追加オフセット。方向は工程に依存して変わります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="163"/>
      <source>Start pocketing at center or boundary</source>
      <translation>中心または境界へのポケット作成を開始</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="177"/>
      <source>Angle of the grid, line and zigzag patterns</source>
      <translation>グリッド、線、ジグザグパターンの角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="212"/>
      <location filename="../../../Path/Op/PocketBase.py" line="359"/>
      <location filename="../../../Path/Op/Profile.py" line="213"/>
      <source>Order processing of the shapes
Automatic: uses nearest neighbour algorithm to sort shapes
Manual: uses order of shapes selection</source>
      <translation>形状のオーダー加工
自動: 最近傍アルゴリズムを使用して形状を並べ替えます
手動: 形状選択の順序を使用します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="221"/>
      <location filename="../../../Path/Op/PocketBase.py" line="337"/>
      <source>Force maximum stepover even if not all area is cleared. Without this flag set, the stepover may be reduced (for large stepover, &gt;50%) to ensure full area coverage.</source>
      <translation>すべてのエリアがクリアされていなくても、最大ステップオーバーを強制します。このフラグが設定されていないと、完全なエリアを確実にカバーするためにステップオーバーが減少する可能性があります (大きなステップオーバーの場合、&gt;50%)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="230"/>
      <location filename="../../../Path/Op/PocketBase.py" line="385"/>
      <location filename="../../../Path/Op/Profile.py" line="222"/>
      <source>Distance between roughing and finishing passes</source>
      <translation>荒加工パスと仕上げパスの間の距離</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="240"/>
      <location filename="../../../Path/Op/PocketBase.py" line="408"/>
      <location filename="../../../Path/Op/Profile.py" line="250"/>
      <source>Adds an additional finishing pass that clears the stock left over from tool deflection</source>
      <translation>工具のたわみで残った取り代を除去するため、仕上げパスを追加します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="249"/>
      <location filename="../../../Path/Op/PocketBase.py" line="397"/>
      <source>Finishing pass will processing with one step down at final depth</source>
      <translation>仕上げパスでは、最終深さまで一度に切り込みます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="183"/>
      <source>Clearing pattern to use</source>
      <translation>使用する除去パターン</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="201"/>
      <location filename="../../../Path/Op/PocketBase.py" line="327"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1781"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1898"/>
      <source>Skips machining regions that have already been cleared by previous operations.</source>
      <translation>前の操作ですでに除去されている加工領域をスキップ。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="55"/>
      <source>X offset between tool and probe</source>
      <translation>ツールとプローブ間のXオフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="61"/>
      <source>Y offset between tool and probe</source>
      <translation>ツールとプローブ間のYオフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="67"/>
      <source>Number of points to probe in X-direction</source>
      <translation>X方向にプローブする点の数</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="73"/>
      <source>Number of points to probe in Y-direction</source>
      <translation>Y方向にプローブする点の数</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="81"/>
      <source>The output location for the probe data to be written</source>
      <translation>書き込まれるプローブデータの出力場所</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Probe.py" line="90"/>
      <location filename="../../../Path/Op/Probe.py" line="102"/>
      <source>Limit probe area by shape. Point should be inside shape at final depth</source>
      <translation>形状によってプローブ領域を制限します。最終的な深さではポイントが形状の内側にある必要があります</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="148"/>
      <location filename="../../../Path/Op/Profile.py" line="105"/>
      <source>The direction that the toolpath should go around the part ClockWise (CW) or CounterClockWise (CCW)</source>
      <translation>ツールパスが部品の周りを移動する時の方向: 時計回り (CW) または 反時計回り (CCW)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="123"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1651"/>
      <location filename="../../../Path/Op/RotarySurface.py" line="173"/>
      <source>Set how much stock to leave on the walls for the operation.</source>
      <translation>この工程で壁上に残すべきストックの量を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="132"/>
      <source>Profile holes as well as the outline.
Only with horizontal faces.</source>
      <translation>輪郭だけでなく穴もプロファイルします。
水平方向の顔のみ。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="141"/>
      <source>Profile the outline.
Only with horizontal faces.</source>
      <translation>輪郭をプロファイルします。
水平方向の顔のみ。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="150"/>
      <source>Profile round holes.
Only with horizontal faces.</source>
      <translation>プロファイルの丸い穴。
水平方向の顔のみ。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="156"/>
      <source>Side of edge that tool should cut</source>
      <translation>ツールが切断するエッジ両端</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="164"/>
      <source>Make True, if using Cutter Radius Compensation</source>
      <translation>工具径補正を使用する場合は True</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="173"/>
      <source>The number of passes to do. If more than one, requires a non-zero value for Stepover</source>
      <translation>実行するパスの数。複数のパスが必要な場合はステップオーバーにゼロ以外の値を指定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="182"/>
      <source>If doing multiple passes, the extra offset of each additional pass</source>
      <translation>複数のパスを実行する場合は、それぞれの追加パスの追加オフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="193"/>
      <source>Override start point
Shoud be used only with Individually HandleMultipleFeaturesand disabled UseStartPoint</source>
      <translation>開始点を上書きする
Individually HandleMultipleFunctions および UseStartPoint を無効にした場合にのみ使用する必要があります</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="231"/>
      <source>Finish pass will processing with one step down at final depth</source>
      <translation>仕上げパスでは、最終深さまで一度に切り込みます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="240"/>
      <source>Start multiple profile from edge or out of edge</source>
      <translation>複数のプロファイルをエッジから、またはエッジの外から開始します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="128"/>
      <location filename="../../../Path/Op/Waterline.py" line="205"/>
      <source>Show the temporary path construction objects when module is in DEBUG mode.</source>
      <translation>DEBUGモード時に一時的なパス構築オブジェクトを表示。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="284"/>
      <location filename="../../../Path/Op/Waterline.py" line="329"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="335"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="344"/>
      <source>Set the geometric clearing pattern to use for the operation.</source>
      <translation>工程に使用する幾何クリアパターンを設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="319"/>
      <location filename="../../../Path/Op/Waterline.py" line="370"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="380"/>
      <source>Complete the operation in a single pass at depth, or multiple passes to final depth.</source>
      <translation>工程をある深さでの単一パスで完了するか、最終深さまで複数パスで完了するか</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="120"/>
      <source>Show the temporary toolpath construction objects when module is in DEBUG mode.</source>
      <translation>DEBUGモード時に一時的なツールパス構築オブジェクトを表示。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="128"/>
      <source>Enter custom start point for slot toolpath.</source>
      <translation>ツールパスのカスタム開始点を入力</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="136"/>
      <source>Enter custom end point for slot toolpath.</source>
      <translation>ツールパスのカスタム終了点を入力</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="145"/>
      <source>Set the cut pattern for the operation.</source>
      <translation>工程の切削パターンを設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="154"/>
      <source>Positive extends the beginning of the toolpath, negative shortens.</source>
      <translation>正の値でツールパス始端を延長、負の値で短縮</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="163"/>
      <source>Positive extends the end of the toolpath, negative shortens.</source>
      <translation>正の値でツールパス終端を延長、負の値で短縮</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="172"/>
      <source>Choose the toolpath orientation with regard to the feature(s) selected.</source>
      <translation>選択されたフィーチャーに関するツールパスの方向を選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="181"/>
      <source>Choose what point to use on the first selected feature.</source>
      <translation>1番目に選択したフィーチャーでどのポイントを使用するか選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="190"/>
      <source>Choose what point to use on the second selected feature.</source>
      <translation>2番目に選択したフィーチャーでどのポイントを使用するか選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="199"/>
      <source>For arcs/circular edges, offset the radius for the toolpath.</source>
      <translation>円弧/円のエッジの場合、ツールパスの半径をオフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="208"/>
      <source>Enable to reverse the cut direction of the slot toolpath.</source>
      <translation>スロットツールパスの切削方向反転を有効化</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="217"/>
      <source>The custom start point for the toolpath of this operation</source>
      <translation>この工程のツールパスのカスタム開始点</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="412"/>
      <location filename="../../../Path/Op/Waterline.py" line="457"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="538"/>
      <source>The custom start point for the path of this operation</source>
      <translation>この工程のパスのカスタム開始点</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="137"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="212"/>
      <source>Smaller values yield a finer, more accurate mesh. Smaller values increase processing time a lot.</source>
      <translation>値を小さくすると、より細かく、より正確なメッシュとなります。小さい値にするほど処理時間が大幅に増加します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="146"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="221"/>
      <source>Smaller values yield a finer, more accurate mesh. Smaller values do not increase processing time much.</source>
      <translation>値を小さくすると、より細かく、より正確なメッシュとなります。小さい値にしても、処理時間はそれほど大幅に増加しません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="152"/>
      <location filename="../../../Path/Op/Surface.py" line="187"/>
      <source>Stop index(angle) for rotational scan</source>
      <translation>回転スキャンの停止インデックス（角度）</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="161"/>
      <source>Dropcutter lines are created parallel to this axis.</source>
      <translation>ドロップカッターラインは、この軸と平行に作成されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="169"/>
      <source>Additional offset to the selected bounding box</source>
      <translation>選択肢したバウンディングボックスへの追加オフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="175"/>
      <source>The model will be rotated around this axis.</source>
      <translation>モデルはこの軸を中心に回転します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="181"/>
      <source>Start index(angle) for rotational scan</source>
      <translation>回転スキャンの開始インデックス（角度）</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="196"/>
      <source>Planar: Flat, 3D surface scan.  Rotational: 4th-axis rotational scan.</source>
      <translation>平面:平面、3D表面スキャン。 回転:4軸回転スキャン。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="205"/>
      <location filename="../../../Path/Op/Waterline.py" line="232"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="271"/>
      <source>Avoid cutting the last &apos;N&apos; faces in the Base Geometry list of selected faces.</source>
      <translation>選択面のベースジオメトリーリストの最後の「N」面を切削しない。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="213"/>
      <location filename="../../../Path/Op/Waterline.py" line="240"/>
      <source>Do not cut internal features on avoided faces.</source>
      <translation>除かれた面の内部フィーチャーを切削しない。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="222"/>
      <location filename="../../../Path/Op/Waterline.py" line="249"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="307"/>
      <source>Positive values push the cutter toward, or beyond, the boundary. Negative values retract the cutter away from the boundary.</source>
      <translation>正の値を指定すると、カッターが境界を超えるようになります。負の値を指定すると、カッターが境界から離れます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="231"/>
      <location filename="../../../Path/Op/Waterline.py" line="258"/>
      <source>If true, the cutter will remain inside the boundaries of the model or selected face(s).</source>
      <translation>True の場合、カッターはモデルまたは選択された面の境界内に残ります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="249"/>
      <location filename="../../../Path/Op/Waterline.py" line="276"/>
      <source>Positive values push the cutter toward, or into, the feature. Negative values retract the cutter away from the feature.</source>
      <translation>正の値を指定すると、カッターがフィーチャーへ向かうようになります。負の値を指定すると、カッターがフィーチャーから離れます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="258"/>
      <location filename="../../../Path/Op/Waterline.py" line="285"/>
      <source>Cut internal feature areas within a larger selected face.</source>
      <translation>大きな選択面内の内部フィーチャー領域を切削</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="266"/>
      <location filename="../../../Path/Op/Waterline.py" line="302"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="317"/>
      <source>Select the overall boundary for the operation.</source>
      <translation>工程の境界全体を選択。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="275"/>
      <location filename="../../../Path/Op/Waterline.py" line="320"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="326"/>
      <source>Set the direction for the cutting tool to engage the material: Climb (ClockWise) or Conventional (CounterClockWise)</source>
      <translation>切削工具の材料処理方向を設定: クライム（時計回り）または従来型（反時計回り）</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="292"/>
      <location filename="../../../Path/Op/Waterline.py" line="337"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="353"/>
      <source>The yaw angle used for certain clearing patterns</source>
      <translation>一定のクリアリング・パターンに使用されるヨー角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="301"/>
      <location filename="../../../Path/Op/Waterline.py" line="346"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="362"/>
      <source>Reverse the cut order of the stepover paths. For circular cut patterns, begin at the outside and work toward the center.</source>
      <translation>ステップオーバーパスの切削順序を反転。円形の切削パターンの場合、外側から始め、中心に向かって作業を進めます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="310"/>
      <location filename="../../../Path/Op/Waterline.py" line="355"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="371"/>
      <source>Set the Z-axis depth offset from the target surface.</source>
      <translation>対象表面からの Z 軸深さオフセットを設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="325"/>
      <location filename="../../../Path/Op/Waterline.py" line="376"/>
      <source>Set the start point for the cut pattern.</source>
      <translation>切削パターンの開始点を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="334"/>
      <location filename="../../../Path/Op/Waterline.py" line="385"/>
      <source>Choose location of the center point for starting the cut pattern.</source>
      <translation>切削パターンを開始する中心点の位置を選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="340"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="298"/>
      <source>Profile the edges of the selection.</source>
      <translation>選択されているエッジをプロファイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="349"/>
      <location filename="../../../Path/Op/Waterline.py" line="394"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="243"/>
      <source>Set the sampling resolution. Smaller values quickly increase processing time.</source>
      <translation>サンプリング分解能を設定します。小さい値ほど処理時間が急激に増加します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="358"/>
      <location filename="../../../Path/Op/Waterline.py" line="412"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="389"/>
      <source>Set the stepover percentage, based on the tool&apos;s diameter.</source>
      <translation>ツールの直径に基づいてステップオーバーパーセントを設定。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="367"/>
      <location filename="../../../Path/Op/Waterline.py" line="421"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="459"/>
      <source>Enable optimization of linear paths (co-linear points). Removes unnecessary co-linear points from G-code output.</source>
      <translation>直線パス (同一直線上の点) の最適化を有効化。Gコード出力から不要な同一直線上の点を削除。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="376"/>
      <location filename="../../../Path/Op/Waterline.py" line="430"/>
      <source>Enable separate optimization of transitions between, and breaks within, each step over path.</source>
      <translation>各ステップオーバーのパス間の遷移と中断の最適化を有効にします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="385"/>
      <source>Convert co-planar arcs to G2/G3 G-code commands for `Circular` and `CircularZigZag` cut patterns.</source>
      <translation>同一平面上の円弧を「円形」と「円形ジグザグ線」の切削パターンのG2/G3 Gコードコマンドに変換します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="394"/>
      <location filename="../../../Path/Op/Waterline.py" line="439"/>
      <source>Collinear and co-radial artifact gaps that are smaller than this threshold are closed in the path.</source>
      <translation>この閾値よりも小さい、同一線・同一円の誤差不一致は、パス内で閉じられます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="403"/>
      <location filename="../../../Path/Op/Waterline.py" line="448"/>
      <source>Feedback: three smallest gaps identified in the path geometry.</source>
      <translation>フィードバック: パス形状で識別される3つの最小ギャップ。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="355"/>
      <source>Set thread orientation</source>
      <translation>ネジ山の方向を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="362"/>
      <source>Currently only internal</source>
      <translation>現在は内部のみ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="369"/>
      <source>Defines which standard thread was chosen</source>
      <translation>どのねじ山規格を選択するかを定義</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="375"/>
      <source>Set thread&apos;s major diameter</source>
      <translation>ねじ山の主直径を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="381"/>
      <source>Set thread&apos;s minor diameter</source>
      <translation>ねじ山の従直径を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="387"/>
      <source>Set thread&apos;s pitch - used for metric threads</source>
      <translation>ねじ山のピッチを設定 - メートルねじで使用</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="396"/>
      <source>Set thread&apos;s TPI (turns per inch) - used for imperial threads</source>
      <translation>ねじのTPI（1インチあたりの山数）の設定。インチねじで使われます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="405"/>
      <source>Override to control how loose or tight the threads are milled</source>
      <translation>ねじ山のフライス加工の緩み締め具合の制御を上書き</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="411"/>
      <source>Set how many passes are used to cut the thread</source>
      <translation>ねじ山を切削するために使用するパスの数を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="417"/>
      <source>Direction of thread cutting operation</source>
      <translation>ねじ切り工程の方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="426"/>
      <source>Set to True to get lead in and lead out arcs at the start and end of the thread cut</source>
      <translation>True に設定すると、ねじ切りの開始と終了でのリードインとリードアウトの円弧を取得</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="432"/>
      <source>Operation to clear the inside of the thread</source>
      <translation>ねじ山の内側をきれいにする操作</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="419"/>
      <source>Optimize movements</source>
      <translation>動作を最適化</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="428"/>
      <source>Add finishing pass</source>
      <translation>仕上げパスを追加</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="437"/>
      <source>Finishing pass Z offset</source>
      <translation>仕上げパスのZオフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="448"/>
      <source>The deflection value for discretizing arcs</source>
      <translation>離散化円弧の偏差の値</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="458"/>
      <source>Cutoff for removing colinear segments (degrees). 
                        default=10.0.</source>
      <translation>同一直線セグメントを除去するためのカットオフ（度）。 
                        デフォルト=10.0。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="464"/>
      <source>Vcarve Tolerance</source>
      <translation>Vカーブの誤差許容値</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="214"/>
      <source>Smaller values yield a finer, more accurate the mesh. Smaller values increase processing time a lot.</source>
      <translation>値を小さくすると、より細かく、より正確なメッシュとなります。小さい値にするほど、処理時間が大幅に増加します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="223"/>
      <source>Smaller values yield a finer, more accurate the mesh. Smaller values do not increase processing time much.</source>
      <translation>値を小さくすると、より細かく、より正確なメッシュとなります。小さい値にしても、処理時間はそれほど大幅に増加しません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="294"/>
      <source>Select the algorithm to use: OCL Dropcutter*, OCL Adaptive or Experimental (Not OCL based).</source>
      <translation>使用するアルゴリズムを選択: OCLドロップカッター*、OCL適応型、または実験的機能（非OCLベース）。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="403"/>
      <source>Set the minimum sampling resolution. Smaller values quickly increase processing time.</source>
      <translation>最小サンプリング分解能を設定します。小さい値ほど処理時間が急激に増加します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="311"/>
      <source>Set to clear last layer in a `Multi-pass` operation.</source>
      <translation>「マルチ・パス」工程で最終レイヤーを除去するよう設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="361"/>
      <source>Ignore outer waterlines above this height.</source>
      <translation>この高さ以上の外側の水位線を無視</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="49"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="78"/>
      <source>Pattern method</source>
      <translation>パターン加工</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="70"/>
      <source>The tool controller that will be used to calculate the toolpath
Should be identical for all base operations</source>
      <translation>ツールパスの計算に使用される工具コントローラー
すべての基本操作で同一である必要があります</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="86"/>
      <source>The number of copies in Linear1D and Polar pattern</source>
      <translation>Linear1DとPolarパターンのコピー数</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="132"/>
      <source>Make copies in X direction before Y in Linear 2D pattern</source>
      <translation>直線2次元パターンでY方向の前にX方向にコピーを作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="141"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="301"/>
      <source>Start from farthest repeat</source>
      <translation>最も遠いリピートから開始</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="153"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="315"/>
      <source>Define the offsets and angle of rotation for repeats from selected shapes

If selection without sub elements:
- shape contains only vertexes: create repeats for each vertex
- shape contains edges: create only one repeat (useful for imported nesting shapes)</source>
      <translation>選択したシェイプからの繰り返しのオフセットと回転角度を定義します。

サブ要素なしで選択した場合:
- シェイプには頂点のみが含まれます: 頂点ごとに繰り返しを作成します
- 形状にエッジが含まれています: 繰り返しを 一つだけ作成します (インポートされたネスト形状に便利です)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="162"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="329"/>
      <source>Define the base offsets and angle of rotation from selected shape</source>
      <translation>選択した形状からのベース オフセットと回転角度を定義します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="168"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="337"/>
      <source>Sorting mode</source>
      <translation>並べ替えモード</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="182"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="272"/>
      <source>Use randomly offset</source>
      <translation>ランダムオフセットを使用</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="194"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="265"/>
      <source>Max angle of rotation for jitter randomness</source>
      <translation>ジッターランダム性のための最大回転角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="66"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="103"/>
      <source>The number of copies in X-direction in linear pattern</source>
      <translation>直線パターンでのX方向のコピー数</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="74"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="111"/>
      <source>The number of copies in Y-direction in linear pattern</source>
      <translation>直線パターンでのY方向のコピー数</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="103"/>
      <source>Make copies in X-direction before Y in linear 2D pattern</source>
      <translation>直線2次元パターンでY方向の前にX方向にコピーを作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="109"/>
      <source>Percent of copies to randomly offset</source>
      <translation>ランダムにオフセットするコピーのパーセント</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="115"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="176"/>
      <source>Maximum random offset of copies</source>
      <translation>コピーの最大ランダムオフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="121"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="188"/>
      <source>Seed value for jitter randomness</source>
      <translation>ジッター乱数のシード値</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="55"/>
      <source>The toolpaths to array</source>
      <translation>配列へのツールパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="58"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="95"/>
      <source>The spacing between the array copies in linear pattern</source>
      <translation>直線パターンでの整列コピーの間隔</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="80"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="117"/>
      <source>Total angle in polar pattern</source>
      <translation>軸周パターンの合計角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="88"/>
      <source>The number of copies in linear 1D and polar pattern</source>
      <translation>直線1次元パターンと軸周パターンでのコピー数</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="94"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="123"/>
      <source>The centre of rotation in polar pattern</source>
      <translation>軸周パターンでの回転の中心</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Copy.py" line="51"/>
      <source>The tool controller that will be used to calculate the toolpath</source>
      <translation>ツールパスの計算に使用するツールコントローラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="62"/>
      <source>Make &apos;False&apos; to prevent operation from generating code</source>
      <translation>操作でコードが生成されないようにするには、&apos;を False&apos;にします</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="80"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="61"/>
      <location filename="../../../Path/Op/Gui/Array.py" line="289"/>
      <source>Operations cycle time estimation</source>
      <translation>工程サイクルの推定時間</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="104"/>
      <source>Normal move feed rate</source>
      <translation>通常移動の送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="110"/>
      <source>Vertical only (step down) move feed rate</source>
      <translation>垂直のみ（ステップダウン）移動送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="118"/>
      <source>Feed start position</source>
      <translation>送り開始位置</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="124"/>
      <source>Enable feed start position</source>
      <translation>送り開始位置を有効にする</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="132"/>
      <source>Use absolute arc center mode (G90.1)</source>
      <translation>絶対円弧中心モードを使用する (G90.1)</translation>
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
      <translation>円弧描画面。G17、G18、G19 に対応します。

&apos;なし&apos;ではない場合、出力ワイヤは選択された平面に合わせて変換されます。
対応する GCode が挿入されます。

&apos;自動&apos;は、最初に遭遇した円弧平面によって平面が決定されることを意味します。
見つかった平面がどの GCode 平面とも一致しない場合は、XY 平面が使用されます。

&apos;変数&apos;は、動作中に円弧面を変更できることを意味します
遭遇した円弧に合わせます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="159"/>
      <source>Break long curves into segments of this length.
One use case is for PCB autolevel,
so that more correction points can be inserted.</source>
      <translation>長い曲線をこの長さのセグメントに分割します。
ユースケースの 一つは PCB オートレベルです。
より多くの修正点を挿入できるようになります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="170"/>
      <source>Deflection for non circular curve discretization.

It also also used for discretizing circular wires,
when you &apos;Explode&apos; the shape for wire operations</source>
      <translation>非円形曲線の離散化の偏向。

円形ワイヤーの離散化にも使用されます。
&apos;&apos;を分解すると、ワイヤ操作の形状が得られます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="181"/>
      <source>Minimum distance for the generated new wires.
Wires maybe broken if the algorithm see fits.

Set zero to disable wire breaking.</source>
      <translation>生成される新しいワイヤ間の最小距離。
アルゴリズムが必要と判断した場合、ワイヤが分割されることがあります。

ワイヤの分割を無効にするには、ゼロを指定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="195"/>
      <source>Enforce loop orientation.

&apos;Normal&apos; means CCW for outer wires when looking against
the positive axis direction and CW for inner wires.

&apos;Reversed&apos; means the other way round.</source>
      <translation>ループの方向を強制します。

&apos;通常の&apos;はアウターワイヤに対して反時計回りの反時計回りを意味します
インナーワイヤの場合は正軸方向とCW。

&apos;逆&apos;は逆を意味します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="201"/>
      <source>Enforce open path direction</source>
      <translation>オープンパスの方向を強制する</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="211"/>
      <source>Invert direction on each step down.
Only if &apos;HandleMultipleFeatures&apos; is &apos;Individually&apos;.</source>
      <translation>ステップダウンするたびに方向を反転します。
&apos;HandleMultiple features&apos;が&apos;の場合のみ 個別には&apos;。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="222"/>
      <source>If two wire&apos;s end points are separated within this threshold,
they are consider as connected.
You may want to set this to the tool diameter to keep the tool down.</source>
      <translation>二つのワイヤ&apos;の終点がこのしきい値以内に離れている場合、
それらは接続されているものとみなされます。
ツールを低く保つために、これをツールの直径に設定するとよいでしょう。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="228"/>
      <source>Add move to Clearanc Height Out in the end</source>
      <translation>最後に Clearanc Height Out への移動を追加します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="234"/>
      <source>Tool retraction axis</source>
      <translation>工具後退軸</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="242"/>
      <source>Choose how to process multiple Base Geometry features</source>
      <translation>複数の基準ジオメトリ フィーチャの処理方法を選択する</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="248"/>
      <source>Parameters of Path.fromShapes(**params)</source>
      <translation>Path.fromShapes(**params) のパラメータ</translation>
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
      <translation>移動距離を最適化するワイヤ仕分けモード。

&apos;2D5&apos;は、シェイプをワイヤに分解し、その平面ごとにシェイプをグループ化します。
&apos;開始&apos;位置は、開始する最初の平面を選択します。
次に、アルゴリズムは平面内でソートし、次に近い平面に移動します。

&apos;3D&apos;は平面性を前提としていません。並べ替えは 3D 空間全体で行われます。

&apos;貪欲な&apos;は&apos;2D5&apos;と似ていますが、現在のミリング層の下で最も近いパスを検索することで移動を最小限に抑えようとします。
下位層のパスは、移動距離が&apos;しきい値&apos;で指定された値以内の場合にのみ選択されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="278"/>
      <source>Controls vertex sampling on wire for nearest point searching.
The sampling is dong using OCC GCPnts_UniformAbscissa.</source>
      <translation>最近点検索のためのワイヤ上の頂点サンプリングを制御します。
サンプリングは OCC GCPnts_UniformAbscissa を使用して行われます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="286"/>
      <source>Nearest k sampling vertices are considered during sorting</source>
      <translation>ソート中に最も近い k 個のサンプリング頂点が考慮されます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="297"/>
      <source>If true, each motion GCode will contain full coordinate and feedrate</source>
      <translation>有効にすると、移動を指示する各Gコードに全座標と送り速度を含めます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="309"/>
      <source>Emit preambles G90.1 G17 G18 G19

Note that emitting preambles between moves breaks some dressups
and prevents path optimization on some controllers</source>
      <translation>プリアンブルの送信 G90.1 G17 G18 G19

動きの間にプリアンブルを発行すると、一部のドレスアップが壊れることに注意してください
一部のコントローラーでパスの最適化を妨げます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="317"/>
      <source>Start depth with step depth.</source>
      <translation>開始深さはステップ深さで指定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="323"/>
      <source>Incremental Step Down of Tool.</source>
      <translation>ツールの段階的なステップダウン。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="332"/>
      <source>Retraction

Tool retraction absolute coordinate along retraction axis</source>
      <translation>撤回

後退軸に沿った工具後退絶対座標</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="341"/>
      <source>Clearance height in the end</source>
      <translation>最終的なクリアランス高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="352"/>
      <source>Resume Height

When return from last retraction,
this gives the pause of the next move</source>
      <translation>履歴書の高さ

前回の撤回から戻ると、
これにより次の動作の一時停止が与えられます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Comment.py" line="42"/>
      <source>Comment or note for CNC program</source>
      <translation>CNCプログラムのコメントまたはメモ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="306"/>
      <source>The unique ID of the tool shape (.fcstd)</source>
      <translation>ツールシェイプのユニークID (.fcstd)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="316"/>
      <source>The tool shape type</source>
      <translation>ツールシェイプのタイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="329"/>
      <source>The parametrized body representing the tool bit</source>
      <translation>ツールビットを表すパラメータ化されたボディー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="336"/>
      <source>The unique ID of the toolbit</source>
      <translation>ツールビットのユニークID</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="353"/>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="862"/>
      <source>Measurement units for the tool bit</source>
      <translation>バイトの測定単位</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="371"/>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="898"/>
      <source>Tool material</source>
      <translation>ツール材質</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="838"/>
      <source>Custom property from shape: {name}</source>
      <translation>形状からのカスタム プロパティ:{name}</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="145"/>
      <source>The active tool</source>
      <translation>アクティブなツール</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="152"/>
      <source>The speed of the cutting spindle in RPM</source>
      <translation>RPM単位での切削スピンドルの速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="158"/>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="362"/>
      <location filename="../../../Path/Tool/toolbit/models/base.py" line="879"/>
      <source>Direction of spindle rotation</source>
      <translation>スピンドルの回転方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="164"/>
      <source>Feed rate for vertical moves in Z</source>
      <translation>Z方向での垂直移動の送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="170"/>
      <source>Feed rate for horizontal moves</source>
      <translation>水平移動の送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="176"/>
      <source>Rapid rate for vertical moves in Z</source>
      <translation>Z方向での垂直移動の高速速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="182"/>
      <source>Rapid rate for horizontal moves</source>
      <translation>水平移動の高速速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="189"/>
      <location filename="../../../Path/Tool/Controller.py" line="285"/>
      <source>Feed rate for ramp moves</source>
      <translation>斜め移動の送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="200"/>
      <location filename="../../../Path/Tool/Controller.py" line="319"/>
      <source>Feed rate used when the tool is not engaged in material, but is also not retracted</source>
      <translation>工具が材料に係合していないが、後退もしていないときに使用される送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="207"/>
      <location filename="../../../Path/Tool/Controller.py" line="296"/>
      <source>Feed rate for lead-in moves</source>
      <translation>リードイン移動の送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="215"/>
      <location filename="../../../Path/Tool/Controller.py" line="306"/>
      <source>Feed rate for lead-out moves</source>
      <translation>リードアウト移動の送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="464"/>
      <source>The tool used by this controller</source>
      <translation>このコントローラーが使用するツール</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Copy.py" line="42"/>
      <source>The toolpath to be copied</source>
      <translation>コピーするツールパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="104"/>
      <source>The time to dwell at bottom of tapping cycle</source>
      <translation>タップサイクルの最下部での休止時間</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="125"/>
      <source>Controls how tool retracts Default=G98</source>
      <translation>ツールを引き上げる方法を制御。 デフォルト=G98</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="134"/>
      <source>The height where feed starts and height during retract tool when path is finished while in a peck operation</source>
      <translation>ペック工程でのフィード開始位置の高さとパス終了時のツール後退中の高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="140"/>
      <source>How far the tap depth is extended</source>
      <translation>タップ深さをどのくらい延長するか</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="74"/>
      <source>An optional comment for this operation</source>
      <translation>この工程のオプションコメント</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Stop.py" line="41"/>
      <source>Add an optional or mandatory stop to the program</source>
      <translation>プログラムにオプションまたは必須の停止を追加</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/mixins/cutting.py" line="40"/>
      <source>Chipload per tooth</source>
      <translation>1刃あたりのチプロード</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Workplane.py" line="180"/>
      <source>Work coordinate system (G54-G59.9, G54.1 Pn) selected while operations on this plane run. Empty: the Job&apos;s own fixture.</source>
      <translation>この平面での操作の実行中に選択されたワーク座標系 (G54-G59.9、G54.1 Pn)。空: ジョブ&apos;自身のフィクスチャ。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="44"/>
      <source>The base path</source>
      <translation>ベースパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="50"/>
      <source>Distance between passes</source>
      <translation>パス間の距離</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="59"/>
      <source>Use drilling cycles instead of G1 moves</source>
      <translation>G1移動の代わりにドリル・サイクルを使用</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="67"/>
      <source>Use chipbreaking
Can be used only if Peck Depth not a zero</source>
      <translation>チップブレーキングを使用する
Peck Depth がゼロでない場合にのみ使用できます</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="77"/>
      <source>Incremental Drill depth before retracting to clear chips
Set 0 to disable pecking</source>
      <translation>切りくずを除去するために後退する前の段階的なドリル深さ
ペッキングを無効にするには 0 を設定します</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="83"/>
      <source>R value: height the tool retracts between pecks</source>
      <translation>R値: ペック間で工具が後退する高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="94"/>
      <source>The time to dwell between peck cycles
Set 0 to disable dwell
Can be used only if Peck Depth is zero</source>
      <translation>ペックサイクル間の滞在時間
滞留を無効にするには 0 を設定します
Peck Depth がゼロの場合にのみ使用できます</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="42"/>
      <source>The base path for mirroring</source>
      <translation>鏡像化のベースパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="48"/>
      <source>The mirroring axis</source>
      <translation>鏡像軸</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="54"/>
      <source>Offset for the mirroring axis </source>
      <translation>鏡像軸のオフセット </translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="60"/>
      <source>Mirroring at the center of base model</source>
      <translation>ベースモデルの中心で鏡像化</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="66"/>
      <source>Add path from base operation</source>
      <translation>ベース工程からパスを追加</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="72"/>
      <source>Center point of selected shape defines offset</source>
      <translation>選択した形状の中心点がオフセットを定義します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="134"/>
      <source>Set the cut mode for the operation.</source>
      <translation>動作時のカットモードを設定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="143"/>
      <source>Set the clearing pattern for the operation.</source>
      <translation>動作の解除パターンを設定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="152"/>
      <source>Set the angle for the operation.</source>
      <translation>動作する角度を設定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="161"/>
      <source>Set the stepover percentage of tool diameter.</source>
      <translation>工具直径のステップオーバー率を設定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="170"/>
      <location filename="../../../Path/Op/Adaptive.py" line="1920"/>
      <source>Set how much stock to leave on the floor for the operation.</source>
      <translation>この工程で床面上に残すべきストックの量を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="179"/>
      <source>Distance to extend cuts beyond polygon boundary for tool disengagement.</source>
      <translation>工具を外すためにポリゴンの境界を越えてカットを延長する距離。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="188"/>
      <source>Extends the boundary in both direction.</source>
      <translation>境界を両方向に延長します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="197"/>
      <source>Reverse the cutting direction for the selected pattern.</source>
      <translation>選択したパターンのカット方向を反転します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketShape.py" line="90"/>
      <source>Close open area formed by edges or vertical faces by straight line.</source>
      <translation>エッジまたは垂直面によって形成される開いた領域を直線で閉じます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1438"/>
      <source>Reverse the cut direction (enters at the deep end).</source>
      <translation>カット方向を逆にします（奥から入ります）。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1447"/>
      <source>Set the stock to leave in the axial (depth) direction.</source>
      <translation>軸方向（深さ方向）に残すストックを設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1458"/>
      <source>Pull the path end back by the tool radius when the flute terminates at depth (blind end). Has no effect when the path ramps back up to stock surface.</source>
      <translation>フルートが深さ (ブラインド エンド) で終了するときに、パスの端を工具半径だけ引き戻します。パスが素材 サーフェスに戻るときは効果がありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1470"/>
      <source>Merge connected edges that meet tangent-continuously (collinear lines or smoothly-joined curves) into a single flute path. When off, every selected edge is its own independent flute path regardless of tangency.</source>
      <translation>接線連続的に交わる接続エッジ(同一直線または滑らかに結合した曲線)を単一のフルート パスにマージします。オフの場合、選択されたすべてのエッジは、接線に関係なく、独自の独立したフルート パスになります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1483"/>
      <source>Base geometry entries (stored as &apos;ObjectName.SubName&apos;) whose individual edge direction is force-reversed before path generation, regardless of how it was drawn. Set from the checkboxes on the Base Geometry list. Independent of FlipStart2D, which reverses the whole result at the end.</source>
      <translation>基本ジオメトリ エントリ (&apos;ObjectName.SubName&apos;として保存)。描画方法に関係なく、パス生成前に個々のエッジの方向が強制的に反転されます。 Base Geometryリストのチェックボックスから設定します。最後に全体の結果を反転する FlipStart2D から独立しています。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1494"/>
      <source>Z profile applied when a flat (2D) wire is selected: RampFull ramps the full length; RampStart ramps only the entry; RampStartEnd ramps both entry and exit.</source>
      <translation>フラット (2D) ワイヤが選択されている場合に適用される Z プロファイル: RampFull は全長をランプします。 RampStart はエントリのみをランプします。 RampStartEnd は、開始と終了の両方をランプします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1507"/>
      <source>Shape of the Z ramp on 2D wires: Linear is a straight plunge; S-Curve eases at both ends; Smooth is tangent to the floor with an angled entry; Fillet rounds tangentially into the floor.</source>
      <translation>2D ワイヤ上の Z ランプの形状: リニアは真っ直ぐなプランジです。 S カーブは両端で緩やかになります。 Smooth は床に接しており、入口が斜めになっています。フィレットは床に対して接線方向に丸くなります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1518"/>
      <source>Reverse which end of the flat wire is treated as the entry point for the 2D ramp profile.</source>
      <translation>フラット ワイヤのどちらの端を 2D ランプ プロファイルのエントリ ポイントとして扱うかを反転します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1529"/>
      <source>Whether Ramp Length or Ramp % defines the ramp size on 2D wires. Only the selected one is used; they are independent (not converted into each other).</source>
      <translation>ランプ長またはランプ % のどちらが 2D ワイヤ上のランプ サイズを定義します。選択されたもののみが使用されます。それらは独立しています (相互に変換されません)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1541"/>
      <source>Length of each ramp segment in mm (2D wires only). Used when Ramp Length Type is Length.</source>
      <translation>各ランプ区間の長さをミリメートルで指定します（二次元ワイヤのみ）。ランプ長の種類が「長さ」の場合に使用されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1554"/>
      <source>Ramp size as a percentage of each wire&apos;s own length (2D wires only). Used when Ramp Length Type is Percent; applied independently to every selected wire. Capped at 50% for Ramp Start End, since each side already ramps that fraction independently -- beyond 50% the two ramps would overlap.</source>
      <translation>‘ワイヤ長&apos;に対するランプ長の割合を指定します（二次元ワイヤのみ）。ランプ長の種類が「パーセント」の場合、選択した各ワイヤに個別に適用します。始端と終端に同じ割合でランプを付ける場合は上限を50%とします。50%を超えると両端のランプが重なります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1568"/>
      <source>How roughing passes are distributed across step-down depths. Constant Angle: same ramp slope every pass — entry point walks, path shortens (lower peak chip load). Variable Angle: full path length every pass — angle steepens each depth (uniform XY engagement, longer cycle time).</source>
      <translation>荒加工パスがステップダウン深さ全体にどのように配分されるか。一定の角度: すべてのパスで同じランプ勾配 — エントリーポイントが歩き、パスが短くなります (ピークチップ負荷が低くなります)。可変角度: パスごとの全経路長 - 角度は各深度を急勾配にします (均一な XY エンゲージメント、より長いサイクル時間)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="127"/>
      <source>Axial start position along the rotary axis.</source>
      <translation>回転軸に沿った軸方向の開始位置。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="135"/>
      <source>Axial stop position along the rotary axis.</source>
      <translation>回転軸に沿った軸方向の停止位置。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="141"/>
      <source>Angular start position (degrees).</source>
      <translation>開始角度の位置 (度)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="147"/>
      <source>Angular stop position (degrees).</source>
      <translation>角度停止位置 (度)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="156"/>
      <source>Axial advance per full revolution of the rotary axis (spiral pitch).</source>
      <translation>回転軸の 一回転あたりの軸方向の前進量 (スパイラル ピッチ)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="165"/>
      <source>Angular spacing between sampled toolpath points (degrees).</source>
      <translation>サンプリングされたツールパス点間の角度間隔 (度)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="181"/>
      <source>Climb or Conventional cutting direction.</source>
      <translation>クライムまたは従来の切断方向。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="190"/>
      <source>Toolpath pattern. Supports Spiral, Parallel, Rings.</source>
      <translation>ツールパスのパターン。渦巻、平行、円環をサポートしています。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="196"/>
      <source>Feed-rate strategy.</source>
      <translation>送り速度戦略。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="207"/>
      <source>Effective feed clamp (mm/min); used to handle the centerline singularity as r approaches zero. 0 means fall back to the tool controller rapid rate.</source>
      <translation>有効送りクランプ (mm/min); r がゼロに近づくときに中心線の特異点を処理するために使用されます。 0 は、工具コントローラーの急速速度にフォールバックすることを意味します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="217"/>
      <source>If true and Base is populated, restrict the toolpath to the projected (axial, angular) extents of selected faces.</source>
      <translation>有効で、基準ジオメトリが設定されている場合は、ツールパスを選択面の投影範囲（軸方向と角度）に制限します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="226"/>
      <source>Tessellation linear deflection. Smaller = finer mesh.</source>
      <translation>テッセレーションの線形偏向。小さい = メッシュが細かい。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="235"/>
      <source>Tessellation angular deflection. Smaller = finer mesh.</source>
      <translation>テッセレーションの角度偏向。小さい = メッシュが細かい。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="202"/>
      <source>Select the 3D surfacing strategy: Surface Scan for projection-based finishing, Waterline for constant-Z contours, or Z-Level Hybrid for non-OCL fallback.</source>
      <translation>3D サーフェス化戦略を選択します。投影ベースの仕上げの場合はサーフェス スキャン、一定の Z 輪郭の場合はウォーターライン、非 OCL フォールバックの場合は Z レベル ハイブリッドです。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="234"/>
      <source>Mesh simplification level (1-7): 1=No reduction, 7=Fastest processing. Aggressively reduces triangle count on flat surfaces to speed up calculation, while safely preserving walls, fillets, and sharp edges. (Note: Requires the &apos;pyvista&apos; Python library to be installed).</source>
      <translation>メッシュの単純化レベル (1 ～ 7): 1= 削減なし、7= 最も高速な処理。平面上の三角形の数を積極的に減らして計算を高速化すると同時に、壁、フィレット、鋭いエッジを安全に維持します。 (注:&apos;pyvista&apos;Python ライブラリをインストールする必要があります)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="252"/>
      <source>Set the minimum sampling resolution for Adaptive Sampling.</source>
      <translation>アダプティブ サンプリングの最小サンプリング解像度を設定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="261"/>
      <source>Dynamically adjusts sampling density in high-curvature areas.</source>
      <translation>曲率の​​高い領域のサンプリング密度を動的に調整します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="280"/>
      <source>Allows the tool to overlap into the avoided area (For positive values only).</source>
      <translation>ツールが回避領域に重なることを許可します (正の値の場合のみ)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="398"/>
      <source>Choose the center point for radial patterns.</source>
      <translation>放射状パターンの中心点を選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="407"/>
      <source>A custom center point for radial patterns.</source>
      <translation>放射状パターンのカスタム中心点</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="416"/>
      <source>Number of sub-slices for 3D tool compensation.</source>
      <translation>3D ツール補正のサブスライスの数。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="425"/>
      <source>Material to leave on the part in the XY plane.</source>
      <translation>XY 平面内のパーツ上に残す材料。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="434"/>
      <source>Clears only detected horizontal floors.</source>
      <translation>検出された水平床のみをクリアします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="440"/>
      <source>Ignore outer waterlines.</source>
      <translation>外側のウォーターラインを無視</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="449"/>
      <source>Selected vertical face(s) in the &apos;Base Geometry&apos; will be filled/capped.</source>
      <translation>&apos;基準ジオメトリ&apos;で選択した垂直面（一つまたは複数）を埋めるか、ふさぎます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="469"/>
      <source>Can drastically decrease processing time from 5% to 150% based on certain criteria.Still in Beta phase - disable if you experience issues.</source>
      <translation>特定の基準に基づいて、処理時間を 5% から 150% に大幅に短縮できます。まだベータ版です。問題が発生した場合は無効にしてください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="478"/>
      <source>Keep tool down during short transitions instead of retracting to safe height.</source>
      <translation>短い移行中は安全な高さまで工具を後退させるのではなく、工具を下げたままにしてください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="488"/>
      <source>Max transition length for keeping the tool down, as a multiple of the tool diameter (e.g. 2.0 = twice the tool diameter).</source>
      <translation>工具を退避させずに移動できる最大距離を工具径の倍数で指定します（例：2.0は工具径の二倍）。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="499"/>
      <source>Enable smart lead-in and lead-out moves for the Surface Scan strategy. Disables Keep Tool Down automatically when  is active.</source>
      <translation>表面スキャン戦略のスマートなリードインおよびリードアウト移動を有効にします。がアクティブな場合、Keep Tool Down を自動的に無効にします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="509"/>
      <source>Lead-in and lead-out feed rate as a percentage of the horizontal feed rate. 100% means full feed rate.</source>
      <translation>水平送り速度のパーセンテージとしてのリードインおよびリードアウト送り速度。 100% は最大送り速度を意味します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="518"/>
      <source>Vertical lift distance applied to the lead-in / lead-out.</source>
      <translation>リードイン/リードアウトに適用される垂直リフト距離。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="528"/>
      <source>Increases the horizontal feed rate at the top of the cut as a percentage (0% disables the boost).</source>
      <translation>カット上部の水平送り速度をパーセンテージで増加します (0% はブーストを無効にします)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="555"/>
      <source>Influences calculation performance vs stability and accuracy.
Larger values will calculate faster; Smaller values will result in more accurate toolpaths.</source>
      <translation>計算パフォーマンスと安定性および精度に影響します。
値が大きいほど計算が速くなります。値が小さいほど、ツールパスの精度が高くなります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="575"/>
      <source>Max length of a keep-tool-down linking path as a multiple of the direct distance between its end points (e.g. 3.0). Not related to tool diameter. Longer links retract to clearance height.</source>
      <translation>終点間の直接距離の倍数として表される、キープツールダウン リンク パスの最大長 (例: 3.0)。工具径とは関係ありません。長いリンクはクリアランスの高さまで後退します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="622"/>
      <source>WARNING: Disabling this allows the Adaptive2d algorithm to roam outside the stock boundary on open pockets. This can cause erratic plunges, unpredictable toolpaths, and machine crashes! Proceed with extreme caution.</source>
      <translation>警告: これを無効にすると、Adaptive2d アルゴリズムがオープン ポケットの素材境界の外側を移動できるようになります。これにより、不規則なプランジ、予測できないツールパス、および機械のクラッシュが発生する可能性があります。細心の注意を払って作業を進めてください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Drilling.py" line="244"/>
      <source>Apply G99 retraction: only retract to StartDepth between holes in this operation</source>
      <translation>G99 リトラクトを適用: この操作では穴間の StartDepth までのみリトラクトします</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="74"/>
      <source>Hint indicating which op category this TC is intended for</source>
      <translation>この TC がどの運用カテゴリを対象としているかを示すヒント</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="86"/>
      <source>Per-field provenance: which source set HorizFeed/VertFeed/SpindleSpeed</source>
      <translation>フィールドごとの来歴: どのソース セットが HorizFeed/VertFeed/SpindleSpeed であるか</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/FeedsSpeeds/presets.py" line="104"/>
      <source>JSON-encoded list of feeds &amp; speeds presets</source>
      <translation>JSON でエンコードされたフィードと速度のプリセットのリスト</translation>
    </message>
  </context>
  <context>
    <name>PathJob</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary.py" line="162"/>
      <source>Unsupported stock object %s</source>
      <translation>サポートされていないストックオブジェクト %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary.py" line="178"/>
      <source>Unsupported stock type %s (%d)</source>
      <translation>サポートされていないストックタイプ %s (%d)</translation>
    </message>
  </context>
  <context>
    <name>PathStock</name>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="90"/>
      <source>Invalid base object %s - no shape found</source>
      <translation>無効なベースオブジェクト %s - 形状が見つかりません</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="106"/>
      <source>Stock Material property is deprecated. Removing the Material property. Please use native material system to assign a ShapeMaterial</source>
      <translation>Stock Material プロパティは廃止予定です。Material プロパティは削除されます。ShapeMaterial を割り当てるにはネイティブのマテリアルシステムを使用してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="223"/>
      <source>Stock length can not be zero or negative. Used length %s mm</source>
      <translation>素材の長さをゼロまたは負にすることはできません。使用長さ%smm</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="233"/>
      <source>Stock width can not be zero or negative. Used width %s mm</source>
      <translation>素材幅をゼロまたは負にすることはできません。使用幅%smm</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="243"/>
      <source>Stock height can not be zero or negative. Used height %s mm</source>
      <translation>株の高さをゼロまたは負にすることはできません。使用高さ%smm</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="673"/>
      <source>Unsupported stock type named {}</source>
      <translation>名前 {} のサポートされていないストックタイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Stock.py" line="677"/>
      <source>Unsupported PathStock template version {}</source>
      <translation>サポートされていないPathStockテンプレートのバージョン {}</translation>
    </message>
  </context>
  <context>
    <name>PathAreaOp</name>
    <message>
      <location filename="../../../Path/Op/Area.py" line="114"/>
      <source>job %s has no Base.</source>
      <translation>ジョブ %s に基準オブジェクトがありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Area.py" line="116"/>
      <source>no job for operation %s found.</source>
      <translation>加工工程 %s のジョブが見つかりません。</translation>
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
      <translation>選択したツールにはCuttingEdgeAngleプロパティがありません。エンドミルとみなします。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="185"/>
      <source>Round</source>
      <translation>円</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Deburr.py" line="186"/>
      <source>Miter</source>
      <translation>留め継ぎ</translation>
    </message>
  </context>
  <context>
    <name>PathProfile</name>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="276"/>
      <source>Outside</source>
      <translation>外側</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="277"/>
      <source>Inside</source>
      <translation/>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="268"/>
      <source>CW</source>
      <translation>時計回り</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="269"/>
      <source>CCW</source>
      <translation>反時計回り</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="272"/>
      <source>Collectively</source>
      <translation>総合</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="273"/>
      <source>Individually</source>
      <translation>個別</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="280"/>
      <source>Automatic</source>
      <translation>自動</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="281"/>
      <source>Manual</source>
      <translation>マニュアル</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="284"/>
      <source>Out of edge</source>
      <translation>端から外れています</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="285"/>
      <source>Edge</source>
      <translation>エッジ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="479"/>
      <source>The selected edge(s) are inaccessible. If multiple, re-ordering selection might work.</source>
      <translation>選択されたエッジに到達できません。複数ある場合、順序を変更するとうまくいくことがあります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Profile.py" line="625"/>
      <source>Unable to create path for face(s).</source>
      <translation>面に対するパスを作成できません。</translation>
    </message>
  </context>
  <context>
    <name>PathSurface</name>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="43"/>
      <source>This operation requires OpenCamLib to be installed.</source>
      <translation>この工程ではOpenCamLibをインストールする必要があります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="547"/>
      <source>The GeometryTolerance for this Job is 0.0.</source>
      <translation>このジョブの幾何公差は0.0です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="548"/>
      <source>Initializing LinearDeflection to 0.001 mm.</source>
      <translation>直線偏差を0.001mmに初期化</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="784"/>
      <source>No job</source>
      <translation>ジョブがありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="809"/>
      <source>Canceling 3D Surface operation. Error creating OCL cutter.</source>
      <translation>3D表面工程をキャンセルしています。OCLカッターの作成中にエラーが発生しました。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1018"/>
      <source>operation time is</source>
      <translation>工程時間:</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1023"/>
      <source>Canceled 3D Surface operation.</source>
      <translation>3D表面工程をキャンセルしました。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1123"/>
      <source>No profile geometry shape returned.</source>
      <translation>プロファイルのジオメトリ形状を取得できませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1130"/>
      <source>No profile path geometry returned.</source>
      <translation>プロファイルのツールパス形状を取得できませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1145"/>
      <source>No clearing shape returned.</source>
      <translation>クリアシェイプが返されませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1151"/>
      <source>No clearing path geometry returned.</source>
      <translation>クリアリング パス ジオメトリが返されませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="1171"/>
      <source>No scan data to convert to G-code.</source>
      <translation>G コードに変換するスキャン データがありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2693"/>
      <source>Failed to identify tool for operation.</source>
      <translation>操作するツールを特定できませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2703"/>
      <source>Failed to map selected tool to an OCL tool type.</source>
      <translation>選択したツールをOCLツールタイプにマッピングできませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2715"/>
      <source>Failed to translate active tool to OCL tool type.</source>
      <translation>アクティブなツールをOCLツールタイプに変換できませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2727"/>
      <source>OCL tool not available. Cannot determine is cutter has tilt available.</source>
      <translation>OCLツールが利用できません。傾斜付きカッターが利用可能かどうか判断できません。</translation>
    </message>
  </context>
  <context>
    <name>PathSurfaceSupport</name>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="95"/>
      <source>Shape appears to not be horizontal planar.</source>
      <translation>形状は水平平面ではないようです。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="116"/>
      <source>Cannot calculate the Center Of Mass.</source>
      <translation>重心を計算できません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="119"/>
      <source>Using Center of Boundbox instead.</source>
      <translation>代わりに、バウンディングボックスの中心を使用します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="484"/>
      <source>Face selection is unavailable for Rotational scans.</source>
      <translation>回転スキャンでは面の選択はできません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="486"/>
      <source>Ignoring selected faces.</source>
      <translation>選択面を無視します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="583"/>
      <source>Failed to pre-process base as a whole.</source>
      <translation>ベース全体の前処理に失敗しました。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2373"/>
      <source>Failed to identify a horizontal cross-section for Face</source>
      <translation>面の水平断面を特定できませんでした</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/SurfaceSupport.py" line="2605"/>
      <source>Diameter dimension missing from ToolBit shape.</source>
      <translation>ツールビットシェイプにない直径寸法</translation>
    </message>
  </context>
  <context>
    <name>PathVcarve</name>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="734"/>
      <source>The Job Base Object has no engraveable element. Engraving operation will produce no output.</source>
      <translation>ジョブベースオブジェクトに彫刻要素がありません。彫刻工程は何も出力しません。</translation>
    </message>
  </context>
  <context>
    <name>path_waterline</name>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="43"/>
      <source>This operation requires OpenCamLib to be installed.</source>
      <translation>この工程ではOpenCamLibをインストールする必要があります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="97"/>
      <source>OCL Dropcutter</source>
      <translation>OCLドロップカッター</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="98"/>
      <source>OCL Adaptive</source>
      <translation>OCL適応型</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="99"/>
      <source>Experimental</source>
      <translation>実験的機能</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="102"/>
      <source>BaseBoundBox</source>
      <translation>ベースバウンディングボックス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="103"/>
      <source>Stock</source>
      <translation>ストック</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="106"/>
      <source>CenterOfMass</source>
      <translation>重心</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="107"/>
      <source>CenterOfBoundBox</source>
      <translation>境界ボックスの中心</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="108"/>
      <source>XminYmin</source>
      <translation>XminYmin</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="109"/>
      <source>Custom</source>
      <translation>カスタム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="112"/>
      <source>Off</source>
      <translation>オフ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="113"/>
      <location filename="../../../Path/Op/Waterline.py" line="126"/>
      <source>Circular</source>
      <translation>円形</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="114"/>
      <location filename="../../../Path/Op/Waterline.py" line="127"/>
      <source>CircularZigZag</source>
      <translation>円形ジグザグ線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="115"/>
      <location filename="../../../Path/Op/Waterline.py" line="128"/>
      <source>Line</source>
      <translation>線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="116"/>
      <location filename="../../../Path/Op/Waterline.py" line="129"/>
      <source>Offset</source>
      <translation>オフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="117"/>
      <location filename="../../../Path/Op/Waterline.py" line="130"/>
      <source>Spiral</source>
      <translation>渦巻</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="118"/>
      <location filename="../../../Path/Op/Waterline.py" line="131"/>
      <source>ZigZag</source>
      <translation>ジグザグ線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="121"/>
      <source>Conventional</source>
      <translation>従来型</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="122"/>
      <source>Climb</source>
      <translation>クライム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="125"/>
      <source>None</source>
      <translation>なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="134"/>
      <source>Collectively</source>
      <translation>総合</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="135"/>
      <source>Individually</source>
      <translation>個別</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="138"/>
      <source>Single-pass</source>
      <translation>単一パス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="139"/>
      <source>Multi-pass</source>
      <translation>マルチパス</translation>
    </message>
  </context>
  <context>
    <name>PathWaterline</name>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="189"/>
      <source>New property added to</source>
      <translation>追加される新規プロパティ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="191"/>
      <source>Check default value(s).</source>
      <translation>デフォルト値をチェック</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="511"/>
      <source>The GeometryTolerance for this Job is 0.0.</source>
      <translation>このジョブの幾何公差は0.0です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="512"/>
      <source>Initializing LinearDeflection to 0.0001 mm.</source>
      <translation>直線偏差を0.0001mmに初期化</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="667"/>
      <location filename="../../../Path/Op/Waterline.py" line="675"/>
      <source>Sample interval limits are 0.0001 to 25.4 millimeters.</source>
      <translation>サンプル間隔制限は0.0001~25.4ミリメートルです。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="685"/>
      <location filename="../../../Path/Op/Waterline.py" line="693"/>
      <source>Min Sample interval limits are 0.0001 to 25.4 millimeters.</source>
      <translation>最小サンプル間隔の制限範囲は0.0001~25.4ミリメートルです。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="700"/>
      <source>Cut pattern angle limits are +-360 degrees.</source>
      <translation>切削パターン角度制限は+- 360度です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="705"/>
      <source>Cut pattern angle limits are +- 360 degrees.</source>
      <translation>切削パターン角度制限は+- 360度です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="721"/>
      <source>AvoidLastX_Faces: Only zero or positive values permitted.</source>
      <translation>AvoidLastX_Faces: ゼロまたは正の値のみが許可されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="729"/>
      <source>AvoidLastX_Faces: Avoid last X faces count limited to 100.</source>
      <translation>AvoidLastX_Faces: 最後の X 面を回避する数は 100 に制限されています。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="804"/>
      <source>No JOB</source>
      <translation>ジョブがありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="829"/>
      <source>Canceling Waterline operation. Error creating OCL cutter.</source>
      <translation>ウォーターライン工程をキャンセルしています。OCLカッターの作成中にエラーが発生しました。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="1046"/>
      <source>operation time is</source>
      <translation>工程時間:</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="1289"/>
      <source>The toolpath has exceeded the stock bounding box limits. Consider using a Boundary Dressup.</source>
      <translation>ツールパスが素材の境界ボックスを超えています。境界ドレスアップの使用を検討してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="1416"/>
      <source>Step Down above model. Skipping height : </source>
      <translation>モデルよりもステップダウンします。スキップ高さ: </translation>
    </message>
  </context>
  <context>
    <name>PathOp</name>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="49"/>
      <source>Make False, to prevent operation from generating code</source>
      <translation>生成されたコードの工程を止めるにはFalseにします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="215"/>
      <source>Operation Deleted</source>
      <translation>オペレーションが削除されました</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="320"/>
      <source>Edit</source>
      <translation>編集</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="324"/>
      <source>Set Work Plane from Face</source>
      <translation>面から作業平面を設定</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="351"/>
      <source>Select a planar face to set a work plane from.</source>
      <translation>作業平面を設定する平面を選択します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="365"/>
      <source>Set %s to work plane %s</source>
      <translation>%sを作業平面%sに設定します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="378"/>
      <source>Click on a planar face to set the work plane for %s</source>
      <translation>平面をクリックして、%sの作業平面を設定します</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="402"/>
      <source>u26a0 Deprecated: {}</source>
      <translation>u26a0 非推奨:{}</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="853"/>
      <source>Base Geometry</source>
      <translation>ベースジオメトリ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="973"/>
      <source>Multiple operations are labeled as</source>
      <translation>複数の工程が以下のようにラベル付けされています:</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1047"/>
      <source>Base Location</source>
      <translation>ベース位置</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1275"/>
      <source>Heights</source>
      <translation>高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1438"/>
      <source>Tool Controller</source>
      <translation>ツールコントローラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1192"/>
      <source>FinalDepth cannot be modified for this operation.
If it is necessary to set the FinalDepth manually please select a different operation.</source>
      <translation>この操作のためにFinalDepthを変更することができません。
FinalDepthを手動で設定する必要がある場合は別の操作を選択してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1475"/>
      <source>Diameters</source>
      <translation>直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1507"/>
      <source>AreaOp Operation</source>
      <translation>AreaOp工程</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1574"/>
      <source>Operation</source>
      <translation>工程</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1670"/>
      <source>Uncreate AreaOp Operation</source>
      <translation>AreaOp工程を破棄</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1885"/>
      <source>No suitable tool controller found.
Aborting op creation</source>
      <translation>適切なツールコントローラーが見つかりませんでした。
工程作成を中止しています。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1889"/>
      <source>No tool controller, aborting op creation</source>
      <translation>ツールコントローラーがないため、工程作成を中断しています</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="75"/>
      <source>{} has been deleted and no longer generates a toolpath. It is replaced by {}.</source>
      <translation>{}は削除され、ツールパスは生成されなくなりました。{}に置き換えられます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="81"/>
      <source>{} is deprecated and will be deleted in the next release. It is replaced by {}. Existing operations still work, but new ones cannot be created.</source>
      <translation>{}は非推奨であり、次のリリースで削除される予定です。{}に置き換えられます。既存のオペレーションは引き続き機能しますが、新しいオペレーションを作成することはできません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="86"/>
      <source>{} is deprecated and will be hidden in the next release. It is replaced by {}.</source>
      <translation>{}は非推奨となり、次のリリースでは非表示になります。{}に置き換えられます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1585"/>
      <source>This operation has been deleted and no longer generates a toolpath.</source>
      <translation>このオペレーションは削除され、ツールパスは生成されなくなりました。</translation>
    </message>
  </context>
  <context>
    <name>PathArray</name>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="300"/>
      <source>No base objects for PathArray.</source>
      <translation>PathArray用のベースオブジェクトがありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="217"/>
      <source>Base is empty or an invalid object.</source>
      <translation>ベースが空、または無効なオブジェクトです。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="405"/>
      <source>Arrays of toolpaths having different tool controllers or tool controller not selected.</source>
      <translation>異なる工具コントローラーを持つツールパスの配列、または工具コントローラーが選択されていません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="414"/>
      <source>Arrays not compatible with coolant modes.</source>
      <translation>配列は冷却モードと併用できません。</translation>
    </message>
  </context>
  <context>
    <name>PathGui</name>
    <message>
      <location filename="../../../Path/Base/Util.py" line="58"/>
      <source>%s has no property %s (%s)</source>
      <translation>%s にはプロパティ %s (%s) がありません</translation>
    </message>
  </context>
  <context>
    <name>PathCustom</name>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="64"/>
      <source>Text</source>
      <translation>テキスト</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="65"/>
      <source>File</source>
      <translation>ファイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="189"/>
      <source>Can not parse expression from line %s: %s</source>
      <translation>%s行の式を解析できません:%s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="228"/>
      <source>Pass Custom G-code through Post Processor should be enabled for legacy post processor</source>
      <translation>従来のポストプロセッサに対してカスタム G コードをポストプロセッサに渡すを有効にする必要があります</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="245"/>
      <source>Total invalid lines in Custom G-code: %s</source>
      <translation>カスタム G コード内の無効な行の合計:%s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="249"/>
      <source>Check lines: %s</source>
      <translation>チェック行:%s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Custom.py" line="235"/>
      <source>Custom file %s could not be found.</source>
      <translation>カスタムファイル %s が見つかりませんでした。</translation>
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
      <translation>CAM</translation>
    </message>
  </context>
  <context>
    <name>CAM_EngraveTools</name>
    <message>
      <location filename="../../../InitGui.py" line="197"/>
      <source>Engraving Operations</source>
      <translation>彫刻工程</translation>
    </message>
  </context>
  <context>
    <name>CAM_3dTools</name>
    <message>
      <location filename="../../../InitGui.py" line="262"/>
      <source>3D Operations</source>
      <translation>3D工程</translation>
    </message>
  </context>
  <context>
    <name>CAM_SelectLoop</name>
    <message>
      <location filename="../../../PathCommands.py" line="51"/>
      <source>Finish Selecting Loop</source>
      <translation>ループ選択を終了</translation>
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
      <translation>ループを形成するエッジまたは面の選択を完了します。
説明した順序で動作しますが、修飾キーによって強制することもできます。

顔の選択:
    垂直面: 壁を形成するループ面を検索します。
        または同じ中心高さの垂直面(SHIFT)。
    水平方向の面: 面の内側のエッジを検索 (CTRL)、
        顔の外側のエッジ (CTRL + ALT)
        または同じ高さの水平面(SHIFT)。
    それ以外の場合は、面のすべてのエッジを選択します (ALT)。

エッジの選択:
    一つのエッジ: 水平面内のループ エッジを検索します。
    二つのエッジ: 形状または接線エッジのワイヤ内のループ エッジを検索します(CTRL)。
    それ以外の場合は、選択したエッジを含む水平ワイヤを検索します (ALT)。

サブ選択なし:
    モデルのすべてのエッジ、面 (ALT)、または頂点 (CTRL) を選択します。</translation>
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
      <translation>スタイル</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="26"/>
      <source>Lead In</source>
      <translation>リードイン</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="70"/>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="156"/>
      <source>Angle</source>
      <translation>角度</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="60"/>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="146"/>
      <source>Radius/length</source>
      <translation>半径/長さ</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="80"/>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="166"/>
      <source>Extend</source>
      <translation>延長</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="90"/>
      <source>Offset Entrance Location</source>
      <translation>入口位置をオフセット</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="100"/>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="186"/>
      <source>Invert Direction</source>
      <translation>方向を反転</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="112"/>
      <source>Lead Out</source>
      <translation>リードアウト</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="176"/>
      <source>Offset Exit Location</source>
      <translation>出口位置をオフセット</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="209"/>
      <source>Rapid plunge</source>
      <translation>高速プランジ加工</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="216"/>
      <source>Retract Threshold</source>
      <translation>引き上げのしきい値</translation>
    </message>
    <message>
      <location filename="../panels/DressUpLeadInOutEdit.ui" line="206"/>
      <source>Plunge at rapid speed</source>
      <translation>高速度でのプランジ加工</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="51"/>
      <source>Arc</source>
      <translation>円弧</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="831"/>
      <source>Lead In/Out</source>
      <translation>進入</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="52"/>
      <source>Line</source>
      <translation>直線</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="53"/>
      <source>Perpendicular</source>
      <translation>直交する|鉛直な</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="54"/>
      <source>Tangent</source>
      <translation>正接</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="56"/>
      <source>Arc3d</source>
      <translation>三次元円弧</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="57"/>
      <source>ArcZ</source>
      <translation>アークZ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="58"/>
      <source>ArcZFollow</source>
      <translation>ArcZフォロー</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="59"/>
      <source>Helix</source>
      <translation>螺旋</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="60"/>
      <source>Line3d</source>
      <translation>三次元直線</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="61"/>
      <source>LineZ</source>
      <translation>ラインZ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="62"/>
      <source>LineZFollow</source>
      <translation>LineZフォロー</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="63"/>
      <source>No Retract</source>
      <translation>引き上げなし</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="64"/>
      <source>Vertical</source>
      <translation>垂直方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="556"/>
      <source>Can not get parameters from base operation and path</source>
      <translation>基本操作とパスからパラメータを取得できません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="835"/>
      <source>Creates entry and exit motions for a selected path</source>
      <translation>選択したパスの入口と出口のモーションを作成します</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="866"/>
      <source>The selected object is not a path</source>
      <translation>選択されたオブジェクトはパスではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/LeadInOut.py" line="871"/>
      <source>Select a profile object</source>
      <translation>プロファイルオブジェクトを選択してください。</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupPathBoundary</name>
    <message>
      <location filename="../../../Path/Dressup/Boundary.py" line="415"/>
      <source>The selected object is not a path</source>
      <translation>選択されたオブジェクトはパスではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary.py" line="267"/>
      <source>Boundary</source>
      <translation>境界</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary.py" line="271"/>
      <source>Creates a boundary dress-up from a selected toolpath</source>
      <translation>選択したツールパスから境界ドレスアップを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupTag</name>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="1295"/>
      <source>Cannot insert holding tags for this path - select a profile path</source>
      <translation>このパスには保持タグを挿入できません - プロファイルパスを選択してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="1344"/>
      <source>The selected object is not a path</source>
      <translation>選択されたオブジェクトはパスではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Tags.py" line="1348"/>
      <source>Select a profile object</source>
      <translation>プロファイルオブジェクトを選択してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/TagPreferences.py" line="83"/>
      <source>Holding Tag</source>
      <translation>保持タグ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Tags.py" line="580"/>
      <source>Tag</source>
      <translation>タグ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Tags.py" line="583"/>
      <source>Creates a tag dress-up object from a selected toolpath</source>
      <translation>選択したツールパスからタグ・ドレスアップ・オブジェクトを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupAxisMap</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="284"/>
      <source>Axis Map</source>
      <translation>軸のマッピング</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/AxisMap.py" line="286"/>
      <source>Remaps one axis to another</source>
      <translation>1つの軸を別の軸へ再マップ</translation>
    </message>
  </context>
  <context>
    <name>CAM_Dressup</name>
    <message>
      <location filename="../../../Path/Dressup/Utils.py" line="38"/>
      <source>Select one toolpath object
</source>
      <translation>ツールパスオブジェクトを 一つ選択します
</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Utils.py" line="44"/>
      <source>The selected object is not a toolpath
</source>
      <translation>選択されたオブジェクトはツールパスではありません
</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Utils.py" line="50"/>
      <source>The selected object is not an operation or dressup
</source>
      <translation>選択したオブジェクトは加工工程またはドレスアップではありません
</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupDogbone</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/DogboneII.py" line="332"/>
      <source>Dogbone</source>
      <translation>ドッグボーン</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/DogboneII.py" line="336"/>
      <source>Creates a dogbone dress-up object from a selected toolpath</source>
      <translation>選択したツールパスからドッグボーン・ドレスアップ・オブジェクトを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupDragKnife</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="599"/>
      <source>Drag Knife</source>
      <translation>ドラッグナイフ</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Dragknife.py" line="603"/>
      <source>Modifies a toolpath to add dragknife corner actions</source>
      <translation>ドラッグナイフのコーナーアクションを追加するためにツールパスを変更</translation>
    </message>
  </context>
  <context>
    <name>CAM_PreferencesPathDressup</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Preferences.py" line="40"/>
      <source>Dressups</source>
      <translation>ドレスアップ</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupRampEntry</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="126"/>
      <source>RampMethod1</source>
      <translation>ランプ方式一</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="127"/>
      <source>RampMethod2</source>
      <translation>ランプ方式二</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="128"/>
      <source>RampMethod3</source>
      <translation>ランプ方式三</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="129"/>
      <source>RampMethod4</source>
      <translation>ランプ方式四</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="327"/>
      <source>The selected object is not a path</source>
      <translation>選択されたオブジェクトはパスではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="332"/>
      <source>Select a profile object</source>
      <translation>プロファイルオブジェクトを選択してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="125"/>
      <source>Helix</source>
      <translation>螺旋</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="293"/>
      <source>Ramp Entry</source>
      <translation>ランプ入口</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/RampEntry.py" line="297"/>
      <source>Creates a ramp entry dress-up object from a selected toolpath</source>
      <translation>選択したツールパスに傾斜進入のドレスアップを作成します</translation>
    </message>
  </context>
  <context>
    <name>CAM_Probe</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="350"/>
      <source>Select Probe Point File</source>
      <translation>プローブ点ファイルを選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="352"/>
      <source>All Files (*)</source>
      <translation>全てのファイル (*)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="114"/>
      <source>All Files (*.*)</source>
      <translation>全てのファイル (*.*)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="112"/>
      <source>Select Output File</source>
      <translation>出力ファイルを選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="126"/>
      <source>Probe</source>
      <translation>プローブ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="127"/>
      <source>Create a Probing Grid from a job stock</source>
      <translation>ジョブストックからプローブ格子を作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupZCorrect</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="115"/>
      <source>Probe file not found: %s</source>
      <translation>プローブ ファイルが見つかりません:%s</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="141"/>
      <source>Skipped non-data lines in file: %s (lines %s)</source>
      <translation>ファイル内のスキップされた非データ行:%s(行%s)</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="148"/>
      <source>Not enough points (%s) got from file: %s</source>
      <translation>ファイルから取得したポイント (%s) が足りません:%s</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="182"/>
      <source>Failed to create surface from probe data: %s</source>
      <translation>プローブ データからのサーフェスの作成に失敗しました:%s</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="210"/>
      <source>Z correction needs a work plane parallel to the table; path left unchanged</source>
      <translation>Z 補正にはテーブルに平行な作業面が必要です。変更されないままのパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="263"/>
      <source>Path point %s is outside of the probe area %s, %s</source>
      <translation>パス ポイント%sはプローブ領域%s、%sの外にあります</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="413"/>
      <source>Z Depth Correction</source>
      <translation>Z深さ補正</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/ZCorrect.py" line="417"/>
      <source>Corrects Z depth using a probe map</source>
      <translation>プローブマップを使用してZ深さを修正</translation>
    </message>
  </context>
  <context>
    <name>CAM_Job</name>
    <message>
      <location filename="../../../Path/Main/Job.py" line="452"/>
      <source>Fixture</source>
      <translation>治具</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="453"/>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="157"/>
      <source>Tool</source>
      <translation>ツール</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="454"/>
      <source>Operation</source>
      <translation>工程</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="457"/>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="63"/>
      <source>2D</source>
      <translation>2D</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="458"/>
      <source>2.5D</source>
      <translation>2.5D</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="459"/>
      <source>Lathe</source>
      <translation>旋盤</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Job.py" line="460"/>
      <source>Multiaxis</source>
      <translation>多軸</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="368"/>
      <source>Edit</source>
      <translation>編集</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="372"/>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="346"/>
      <source>Update Tools from Library</source>
      <translation>ライブラリからツールを更新</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="388"/>
      <source>Assign Stock Material</source>
      <translation>ストック材料を割り当て</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="693"/>
      <source>Stock not a cylinder!</source>
      <translation>ストックが円筒ではありません！</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="929"/>
      <source>(none assigned)</source>
      <translation>(何も割り当てられていません)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1222"/>
      <source>Select Output File</source>
      <translation>出力ファイルを選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1224"/>
      <source>All Files (*)</source>
      <translation>全てのファイル (*)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1361"/>
      <source>Tool Number In Use</source>
      <translation>使用中のツール番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1362"/>
      <source>Tool number {} is already used by {}.</source>
      <translation>ツール番号 {} は既に {} で使用されています。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1664"/>
      <source>The models did not move together, so the operations&apos; points and heights were left where they were. Check them.</source>
      <translation>モデルは一緒に移動しなかったため、操作&apos;の点と高さはそのまま残されました。チェックしてください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2121"/>
      <source>Add one.</source>
      <translation>一つ追加します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1755"/>
      <source>Unsupported stock object %s</source>
      <translation>サポートされていないストックオブジェクト %s</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1771"/>
      <source>Unsupported stock type %s (%d)</source>
      <translation>サポートされていないストックタイプ %s (%d)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1854"/>
      <source>Model Selection</source>
      <translation>モデル選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1909"/>
      <source>Taking {model} out of the Job unlinks what is made from it: the base geometry of {ops} operations, the attachments of {planes} work planes and {others} other links. They are linked again if {model} is added back to this Job.

Take it out?</source>
      <translation>{model}をジョブから取り出すと、そこから作成されたもののリンクが解除されます。つまり、{ops}操作の基本ジオメトリ、{planes}作業平面のアタッチメント、および{others}のその他のリンクです。{model}がこのジョブに再度追加されると、それらは再びリンクされます。

取り出しますか？</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="1912"/>
      <source>Take the model out</source>
      <translation>模型を取り出して</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2120"/>
      <source>Warning</source>
      <translation>警告</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2122"/>
      <source>Ok</source>
      <translation>OK</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2124"/>
      <source>Add</source>
      <translation>追加</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2135"/>
      <source>This job has no base model.</source>
      <translation>このジョブにはベースモデルがありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Job.py" line="2142"/>
      <source>This job has no tool.</source>
      <translation>このジョブにはツールがありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="62"/>
      <source>Solids</source>
      <translation>ソリッド</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="64"/>
      <source>Jobs</source>
      <translation>ジョブ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="277"/>
      <source>Model</source>
      <translation>モデル</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="278"/>
      <source>Count</source>
      <translation>総数</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="131"/>
      <source>Velocity expressed per minute (recommended for G-code)</source>
      <translation>一分あたりの速度を表します (G コードに推奨)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="137"/>
      <source>Velocity expressed per second. Unsafe for G-code feed rates.</source>
      <translation>速度を秒単位で表します。Gコードの送り速度には安全に使用できません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="391"/>
      <source>(none)</source>
      <translation>(なし)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="485"/>
      <source>Base -/+ %.2f/%.2f %.2f/%.2f %.2f/%.2f</source>
      <translation>ベース -/+%.2f/%.2f%.2f/%.2f%.2f/%.2f</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="495"/>
      <source>Box: %.2f x %.2f x %.2f</source>
      <translation>ボックス：%.2f × %.2f × %.2f</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="510"/>
      <source>Unsupported stock type</source>
      <translation>サポートされていないストックタイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobCmd.py" line="57"/>
      <source>New Job</source>
      <translation>新しいジョブ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobCmd.py" line="59"/>
      <source>Creates a CAM job</source>
      <translation>CAMジョブを作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="58"/>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="78"/>
      <source>Presets</source>
      <translation>プリセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="60"/>
      <source>Geometry</source>
      <translation>ジオメトリ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="120"/>
      <source>Tool Updates Available</source>
      <translation>利用可能なツールのアップデート</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="144"/>
      <source>&apos;{}&apos; has tools that differ from the library (newer presets, changed dimensions - e.g. a regrind - or both). Updating replaces the whole tool with the current library version and recomputes the document - expand a row to review before applying.</source>
      <translation>&apos;{}&apos;には、ライブラリとは異なるツール (新しいプリセット、変更された寸法 - 例: リグラインド、またはその両方) が含まれています。更新すると、ツール全体が現在のライブラリ バージョンに置き換えられ、ドキュメントが再計算されます。適用する前に行を展開して確認してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="155"/>
      <source>Job</source>
      <translation>ジョブ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="156"/>
      <source>Tool #</source>
      <translation>ツール番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="158"/>
      <source>Changes</source>
      <translation>変更点</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="206"/>
      <source>Select all</source>
      <translation>すべて選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="225"/>
      <source>Update</source>
      <translation>更新</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/UpdateDocumentToolsDlg.py" line="347"/>
      <source>This job has no tool updates available.</source>
      <translation>このジョブには更新可能なツールがありません。</translation>
    </message>
  </context>
  <context>
    <name>CAM_Fixture</name>
    <message>
      <location filename="../../../Path/Main/Gui/Fixture.py" line="154"/>
      <source>Fixture</source>
      <translation>治具</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Fixture.py" line="155"/>
      <source>Creates a fixture offset</source>
      <translation>治具オフセットを作成</translation>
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
      <translation>生</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="130"/>
      <source>Raw shows the commands exactly as the operation stored them: no rounding, no unit conversion, and no Placement applied. An operation on a work plane stores its path in the plane&apos;s own frame.</source>
      <translation>Raw では、操作で保存されたとおりにコマンドが表示されます。丸めも単位変換も、配置も適用されません。作業平面上の操作は、そのパスを平面&apos;の独自のフレームに保存します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="137"/>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="184"/>
      <source>Show tool: %s</source>
      <translation>ツールを表示:%s</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="143"/>
      <source>Show tool shape
G-code under the cursor defines tool shape placement</source>
      <translation>工具形状を表示
カーソルの下の G コードはツール形状の配置を定義します</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="326"/>
      <source>&lt;b&gt;Caution&lt;/b&gt;: This windows shows commands generated by operation.&lt;br&gt;The final G-code will be created by post processor.&lt;br&gt;&lt;b&gt;Current units&lt;/b&gt;: %slength - &lt;b&gt;%s&lt;/b&gt;, feed - &lt;b&gt;%s/%s&lt;/b&gt;.</source>
      <translation>&lt;b&gt;注意&lt;/b&gt;: このウィンドウは、操作によって生成されたコマンドを表示します。&lt;br&gt;最終的な G コードはポストプロセッサによって作成されます。&lt;br&gt;&lt;b&gt;現在の単位&lt;/b&gt;:%s長さ -&lt;b&gt;%s&lt;/b&gt;、フィード -&lt;b&gt;%s/%s&lt;/b&gt;。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="339"/>
      <source>&lt;br&gt;&lt;b&gt;Raw&lt;/b&gt;: as stored, in the operation&apos;s own frame; the frame&apos;s origin (%.3f, %.3f, %.3f) and rotation are not applied.</source>
      <translation>&lt;br&gt;&lt;b&gt;生の&lt;/b&gt;: オペレーション&apos;の独自のフレームで保存されたもの。フレーム&apos;の原点 (%.3f、%.3f、%.3f) と回転は適用されません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="368"/>
      <source>Inspect Toolpath</source>
      <translation>ツールパスを検査</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="372"/>
      <source>Inspects the contents of a toolpath object</source>
      <translation>ツールパスオブジェクトの内容を検査</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="387"/>
      <location filename="../../../Path/Main/Gui/Inspect.py" line="392"/>
      <source>Select exactly one path object</source>
      <translation>パスオブジェクトを1つだけ選択</translation>
    </message>
  </context>
  <context>
    <name>CAM_ExportTemplate</name>
    <message>
      <location filename="../../../Path/Main/Gui/JobCmd.py" line="101"/>
      <source>Export Template</source>
      <translation>テンプレートをエクスポート</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/JobCmd.py" line="105"/>
      <source>Exports the CAM job as a template to be used for other jobs</source>
      <translation>CAMジョブを他のジョブで使用するテンプレートとしてエクスポート</translation>
    </message>
  </context>
  <context>
    <name>CAM_Job:</name>
    <message>
      <location filename="../../../Path/Main/Gui/JobDlg.py" line="501"/>
      <source>Cylinder: %.2f x %.2f</source>
      <translation>円筒: %.2f x %.2f</translation>
    </message>
  </context>
  <context>
    <name>CAM_Sanity</name>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="104"/>
      <source>Table of Contents</source>
      <translation>目次</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="92"/>
      <source>Part Information</source>
      <translation>パーツ情報</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="97"/>
      <source>Run Summary</source>
      <translation>実行の概要</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="96"/>
      <source>Rough Stock</source>
      <translation>粗加工用素材</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="106"/>
      <source>Tool Data</source>
      <translation>工具データ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="76"/>
      <source>Fixtures</source>
      <translation>治具</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="100"/>
      <source>Squawks</source>
      <translation>鳴く</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="118"/>
      <source>Job Type</source>
      <translation>ジョブタイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="121"/>
      <source>Customer</source>
      <translation>顧客</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="88"/>
      <source>Operation</source>
      <translation>工程</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="115"/>
      <source>Cycle Time</source>
      <translation>サイクルタイム</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="107"/>
      <source>Tool Number</source>
      <translation>ツール番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="72"/>
      <source>Description</source>
      <translation>説明</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="84"/>
      <source>Manufacturer</source>
      <translation>メーカー</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="91"/>
      <source>Output (G-code)</source>
      <translation>出力 (Gコード)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="93"/>
      <source>Part Number</source>
      <translation>パーツ番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="103"/>
      <source>Surface Speed HSS</source>
      <translation>表面速度 ハイス鋼</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="108"/>
      <source>URL</source>
      <translation>URL</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="80"/>
      <source>Inspection Notes</source>
      <translation>検査ノート</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="105"/>
      <source>Tool Controller</source>
      <translation>ツールコントローラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="74"/>
      <source>Feed Rate</source>
      <translation>送り速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="99"/>
      <source>Spindle Speed</source>
      <translation>回転速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="98"/>
      <source>Tool Shape</source>
      <translation>ツール形状</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="73"/>
      <source>Tool Diameter</source>
      <translation>ツールの直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="79"/>
      <source>Setup Report for CAM Job</source>
      <translation>CAMジョブの設定レポート</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="102"/>
      <source>Surface Speed Carbide</source>
      <translation>表面速度 カーバイド</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="109"/>
      <source>X Size</source>
      <translation>X サイズ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="110"/>
      <source>Y Size</source>
      <translation>Y サイズ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="111"/>
      <source>Z Size</source>
      <translation>Z サイズ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="112"/>
      <source>Minimum Z</source>
      <translation>最小 Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="113"/>
      <source>Maximum Z</source>
      <translation>最大 Z</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="114"/>
      <source>Coolant Mode</source>
      <translation>冷却モード</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="116"/>
      <source>Part</source>
      <translation>部品</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="117"/>
      <source>Sequence</source>
      <translation>シーケンス</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="119"/>
      <source>CAD File</source>
      <translation>CADファイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="120"/>
      <source>Last Save</source>
      <translation>最後の保存</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="85"/>
      <source>Material</source>
      <translation>マテリアル</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="87"/>
      <source>Work Offsets</source>
      <translation>ワークのオフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="90"/>
      <source>Order By</source>
      <translation>並べ替え</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="71"/>
      <source>Part Datum</source>
      <translation>部品データム</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="78"/>
      <source>G-code File</source>
      <translation>Gコードファイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="81"/>
      <source>Last Post Process Date</source>
      <translation>最終ポスト処理の日付</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="101"/>
      <source>Stops</source>
      <translation>停止</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="95"/>
      <source>Programmer</source>
      <translation>プログラマー</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="83"/>
      <source>Machine</source>
      <translation>マシン</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="94"/>
      <source>Postprocessor</source>
      <translation>ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="77"/>
      <source>Post Processor Flags</source>
      <translation>ポストプロセッサーフラグ</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="75"/>
      <source>File Size (kB)</source>
      <translation>ファイルサイズ (kB)</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="82"/>
      <source>Line Count</source>
      <translation>行数</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="86"/>
      <source>Note</source>
      <translation>注記</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="89"/>
      <source>Operator</source>
      <translation>演算子</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/ReportGenerator.py" line="70"/>
      <source>Date</source>
      <translation>日時</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="280"/>
      <source>The Job&apos;s last post-processed file is missing</source>
      <translation>ジョブの最終ポスト処理ファイルが見つかりません</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="313"/>
      <source>Operation &apos;{}&apos; is missing from the output: {}</source>
      <translation>オペレーション&apos;{}&apos;が出力にありません:{}</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="321"/>
      <source>Operation &apos;{}&apos; is deprecated: {}</source>
      <translation>オペレーション&apos;{}&apos;は非推奨です:{}</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="459"/>
      <source>Tool number {} is a legacy tool. Legacy tools not 
                    supported by Path-Sanity</source>
      <translation>ツール番号{}は従来のツールです。従来のツールではない 
                    Path-Sanity によるサポート</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="471"/>
      <source>Tool number {} used by multiple tools</source>
      <translation>複数のツールで使用されるツール番号{}</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="505"/>
      <source>Toolbit Shape for TC: {} not found</source>
      <translation>TC のツールビット形状:{}が見つかりません</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="530"/>
      <source>Tool Controller &apos;{}&apos; has no feedrate</source>
      <translation>ツールコントローラー &apos;{}&apos; に送り速度がありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="542"/>
      <source>Tool Controller &apos;{}&apos; has no spindlespeed</source>
      <translation>ツールコントローラー &apos;{}&apos; に主軸速度がありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="568"/>
      <source>Tool Controller &apos;{}&apos; is not used</source>
      <translation>ツールコントローラー &apos;{}&apos; は使用されません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="733"/>
      <source>No operations found in job</source>
      <translation>ジョブに操作が見つかりません</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="743"/>
      <source>No model/base geometry found in job</source>
      <translation>ジョブ内にモデル/基準ジオメトリが見つかりません</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="430"/>
      <source>Consider Specifying the Stock Material</source>
      <translation>スットック材料指定を考慮</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="72"/>
      <source>output location {0} doesn&apos;t exist</source>
      <translation type="unfinished">output location {0} doesn&apos;t exist</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="207"/>
      <source>Document unit schema &apos;{}&apos; expresses velocity per second. Feed rates will not match what the G-code emits. Use a schema with velocity per minute.</source>
      <translation>ドキュメントの単位系&apos;{}&apos;は速度を秒単位で表します。そのままでは、送り速度とGコードへの出力が一致しません。速度を分単位で表す単位系を使用してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Sanity/Sanity.py" line="263"/>
      <source>The Job has not been post-processed</source>
      <translation>ジョブがポスト処理されていません</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="56"/>
      <source>Sanity Check</source>
      <translation>正常性チェック</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="58"/>
      <source>Checks the CAM job for common errors</source>
      <translation>CAMジョブの一般的なエラーを検査</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="155"/>
      <source>Quick Validate: No issues found.
</source>
      <translation>クイック検証: 問題は見つかりませんでした。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="158"/>
      <source>=== Quick Validation Results ===
</source>
      <translation>=== 簡単な検証結果 ===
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
      <translation>高</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SimulatorGL.py" line="316"/>
      <source>Low</source>
      <translation>低</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SimulatorGL.py" line="318"/>
      <source>Medium</source>
      <translation>中</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Simulator.py" line="628"/>
      <source>Legacy CAM Simulator</source>
      <translation>旧来のCAMシミュレーター</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/Simulator.py" line="630"/>
      <source>Simulates G-code on stock</source>
      <translation>ストックに対するGコードをシミュレート</translation>
    </message>
  </context>
  <context>
    <name>CAM_Adaptive</name>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1563"/>
      <source>Outside</source>
      <translation>外側</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1564"/>
      <source>Inside</source>
      <translation>内側</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1567"/>
      <source>Clearing</source>
      <translation>クリアリング</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="1568"/>
      <source>Profiling</source>
      <translation>プロファイリング</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Adaptive.py" line="221"/>
      <source>Adaptive</source>
      <translation>自動</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Adaptive.py" line="222"/>
      <source>Adaptive clearing and profiling</source>
      <translation>自動によるクリーニングとプロファイリング</translation>
    </message>
  </context>
  <context>
    <name>CAM_Operation</name>
    <message>
      <location filename="../../../Path/Op/Base.py" line="504"/>
      <source>None</source>
      <translation>なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="505"/>
      <source>Flood</source>
      <translation>フラッド</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="506"/>
      <source>Mist</source>
      <translation>ミスト</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1031"/>
      <source>No parent job found for operation</source>
      <translation>操作対象の親ジョブが見つかりません</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1037"/>
      <source>Parent job %s doesn&apos;t have a base object</source>
      <translation>親ジョブ%sにはベース オブジェクトがありません&apos;</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1181"/>
      <source>%s: Final depth is above start depth</source>
      <translation>%s: 最終深度が開始深度を超えています</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1190"/>
      <source>%s: Start depth is above safe height</source>
      <translation>%s: 開始深度が安全な高さを超えています</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1197"/>
      <source>%s: Safe height is above clearance height</source>
      <translation>%s: 安全な高さがクリアランス高さを超えています</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1528"/>
      <source>Base object %s.%s already in the list</source>
      <translation>ベースオブジェクト%s。%sはすでにリストにあります</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1538"/>
      <source>Base object %s.%s rejected by operation</source>
      <translation>ベースオブジェクト%s。%sは操作によって拒否されました</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="657"/>
      <source>Copy {0}…</source>
      <translation>コピー {0}…</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="658"/>
      <source>New tool controller…</source>
      <translation>新しいツールコントローラー…</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="709"/>
      <source>This tool controller is used by 1 other operation.</source>
      <translation>この工具コントローラーは他の 1 つの操作で使用されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="712"/>
      <source>This tool controller is used by {0} other operations.</source>
      <translation>このツールコントローラーは {0} の他の工程で使用されています。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1246"/>
      <source>None (Job XY)</source>
      <translation>なし (ジョブ XY)</translation>
    </message>
  </context>
  <context>
    <name>CAM</name>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1023"/>
      <source>%s: FinalDepth (%.3f) is outside the stock in this work plane (%.3f to %.3f). Heights and depths set before the work plane was assigned do not carry over - use Reset to defaults on the Heights page.</source>
      <translation>%s: FinalDepth (%.3f) は、この作業平面 (%.3fから%.3f) の素材の外にあります。作業面が割り当てられる前に設定された高さと深さは引き継がれません。[高さ]ページで[既定にリセット]を使用します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1370"/>
      <source>No Tool Controller is selected. We need a tool to build a Path.</source>
      <translation>ツールコントローラーが選択されていません。パスを構築するためのツールが必要です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Base.py" line="1388"/>
      <source>No Tool found or diameter is zero. We need a tool to build a Path.</source>
      <translation>ツールが見つからないか、直径がゼロです。パスを構築するためのツールが必要です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="688"/>
      <source>No Tool Controller selected.</source>
      <translation>ツールコントローラーが選択されていません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="691"/>
      <source>Tool Error</source>
      <translation>ツールエラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="703"/>
      <source>Tool Controller feedrates required to calculate the cycle time.</source>
      <translation>ツールコントローラーの送り速度ではサイクルタイムの計算が必要です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="706"/>
      <source>Tool Feedrate Error</source>
      <translation>ツール送り速度エラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="712"/>
      <source>Add Tool Controller Rapid Speeds on the SetupSheet for more accurate cycle times.</source>
      <translation>ツールコントローラーの高速速度をセットアップシートに追加し、サイクルタイムをより正確にします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Util.py" line="720"/>
      <source>Cycletime Error</source>
      <translation>サイクルタイムエラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="168"/>
      <source>Hole diameter may be inaccurate due to tessellation on face. Consider selecting hole edge.</source>
      <translation>穴の直径は面のテセレーションによって不正確になる可能性があります。穴の縁を選択することを検討してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/CircularHoleBase.py" line="203"/>
      <source>Feature %s.%s cannot be processed as a circular hole - please remove from Base geometry list.</source>
      <translation>フィーチャー %s.%s は丸穴として処理できません。ベースジオメトリーの一覧から削除してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="188"/>
      <source>Final depth set below ZMin of face(s) selected.</source>
      <translation>選択面のZMin以下に設定された最終深さ。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="318"/>
      <source>A planar adaptive start is unavailable. The non-planar will be attempted.</source>
      <translation>平面適応スタートは利用できません。非平面が試行されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="332"/>
      <location filename="../../../Path/Op/Pocket.py" line="357"/>
      <source>The non-planar adaptive start is also unavailable.</source>
      <translation>非平面アダプティブスタートも利用できません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="59"/>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="124"/>
      <location filename="../../../Path/Op/Gui/ThreadMilling.py" line="78"/>
      <source>No valid toolcontroller</source>
      <translation>有効なツールコントローラーがありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="128"/>
      <source>This operation requires a tool controller with a v-bit tool</source>
      <translation>この工程にはvビットツールを持つツールコントローラが必要です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Engrave.py" line="70"/>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="65"/>
      <source>Base shape %s already in the list</source>
      <translation>ベースシェイプ %s が既にリストにあります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="114"/>
      <source>Edit</source>
      <translation>編集</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_post.py" line="64"/>
      <source>Generic post processor</source>
      <translation>汎用ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Probe.py" line="63"/>
      <source>This operation requires a tool controller with a probe tool</source>
      <translation>この工程にはプローブツールを持つツールコントローラーが必要です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/ThreadMilling.py" line="82"/>
      <source>This operation requires a tool controller with a threadmilling tool</source>
      <translation>この工程にはねじフライス工具を持つツールコントローラーが必要です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/snapmaker_legacy_post.py" line="245"/>
      <source>Snapmaker post processor</source>
      <translation>Snapmaker ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/svg_post.py" line="49"/>
      <source>SVG post processor</source>
      <translation>SVG ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/serializers/camotics.py" line="85"/>
      <source>Camotics Tool Library</source>
      <translation>CAMoticsツールライブラリ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/serializers/fctl.py" line="43"/>
      <source>FreeCAD Tool Library</source>
      <translation>FreeCADツールライブラリ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/serializers/linuxcnc.py" line="43"/>
      <source>LinuxCNC Tool Table</source>
      <translation>LinuxCNCツールテーブル</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/drill.py" line="56"/>
      <source>Drill</source>
      <translation>ドリル</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/custom.py" line="44"/>
      <source>Unknown custom toolbit type</source>
      <translation>不明なカスタムツールビットのタイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/models/reamer.py" line="47"/>
      <source>{diameter} reamer, {cutting_edge_height} cutting edge</source>
      <translation>{diameter}リーマ、{cutting_edge_height}刃先</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/serializers/camotics.py" line="69"/>
      <source>Camotics Tool</source>
      <translation>CAMoticsツール</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/serializers/fctb.py" line="47"/>
      <source>FreeCAD Tool</source>
      <translation>FreeCADツール</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="86"/>
      <source>Toolbit</source>
      <translation>ツールビット</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="88"/>
      <source>Label:</source>
      <translation>ラベル:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="89"/>
      <source>Toolbit Type:</source>
      <translation>ツールビットタイプ:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="436"/>
      <source>Feeds &amp;&amp; Speeds</source>
      <translation>送りと速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="96"/>
      <source>Tool Number:</source>
      <translation>ツール番号:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/editor.py" line="101"/>
      <source>Properties</source>
      <translation>プロパティ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/browser.py" line="544"/>
      <source>Confirm Removal</source>
      <translation>削除を確認</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/browser.py" line="547"/>
      <source>Are you sure you want to remove the selected toolbit(s) from the library?</source>
      <translation>選択したツールビットをライブラリから削除してもよろしいですか？</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/browser.py" line="671"/>
      <source>All Tools</source>
      <translation>すべてのツール</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/typefilter.py" line="117"/>
      <source>All Toolbit Types</source>
      <translation>すべてのツールビットタイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="291"/>
      <source>All Toolbits</source>
      <translation>すべてのツールビット</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="386"/>
      <source>New Library</source>
      <translation>新しいライブラリ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="406"/>
      <source>Confirm Library Removal</source>
      <translation>ライブラリの削除を確認</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="411"/>
      <source>Are you sure you want to remove the library &apos;{0}&apos;?
This will not delete the toolbits contained within it.</source>
      <translation>本当にライブラリ &apos;{0}&apos; を削除しますか？
含まれるツールビットは削除されません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="471"/>
      <source>Failed to import library: {0} {1}</source>
      <translation type="unfinished">Failed to import library: {0} {1}</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="579"/>
      <source>Select a library first.</source>
      <translation>最初にライブラリを選択してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="641"/>
      <source>Failed to import toolbit from &apos;{0}&apos; to library &apos;{1}&apos;.</source>
      <translation type="unfinished">Failed to import toolbit from &apos;{0}&apos; to library &apos;{1}&apos;.</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="653"/>
      <source>Select a toolbit to export.</source>
      <translation>エクスポートするツールビットを選択してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="662"/>
      <source>Select only one toolbit to export.</source>
      <translation>エクスポートするツールビットを1つだけ選択してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="289"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="430"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="470"/>
      <source>Error</source>
      <translation>エラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="431"/>
      <source>Failed to delete library &apos;{0}&apos;: {1}</source>
      <translation>ライブラリ &apos;{0}&apos; の削除に失敗しました: {1}</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="510"/>
      <source>New Toolbit</source>
      <translation>新しいツールビット</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="543"/>
      <source>Error Creating Toolbit</source>
      <translation>ツールビットの作成エラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="578"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="638"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="652"/>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="661"/>
      <source>Warning</source>
      <translation>警告</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="279"/>
      <source>Missing Toolbit</source>
      <translation>ツールビットがありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="283"/>
      <source>This toolbit is missing from your local store. It may be a placeholder for a toolbit that was not found during library import.</source>
      <translation>このツールビットはローカル保存領域に存在しません。ライブラリのインポート中に見つからなかったツールビットの予約名の可能性があります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="290"/>
      <source>Failed to load toolbit: {0}</source>
      <translation type="unfinished">Failed to load toolbit: {0}</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="427"/>
      <source>Confirm Deletion</source>
      <translation>本当に削除</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/browser.py" line="431"/>
      <source>Are you sure you want to delete the selected toolbit(s)? This is not reversible. The toolbits will be removed from disk and from all libraries that contain them.</source>
      <translation>選択したツールビットを削除してもよろしいですか？　この操作は元に戻せません。 ツールビットはディスクとそれらを含むすべてのライブラリから削除されます。</translation>
    </message>
    <message>
      <location filename="../../../PathScripts/PathUtils.py" line="266"/>
      <source>Selected faces should be vertical</source>
      <translation>選択面は垂直である必要があります</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="106"/>
      <source>No Job found to add a work plane to.</source>
      <translation>作業平面を追加するジョブが見つかりません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="137"/>
      <source>Created %s at the Job origin. Select a planar face before the command to derive one from the model.</source>
      <translation>ジョブの起点に%sを作成しました。コマンドの前に平面を選択して、モデルから平面を導出します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="221"/>
      <source>CAM Export Gcode</source>
      <translation>CAM エクスポート Gコード</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="231"/>
      <source>Save With Changes</source>
      <translation>変更を加えて保存</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="238"/>
      <location filename="../../../Path/Post/Utils.py" line="241"/>
      <source>Save Without Changes</source>
      <translation>変更せずに保存</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="239"/>
      <source>Abort</source>
      <translation>中断</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="528"/>
      <source>File Extension</source>
      <extracomment>Scope assumed when a schema entry declares none.  Matches the historical behaviour of postprocessor-specific properties without a &quot;runtime&quot; key.</extracomment>
      <translation>ファイル拡張子</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="534"/>
      <source>Default file extension for output files (without the dot). Common extensions: nc, gcode, tap, ngc, sbp, etc.</source>
      <translation>出力ファイルの既定のファイル拡張子 (ドットなし)。一般的な拡張子: nc、gcode、tap、ngc、sbp など。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="540"/>
      <source>Tool Radius Compensation (G41/G42)</source>
      <translation>工具半径補正(G41/G42)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="546"/>
      <source>Enable if this postprocessor supports G41/G42 tool radius compensation commands. When enabled, the postprocessor can output cutter compensation codes.</source>
      <translation>このポストプロセッサが G41/G42 工具半径補正コマンドをサポートする場合に有効にします。有効にすると、ポストプロセッサはカッター補正コードを出力できます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="552"/>
      <source>Supported G-code Commands</source>
      <translation>サポートされているGコードコマンド</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="558"/>
      <source>List of G-code commands supported by this postprocessor (one per line). Commands not in this list will be filtered out or cause warnings.</source>
      <translation>このポストプロセッサーでサポートされているGコードコマンドのリスト（1行1コマンド）。このリストにないコマンドは除外されるか警告を引き起こします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="564"/>
      <source>Ignore G-code Commands</source>
      <translation>Gコードコマンドを無視</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="571"/>
      <source>List of G-code commands, tolerated but ignored by this post-processor (one per line). Commands in this list will be filtered out.</source>
      <translation>G コード コマンドのリスト。このポストプロセッサでは許容されますが無視されます (一行に 一つ)。このリスト内のコマンドはフィルターで除外されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="577"/>
      <source>Drill Cycles to Translate</source>
      <translation>変換するドリル サイクル</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="584"/>
      <source>List of drill cycle commands to translate to G0/G1 moves (one per line). Standard drill cycles: {&apos;, &apos;.join(Constants.EXPANDABLE_DRILL_CYCLES)}. Leave empty if postprocessor supports drill cycles natively.</source>
      <translation>G0/G1の移動指令に展開する穴あけサイクルの一覧（一行につき一つ）。標準の穴あけサイクル：{&apos;, &apos;.join(Constants.EXPANDABLE_DRILL_CYCLES)}。ポストプロセッサが穴あけサイクルに対応している場合は空欄にしてください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="590"/>
      <source>Preamble</source>
      <translation>前文</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="594"/>
      <source>G-code commands inserted at the start of the program after the header.</source>
      <translation>G コード コマンドは、プログラムの先頭のヘッダーの後に挿入されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="600"/>
      <source>Postamble</source>
      <translation>ポストアンブル</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="602"/>
      <source>G-code commands inserted at the end of the program.</source>
      <translation>プログラムの最後に挿入される G コード コマンド。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="608"/>
      <source>Safety Block</source>
      <translation>セーフティブロック</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="613"/>
      <source>Safety commands to reset machine to known safe condition (e.g., G40, G49, G80).</source>
      <translation>機械を既知の安全な状態にリセットするための安全コマンド (G40、G49、G80 など)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="619"/>
      <source>Pre-Job</source>
      <translation>プレジョブ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="621"/>
      <source>G-code commands inserted before each Job.</source>
      <translation>各ジョブの前に挿入される G コード コマンド。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="627"/>
      <source>Post-Job</source>
      <translation>就職後</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="629"/>
      <source>G-code commands inserted after each Job.</source>
      <translation>各ジョブの後に挿入される G コード コマンド。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="635"/>
      <source>Pre-Fixture</source>
      <translation>プレフィクスチャ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="637"/>
      <source>G-code commands inserted before fixture change.</source>
      <translation>フィクスチャ変更前に挿入された G コード コマンド。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="643"/>
      <source>Post-Fixture</source>
      <translation>ポストフィクスチャ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="645"/>
      <source>G-code commands inserted after fixture change.</source>
      <translation>フィクスチャ変更後に挿入された G コード コマンド。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="651"/>
      <source>Pre-Operation</source>
      <translation>手術前</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="653"/>
      <source>G-code commands inserted before each operation.</source>
      <translation>各操作の前に挿入される G コード コマンド。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="659"/>
      <source>Post-Operation</source>
      <translation>手術後</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="661"/>
      <source>G-code commands inserted after each operation.</source>
      <translation>各操作の後に挿入される G コード コマンド。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="667"/>
      <source>Pre-Tool Change</source>
      <translation>工具交換前</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="669"/>
      <source>G-code commands inserted before tool changes.</source>
      <translation>ツールを変更する前に G コード コマンドが挿入されました。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="675"/>
      <source>Post-Tool Change</source>
      <translation>工具交換後</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="680"/>
      <source>G-code to execute immediately after a tool change (M6), before the spindle is turned on. Use for a custom tool length offset routine, custom cutter compensation, or a return motion before the spindle starts.</source>
      <translation>工具交換直後 (M6)、主軸がオンになる前に実行する G コード。カスタム工具長オフセット ルーチン、カスタム カッター補正、またはスピンドル開始前の戻り動作に使用します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="686"/>
      <source>Tool Return after tool changes</source>
      <translation>工具交換後の工具復帰</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="691"/>
      <source>G-code to execute immediately after the spindle is turned on after a tool change.</source>
      <translation>工具交換後に主軸がオンになった直後に実行される G コード。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="697"/>
      <source>Pre-Rotary Move</source>
      <translation>回転前の移動</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="707"/>
      <source>G-code commands inserted before the rotary axes move: before a rotary positioning move, and before a tilted work plane is declared when the control positions the axes itself. Put the moves that bring the tool clear of the part here, in machine coordinates (for example G53 G0 Z0); an operation&apos;s clearance height is measured in its own work plane and says nothing about the tool while the table turns.</source>
      <translation>回転軸が移動する前、つまり回転位置決め移動の前、およびコントロールが軸自体を位置決めするときに傾斜した作業平面が宣言される前に、G コード コマンドが挿入されます。工具を部品から遠ざける移動をここに機械座標で入力します (例: G53 G0 Z0)。オペレーション&apos;のクリアランス高さは、それ自体の作業平面で測定され、テーブルが回転している間は工具については何も言われません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="713"/>
      <source>Post-Rotary Move</source>
      <translation>回転後の移動</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="719"/>
      <source>G-code commands inserted after the rotary axes have moved, and after a tilted work plane has been declared and aligned to.</source>
      <translation>回転軸が移動した後、傾斜した作業平面が宣言されて位置合わせされた後に挿入される G コード コマンド。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="725"/>
      <source>Tilted work plane: control positions the rotaries</source>
      <translation>傾斜した作業面: ロータリーの位置を制御します</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="731"/>
      <source>The plane command positions the rotary axes itself (G53.1, TURN). Off, the program commands them with a rotary move before declaring the plane.</source>
      <translation>平面コマンドは回転軸自体の位置を決めます (G53.1、TURN)。オフの場合、プログラムは飛行機を宣言する前に回転移動を命令します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="737"/>
      <source>Tilted work plane: declare</source>
      <translation>傾斜した作業平面: 宣言します</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="744"/>
      <source>The line that declares a tilted work plane, with {x} {y} {z} the plane&apos;s origin and {a1} {a2} {a3} the plane command&apos;s angles. Empty uses the plane command&apos;s own form.</source>
      <translation>傾斜した作業平面を宣言する行。{x}{y}{z}は平面&apos;の原点、{a1}{a2}{a3}は平面コマンド&apos;の角度を表します。 Empty は、平面コマンド&apos;独自の形式を使用します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="750"/>
      <source>Tilted work plane: align</source>
      <translation>傾斜した作業平面: 位置合わせ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="756"/>
      <source>The line that points the tool along a declared plane when the control positions the rotary axes itself. Empty uses the plane command&apos;s own form.</source>
      <translation>コントロールが回転軸自体を配置するときに、宣言された平面に沿ってツールを指す線。 Empty は、平面コマンド&apos;独自の形式を使用します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="762"/>
      <source>Tilted work plane: cancel</source>
      <translation>傾斜した作業平面: キャンセル</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="768"/>
      <source>The line that cancels a declared plane. Empty uses the plane command&apos;s own form.</source>
      <translation>宣言された飛行機をキャンセルする行。 Empty は、平面コマンド&apos;独自の形式を使用します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="774"/>
      <source>Show Pre-processing Dialogs</source>
      <translation>前処理ダイアログを表示する</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="780"/>
      <source>Show interactive dialogs during post-processing. Disable for automated operation or testing.</source>
      <translation>後処理中に対話型ダイアログを表示します。自動操作またはテストの場合は無効にします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="786"/>
      <source>Generated Parameter Order for GCode</source>
      <translation>GCode の生成されたパラメータの順序</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="788"/>
      <source>Generated Parameter Order for GCode for output</source>
      <translation>出力用の GCode の生成されたパラメーターの順序</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="794"/>
      <source>TLO after tool-change</source>
      <translation>工具交換後のTLO</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="799"/>
      <source>Output a G43 TLO after tool-change</source>
      <translation>工具交換後に G43 TLO を出力する</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="805"/>
      <source>Axis precision in output</source>
      <translation>出力の軸精度</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="810"/>
      <source>Decimals of precision for axis motion</source>
      <translation>軸の動きの精度の小数点</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="816"/>
      <source>Feedrate precision in output</source>
      <translation>出力での送り速度の精度</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="821"/>
      <source>Decimals of precision for feedrate (F)</source>
      <translation>送り速度の小数点以下の精度 (F)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="827"/>
      <source>Spindle-speed precision in output</source>
      <translation>出力の主軸速度精度</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="832"/>
      <source>Decimals of precision for spindle-speed</source>
      <translation>主軸速度の小数点以下の精度</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="838"/>
      <source>Output F parameter for G0 (rapid)</source>
      <translation>G0のFパラメータを出力（高速）</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="843"/>
      <source>Whether to output the F parameter for G0 (rapid moves)</source>
      <translation>G0（早送り）のFパラメータを出力するかどうか</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="851"/>
      <source>Output non-engaging moves at the no-engagement feed rate</source>
      <translation>非噛み合い送り速度で非噛み合い移動を出力します</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="856"/>
      <source>Certain G0&apos;s become G1 for operations that have &quot;No-Engagement Feedrate&quot;</source>
      <translation>特定の G0&apos;は、&quot;非係合送り速度&quot;の操作では G1 になります</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2332"/>
      <source>{op} is on a tilted work plane, and {machine} has no rotary axes to point the tool along it. Without rotary axes a work plane must be parallel to the table.</source>
      <translation>{op}は傾斜した作業平面上にあり、{machine}にはそれに沿って工具を向けるための回転軸がありません。回転軸がない場合、作業面はテーブルと平行でなければなりません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2334"/>
      <source>the Job</source>
      <translation>ジョブ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2353"/>
      <source>{op} is on a tilted work plane, and machine &apos;{machine}&apos; does not say how it handles rotation. Set its Rotation strategy in the Machine Editor: DWO for a control with dynamic work offsets, TWP for one with a tilted work plane command.</source>
      <translation>{op}は傾斜した作業平面上にあり、マシン&apos;{machine}&apos;は回転をどのように処理するかを示しません。マシン エディタで回転戦略を設定します。動的作業オフセットを持つコントロールの場合は DWO、傾斜した作業平面コマンドを持つコントロールの場合は TWP です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2363"/>
      <source>{op} is on a tilted work plane, and this post-processor cannot emit the {strategy} strategy machine &apos;{machine}&apos; declares.</source>
      <translation>{op}は傾斜した作業平面上にあり、このポストプロセッサは{strategy}戦略マシン&apos;{machine}&apos;宣言を発行できません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2526"/>
      <source>{op} is on work plane &apos;{plane}&apos;, which machine &apos;{machine}&apos; cannot index to: {reason}. Its rotary limits are {limits}.</source>
      <translation>{op}は作業平面&apos;{plane}&apos;上にありますが、このマシン&apos;{machine}&apos;は{reason}にインデックスを付けることができません。その回転限界は{limits}です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="2569"/>
      <source>Work plane &apos;{plane}&apos; names &apos;{fixture}&apos; as its fixture, which is not a work coordinate system (G54-G59.9, or G54.1 Pn).</source>
      <translation>作業平面&apos;{plane}&apos;は、治具として&apos;{fixture}&apos;という名前を付けますが、これはワーク座標系 (G54-G59.9、または G54.1 Pn) ではありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3711"/>
      <source>The rotary axes move between operations and the Pre-Rotary Move property of machine &apos;{machine}&apos; is empty. Put the moves that bring the tool clear of the part there, in machine coordinates (for example G53 G0 Z0).</source>
      <translation>回転軸は操作間で移動しますが、マシン&apos;{machine}&apos;の Pre-Rotary Move プロパティは空です。工具を部品から遠ざける移動を機械座標に入力します (例: G53 G0 Z0)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3731"/>
      <source>Machine &apos;{machine}&apos; uses the DWO rotation strategy and its Post-Rotary Move property is empty. The control has to be told to recompute the work offset after the rotary axes move: put that command there (G54.2 P1 on a Fanuc, or the call to a macro that does it).</source>
      <translation type="unfinished">Machine &apos;{machine}&apos; uses the DWO rotation strategy and its Post-Rotary Move property is empty. The control has to be told to recompute the work offset after the rotary axes move: put that command there (G54.2 P1 on a Fanuc, or the call to a macro that does it).</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3747"/>
      <source>Machine &apos;{machine}&apos; uses the post transform rotation strategy: the path is rotated about the work offset&apos;s zero and the control applies no pivot offset. Set that zero ({fixtures}) on the rotary axis centerline: anywhere else the cuts land off by its distance from the axis.</source>
      <translation type="unfinished">Machine &apos;{machine}&apos; uses the post transform rotation strategy: the path is rotated about the work offset&apos;s zero and the control applies no pivot offset. Set that zero ({fixtures}) on the rotary axis centerline: anywhere else the cuts land off by its distance from the axis.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3795"/>
      <source>&apos;T# M6&apos; tool change and early tool prep are both enabled. Depending on the machine this may cause the wrong tool to be loaded</source>
      <translation>&apos;T# M6&apos;工具交換と初期工具準備の両方が有効になります。マシンによっては、これにより間違ったツールがロードされる可能性があります</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3808"/>
      <source>Machine &apos;{machine}&apos; uses Assert Tool Prep without Early Tool Prep. No tool prep commands will be written</source>
      <translation>マシン&apos;{machine}&apos;は、早期ツール準備なしでアサート ツール準備を使用します。ツール準備コマンドは書き込まれません</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3835"/>
      <source>Work plane &apos;{plane}&apos; names &apos;{fixture}&apos; as its fixture, which is not a work coordinate system (G54-G59.9, or G54.1 Pn). The post will refuse it.</source>
      <translation>作業平面&apos;{plane}&apos;は、治具として&apos;{fixture}&apos;という名前を付けますが、これはワーク座標系 (G54-G59.9、または G54.1 Pn) ではありません。ポストはそれを拒否します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3847"/>
      <source>Work plane &apos;{plane}&apos; selects {fixture}, which is also one of the fixtures the Job repeats its program for. Inside each repetition the plane&apos;s selection wins.</source>
      <translation>作業平面&apos;{plane}&apos;は{fixture}を選択します。これは、ジョブがプログラムを繰り返すフィクスチャの 一つでもあります。各繰り返し内では、平面&apos;の選択が優先されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3992"/>
      <source> (in the Custom op, uncheck Post Process Output, or put &apos;!&apos; in front of specific command)</source>
      <translation> (カスタム操作では、ポストプロセス出力のチェックを外すか、特定のコマンドの前に&apos;!&apos;を置きます)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="4342"/>
      <source>S parameter is required for a tapping operation</source>
      <translation>タップ操作にはSパラメータが必要です</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="4350"/>
      <source>S parameter must be &gt; 0 for a tapping operation</source>
      <translation>タッピング操作の場合、S パラメータは&gt;0 である必要があります</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="4581"/>
      <source>{op} is on a tilted work plane. Legacy post-processor &apos;{post}&apos; cannot position a rotary machine; select a post-processor of the current kind.</source>
      <translation>{op}は傾斜した作業平面上にあります。従来のポストプロセッサ&apos;{post}&apos;は回転マシンの位置を決めることができません。現在の種類のポストプロセッサを選択します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="126"/>
      <source>G-code inserted before the rotary axes move, and before a tilted work plane is aligned to with G53.1. Put the moves that bring the tool clear of the part here, in machine coordinates: G53 G0 Z0 lifts the tool to machine Z zero; G91 G28 Z0 followed by G90 references it. Left empty, nothing clears the part before the table turns, and the sanity check says so.</source>
      <translation>回転軸が移動する前、および傾斜した作業平面が G53.1 に合わせられる前に、G コードが挿入されます。工具を部品から遠ざける動きをここに機械座標で入れます。 G53 G0 Z0 は工具を機械 Z ゼロまで持ち上げます。 G91 G28 Z0 に続く G90 はそれを参照します。空のままにしておくと、テーブルが回転する前にパーツをクリアすることができず、健全性チェックでそのように表示されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="134"/>
      <source>G-code inserted after the rotary axes have moved. Under the DWO rotation strategy this is where the control&apos;s dynamic fixture offset is selected: G54.2 P1 on a Fanuc with that option. Under TWP the plane command handles the rotation and this block is usually empty.</source>
      <translation>回転軸が移動した後に挿入される G コード。 DWO 回転戦略では、ここで制御&apos;の動的フィクスチャ オフセットが選択されます: そのオプションを備えたファナックの G54.2 P1。 TWP では、平面コマンドが回転を処理し、このブロックは通常は空です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="143"/>
      <source>The line that points the tool along a declared plane&apos;s normal. Empty is G53.1, which positions the rotary axes for the plane declared by G68.2. 30i-class controls with the option accept G53.6 to keep the tool tip in place while the rotaries move.</source>
      <translation>宣言された平面&apos;の法線に沿ってツールを指す線。空は G53.1 で、G68.2 で宣言された平面の回転軸を配置します。オプション付きの 30i クラスのコントロールは G53.6 を受け入れ、ロータリーの移動中にツールチップを所定の位置に保ちます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="159"/>
      <source>Write the P word of G4 and of the dwelling canned cycles as an integer number of milliseconds, the Fanuc default (parameter DWL = 0). Off, P is written in seconds with decimals, for a control set to read it that way.</source>
      <translation>G4とドウェル付き固定サイクルのPワードを、Fanucの既定値（パラメーターDWL = 0）に従い、ミリ秒の整数で出力します。無効にすると、秒単位の小数で出力します。制御装置もその形式に対応する設定にしてください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="161"/>
      <source>Rigid Tapping (M29)</source>
      <translation>リジッドタッピング(M29)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="169"/>
      <source>Write M29 S&lt;rpm&gt; immediately before every G84 or G74 block, so the control synchronises the spindle with the feed. Off, the cycle runs with a floating tap holder. The feed is pitch times spindle speed in either case.</source>
      <translation>G84またはG74の各ブロックの直前にM29 S&lt;rpm&gt; を書き込んで、制御装置に主軸の回転と送り動作を同期させます。オフにすると、サイクルはフローティングタップホルダーを使用して実行されます。いずれの場合も送り速度は「ピッチ × 主軸回転速度」となります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/fanuc_post.py" line="178"/>
      <source>Fanuc post processor</source>
      <translation>ファナックのポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="132"/>
      <source>Program Number</source>
      <translation>プログラム番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="141"/>
      <source>The O number written after the leading % mark, zero-padded to four digits. 0 writes no O line. The control files the program under this number when it is loaded.</source>
      <translation>先頭の%記号の直後に出力するO番号です。ゼロで埋めて四桁にします。0を指定するとO行を出力しません。制御装置は、読み込んだプログラムをこの番号で保存します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="147"/>
      <source>Tape Marks (%)</source>
      <translation>テープ跡 (%)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="152"/>
      <source>Write % as the first and last line, as tape-format DNC expects.</source>
      <translation>テープ形式の DNC が期待するように、最初と最後の行に % を書き込みます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="158"/>
      <source>Upper-Case Output</source>
      <translation>大文字の出力</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="164"/>
      <source>Write the whole program in upper case, comments included. Older controls read nothing else.</source>
      <translation>プログラム全体をコメントも含めて大文字で記述します。古いコントロールは他に何も読み取りません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="170"/>
      <source>Dwell in Milliseconds</source>
      <translation>ミリ秒単位で滞在</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="177"/>
      <source>Write the P word of G4 and of the dwelling canned cycles as an integer number of milliseconds. Off, P is written in seconds with decimals, for a control set to read it that way.</source>
      <translation>G4とドウェル付き固定サイクルのPワードをミリ秒の整数で出力します。無効にすると、秒単位の小数で出力します。制御装置もその形式に対応する設定にしてください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="183"/>
      <source>Rigid Tapping</source>
      <translation>リジッドタッピング</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="191"/>
      <source>Write S&lt;rpm&gt; immediately before every G84 or G74 block, so the control synchronises the spindle with the feed.
Off, the cycle runs with a floating tap holder.
The feed is pitch times spindle speed in either case</source>
      <translation>各 G84 または G74 ブロックの直前に S&lt;rpm&gt;を書き込むと、制御がスピンドルと送りを同期させます。
オフの場合、サイクルはフローティングタップホルダーで実行されます。
どちらの場合も、送りはピッチと主軸速度の積です</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="197"/>
      <source>Parametric Tool Length Offset</source>
      <translation>パラメトリック工具長オフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="204"/>
      <source>After a tool change write G91 G0 G43 G54 Z-[#[2000+#4120]] H#4120 and G90 instead of G43 H&lt;n&gt;. For shops whose offset table keeps the negated length of tool n in #[2000+n]; #4120 is the active T code.</source>
      <translation>工具変更後は、 G43 H&lt;n&gt;の代わりに G91 G0 G43 G54 Z-[#[2000+#4120]] H#4120 および G90 を書き込みます。オフセット テーブルが工具 n の否定長さを #[2000+n] に保持しているショップの場合。 #4120 はアクティブな T コードです。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="210"/>
      <source>Park Empty Spindle at End</source>
      <translation>加工終了時に工具のない主軸を退避位置に移動</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="217"/>
      <source>Before the postamble stop the spindle, retract, and write M6 T0 so the last tool goes back to the magazine. Not every control accepts T0; leave this off unless yours does.</source>
      <translation>ポストアンブルの前にスピンドルを停止し、後退させて M6 T0 を書き込み、最後の工具がマガジンに戻るようにします。すべてのコントロールが T0 を受け入れるわけではありません。あなたがそうでない限り、これはオフのままにしてください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="223"/>
      <source>Empty-Spindle Retract</source>
      <translation>工具のない主軸の退避</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="229"/>
      <source>The retract written between M05 and M6 T0 when the empty-spindle park is on.</source>
      <translation>工具のない主軸を退避する設定が有効なとき、M05とM6 T0の間に出力する退避指令。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="240"/>
      <source>Generic multi axis industrial post processor</source>
      <translation>汎用多軸産業用ポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="315"/>
      <source>Rigid tapping needs a spindle speed: {op} taps with {cmd} and no S has been commanded</source>
      <translation>リジッドタッピングには主軸速度が必要です:{op}タップは{cmd}であり、S は指令されていません</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_multi_axis_industrial_post.py" line="489"/>
      <source>&apos;{op}&apos; taps with {cmd} but commands no spindle speed; rigid tapping{mode} needs one</source>
      <translation>&apos;{op}&apos;は{cmd}とタップしますが、主軸速度は指令しません。リジッドタッピング{mode}には 一つが必要です</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/smoothie_post.py" line="64"/>
      <source>Refactored SmoothieBoard post processor</source>
      <translation>リファクタリングされた SmoothieBoard ポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="152"/>
      <source>G-code inserted before the rotary axes move, before G255 and before a feature coordinate system is aligned to with G253. Put the moves that bring the tool clear of the part here, in machine coordinates: G53 G0 Z0 lifts the tool to machine Z zero. Do not use G28 here; the control ignores a dynamic work offset for it.</source>
      <translation>回転軸が移動する前、G255 の前、およびフィーチャ座標系が G253 と位置合わせされる前に挿入される G コード。工具を部品から遠ざける動きをここに機械座標で入力します。 G53 G0 Z0 は工具を機械 Z ゼロまで持ち上げます。ここでは G28 を使用しないでください。コントロールは、その動的な作業オフセットを無視します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="158"/>
      <source>G-code inserted after the rotary axes have moved. Under the DWO rotation strategy the post writes G254 itself, before this block. Usually empty.</source>
      <translation>回転軸が移動した後に挿入される G コード。 DWO ローテーション戦略では、ポストはこのブロックの前に G254 自体を書き込みます。通常は空です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="166"/>
      <source>The line that points the spindle along a declared feature coordinate system. Empty is G253, which moves the rotary axes for the plane declared by G268.</source>
      <translation>宣言されたフィーチャー座標系に沿ってスピンドルを指す線。空は G253 で、G268 で宣言された平面の回転軸を移動します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="183"/>
      <source>The O number written after the leading % mark, zero-padded to 5 digits. 0 writes no O line. The control files the program under this number when it is loaded. O09000 to O09999 are reserved by the control.</source>
      <translation>先頭の % マークの後に書かれる O の数値。ゼロ埋めされて 5 桁になります。 0 は O 行を書き込みません。制御は、プログラムがロードされるときに、この番号の下にプログラムをファイルします。 O09000 ～ O09999 はコントロールによって予約されています。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="191"/>
      <source>Write the P word of G4 and of the dwelling canned cycles as an integer number of milliseconds. A Haas reads a P without a decimal point as milliseconds and one with a decimal point as seconds. Off, P is written in seconds with decimals.</source>
      <translation>G4 および常駐の固定サイクルの P ワードをミリ秒の整数として書き込みます。 Haas は、小数点のない P をミリ秒として読み取り、小数点付きの P を秒として読み取ります。オフの場合、P は秒単位で小数点で書き込まれます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="199"/>
      <source>Write S&lt;rpm&gt; in a block of its own immediately before every G84 or G74 block, so the control synchronises the spindle with the feed. A Haas has no rigid-tap mode word. Off, the speed is written on the cycle block. The feed is pitch times spindle speed in either case.</source>
      <translation>各 G84 または G74 ブロックの直前に独自のブロックに S&lt;rpm&gt;を書き込むと、制御はスピンドルと送りを同期させます。 Haas にはリジッドタップ モード ワードがありません。オフの場合、速度はサイクル ブロックに書き込まれます。どちらの場合も、送りはピッチと主軸速度の積になります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="211"/>
      <source>Haas post processor</source>
      <translation>Haas ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="292"/>
      <source>{cmd} needs an offset number P from 1 to {max}; a Haas has G154 P1 to P{max}</source>
      <translation>{cmd}には、1 から{max}までのオフセット番号 P が必要です。 Haas には G154 P1 ～ P{max}があります</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/haas_post.py" line="325"/>
      <source>The machine declares the tilted work plane strategy, but the program writes no tool length offset. A Haas needs G43 active before G268.</source>
      <translation>機械は傾斜作業平面戦略を宣言しますが、プログラムは工具長オフセットを書き込みません。 Haas では、G268 の前に G43 をアクティブにする必要があります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/mach3_mach4_post.py" line="59"/>
      <source>Mach3_Mach4 post processor</source>
      <translation>Mach3_Mach4 ポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="180"/>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="156"/>
      <source>Program Name</source>
      <translation>プログラム名</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="187"/>
      <source>Name written in the BEGIN PGM and END PGM blocks. Leave empty to derive it from the job label. Characters other than letters, digits and underscore are replaced.</source>
      <translation>BEGINのPGMとENDのPGMブロックに書かれる名前。空白のままにするとジョブのラベルから取得されます。 アルファベット、数字、アンダースコア以外の文字は置き換えられます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="193"/>
      <source>Tool Axis</source>
      <translation>工具軸</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="200"/>
      <source>Spindle axis written in TOOL CALL and BLK FORM. Arcs are always output in the XY plane.</source>
      <translation>主軸軸は TOOL CALL と BLK FORM で記述されます。円弧は常に XY 平面に出力されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="206"/>
      <source>Rapid Feed Rate (0 = FMAX)</source>
      <translation>早送り速度 (0 = FMAX)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="215"/>
      <source>Feed rate in mm/min written on rapid blocks instead of FMAX. Older controls do not accept FMAX. 0 writes FMAX.</source>
      <translation>FMAXの代わりに早送りブロックへ出力する送り速度をmm/minで指定します。古い制御装置はFMAXに対応していません。0を指定するとFMAXを出力します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="221"/>
      <source>Drill Cycle Format</source>
      <translation>ドリルサイクル形式</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="230"/>
      <source>q_parameter: CYCL DEF 200/202/203/207 with Q parameters (TNC 4xx and newer). legacy: CYCL DEF 1.x PECKING and 17.x RIGID TAPPING for controls without Q-parameter cycles.</source>
      <translation>q_parameter：Qパラメーター付きのCYCL DEF 200/202/203/207（TNC 4xx以降）。legacy：Qパラメーター付きサイクルに非対応の制御装置向けのCYCL DEF 1.x PECKINGおよび17.x RIGID TAPPING。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="236"/>
      <source>Drill Cycle Set-Up Clearance</source>
      <translation>ドリルサイクル設定クリアランス</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="246"/>
      <source>Set-up clearance (Q200) in mm. The cycle&apos;s surface coordinate is placed this far below the operation&apos;s retract height so that feed motion starts at the retract height, as in the G-code cycle.</source>
      <translation>セットアップクリアランス（Q200）をミリメートルで指定します。サイクルの‘表面座標&apos;は、加工工程の‘退避高さ&apos;よりこの距離だけ下に設定されます。これにより、Gコードのサイクルと同様に、退避高さから送り動作を開始します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="252"/>
      <source>Chip Breaking Retract</source>
      <translation>切りくず分断リトラクト</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="261"/>
      <source>Retraction distance (Q256) in mm used for G73 chip breaking in CYCL DEF 203.</source>
      <translation>CYCL DEF 203でG73の切りくず分断に使用する退避距離（Q256）をミリメートルで指定します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="267"/>
      <source>Fixture Output</source>
      <translation>フィクスチャ出力</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="275"/>
      <source>preset: CYCL DEF 247 PRESETTING selects a preset table entry. datum: CYCL DEF 7 DATUM SHIFT selects a datum table entry. none: fixture commands are not output.</source>
      <translation>プリセット: CYCL DEF 247 PRESETTING は、プリセット テーブル エントリを選択します。 datum: CYCL DEF 7 DATUM SHIFT はデータム テーブル エントリを選択します。 none: フィクスチャコマンドを出力しません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="281"/>
      <source>Fixture Number for G54</source>
      <translation>G54 の治具番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="288"/>
      <source>Preset or datum number selected for G54. G55 selects the next one, and so on.</source>
      <translation>G54 に選択されたプリセットまたはデータム番号。 G55 は次のものを選択し、以下同様に続きます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="294"/>
      <source>Output BLK FORM</source>
      <translation>出力 BLK FORM</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="300"/>
      <source>Write the stock bounding box as BLK FORM 0.1 / 0.2 blocks after BEGIN PGM for graphic simulation on the control.</source>
      <translation>コントロール上のグラフィック シミュレーション用に、素材 バウンディング ボックスを BEGIN PGM の後に BLK FORM 0.1 / 0.2 ブロックとして書き込みます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/heidenhain_post.py" line="311"/>
      <source>Heidenhain Klartext post processor</source>
      <translation>ハイデンハイン Klartext ポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/masso_g3_post.py" line="61"/>
      <source>Masso G3 post processor</source>
      <translation>Masso G3 ポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/test_post.py" line="57"/>
      <source>Test post processor</source>
      <translation>テストポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="114"/>
      <source>G-code inserted before the rotary axes move, and before a tilted work plane is aligned to with G53.1. Put the moves that bring the tool clear of the part here, in machine coordinates: G53 G0 Z0 lifts the tool tip to machine Z zero; on the kinematics of LinuxCNC pull request #4374, G53.5 G0 Z0 parks the Z slide whatever the head is doing. Left empty, nothing clears the part before the table turns, and the sanity check says so.</source>
      <translation>回転軸が移動する前、および傾斜した作業平面が G53.1 に合わせられる前に、G コードが挿入されます。工具を部品から遠ざける動きをここに機械座標で入れます。 G53 G0 Z0 は工具先端を機械 Z ゼロまで持ち上げます。 LinuxCNC プル リクエスト #4374 の運動学では、G53.5 G0 Z0 はヘッドが何をしていても Z スライドをパークします。空のままにすると、テーブルが回転する前にパーツをクリアすることができず、健全性チェックでそのように表示されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="122"/>
      <source>G-code inserted after the rotary axes have moved. Under the DWO rotation strategy this is where the work offset is recomputed for the new table angle: the call to the remap or O-word macro that does it. Under TWP and post transform it is usually empty.</source>
      <translation type="unfinished">G-code inserted after the rotary axes have moved. Under the DWO rotation strategy this is where the work offset is recomputed for the new table angle: the call to the remap or O-word macro that does it. Under TWP and post transform it is usually empty.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="131"/>
      <source>The line that points the tool along a declared plane&apos;s normal. Empty is G53.1, which moves the rotaries alone and lets the tool tip swing: G53.1 P1 or P2 names which of the two poses, Q1 lets the table take part. G53.6 keeps the tool center point where it is instead.</source>
      <translation>指定平面の‘法線方向&apos;に工具を向ける指令です。空欄の場合はG53.1を使用し、回転軸だけを動かして工具先端を旋回させます。G53.1 P1またはP2で二通りの姿勢から選択し、Q1でテーブルも動かします。G53.6では、工具中心点の位置を維持します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="141"/>
      <source>Path Blending Mode</source>
      <translation>パスブレンディングモード</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="148"/>
      <source>Path blending mode: EXACT_PATH (G61) stops at each point, EXACT_STOP (G61.1) stops at path ends, BLEND (G64) allows smooth motion</source>
      <translation>パス ブレンディング モード: EXACT_PATH (G61) は各点で停止、EXACT_STOP (G61.1) はパスの終点で停止、BLEND (G64) はスムーズなモーションを可能にします</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="154"/>
      <source>Blend Tolerance</source>
      <translation>ブレンド許容値</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="163"/>
      <source>Tolerance for BLEND mode (P value): 0 = no tolerance (G64), &gt;0 = tolerance (G64 P-), in current units</source>
      <translation>ブレンド モードの許容差 (P 値): 0 = 許容差なし (G64)、&gt;0 = 許容差 (G64 P-)、現在の単位で</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="169"/>
      <source>Tilted work plane: kinematics select</source>
      <translation>傾斜した作業平面: キネマティクスの選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="177"/>
      <source>A line emitted after the preamble when the job has an operation on a tilted work plane. G53.1 needs a kinematics type whose frames describe the machine; on a switchable module that starts in identity kinematics this is where G12.1 P1 goes.</source>
      <translation>ジョブが傾斜した作業平面上で操作を行う場合に、プリアンブルの後に出力される行。 G53.1 には、フレームがマシンを記述する運動学タイプが必要です。アイデンティティキネマティクスで始まる切り替え可能なモジュールでは、これが G12.1 P1 の目的です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/linuxcnc_post.py" line="184"/>
      <source>LinuxCNC post processor</source>
      <translation>LinuxCNCポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="139"/>
      <source>Write G43 H&lt;tool&gt; after every tool change. A Delta applies the tool table&apos;s length with the T word; enable this only on a control set up for separate T and H codes.</source>
      <translation>工具を交換するたびに G43 H&lt;tool&gt;を書き込みます。デルタは、工具テーブル&apos;の長さを T ワードに適用します。これは、個別の T コードと H コードに対して設定されたコントロールでのみ有効になります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="163"/>
      <source>The name written in parentheses on the first line, which the control files the program under. Eight characters at most, letters and digits; empty takes the document&apos;s name.</source>
      <translation>先頭行の括弧内に出力し、制御装置がプログラムの保存名として使う名前です。英数字八文字以内で、空欄なら‘ドキュメント名&apos;を使用します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="169"/>
      <source>Upper-Case Comments</source>
      <translation>大文字のコメント</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="175"/>
      <source>Write the program name and every text event in upper case, as the control displays them.</source>
      <translation>プログラム名とすべてのテキスト イベントは、コントロールに表示されるように大文字で記述します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="181"/>
      <source>Absolute Arc Centers</source>
      <translation>絶対円弧中心</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="187"/>
      <source>Write I and J as the absolute coordinates of the arc center, which is how a Delta reads them. Off, I and J are offsets from the start point.</source>
      <translation>I と J を円弧の中心の絶対座標として書き込みます。これがデルタでの読み取り方法です。オフの場合、I と J は開始点からのオフセットです。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="193"/>
      <source>Second Reference Plane (O)</source>
      <translation>第二基準面（O）</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="201"/>
      <source>Write the operation&apos;s clearance height as the O word of every quill cycle: the absolute Z the tool returns to before the rapid to the next hole, so it clears a clamp the R plane would not. Off, the cycle retracts to R between holes.</source>
      <translation>操作&apos;のクリアランス高さを各クイル サイクルの O ワードとして書き込みます。工具が次の穴への早送りの前に戻る絶対 Z です。これにより、R 平面ではクリアできないクランプがクリアされます。オフの場合、サイクルはホール間で R に後退します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="207"/>
      <source>XYZ Move After Tool Change</source>
      <translation>工具交換後の XYZ 移動</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="214"/>
      <source>A Delta refuses a program whose first move after M6 does not command all three axes. The first rapid with a Z after a tool change gets X0 Y0 when it carries no XY of its own.</source>
      <translation>デルタは、M6 後の最初の動作が 三つの軸すべてを指令しないプログラムを拒否します。工具交換後の Z を持つ最初の急流は、それ自身の XY を持たない場合、X0 Y0 を取得します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="220"/>
      <source>End-of-File Marker (E)</source>
      <translation>ファイルの終わりマーカー (E)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="226"/>
      <source>Write E on the last line. The control reads it as end of file when loading from external media and strips it from the stored program.</source>
      <translation>最後の行に「E」と書きます。コントロールは、外部メディアからロードするときにそれをファイルの終わりとして読み取り、格納されたプログラムからそれを削除します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="237"/>
      <source>Dynapath post processor</source>
      <translation>Dynapath ポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/dynapath_post.py" line="543"/>
      <source>Sequence numbers would reach N{last}; a Dynapath stops at N{max}. Turn line numbers off, lower the increment, or split the output.</source>
      <translation>シーケンス番号は N{last}に達します。 Dynapath は N{max}で停止します。行番号をオフにするか、増分を下げるか、出力を分割してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/marlin_post.py" line="85"/>
      <source>Marlin post processor</source>
      <translation>マーリンポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/grbl_post.py" line="64"/>
      <source>Grbl post processor</source>
      <translation>Grblポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="170"/>
      <source>Automatic Tool Changer</source>
      <translation>自動ツールチェンジャー</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="176"/>
      <source>Enable if machine has automatic tool changer. If disabled, tool changes will pause for manual intervention.</source>
      <translation>機械に自動工具交換装置がある場合に有効にします。無効にすると、工具の交換は手動介入のために一時停止されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="182"/>
      <source>Automatic Spindle Control</source>
      <translation>自動主軸制御</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="188"/>
      <source>Enable if machine has automatic spindle speed control. If disabled, spindle commands will prompt for manual adjustment.</source>
      <translation>機械に自動主軸速度制御機能がある場合に有効にします。無効にすると、スピンドル コマンドで手動調整を求めるプロンプトが表示されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/opensbp_post.py" line="195"/>
      <source>OpenSBP post processor for ShopBot controllers</source>
      <translation>ShopBot コントローラー用の OpenSBP ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/centroid_post.py" line="87"/>
      <source>Centroid post processor</source>
      <translation>セントロイドポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/estlcam_post.py" line="81"/>
      <source>Use Alternative Tool Change</source>
      <translation>代替ツール変更を使用する</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/estlcam_post.py" line="83"/>
      <source>Use M0 instead of M6 for tool changes</source>
      <translation>工具交換には M6 の代わりに M0 を使用してください</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/estlcam_post.py" line="90"/>
      <source>Estlcam post processor</source>
      <translation>Estlcam ポストプロセッサ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="105"/>
      <source>Pierce Delay</source>
      <translation>ピアスディレイ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="112"/>
      <source>Pierce delay in milliseconds to wait after torch ignites (M3) before starting movement</source>
      <translation>トーチ点火（M3）から移動開始までの穿孔待ち時間をミリ秒で指定します</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="118"/>
      <source>Cooling Delay</source>
      <translation>冷却遅延</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="125"/>
      <source>Cooling delay in milliseconds to wait after torch extinguishes (M5) before movement</source>
      <translation>トーチ消火（M5）から移動開始までの冷却待ち時間をミリ秒で指定します</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="131"/>
      <source>Marking Delay</source>
      <translation>マーキング遅延</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="138"/>
      <source>Marking delay in milliseconds to wait after torch ignites (M3) when making a mark</source>
      <translation>マーキング時にトーチ点火（M3）後の待ち時間をミリ秒で指定します</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="143"/>
      <source>Control Method For Cutter</source>
      <translation>カッターの制御方法</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="151"/>
      <source>Z_Control: Torch ignites (M3) on Z- movement and extinguishes (M5) on Z+ movement.
G0_Control: Torch ignites (M3) on change from G0 to G1 and extinguishes (M5) on G1 to G0.
Spindle_Control: Any M3/M5 commands are output as-is.</source>
      <translation>Z_Control: トーチは Z- 動作で点火 (M3)、Z+ 動作で消火 (M5) します。
G0_Control: G0 から G1 に変化するとトーチが点火 (M3) し、G1 から G0 に変化すると消火します (M5)。
Spindle_Control: M3/M5 コマンドがそのまま出力されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="157"/>
      <source>Force Rapid Feeds</source>
      <translation>高速送りを強制</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="163"/>
      <source>Force rapid-feed speeds for all feed specified commands. Useful for dry runs to verify paths without cutting.</source>
      <translation>指定された全てのコマンドで高速送り速度を強制。パスを確認するための切削無しでの動作確認に便利です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="169"/>
      <source>Mark Entry Points Only</source>
      <translation>エントリポイントのみをマークする</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="175"/>
      <source>Mark first entry points only (for drilling prep). Skips cutting moves and only marks where the torch would pierce.</source>
      <translation>最初のエントリ ポイントのみにマークを付けます (穴あけ準備用)。切断動作をスキップし、トーチが突き刺さる場所のみをマークします。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="180"/>
      <source>Strip Z Parameters</source>
      <translation>ストリップ Z パラメータ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="184"/>
      <source>Skips Z parameters from output should the machine not support them</source>
      <translation>マシンが Z パラメータをサポートしていない場合、出力から Z パラメータをスキップします</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="189"/>
      <source>Strip F Parameters</source>
      <translation>ストリップ F パラメータ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="193"/>
      <source>Skips F parameters from output should the machine not support them</source>
      <translation>マシンが F パラメータをサポートしていない場合、出力から F パラメータをスキップします</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/generic_sheet_cutting_post.py" line="200"/>
      <source>Generic Sheet Cutting post processor</source>
      <translation>汎用シートカッティングポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Adaptive.py" line="419"/>
      <source>Adaptive operation couldn&apos;t determine the boundary wire. Did you select base geometry?</source>
      <translation>適応操作では、&apos;は境界線を決定できませんでした。ベースジオメトリを選択しましたか？</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/Generator/leadinout.py" line="950"/>
      <source>Exceeded length in cutTravelEnd</source>
      <translation>CutTravelEnd で長さを超えました</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/Generator/leadinout.py" line="971"/>
      <source>Exceeded length in cutTravelBegin</source>
      <translation>カットトラベル開始で長さを超えました</translation>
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
      <translation>タッピング</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="72"/>
      <source>None</source>
      <translation>なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="73"/>
      <source>Tool Tip</source>
      <translation>ツールチップ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="74"/>
      <source>2x Tool Tip</source>
      <translation>2x ツールチップ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="587"/>
      <source>Tapping strategy requires a Tap tool with Pitch</source>
      <translation>タッピング戦略にはピッチを備えたタップツールが必要です</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="661"/>
      <source>Tapping strategy requires a Tap tool with non-zero Pitch</source>
      <translation>タッピング戦略にはゼロ以外のピッチのタップ ツールが必要です</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="671"/>
      <source>Tapping strategy requires a ToolController with non-zero SpindleSpeed</source>
      <translation>タッピング戦略にはゼロ以外の SpindleSpeed を持つ ToolController が必要です</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Drilling.py" line="68"/>
      <location filename="../../../Path/Op/Gui/Drilling.py" line="312"/>
      <source>Drilling</source>
      <translation>穴開け</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Drilling.py" line="316"/>
      <source>Creates a Drilling toolpath from the features of a base object</source>
      <translation>ベースオブジェクトのフィーチャーからドリルツールパスを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_Helix</name>
    <message>
      <location filename="../../../Path/Op/Gui/Helix.py" line="206"/>
      <source>Helix</source>
      <translation>螺旋</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Helix.py" line="207"/>
      <source>Creates a Helical toolpath from the features of a base object</source>
      <translation>ベースオブジェクトのフィーチャーかららせん形のツールパスを作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="91"/>
      <source>CW</source>
      <translation>時計回り</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="92"/>
      <source>CCW</source>
      <translation>反時計回り</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="95"/>
      <location filename="../../../Path/Op/Helix.py" line="103"/>
      <source>Inside</source>
      <translation>内側</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="96"/>
      <location filename="../../../Path/Op/Helix.py" line="104"/>
      <source>Outside</source>
      <translation>外側</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="99"/>
      <source>Climb</source>
      <translation>クライム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="100"/>
      <source>Conventional</source>
      <translation>従来型</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="334"/>
      <source>Faces Cone angle is not identical</source>
      <translation>面の円錐角が同一ではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="341"/>
      <source>Automatic cone angle definition allowed only for cone faces</source>
      <translation>円錐角度の自動定義は円錐面にのみ許可されます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="382"/>
      <source>OverrideProfileDiameter can not be less than tool diameter {0}</source>
      <translation type="unfinished">OverrideProfileDiameter can not be less than tool diameter {0}</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Helix.py" line="785"/>
      <source>Skipped hole at position %s</source>
      <translation>%sの位置にあるスキップされた穴</translation>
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
      <translation>境界ボックス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="74"/>
      <source>Face Region</source>
      <translation>面領域</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="75"/>
      <source>Perimeter</source>
      <translation>外周</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="76"/>
      <source>Stock</source>
      <translation>ストック</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="118"/>
      <source>Collectively</source>
      <translation>総合</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Pocket.py" line="119"/>
      <source>Individually</source>
      <translation>個別</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="63"/>
      <source>Climb</source>
      <translation>クライム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="64"/>
      <source>Conventional</source>
      <translation>従来型</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="67"/>
      <source>Center</source>
      <translation>中心</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="68"/>
      <source>Edge</source>
      <translation>エッジ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="71"/>
      <source>ZigZag</source>
      <translation>ジグザグ線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="72"/>
      <source>Offset</source>
      <translation>オフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="75"/>
      <source>No clearing</source>
      <translation>清算なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="78"/>
      <source>Automatic</source>
      <translation>自動</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="79"/>
      <source>Manual</source>
      <translation>マニュアル</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="73"/>
      <source>Line</source>
      <translation>直線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketBase.py" line="74"/>
      <source>Grid</source>
      <translation>グリッド</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/FeatureExtension.py" line="180"/>
      <source>Normal</source>
      <translation>標準</translation>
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
      <translation>拡張</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PocketBase.py" line="239"/>
      <source>Set start point: %s, %s</source>
      <translation>開始点の設定:%s、%s</translation>
    </message>
  </context>
  <context>
    <name>CAM_Slot</name>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="103"/>
      <source>New property added to</source>
      <translation>追加される新規プロパティ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="105"/>
      <source>Check default value(s).</source>
      <translation>デフォルト値をチェック</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="241"/>
      <source>Directional</source>
      <translation>一方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="242"/>
      <source>Bidirectional</source>
      <translation>双方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="245"/>
      <source>Start to End</source>
      <translation>最初～最後</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="246"/>
      <source>Perpendicular</source>
      <translation>直交する|鉛直な</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="249"/>
      <location filename="../../../Path/Op/Slot.py" line="261"/>
      <source>Center of Mass</source>
      <translation>重心</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="251"/>
      <location filename="../../../Path/Op/Slot.py" line="263"/>
      <source>Center of Bounding Box</source>
      <translation>バウンディングボックスの中心</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="254"/>
      <location filename="../../../Path/Op/Slot.py" line="266"/>
      <source>Lowest Point</source>
      <translation>最下点</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="255"/>
      <location filename="../../../Path/Op/Slot.py" line="267"/>
      <source>Highest Point</source>
      <translation>最上点</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="256"/>
      <source>Long Edge</source>
      <translation>長いエッジ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="257"/>
      <source>Short Edge</source>
      <translation>短いエッジ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="258"/>
      <location filename="../../../Path/Op/Slot.py" line="268"/>
      <source>Vertex</source>
      <translation>頂点</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="595"/>
      <source>No Base Geometry object in the operation.</source>
      <translation>工程にベースジオメトリーオブジェクトがありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="606"/>
      <source>Custom points are identical. No slot path will be generated</source>
      <translation>カスタム点が同一です。スロットパスは生成されません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="615"/>
      <source>Custom points not at same Z height. No slot path will be generated</source>
      <translation>カスタム点のZ高さが異なります。スロットパスは生成されません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="642"/>
      <source>Only one or two shapes should be selected.</source>
      <translation>選択する図形は 一つまたは 二つだけです。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="674"/>
      <source>Current Extend Radius value produces negative arc radius.</source>
      <translation>現在の延長半径の値では負の円弧半径になります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="690"/>
      <source>No path extensions available for full circles.</source>
      <translation>完全な円に利用できるパスの延長はありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="718"/>
      <location filename="../../../Path/Op/Slot.py" line="853"/>
      <source>operation collides with model.</source>
      <translation>工程がモデルと衝突します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="817"/>
      <location filename="../../../Path/Op/Slot.py" line="1086"/>
      <source>Verify slot path start and end points.</source>
      <translation>スロット パスの開始点と終了点を確認します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="824"/>
      <source>Shapes should be parallel to create slot between them.</source>
      <translation>形状の間にスロットを作成するには、形状は平行である必要があります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="917"/>
      <source>Points not defined.</source>
      <translation>ポイントが定義されていません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="932"/>
      <source>Only one vertex selected. Add another feature to the Base Geometry.</source>
      <translation>頂点が 一つだけ選択されています。別のフィーチャーを基準ジオメトリに追加します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="963"/>
      <source>A single selected face must have four edges.</source>
      <translation>選択した 一つの面には 四つのエッジが必要です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1128"/>
      <source>Can not create slot from this circle</source>
      <translation>このサークルからスロットを作成できません</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1132"/>
      <source>Can not create slot from not horizontal circle</source>
      <translation>水平でない円からはスロットを作成できません</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1150"/>
      <location filename="../../../Path/Op/Slot.py" line="1168"/>
      <location filename="../../../Path/Op/Slot.py" line="1177"/>
      <source>Can not create slot from this edge</source>
      <translation>このエッジからはスロットを作成できません</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1160"/>
      <source>Can not create slot from too small circle</source>
      <translation>小さすぎる円からはスロットを作成できません</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1022"/>
      <source>No parallel edges identified.</source>
      <translation>平行なエッジが特定されていません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1044"/>
      <source>value error.</source>
      <translation>値のエラー。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1097"/>
      <source>Current tool larger than arc diameter.</source>
      <translation>現在のツールが円弧の直径より大きい。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1195"/>
      <source>Failed to determine point 1 from</source>
      <translation>ポイント 1 を決定できませんでした</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1205"/>
      <source>Failed to determine point 2 from</source>
      <translation>ポイント 2 を決定できませんでした</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1218"/>
      <source>Selected geometry not parallel.</source>
      <translation>選択したジオメトリーは平行ではありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1284"/>
      <source>The selected face is not oriented vertically:</source>
      <translation>選択した面が垂直方向を向いていません：</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Slot.py" line="1665"/>
      <location filename="../../../Path/Op/Slot.py" line="1673"/>
      <source>Current offset value produces negative radius.</source>
      <translation>現在のオフセット値は負の半径を生成します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Slot.py" line="274"/>
      <source>Slot</source>
      <translation>スロット</translation>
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
      <translation>二つの点の間に単一の水平スロットを作成します。

ポイントは、選択したジオメトリまたはカスタム ポイントを通じて指定できます。
一つのモデルからのみ選択できます:
  - 二つの頂点、
  - 一つまたは 二つのエッジ、
  - 一つの水平または垂直面、
  - 一つまたは 二つの垂直面。</translation>
    </message>
  </context>
  <context>
    <name>CAM_Surface</name>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="436"/>
      <source>BaseBoundBox</source>
      <translation>ベースバウンディングボックス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="437"/>
      <source>Stock</source>
      <translation>ストック</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="440"/>
      <source>CenterOfMass</source>
      <translation>重心</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="441"/>
      <source>CenterOfBoundBox</source>
      <translation>境界ボックスの中心</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="442"/>
      <source>XminYmin</source>
      <translation>XminYmin</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="443"/>
      <source>Custom</source>
      <translation>カスタム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="446"/>
      <source>Conventional</source>
      <translation>従来型</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="447"/>
      <source>Climb</source>
      <translation>クライム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="450"/>
      <source>Circular</source>
      <translation>円形</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="451"/>
      <source>CircularZigZag</source>
      <translation>円形ジグザグ線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="452"/>
      <source>Line</source>
      <translation>直線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="453"/>
      <source>Offset</source>
      <translation>オフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="454"/>
      <source>Spiral</source>
      <translation>渦巻</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="455"/>
      <source>ZigZag</source>
      <translation>ジグザグ線</translation>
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
      <translation>総合</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="463"/>
      <source>Individually</source>
      <translation>個別</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="466"/>
      <source>Single-pass</source>
      <translation>単一パス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="467"/>
      <source>Multi-pass</source>
      <translation>マルチパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="470"/>
      <source>None</source>
      <translation>なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="471"/>
      <source>Only</source>
      <translation>のみ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="472"/>
      <source>First</source>
      <translation>第1</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="473"/>
      <source>Last</source>
      <translation>最後</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="480"/>
      <source>Planar</source>
      <translation>平面</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="481"/>
      <source>Rotational</source>
      <translation>回転</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="591"/>
      <source>The Rotational scan type</source>
      <translation>回転スキャンタイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Surface.py" line="592"/>
      <source>the Rotary Surface operation</source>
      <translation>回転面操作</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Surface.py" line="269"/>
      <source>3D Surface</source>
      <translation>3Dサーフェス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Surface.py" line="270"/>
      <source>Create a 3D Surface Operation from a model</source>
      <translation>モデルから3Dサーフェス工程を作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_ThreadMilling</name>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="273"/>
      <source>Custom External</source>
      <translation>カスタム外部</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="277"/>
      <source>Custom Internal</source>
      <translation>カスタム内部</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="281"/>
      <source>Imperial External (2A)</source>
      <translation>インペリアル外部 (2A)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="285"/>
      <source>Imperial External (3A)</source>
      <translation>インペリアル外部 (3A)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="289"/>
      <source>Imperial Internal (2B)</source>
      <translation>インペリアル内部 (2B)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="293"/>
      <source>Imperial Internal (3B)</source>
      <translation>インペリアル内部 (3B)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="297"/>
      <source>Metric External (4G6G)</source>
      <translation>外部メトリック（4G6G）</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="301"/>
      <source>Metric External (6G)</source>
      <translation>外部メトリック (6G)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="305"/>
      <source>Metric Internal (6H)</source>
      <translation>内部メトリック (6H)</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="311"/>
      <source>LeftHand</source>
      <translation>左手</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="315"/>
      <source>RightHand</source>
      <translation>右手</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="321"/>
      <source>Climb</source>
      <translation>クライム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/ThreadMilling.py" line="325"/>
      <source>Conventional</source>
      <translation>従来型</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/ThreadMilling.py" line="258"/>
      <source>Thread Milling</source>
      <translation>ねじフライス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/ThreadMilling.py" line="262"/>
      <source>Creates a Thread Milling toolpath from features of a base object</source>
      <translation>ベース オブジェクトのフィーチャからねじ切りフライス ツールパスを作成します</translation>
    </message>
  </context>
  <context>
    <name>CAM_Vcarve</name>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="693"/>
      <source>VCarve requires an engraving cutter with a cutting edge angle</source>
      <translation>VCarveには切込み角を持つ彫刻加工カッターが必要です</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Vcarve.py" line="699"/>
      <source>Engraver cutting edge angle must be &lt; 180 degrees.</source>
      <translation>彫刻加工の切込み角は180度未満でなければなりません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="220"/>
      <source>Vcarve</source>
      <translation>Vカーブ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Vcarve.py" line="221"/>
      <source>Creates a medial line engraving toolpath</source>
      <translation>内部線彫刻ツールパスを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_Array</name>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="827"/>
      <source>Array</source>
      <translation>配列</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="828"/>
      <source>Creates an array from selected toolpaths</source>
      <translation>選択したツールパスから配列を作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Array.py" line="861"/>
      <source>Arrays can be created only from toolpath operations.</source>
      <translation>配列はツールパス操作からのみ作成できます。</translation>
    </message>
  </context>
  <context>
    <name>CAM_Comment</name>
    <message>
      <location filename="../../../Path/Op/Gui/Comment.py" line="104"/>
      <source>Comment</source>
      <translation>コメント</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Comment.py" line="105"/>
      <source>Adds a Comment to the CNC program</source>
      <translation>CNCプログラムにコメントを追加</translation>
    </message>
  </context>
  <context>
    <name>CAM_Copy</name>
    <message>
      <location filename="../../../Path/Op/Gui/Copy.py" line="94"/>
      <source>Copy</source>
      <translation>コピー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Copy.py" line="95"/>
      <source>Creates a linked copy of another toolpath</source>
      <translation>別のツールパスのリンクコピーを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_Custom</name>
    <message>
      <location filename="../../../Path/Op/Gui/Custom.py" line="139"/>
      <source>Select file containing the gcode</source>
      <translation>Gコードを含むファイルを選択してください</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Custom.py" line="154"/>
      <source>Custom</source>
      <translation>カスタム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Custom.py" line="155"/>
      <source>Create custom G-code snippet</source>
      <translation>カスタムGコードスニペットを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_Deburr</name>
    <message>
      <location filename="../../../Path/Op/Gui/Deburr.py" line="136"/>
      <source>Deburr</source>
      <translation>バリ取り</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Deburr.py" line="137"/>
      <source>Creates a Deburr toolpath along Edges or around Faces</source>
      <translation>エッジまたは面の周りにバリ取りツールパスを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_Engrave</name>
    <message>
      <location filename="../../../Path/Op/Gui/Engrave.py" line="193"/>
      <source>Engrave</source>
      <translation>彫刻</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Engrave.py" line="196"/>
      <source>Creates an Engraving toolpath around a Draft ShapeString</source>
      <translation>ドラフト ShapeString 周りの彫刻ツールパスを作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="63"/>
      <location filename="../../../Path/Op/Engrave.py" line="194"/>
      <source>Bidirectional</source>
      <translation>双方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="64"/>
      <location filename="../../../Path/Op/Engrave.py" line="193"/>
      <source>Directional</source>
      <translation>一方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="67"/>
      <source>Automatic</source>
      <translation>自動</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Engrave.py" line="68"/>
      <source>Manual</source>
      <translation>マニュアル</translation>
    </message>
  </context>
  <context>
    <name>CAM_MillFace</name>
    <message>
      <location filename="../../../Path/Op/Gui/MillFace.py" line="76"/>
      <source>Face</source>
      <translation>面</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/MillFace.py" line="77"/>
      <source>Create a Facing Operation from a model or face</source>
      <translation>モデルまたは面からフェイシング工程を作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="96"/>
      <source>The Face operation</source>
      <translation>顔の操作</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFace.py" line="97"/>
      <source>the Mill Facing operation</source>
      <translation>ミルフェーシング作業</translation>
    </message>
  </context>
  <context>
    <name>CAM_Pocket3D</name>
    <message>
      <location filename="../../../Path/Op/Gui/Pocket.py" line="58"/>
      <source>3D Pocket</source>
      <translation>3Dポケット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Pocket.py" line="59"/>
      <source>Creates a 3D Pocket toolpath from a face or faces</source>
      <translation>1面または複数面から3Dポケットツールパスを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_Pocket_Shape</name>
    <message>
      <location filename="../../../Path/Op/Gui/PocketShape.py" line="73"/>
      <source>Pocket Shape</source>
      <translation>ポケット形状</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PocketShape.py" line="74"/>
      <source>Creates a pocket toolpath from a face or faces</source>
      <translation>1面または複数面からポケットツールパスを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_SimpleCopy</name>
    <message>
      <location filename="../../../Path/Op/Gui/SimpleCopy.py" line="59"/>
      <source>Simple Copy</source>
      <translation>単純コピー</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/SimpleCopy.py" line="64"/>
      <source>Creates a non-parametric copy of another toolpath
Several operations can be used with identical tool controller and coolant mode</source>
      <translation>別のツールパスの非パラメトリックなコピーを作成
同一のツールコントローラーと冷却モードを使用して、複数の加工操作を行えます。
</translation>
    </message>
  </context>
  <context>
    <name>CAM_Stop</name>
    <message>
      <location filename="../../../Path/Op/Gui/Stop.py" line="109"/>
      <source>Stop</source>
      <translation>停止</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Stop.py" line="112"/>
      <source>Adds an optional or mandatory stop to the program</source>
      <translation>プログラムにオプションまたは必須の停止を追加</translation>
    </message>
  </context>
  <context>
    <name>CAM_Waterline</name>
    <message>
      <location filename="../../../Path/Op/Gui/Waterline.py" line="199"/>
      <source>Waterline</source>
      <translation>ウォーターライン</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Waterline.py" line="200"/>
      <source>Create a Waterline toolpath from a model</source>
      <translation>モデルからウォーターラインツールパスを作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="582"/>
      <source>The Waterline operation</source>
      <translation>ウォーターラインの操作</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="585"/>
      <source>the Planar Surface operation with Strategy set to &apos;Waterline&apos;</source>
      <translation>ストラテジーを&apos;ウォーターライン&apos;に設定した平面サーフェス操作</translation>
    </message>
  </context>
  <context>
    <name>CAM_Post</name>
    <message>
      <location filename="../../../Path/Post/Command.py" line="116"/>
      <source>Post Process</source>
      <translation>ポスト処理</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Command.py" line="118"/>
      <source>Post Processes the selected Job</source>
      <translation>選択したジョブを後処理します</translation>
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
      <translation>(レガシーポストプロセッサー)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Utils.py" line="197"/>
      <source>The %T, %t, %W and %O substitutions name the section of a split output. The job is not splitting its output, so they are ignored.
</source>
      <translation>%T、%t、%W、および %O 置換は、分割出力のセクションに名前を付けます。ジョブは出力を分割していないため、無視されます。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3612"/>
      <source>&apos;{}&apos; commands spindle speed {} rpm, below the machine minimum of {} rpm</source>
      <translation>&apos;{}&apos;は、機械の最小値{}rpm を下回る主軸速度{}rpm を指令します</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3624"/>
      <source>&apos;{}&apos; commands spindle speed {} rpm, above the machine maximum of {} rpm</source>
      <translation>&apos;{}&apos;は、機械の最大値{}rpm を上回る主軸速度{}rpm を指令します</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Processor.py" line="3648"/>
      <source>Machine defines {} toolheads; spindle speed was not checked against their limits</source>
      <translation>機械に{}個のツールヘッドが定義されているため、それぞれの主軸回転速度の上限は確認されませんでした</translation>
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
      <translation>出力を生成</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="169"/>
      <source>Post Processing - Job: {}</source>
      <translation>後処理 - ジョブ:{}</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="338"/>
      <source>Postprocessor Properties</source>
      <translation>ポストプロセッサーのプロパティ</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="560"/>
      <source>(no fixtures defined)</source>
      <translation>(フィクスチャが定義されていません)</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="690"/>
      <source>No issues found.</source>
      <translation>問題は見つかりませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="723"/>
      <source>{} critical issue(s) — review before machining.</source>
      <translation>重大な問題を検出（{}件）。加工前に確認してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="730"/>
      <source>{} advisory notice(s) found.</source>
      <translation>注意事項を検出（{}件）。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="750"/>
      <source>Operations ({}/{})</source>
      <translation>操作 ({}/{})</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="756"/>
      <source>Warnings (!) {}</source>
      <translation>警告 (!) {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="759"/>
      <source>Warnings {}</source>
      <translation>警告 {}</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="762"/>
      <source>Warnings</source>
      <translation>警告</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="817"/>
      <source>Workplan</source>
      <translation>ワークプラン</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1079"/>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1092"/>
      <source>The selected machine has no post-processor configured.</source>
      <translation>選択したマシンにはポストプロセッサが構成されていません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1104"/>
      <source>No post-processor configured for this job.</source>
      <translation>このジョブにはポストプロセッサが構成されていません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1114"/>
      <source>Could not load post-processor &apos;{0}&apos;.</source>
      <translation type="unfinished">Could not load post-processor &apos;{0}&apos;.</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1153"/>
      <source>Post-processor returned no output.</source>
      <translation>ポストプロセッサは出力を返しませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1191"/>
      <source>Error during generation:
{}</source>
      <translation>生成中のエラー:
{}</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1251"/>
      <source>Rename</source>
      <translation>名前の変更</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1339"/>
      <source>Select Output Folder</source>
      <translation>出力先のフォルダを選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Gui/DlgPostProcess.py" line="1374"/>
      <source>{} error(s) while saving:
{}</source>
      <translation>保存中に {} エラー:
{}</translation>
    </message>
  </context>
  <context>
    <name>CAM_Gcode_pre</name>
    <message>
      <location filename="../../../Path/Post/scripts/gcode_pre.py" line="225"/>
      <source>No active document</source>
      <translation>アクティブなドキュメントがありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/scripts/gcode_pre.py" line="228"/>
      <source>No job object</source>
      <translation>ジョブオブジェクトがありません</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolController</name>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="241"/>
      <source>Forward</source>
      <translation>前進</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="242"/>
      <source>Reverse</source>
      <translation>反転</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Controller.py" line="243"/>
      <source>None</source>
      <translation>なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="160"/>
      <source>Tool Controller</source>
      <translation>ツールコントローラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="163"/>
      <source>Adds a new tool controller to the active job</source>
      <translation>アクティブなジョブに新しいツールコントローラーを追加</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="259"/>
      <source>Feeds and Speeds Wizard</source>
      <translation>フィードと速度のウィザード</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="364"/>
      <source>Tool Number In Use</source>
      <translation>使用中のツール番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/Controller.py" line="365"/>
      <source>Tool number {} is already used by {}.</source>
      <translation>ツール番号 {} は既に {} で使用されています。</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitSave</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="83"/>
      <source>Save Tool</source>
      <translation>ツールを保存</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="86"/>
      <source>Saves an existing toolbit object to a file</source>
      <translation>既存のツールビットオブジェクトをファイルに保存</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitLoad</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="129"/>
      <source>Load Tool</source>
      <translation>ツールを読み込む</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="132"/>
      <source>Loads an existing toolbit object from a file</source>
      <translation>既存のツールビットオブジェクトをファイルから読み込み</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBit</name>
    <message>
      <location filename="../../../Path/Tool/library/ui/editor.py" line="379"/>
      <source>Error Saving Library</source>
      <translation>ライブラリの保存エラー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="62"/>
      <source>Toolbit Selector</source>
      <translation>ツールビットセレクター</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="92"/>
      <source>Open Library Editor</source>
      <translation>ライブラリ・エディターを開く</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="93"/>
      <source>Add to Job</source>
      <translation>ジョブに追加</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="94"/>
      <source>Close</source>
      <translation>閉じる</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="180"/>
      <source>Tool number for {}:</source>
      <translation>{}のツール番号:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="184"/>
      <source>Tool number {} is already used by {}.
Tool number for {}:</source>
      <translation>工具番号{}は、すでに{}によって使用されています。
{}のツール番号:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="188"/>
      <source>Tool Number</source>
      <translation>ツール番号</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="225"/>
      <source>No Job Found</source>
      <translation>ジョブが見つかりません</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/dock.py" line="226"/>
      <source>Create a Job first.</source>
      <translation>最初にジョブを作成してください。</translation>
    </message>
  </context>
  <context>
    <name>CAM_Profile</name>
    <message>
      <location filename="../../../Path/Op/Gui/Profile.py" line="212"/>
      <source>Set start point: %s, %s</source>
      <translation>開始点の設定:%s、%s</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Profile.py" line="235"/>
      <source>Profile</source>
      <translation>プロファイル</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Profile.py" line="236"/>
      <source>Profile entire model, selected face(s) or selected edge(s)</source>
      <translation>モデル全体、選択した面、または選択したエッジをプロファイル</translation>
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
      <translation>CAMoticsを使用してシミュレート</translation>
    </message>
  </context>
  <context>
    <name>CAM_DrillingTools</name>
    <message>
      <location filename="../../../InitGui.py" line="206"/>
      <source>Drilling Operations</source>
      <translation>ドリル工程</translation>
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
      <translation>なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="75"/>
      <source>Drill Tip</source>
      <translation>ドリルのヒント</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="76"/>
      <source>2x Drill Tip</source>
      <translation>2x ドリルチップ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="297"/>
      <source>The Tapping operation</source>
      <translation>タッピング操作</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="298"/>
      <source>the Drilling operation with Strategy set to &apos;Tapping&apos;</source>
      <translation>ストラテジを&apos;に設定したドリル操作&apos;をタップする</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Tapping.py" line="172"/>
      <source>Tapping</source>
      <translation>タッピング</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Tapping.py" line="176"/>
      <source>Creates a Tapping toolpath from the features of a base object</source>
      <translation>ベースオブジェクトのフィーチャーからタッピングツールパスを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupTools</name>
    <message>
      <location filename="../../../InitGui.py" line="217"/>
      <source>Dressup Operations</source>
      <translation>ドレスアップ操作</translation>
    </message>
  </context>
  <context>
    <name>DressupArray</name>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="187"/>
      <source>Removing CoolantMode property from {} as base operation&apos;s CoolantMode is now used.</source>
      <translation>{} からCoolantModeプロパティが取り除かれているためベース工程CoolantModeが使用されます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="197"/>
      <source>Removing ToolController property from {} as base operation&apos;s ToolController is now used.</source>
      <translation>基本操作として{}から ToolController プロパティを削除&apos;s ToolController が使用されるようになりました。</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupArray</name>
    <message>
      <location filename="../../../Path/Dressup/Array.py" line="393"/>
      <source>The selected object is not a path</source>
      <translation>選択されたオブジェクトはパスではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Array.py" line="60"/>
      <source>Array</source>
      <translation>整列</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Array.py" line="64"/>
      <source>Creates an array from a selected toolpath</source>
      <translation>選択したパスから配列を作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_OpActiveToggle</name>
    <message>
      <location filename="../../../PathCommands.py" line="181"/>
      <source>Toggle Operation</source>
      <translation>工程の切り替え</translation>
    </message>
    <message>
      <location filename="../../../PathCommands.py" line="185"/>
      <source>Toggles the active state of the operation</source>
      <translation>工程のアクティブ状態を切り替え</translation>
    </message>
  </context>
  <context>
    <name>CAM_OperationCopy</name>
    <message>
      <location filename="../../../PathCommands.py" line="251"/>
      <source>Copy Operation</source>
      <translation>工程をコピー</translation>
    </message>
    <message>
      <location filename="../../../PathCommands.py" line="252"/>
      <source>Copies the operation in the job</source>
      <translation>ジョブ内の工程をコピー</translation>
    </message>
  </context>
  <context>
    <name>Param1</name>
    <message>
      <location filename="../../../CAMTests/TestPathToolShapeClasses.py" line="38"/>
      <source>Parameter 1</source>
      <translation>パラメーター 1</translation>
    </message>
  </context>
  <context>
    <name>Param2</name>
    <message>
      <location filename="../../../CAMTests/TestPathToolShapeClasses.py" line="42"/>
      <source>Parameter 2</source>
      <translation>パラメーター 2</translation>
    </message>
  </context>
  <context>
    <name>CAM_PropertyBag</name>
    <message>
      <location filename="../../../Path/Base/Gui/PropertyBag.py" line="428"/>
      <source>Property Bag</source>
      <translation>プロパティ・バッグ</translation>
    </message>
    <message>
      <location filename="../../../Path/Base/Gui/PropertyBag.py" line="432"/>
      <source>Creates an object which can be used to store reference properties</source>
      <translation>参照プロパティを保存するために使用できるオブジェクトを作成します</translation>
    </message>
  </context>
  <context>
    <name>CAM_PreferencesAssets</name>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="50"/>
      <source>Assets</source>
      <translation>アセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="56"/>
      <source>Asset Location</source>
      <translation>資産の場所</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="57"/>
      <source>Default path</source>
      <translation>デフォルトパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="65"/>
      <source>Note: Select the directory that will contain the Tools folder with Bit/, Shape/, and Library/ subfolders and the Machines/ folder.</source>
      <translation>注: Bit/、Shape/、および Library/ サブフォルダーを含む Tools フォルダーと Machines/ フォルダーを含むディレクトリを選択します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="70"/>
      <source>Reset</source>
      <translation>リセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="88"/>
      <source>Machines</source>
      <translation>機械</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="96"/>
      <source>Add</source>
      <translation>追加</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="97"/>
      <source>Import...</source>
      <translation>インポート…</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="103"/>
      <source>Create a machine from the probe document of an MTConnect agent</source>
      <translation>MTConnectエージェントのプローブドキュメントからマシンを作成する</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="104"/>
      <source>Edit</source>
      <translation>編集</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="105"/>
      <source>Delete</source>
      <translation>削除</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="122"/>
      <source>Check for tool updates from the library when opening a document</source>
      <translation>ドキュメントを開くときにライブラリからツールの更新を確認する</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="143"/>
      <source>Select Asset Directory</source>
      <translation>アセットディレクトリを選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="162"/>
      <source>Warning</source>
      <translation>警告</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="163"/>
      <source>The selected asset path is not writable.</source>
      <translation>選択したアセットのパスには書き込みできません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="242"/>
      <source>Delete Machine</source>
      <translation>マシンの削除</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/assets/ui/preferences.py" line="245"/>
      <source>Are you sure you want to delete this machine file?</source>
      <translation>このマシンファイルを削除してもよろしいですか？</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitLibraryOpen</name>
    <message>
      <location filename="../../../Path/Tool/library/ui/cmd.py" line="76"/>
      <source>Toolbit Library Manager</source>
      <translation>ツールビット・ライブラリ・マネージャー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/cmd.py" line="79"/>
      <source>Opens an editor to manage toolbit libraries</source>
      <translation>ツールビットライブラリーを管理するためにエディターを開く</translation>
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
      <translation>切れ刃高さ</translation>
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
      <translation>直径</translation>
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
      <translation>溝</translation>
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
      <translation>ツール全体長さ</translation>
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
      <translation>シャンクの直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/ballend.py" line="60"/>
      <source>Ballend</source>
      <translation>ボールエンド</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="42"/>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="36"/>
      <source>Cutting edge angle</source>
      <translation>切込み角</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="60"/>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="66"/>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="60"/>
      <source>Tip diameter</source>
      <translation>先端の直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/chamfer.py" line="90"/>
      <source>Chamfer</source>
      <translation>面取り</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/custom.py" line="66"/>
      <source>Unknown custom shape</source>
      <translation>不明なカスタム形状</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="36"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="36"/>
      <source>Crest height</source>
      <translation>頂点の高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="40"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="64"/>
      <source>Cutting angle</source>
      <translation>切削角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="44"/>
      <source>Dovetail height</source>
      <translation>ダブテールの高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="48"/>
      <source>Major diameter</source>
      <translation>主直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="60"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="52"/>
      <source>Neck diameter</source>
      <translation>ネックの直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="64"/>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="56"/>
      <source>Neck length</source>
      <translation>ネックの長さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/dovetail.py" line="76"/>
      <source>Dovetail</source>
      <translation>ダブテール</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/drill.py" line="48"/>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="56"/>
      <source>Tip angle</source>
      <translation>先端角度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/endmill.py" line="60"/>
      <source>Endmill</source>
      <translation>エンドミル</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/probe.py" line="36"/>
      <source>Ball diameter</source>
      <translation>ボールの直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/probe.py" line="40"/>
      <source>Length of probe</source>
      <translation>プローブの長さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/probe.py" line="44"/>
      <source>Shaft diameter</source>
      <translation>シャフトの直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/probe.py" line="52"/>
      <source>Probe</source>
      <translation>プローブ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/reamer.py" line="56"/>
      <source>Reamer</source>
      <translation>リーマー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="36"/>
      <source>Blade thickness</source>
      <translation>刃の厚み</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="40"/>
      <source>Cap diameter</source>
      <translation>キャップの直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="44"/>
      <source>Cap height</source>
      <translation>キャップの高さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/slittingsaw.py" line="68"/>
      <source>Slitting Saw</source>
      <translation>スリットソー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="36"/>
      <source>Cutting edge length</source>
      <translation>切れ刃長さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="40"/>
      <source>Tap diameter</source>
      <translation>タップの直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="48"/>
      <source>Overall length of tap</source>
      <translation>タップ全体長さ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="60"/>
      <source>Thread pitch</source>
      <translation>ねじ山ピッチ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/tap.py" line="68"/>
      <source>Tap</source>
      <translation>タップ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="40"/>
      <source>Cutting diameter</source>
      <translation>切削直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/threadmill.py" line="72"/>
      <source>Thread Mill</source>
      <translation>スレッドミル</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/vbit.py" line="68"/>
      <source>V-Bit</source>
      <translation>V-ビット</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/bullnose.py" line="64"/>
      <source>Corner radius</source>
      <translation>角の半径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/bullnose.py" line="72"/>
      <source>Bullnose</source>
      <translation>丸面</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="44"/>
      <source>Cutting radius</source>
      <translation>切削半径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/radius.py" line="68"/>
      <source>Radius Mill</source>
      <translation>ラジアスミル</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="54"/>
      <source>Included Taper angle</source>
      <translation>テーパー角度を含む</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="58"/>
      <source>Diameter at top of Taper</source>
      <translation>テーパー上部の直径</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/shape/models/taperedballnose.py" line="66"/>
      <source>Tapered Ball Nose</source>
      <translation>テーパーボールノーズ</translation>
    </message>
  </context>
  <context>
    <name>ToolBitToolBitShapeShapeEndMill</name>
    <message>
      <location filename="../../../Path/Tool/shape/models/endmill.py" line="52"/>
      <location filename="../../../Path/Tool/shape/models/custom.py" line="58"/>
      <source>Shank diameter</source>
      <translation>シャフトの直径</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitCreate</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="53"/>
      <source>New Toolbit</source>
      <translation>新しいツールビット</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="54"/>
      <source>Creates a new toolbit object</source>
      <translation>新しいツールビットオブジェクトを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitSaveAs</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="78"/>
      <source>Save Tool As…</source>
      <translation>名前を付けてツールを保存…</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/cmd.py" line="81"/>
      <source>Saves an existing toolbit object to a file</source>
      <translation>既存のツールビットオブジェクトをファイルに保存</translation>
    </message>
  </context>
  <context>
    <name>CAM_Toolbit</name>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/tablecell.py" line="111"/>
      <source>Pocket</source>
      <translation>ポケット</translation>
    </message>
  </context>
  <context>
    <name>Frame</name>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="30"/>
      <source>Controller Name / Tool Number</source>
      <translation>コントローラー名 / ツール番号</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="68"/>
      <source>Horizontal feed</source>
      <translation>水平方向のフィード</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="94"/>
      <source>Vertical feed</source>
      <translation>垂直方向のフィード</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="120"/>
      <source>Lead-in feed</source>
      <translation>リードイン・フィード</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="146"/>
      <source>Lead-out feed</source>
      <translation>リードアウト・フィード</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="172"/>
      <source>Ramp feed</source>
      <translation>傾斜フィード</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="179"/>
      <source>Feed rate for ramp and helical entry moves</source>
      <translation type="unfinished">Feed rate for ramp and helical entry moves</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="201"/>
      <source>No-Engagement feed</source>
      <translation>非作業時フィード</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="227"/>
      <source>Horizontal rapid</source>
      <translation>水平高速</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="253"/>
      <source>Vertical rapid</source>
      <translation>垂直高速</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="282"/>
      <source>Spindle</source>
      <translation>スピンドル</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="295"/>
      <source>Forward</source>
      <translation>前進</translation>
    </message>
    <message>
      <location filename="../panels/ToolControllerEdit.ui" line="300"/>
      <source>Reverse</source>
      <translation>反転</translation>
    </message>
  </context>
  <context>
    <name>LibraryProperties</name>
    <message>
      <location filename="../panels/LibraryProperties.ui" line="14"/>
      <source>Library Property Editor</source>
      <translation>ライブラリ・プロパティ・エディター</translation>
    </message>
    <message>
      <location filename="../panels/LibraryProperties.ui" line="34"/>
      <source>Name</source>
      <translation>名前</translation>
    </message>
  </context>
  <context>
    <name>ShapeSelector</name>
    <message>
      <location filename="../panels/ShapeSelector.ui" line="14"/>
      <source>Toolbit Shape Selection</source>
      <translation>ツールビット形状の選択</translation>
    </message>
  </context>
  <context>
    <name>Path_Tapping</name>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="157"/>
      <source>Tapping Operation requires a Tap tool with Pitch</source>
      <translation>タップ工程にはPitchを持つタップツールが必要です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="237"/>
      <source>Tapping Operation requires a Tap tool with non-zero Pitch</source>
      <translation>タップ工程にはPitchがゼロでないタップツールが必要です。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Tapping.py" line="247"/>
      <source>Tapping Operation requires a ToolController with non-zero SpindleSpeed</source>
      <translation>タップ工程にはSpindleSpeedがゼロでないツールコントローラーが必要です。</translation>
    </message>
  </context>
  <context>
    <name>CAM_PostTools</name>
    <message>
      <location filename="../../../InitGui.py" line="181"/>
      <source>Post process Operations</source>
      <translation>後処理操作</translation>
    </message>
  </context>
  <context>
    <name>CAM_SimTools</name>
    <message>
      <location filename="../../../InitGui.py" line="189"/>
      <source>Simulators</source>
      <translation>シミュレーター</translation>
    </message>
  </context>
  <context>
    <name>FeedsSpeedsPresetEdit</name>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="14"/>
      <source>Edit preset</source>
      <translation>プリセットの編集</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="22"/>
      <source>Name:</source>
      <translation>名前:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="32"/>
      <source>Material:</source>
      <translation>材料:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="41"/>
      <source>(none)</source>
      <translation>(なし)</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="48"/>
      <source>Browse…</source>
      <translation>ブラウジング…</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="55"/>
      <source>Generic (any material)</source>
      <translation>汎用（あらゆる素材）</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="64"/>
      <source>Op type:</source>
      <translation>操作タイプ:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="74"/>
      <source>Surface speed:</source>
      <translation>表面速度:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="91"/>
      <source>Chipload (per tooth):</source>
      <translation>送り（一刃当たり）：</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="111"/>
      <source>Vert feed ratio:</source>
      <translation>垂直送り速度:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="136"/>
      <source>Direct feed and speed</source>
      <translation>フィードと速度を指示</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="142"/>
      <source>Horiz feed:</source>
      <translation>水平方向送り:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="162"/>
      <source>Spindle speed:</source>
      <translation>回転速度:</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="185"/>
      <source>Notes</source>
      <translation>メモ</translation>
    </message>
    <message>
      <location filename="../panels/FeedsSpeedsPresetEdit.ui" line="201"/>
      <source>Tool diameter and/or flute count missing — surface speed and chipload won&apos;t auto-sync with direct feed/speed.</source>
      <translation>工具直径および/または刃数がありません - 表面速度と一刃当たりの送りは&apos;を獲得し、直接送り/速度と自動同期します。</translation>
    </message>
  </context>
  <context>
    <name>DlgPostProcess</name>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="14"/>
      <source>Post Processing</source>
      <translation>ポストプロセス</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="29"/>
      <source>Post Processing - Job: (unknown)</source>
      <translation>ポストプロセッサー - ジョブ: (不明)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="40"/>
      <source>Overview</source>
      <translation>概要</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="46"/>
      <location filename="../panels/DlgPostProcess.ui" line="55"/>
      <source>Machine</source>
      <translation>マシン</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="68"/>
      <source>Machine configuration (.fcm) to use for post-processing</source>
      <translation>後処理に使用するマシン構成 (.fcm)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="78"/>
      <source>Fixtures</source>
      <translation>フィクスチャー</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="90"/>
      <source>Check fixtures to include in the G-code output</source>
      <translation>G コード出力に含めるフィクスチャを確認してください</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="100"/>
      <source>Job Details</source>
      <translation>ジョブの詳細</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="109"/>
      <source>Author</source>
      <translation>作成者</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="116"/>
      <source>Author name written into the G-code header comment</source>
      <translation>Gコードのヘッダコメントに書かれた著者名</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="119"/>
      <location filename="../panels/DlgPostProcess.ui" line="145"/>
      <source>(optional)</source>
      <translation>(オプション)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="126"/>
      <source>Comment</source>
      <translation>コメント</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="142"/>
      <source>Arbitrary comment written into the G-code header</source>
      <translation>Gコードヘッダーに書き込まれる任意のコメント</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="155"/>
      <location filename="../panels/DlgPostProcess.ui" line="310"/>
      <source>Options</source>
      <translation>オプション</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="161"/>
      <source>Generate a full sanity/setup report alongside the G-code file</source>
      <translation>G コード ファイルと一緒に完全な健全性/セットアップ レポートを生成します</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="164"/>
      <source>Generate HTML sanity report</source>
      <translation>HTML 健全性レポートを生成する</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="177"/>
      <source>Post Processor Parameters</source>
      <translation>ポストプロセッサーパラメーター</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="186"/>
      <source>(No additional parameters for this post processor)</source>
      <translation>(このポストプロセッサには追加パラメータはありません)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="213"/>
      <source>Operations</source>
      <translation>工程</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="219"/>
      <source>Check operations to include in the G-code output. Uncheck to skip.</source>
      <translation>Gコード出力に含める工程をチェックします。スキップするにはチェックを外してください。</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="232"/>
      <source>#</source>
      <translation>#</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="237"/>
      <source>Operation</source>
      <translation>工程</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="242"/>
      <source>Tool</source>
      <translation>ツール</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="250"/>
      <source>Tool Controller</source>
      <translation>ツールコントローラー</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="255"/>
      <source>Coolant</source>
      <translation>冷却</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="260"/>
      <source>Time</source>
      <translation>時刻</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="270"/>
      <source>Select All</source>
      <translation>全て選択</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="277"/>
      <source>Select None</source>
      <translation>選択無し</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="284"/>
      <source>Show the workplan (postable items structure)</source>
      <translation>作業計画の表示 (転記可能な項目の構造)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="287"/>
      <source>Workplan</source>
      <translation>ワークプラン</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="337"/>
      <source>(Select a machine on the Overview tab to see machine output options)</source>
      <translation>(マシンの出力オプションを表示するには、「概要」タブでマシンを選択します)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="365"/>
      <source>Output</source>
      <translation>出力</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="373"/>
      <source>Output folder</source>
      <translation>出力フォルダー</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="380"/>
      <source>Folder where G-code files will be saved</source>
      <translation>Gコードファイルが保存されるフォルダー</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="383"/>
      <source>(resolved when output is generated)</source>
      <translation>(出力の生成時に解決されます)</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="396"/>
      <source>Browse…</source>
      <translation>ブラウジング…</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="407"/>
      <source>Filename template</source>
      <translation>ファイル名テンプレート</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="414"/>
      <source>Filename template. Substitutions: %j=job name, %d=document, %S=sequence number.
%T=tool number, %t=tool controller, %W=fixture and %O=operation name a section of a split output and are ignored when the output is not split.</source>
      <translation>ファイル名のテンプレート。置換: %j=ジョブ名、%d=ドキュメント、%S=シーケンス番号。
%T=ツール番号、%t=ツールコントローラ、%W=フィクスチャ、%O=オペレーション名は分割出力のセクションであり、出力が分割されていない場合は無視されます。</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="418"/>
      <source>e.g. %j.nc</source>
      <translation>例: %j.nc</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="434"/>
      <source>Regenerate output filenames using this template</source>
      <translation>このテンプレートを使用して出力ファイル名を再生成します</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="437"/>
      <source>Apply</source>
      <translation>適用する</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="449"/>
      <source>Press &quot;Generate Output&quot; to preview G-code before saving.</source>
      <translation>&quot;Generate Output&quot;を押して、保存する前に G コードをプレビューします。</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="469"/>
      <source>Generated output files. Select a file to view or edit its contents.</source>
      <translation>生成された出力ファイル。ファイルを選択して、その内容を表示または編集します。</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="480"/>
      <source>G-code content for the selected file. You may edit before saving.</source>
      <translation>選択したファイルの G コード コンテンツ。保存する前に編集することもできます。</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="493"/>
      <source>Save to Disk</source>
      <translation>ディスクに保存</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="516"/>
      <source>Warnings</source>
      <translation>警告</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="525"/>
      <source>No issues found</source>
      <translation>問題は見つかりませんでした</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="535"/>
      <source>Validation issues found in the job. WARNING and CAUTION items should be addressed before machining.</source>
      <translation>ジョブ内で検証の問題が見つかりました。警告および注意事項は、加工前に対処する必要があります。</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="557"/>
      <source>Severity</source>
      <translation>重大度</translation>
    </message>
    <message>
      <location filename="../panels/DlgPostProcess.ui" line="562"/>
      <source>Note</source>
      <translation>注記</translation>
    </message>
  </context>
  <context>
    <name>CAM_MachineImport</name>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="77"/>
      <source>Only http and https URLs are supported.</source>
      <translation>対応するURLはhttpとhttpsのみです。</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="88"/>
      <source>Import Machine from MTConnect</source>
      <translation>MTConnectからマシンをインポート</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="100"/>
      <source>Enter the URL of the machine&apos;s MTConnect agent (for example http://machine:5000/probe) or select a saved probe XML file.</source>
      <translation>マシン&apos;の MTConnect エージェント (http://machine:5000/probeなど) の URL を入力するか、保存されたプローブ XML ファイルを選択します。</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="110"/>
      <source>Select a probe XML file</source>
      <translation>プローブ XML ファイルを選択します</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="116"/>
      <source>Import</source>
      <translation>インポート</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="126"/>
      <source>Select Probe XML File</source>
      <translation>プローブ XML ファイルの選択</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="128"/>
      <source>XML files (*.xml);;All files (*)</source>
      <translation>XML ファイル (*.xml);;すべてのファイル (*)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="145"/>
      <source>Select Device</source>
      <translation>デバイスの選択</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="146"/>
      <source>This agent describes several machines:</source>
      <translation>このエージェントはいくつかのマシンについて説明します。</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="159"/>
      <source>Import Failed</source>
      <translation>インポートに失敗しました</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="174"/>
      <source>Machine Imported</source>
      <translation>マシンがインポートされました</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/mtconnect_import_dialog.py" line="178"/>
      <source>The machine was imported. Review it in the editor.

{summary}</source>
      <translation>機械は輸入されました。エディターで確認してください。

{summary}</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="106"/>
      <source>Imported:</source>
      <translation>インポート:</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="109"/>
      <source>Assumed (please review):</source>
      <translation>想定 (確認してください):</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="112"/>
      <source>Not imported:</source>
      <translation>インポートされていません:</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="320"/>
      <source>Rotary axes wired as a {label} configuration; the probe does not describe rotary mounting. Review roles and chain order.</source>
      <translation>回転軸は{label}構成として配線されます。プローブには回転取り付けについては記載されていません。役割とチェーンの順序を確認します。</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="331"/>
      <source>Rotary axis {letter} assumed to be a table rotary. Review its role.</source>
      <translation>回転軸{letter}をテーブルロータリーとします。その役割を見直してください。</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="339"/>
      <source>Rotary axes {letters} have no default chain wiring; assign roles and parents in the editor.</source>
      <translation>回転軸{letters}には既定のチェーン配線がありません。エディターで役割と親を割り当てます。</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="387"/>
      <source>Imported from MTConnect probe</source>
      <translation>MTConnect プローブからインポート</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="409"/>
      <source>Linear component &apos;{name}&apos; is not a recognized axis.</source>
      <translation>直線コンポーネント&apos;{name}&apos;は認識された軸ではありません。</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="429"/>
      <source>Linear axis {letter}{detail}</source>
      <translation>直線軸{letter}{detail}</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="440"/>
      <source>Rotary component &apos;{name}&apos; is neither an A/B/C axis nor a spindle.</source>
      <translation>回転部品&apos;{name}&apos;は A/B/C 軸でも主軸でもありません。</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="454"/>
      <source>Rotary axis {letter}{detail}</source>
      <translation>回転軸{letter}{detail}</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="484"/>
      <source>Spindle{detail}</source>
      <translation>スピンドル{detail}</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="491"/>
      <source>Additional spindles found; only the first was imported.</source>
      <translation>追加のスピンドルが見つかりました。最初のものだけがインポートされました。</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="498"/>
      <source>No spindle described by the probe; a default rotary toolhead was added.</source>
      <translation>プローブによってスピンドルが記述されていません。既定の回転ツールヘッドが追加されました。</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="507"/>
      <source>Axis velocities are not published by this machine; defaults were used.</source>
      <translation>軸速度はこのマシンでは公開されません。既定が使用されました。</translation>
    </message>
    <message>
      <location filename="../../../Machine/models/mtconnect_import.py" line="511"/>
      <source>Import assumptions:</source>
      <translation>インポートの前提条件:</translation>
    </message>
  </context>
  <context>
    <name>CAM_MachineEditor</name>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="63"/>
      <source>Main Options</source>
      <translation>主なオプション</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="67"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1169"/>
      <source>Metric</source>
      <translation>メートル法</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="68"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1170"/>
      <source>Imperial</source>
      <translation>帝国単位</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="77"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1172"/>
      <source>Units</source>
      <translation>単位</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="83"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="163"/>
      <source>Output Header</source>
      <translation>出力ヘッダー</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="86"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="147"/>
      <source>Output Tool Length Offset (G43)</source>
      <translation>出力工具長オフセット(G43)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="88"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="148"/>
      <source>Enable Remote Posting</source>
      <translation>リモート投稿を有効にする</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="105"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="158"/>
      <source>Header Options</source>
      <translation>ヘッダーオプション</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="106"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="159"/>
      <source>Comment Options</source>
      <translation>コメントオプション</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="107"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="160"/>
      <source>Formatting Options</source>
      <translation>書式オプション</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="108"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="161"/>
      <source>Precision Options</source>
      <translation>精度オプション</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="109"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="162"/>
      <source>Duplicate Output Options</source>
      <translation>重複出力オプション</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/output_options_layout.py" line="133"/>
      <source>Processing Options</source>
      <translation>処理オプション</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="118"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="177"/>
      <source>Include Blank Lines</source>
      <translation>空白行を含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="119"/>
      <source>Path Labels</source>
      <translation>パスラベル</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="120"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="168"/>
      <source>Include Machine Name</source>
      <translation>マシン名を含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="121"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="122"/>
      <source>Output Duplicate Axis Values</source>
      <translation>重複した軸の値を出力</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="123"/>
      <source>Adaptive Output</source>
      <translation>適応出力</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="124"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="187"/>
      <source>Axis Precision</source>
      <translation>軸の精度</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="125"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="188"/>
      <source>Feed Precision</source>
      <translation>フィードの精度</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="126"/>
      <source>Toolhead Decimals</source>
      <translation>ツールヘッドの小数点</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="127"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="175"/>
      <source>Comment Symbol</source>
      <translation>コメント記号</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="128"/>
      <source>Modal Output (Suppress Repeats)</source>
      <translation>モーダル出力 (繰り返しの抑制)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="129"/>
      <source>Translate Drill Cycles</source>
      <translation>ドリルサイクルの変換</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="130"/>
      <source>Translate Rapid Moves</source>
      <translation>素早い動きを翻訳する</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="131"/>
      <source>Split Arcs</source>
      <translation>分割アーク</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="134"/>
      <source>XY Before Z After Tool Change</source>
      <translation>XY 前 Z 工具交換後</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="135"/>
      <source>Show Editor After Generation</source>
      <translation>生成後にエディターを表示</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="136"/>
      <source>List Tools in Preamble</source>
      <translation>プリアンブルにツールをリストする</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="137"/>
      <source>Show Machine Units</source>
      <translation>マシンユニットを表示</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="138"/>
      <source>Show Operation Labels</source>
      <translation>操作ラベルを表示</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="139"/>
      <source>Output T Before M6</source>
      <translation>M6 の前の出力 T</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="140"/>
      <source>Chipbreaking Amount (mm)</source>
      <translation>切りくず分断量(mm)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="141"/>
      <source>Toolhead Wait Time (seconds)</source>
      <translation>ツールヘッドの待機時間 (秒)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="142"/>
      <source>Post Processor</source>
      <translation>ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="143"/>
      <source>Post Processor Arguments</source>
      <translation>ポストプロセッサの引数</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="144"/>
      <source>Use Tool Length Offset</source>
      <translation>工具長オフセットを使用</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="151"/>
      <source>Stop Toolhead for Tool Change</source>
      <translation>工具交換のためにツールヘッドを停止します</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="152"/>
      <source>Enable Coolant</source>
      <translation>クーラントを有効にする</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="155"/>
      <source>Enable Machine-Specific Commands</source>
      <translation>マシン固有のコマンドを有効にする</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="157"/>
      <source>Output Units</source>
      <translation>出力ユニット</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="165"/>
      <source>Include Date</source>
      <translation>日付を含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="166"/>
      <source>Include Description</source>
      <translation>説明を含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="167"/>
      <source>Include Document Name</source>
      <translation>ドキュメント名を含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="169"/>
      <source>Include Project File</source>
      <translation>プロジェクトファイルを含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="170"/>
      <source>Include Units</source>
      <translation>単位を含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="171"/>
      <source>Include Tool List</source>
      <translation>ツールリストを含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="172"/>
      <source>Include Fixture List</source>
      <translation>フィクスチャーリストを含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="174"/>
      <source>Enable Comments</source>
      <translation>コメントを有効にする</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="176"/>
      <source>Include Operation Labels</source>
      <translation>操作ラベルを含める</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="178"/>
      <source>Output bCNC Comments</source>
      <translation>bCNC コメントの出力</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="180"/>
      <source>Line Numbers</source>
      <translation>行番号</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="181"/>
      <source>Line Number Start</source>
      <translation>行番号の開始</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="182"/>
      <source>Line Number Prefix</source>
      <translation>行番号プレフィックス</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="183"/>
      <source>Line Increment</source>
      <translation>行の増分</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="184"/>
      <source>Command Space</source>
      <translation>コマンドスペース</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="185"/>
      <source>End of Line Chars</source>
      <translation>行末文字</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="189"/>
      <source>Toolhead Precision</source>
      <translation>ツールヘッドの精度</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="191"/>
      <source>Duplicate Commands</source>
      <translation>重複したコマンド</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="192"/>
      <source>Duplicate Parameters</source>
      <translation>重複したパラメータ</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="194"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1181"/>
      <source>Kinematics</source>
      <translation>運動学</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="195"/>
      <source>Base Frame</source>
      <translation>ベースフレーム</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="196"/>
      <source>Origin</source>
      <translation>原点</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="197"/>
      <source>Orientation Quaternion</source>
      <translation>方向クォータニオン</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="198"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1190"/>
      <source>TCP Supported</source>
      <translation>TCP対応</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="199"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1223"/>
      <source>Rotation Strategy</source>
      <translation>ローテーション戦略</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="200"/>
      <source>Kinematics Notes</source>
      <translation>運動学に関するメモ</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="202"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1377"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1526"/>
      <source>Role</source>
      <translation>役割</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="203"/>
      <source>Parent Axis</source>
      <translation>親軸</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="204"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1401"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1550"/>
      <source>Sequence</source>
      <translation>シーケンス</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="205"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1488"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1630"/>
      <source>Joint Origin</source>
      <translation>ジョイント原点</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="206"/>
      <source>Joint Axis</source>
      <translation>関節軸</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="207"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1643"/>
      <source>Solution Preference</source>
      <translation>ソリューションの好み</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="208"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1651"/>
      <source>Allow Flip</source>
      <translation>反転を許可</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="209"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1673"/>
      <source>Wrap Strategy</source>
      <translation>ラップ戦略</translation>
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
      <translation>カスタムマシン</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="418"/>
      <source>2-Axis Lathe (X, Z)</source>
      <translation>2軸旋盤（X、Z）</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="423"/>
      <source>3-Axis Mill (XYZ)</source>
      <translation>3軸ミル(XYZ)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="428"/>
      <source>4-Axis Mill (XYZ + A)</source>
      <translation>4軸ミル(XYZ+A)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="433"/>
      <source>4-Axis Mill (XYZ + B)</source>
      <translation>4軸ミル(XYZ+B)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="438"/>
      <source>5-Axis Mill (XYZ + A, C)</source>
      <translation>5軸ミル(XYZ+A、C)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="443"/>
      <source>5-Axis Mill (XYZ + B, C)</source>
      <translation>5軸ミル（XYZ＋B、C）</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="484"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="699"/>
      <source>Machine Editor</source>
      <translation>マシンエディター</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="500"/>
      <source>Machine</source>
      <translation>マシン</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="505"/>
      <source>Toolheads</source>
      <translation>ツールヘッド</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="510"/>
      <source>Postprocessor</source>
      <translation>ポストプロセッサー</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="515"/>
      <source>Options</source>
      <translation>オプション</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="542"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2470"/>
      <source>Edit as Text</source>
      <translation>テキストとして編集</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="546"/>
      <source>Validate</source>
      <translation>検証</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="553"/>
      <source>Check this machine for problems that would stop it loading or would silently drop settings</source>
      <translation>このマシンに、ロードを停止したり、設定を自動的に削除したりする問題がないかどうかを確認してください</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="563"/>
      <source>Save</source>
      <translation>保存</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="566"/>
      <source>Close</source>
      <translation>閉じる</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="868"/>
      <source>Remove Toolhead</source>
      <translation>ツールヘッドの削除</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="869"/>
      <source>Remove toolhead? This action cannot be undone.</source>
      <translation>ツールヘッドを削除しますか?この操作は元に戻すことができません。</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="928"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1062"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1145"/>
      <source>Custom</source>
      <translation>カスタム</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="976"/>
      <source>Community-maintained machine definitions are available in the Machines addon.</source>
      <translation>コミュニティが管理するマシン定義は、マシン アドオンで利用できます。</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="977"/>
      <source>Open Addon Manager</source>
      <translation>アドオンマネージャーを開く</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="978"/>
      <source>Do not show again</source>
      <translation>今後表示しない</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1070"/>
      <source>Template Load Error</source>
      <translation>テンプレートロードエラー</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1071"/>
      <source>Could not load template</source>
      <translation>テンプレートを読み込めませんでした</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1128"/>
      <source>Name</source>
      <translation>名前</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1151"/>
      <source>Load settings from an existing machine template</source>
      <translation>既存のマシンテンプレートから設定をロードする</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1152"/>
      <source>Template</source>
      <translation>テンプレート</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1162"/>
      <source>Manufacturer</source>
      <translation>メーカー</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1166"/>
      <source>Description</source>
      <translation>説明</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1178"/>
      <source>Type</source>
      <translation>タイプ</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1196"/>
      <source>Not declared</source>
      <translation>宣言されていない</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1197"/>
      <source>Dynamic work offset (DWO)</source>
      <translation>動的ワークオフセット (DWO)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1198"/>
      <source>Tilted work plane (TWP)</source>
      <translation>傾斜作業平面 (TWP)</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1201"/>
      <source>Post transform</source>
      <translation type="unfinished">Post transform</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1216"/>
      <source>How the control runs an operation on a tilted work plane. DWO: the post commands the rotary axes and the control applies its pivot offsets. TWP: the post declares the plane and the control positions the rotary axes. Post transform: the post commands the rotary axes and rotates the path about the work offset&apos;s zero, which has to lie on the rotary axes. A machine with rotary axes and no strategy cannot post such an operation. The command the plane is declared with comes from the post-processor.</source>
      <translation type="unfinished">How the control runs an operation on a tilted work plane. DWO: the post commands the rotary axes and the control applies its pivot offsets. TWP: the post declares the plane and the control positions the rotary axes. Post transform: the post commands the rotary axes and rotates the path about the work offset&apos;s zero, which has to lie on the rotary axes. A machine with rotary axes and no strategy cannot post such an operation. The command the plane is declared with comes from the post-processor.</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1232"/>
      <source>Notes</source>
      <translation>メモ</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1238"/>
      <source>Axes</source>
      <translation>軸</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1266"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1267"/>
      <source>Add Toolhead</source>
      <translation>ツールヘッドの追加</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1392"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1541"/>
      <source>Parent</source>
      <translation>親</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1419"/>
      <source>Direction</source>
      <translation>方向</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1430"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1558"/>
      <source>Min Limit</source>
      <translation>最小制限</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1440"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1565"/>
      <source>Max Limit</source>
      <translation>最大制限</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1450"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1574"/>
      <source>Max Velocity</source>
      <translation>最大速度</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1592"/>
      <source>Rotation Axis</source>
      <translation>回転軸</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="1661"/>
      <source>Prefer Positive</source>
      <translation>ポジティブを好む</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2039"/>
      <source>Postprocessor Selection</source>
      <translation>ポストプロセッサーの選択</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2049"/>
      <source>Select the postprocessor file for this machine</source>
      <translation>このマシン用のポストプロセッサーファイルを選択</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2075"/>
      <source>Post Processor:</source>
      <translation>ポストプロセッサー:</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2081"/>
      <source>Postprocessor Configuration</source>
      <translation>ポストプロセッサーの設定</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2475"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2637"/>
      <source>JSON Error</source>
      <translation>JSONエラー</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2476"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2533"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2638"/>
      <source>Invalid JSON: {}</source>
      <translation>無効な JSON:{}</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2481"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2500"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2644"/>
      <source>Error</source>
      <translation>エラー</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2482"/>
      <source>Failed to parse data: {}</source>
      <translation>データの解析に失敗しました:{}</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2495"/>
      <source>Edit as Form</source>
      <translation>フォームで編集</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2501"/>
      <source>Failed to generate JSON: {}</source>
      <translation>JSON の生成に失敗しました:{}</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2532"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2539"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2555"/>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2571"/>
      <source>Validation</source>
      <translation>検証</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2540"/>
      <source>This machine does not load: {}</source>
      <translation>このマシンはロードされません:{}</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2556"/>
      <source>No problems found.</source>
      <translation>問題は検出されませんでした。</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2562"/>
      <source>{} error(s) and {} warning(s) found.</source>
      <translation>処理結果にエラー（{}件）と警告（{}件）がありました。</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2567"/>
      <source>{} warning(s) found.</source>
      <translation>処理結果に警告（{}件）がありました。</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2611"/>
      <source>Duplicate Machine Name</source>
      <translation>マシン名を複製</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2615"/>
      <source>A machine with the name &apos;{}&apos; already exists. Please choose a different name.</source>
      <translation>&apos;{}&apos;という名前のマシンはすでに存在します。別の名前を選択してください。</translation>
    </message>
    <message>
      <location filename="../../../Machine/ui/editor/machine_editor.py" line="2645"/>
      <source>Failed to save: {}</source>
      <translation>保存に失敗しました:{}</translation>
    </message>
  </context>
  <context>
    <name>CAMSimulator::GuiDisplay</name>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="39"/>
      <source>Play simulation</source>
      <translation>シミュレーションを再生</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="53"/>
      <source>Single step simulation</source>
      <translation>1ステップだけシミュレーション</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="67"/>
      <source>Decrease simulation speed</source>
      <translation>シミュレーション速度を下げる</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="81"/>
      <source>Increase simulation speed</source>
      <translation>シミュレーション速度を上げる</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="98"/>
      <source>x1</source>
      <translation>x1</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="105"/>
      <source>Reset camera</source>
      <translation>カメラをリセット</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="119"/>
      <source>Toggle view simulation/model</source>
      <translation>シミュレーション/モデルの表示を切り替えます</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="136"/>
      <source>Toggle turn table animation</source>
      <translation>ターンテーブルアニメーションの切り替え</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="153"/>
      <source>Show/hide tool path</source>
      <translation>ツールパスを表示/非表示</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.ui" line="170"/>
      <source>Toggle ambient occlusion</source>
      <translation>アンビエントオクルージョンを切り替え</translation>
    </message>
    <message>
      <location filename="../../../PathSimulator/AppGL/GuiDisplay.cpp" line="99"/>
      <source>x%1</source>
      <translation>×%1</translation>
    </message>
  </context>
  <context>
    <name>CAM_Workplane</name>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="80"/>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="121"/>
      <source>Work Plane</source>
      <translation>作業平面</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="85"/>
      <source>Create a named work plane on the Job, from a selected planar face or at the Job origin. Operations can share one work plane.</source>
      <translation>選択平面またはジョブ原点から名前付き作業平面を作成します。工程は1つの作業平面を共有できます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/WorkplaneCmd.py" line="122"/>
      <source>Name</source>
      <translation>名前</translation>
    </message>
  </context>
  <context>
    <name>CAM_SimulatorGL</name>
    <message>
      <location filename="../../../Path/Main/Gui/SimulatorGL.py" line="366"/>
      <source>CAM Simulator</source>
      <translation>CAMシミュレーター</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SimulatorGL.py" line="368"/>
      <source>Simulates G-code on stock</source>
      <translation>ストックに対するGコードをシミュレート</translation>
    </message>
  </context>
  <context>
    <name>CAM_QuickValidate</name>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="127"/>
      <source>Quick Validate</source>
      <translation>簡易検証</translation>
    </message>
    <message>
      <location filename="../../../Path/Main/Gui/SanityCmd.py" line="132"/>
      <source>Validates the CAM job for common issues without generating a full report</source>
      <translation>完全なレポートを生成せずに一般的な問題についてCAMジョブを検証</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupPathBoundary2</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="118"/>
      <source>Boundary model missing</source>
      <translation>境界モデルがありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="122"/>
      <source>Boundary has no shape</source>
      <translation>境界には形がない</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="126"/>
      <source>Boundary shape is not a solid</source>
      <translation>境界形状は立体ではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="172"/>
      <source>No path with such boundary</source>
      <translation>そのような境界のあるパスはありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="281"/>
      <source>The selected object is not a path</source>
      <translation>選択されたオブジェクトはパスではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="286"/>
      <source>Select a profile object</source>
      <translation>プロファイルオブジェクトを選択してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="305"/>
      <source>Boundary2</source>
      <translation>境界その二</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Boundary2.py" line="309"/>
      <source>Creates a boundary dress-up from a selected toolpath</source>
      <translation>選択したツールパスから境界ドレスアップを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupPlungeMilling</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="137"/>
      <source>No base operation</source>
      <translation>基本操作なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="146"/>
      <source>Base object &apos;%s&apos; is not derived from Path::Feature</source>
      <translation>ベース オブジェクト&apos;%s&apos;は Path::Feature から派生していません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="154"/>
      <source>Base operation &apos;%s&apos; with empty path</source>
      <translation>空のパスを使用した基本操作&apos;%s&apos;</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="160"/>
      <source>Negative or zero stepover</source>
      <translation>負のステップオーバーまたはゼロステップオーバー</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="278"/>
      <source>Plunge Milling</source>
      <translation>プランジフライス加工</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="282"/>
      <source>Creates plunge milling for a selected path</source>
      <translation>選択したパスにプランジ加工を作成します</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="312"/>
      <source>The selected object is not a path</source>
      <translation>選択されたオブジェクトはパスではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/PlungeMilling.py" line="317"/>
      <source>Select a profile object</source>
      <translation>プロファイルオブジェクトを選択してください。</translation>
    </message>
  </context>
  <context>
    <name>MirrorDressup</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="118"/>
      <source>No base operation</source>
      <translation>基本操作なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="125"/>
      <source>Base object &apos;%s&apos; is not derived from Path::Feature</source>
      <translation>ベース オブジェクト&apos;%s&apos;は Path::Feature から派生していません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="132"/>
      <source>Base operation &apos;%s&apos; with empty path</source>
      <translation>空のパスを使用した基本操作&apos;%s&apos;</translation>
    </message>
  </context>
  <context>
    <name>CAM_DressupMirror</name>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="277"/>
      <source>Mirror</source>
      <translation>鏡像</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="279"/>
      <source>Creates mirror of a selected path</source>
      <translation>選択したパスの鏡像を作成</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="308"/>
      <source>The selected object is not a path</source>
      <translation>選択されたオブジェクトはパスではありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Dressup/Gui/Mirror.py" line="312"/>
      <source>Select a profile object</source>
      <translation>プロファイルオブジェクトを選択してください。</translation>
    </message>
  </context>
  <context>
    <name>CAM_PostSelected</name>
    <message>
      <location filename="../../../Path/Post/Command.py" line="360"/>
      <source>Post Process Selected</source>
      <translation>ポストプロセスが選択されました</translation>
    </message>
    <message>
      <location filename="../../../Path/Post/Command.py" line="364"/>
      <source>Post Processes the selected operations</source>
      <translation>選択した操作を後処理します</translation>
    </message>
  </context>
  <context>
    <name>CAM_MillFacing</name>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="98"/>
      <source>New property added to</source>
      <translation>追加される新規プロパティ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="100"/>
      <source>Check default value(s).</source>
      <translation>デフォルト値をチェック</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="215"/>
      <source>Climb</source>
      <translation>クライム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="216"/>
      <source>Conventional</source>
      <translation>従来型</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="219"/>
      <source>ZigZag</source>
      <translation>ジグザグ線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="220"/>
      <source>Bidirectional</source>
      <translation>双方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="221"/>
      <source>Directional</source>
      <translation>一方向</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="222"/>
      <source>Spiral Circular</source>
      <translation>スパイラル円形</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="223"/>
      <source>Spiral Rectangular</source>
      <translation>スパイラル長方形</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/MillFacing.py" line="443"/>
      <source>%s: Generating empty toolpath. Take attention to extensions and tool diameter.</source>
      <translation>%s: 空のツールパスを生成しています。延長量と工具径を確認してください。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/MillFacing.py" line="181"/>
      <source>Mill Facing</source>
      <translation>ミルフェーシング</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/MillFacing.py" line="184"/>
      <source>Create a Mill Facing Operation to machine the top surface of stock</source>
      <translation>素材の上面を加工するための正面フライス加工工程を作成します</translation>
    </message>
  </context>
  <context>
    <name>Waterline</name>
    <message>
      <location filename="../../../Path/Op/Waterline.py" line="1393"/>
      <source>: Steps below the model&apos;s top Face will be the only ones processed.</source>
      <translation>: モデル&apos;の上部のステップの下のステップは、面のみを処理するものになります。</translation>
    </message>
  </context>
  <context>
    <name>Pocket_Shape</name>
    <message>
      <location filename="../../../Path/Op/PocketShape.py" line="161"/>
      <source>Pocket_Shape can not process open wire.
You can enable feature Close Open Path</source>
      <translation>Pocket_Shape はオープン ワイヤーを処理できません。
開いたパスを閉じる機能を有効にすることができます</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketShape.py" line="342"/>
      <source>Processing vertical faces was failed</source>
      <translation>垂直面の処理に失敗しました</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PocketShape.py" line="350"/>
      <source>Processing vertical faces was failed.
You can enable feature Close Open Path</source>
      <translation>垂直面の処理に失敗しました。
開いたパスを閉じる機能を有効にすることができます</translation>
    </message>
  </context>
  <context>
    <name>CAM_Flute</name>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="293"/>
      <source>Face appears to be a single wall of a V-groove (its centerline coincides with a face edge). Select both walls of the groove, or select the valley edge directly.
</source>
      <translation>フェースは V 溝の単一の壁のように見えます (その中心線はフェースのエッジと一致します)。溝の両方の壁を選択するか、谷のエッジを直接選択します。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="601"/>
      <source>CAM_Flute: tool diameter ({}) exceeds groove width ({}) - path may overcut.
</source>
      <translation>CAM_Flute: 工具直径 ({}) が溝幅 ({}) を超えています - パスがオーバーカットされる可能性があります。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="630"/>
      <source>CAM_Flute: V-bit half-angle ({:.1f}°) exceeds groove half-angle ({:.1f}°) - flanks may contact walls before reaching depth.
</source>
      <translation>CAM_Flute: V ビットの半角 ({:.1f}°) が溝の半角 ({:.1f}°) を超えています - 側面が深さに達する前に壁に接触する可能性があります。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="950"/>
      <source>Selected edges do not form a single connected wire.
</source>
      <translation>選択したエッジは単一の接続されたワイヤを形成しません。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1760"/>
      <location filename="../../../Path/Op/Flute.py" line="1853"/>
      <source>No depth to cut for: {}
</source>
      <translation>切削する深さがありません:{}
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1790"/>
      <source>No passes computed for: {}
</source>
      <translation>計算されたパスはありません:{}
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="1998"/>
      <source>No base geometry selected for Flute operation.
</source>
      <translation>フルート操作用の基準ジオメトリが選択されていません。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="2005"/>
      <source>StepDown must be greater than zero.
</source>
      <translation>StepDown はゼロより大きくなければなりません。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="2038"/>
      <source>No valid faces or edges found in base geometry.
</source>
      <translation>基本ジオメトリに有効な面またはエッジが見つかりません。
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Flute.py" line="2127"/>
      <source>Could not determine centerline for: {}
</source>
      <translation>{}の中心線を特定できませんでした
</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Flute.py" line="104"/>
      <source>Force-reverse this segment&apos;s direction (2D wires only).</source>
      <translation>このセグメント&apos;の方向を強制的に反転します (2D ワイヤのみ)。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Flute.py" line="380"/>
      <source>Flute</source>
      <translation>フルート</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Flute.py" line="389"/>
      <source>Create a ramping flute toolpath from a selected bottom face or flat wire.

For a 3D face (or pair of faces forming a V-bottom), the path follows
the face centerline.  For a flat (2D) wire, the path follows the wire
itself, with its Z ramp shaped by the Fluting/Ramp Type settings.
Both cases step down in multiple passes to final depth.

Supported tool types: flat, bull-nose, V-bit.</source>
      <translation>選択した底面またはフラット ワイヤからランピング フルート ツールパスを作成します。

3D 面 (または V 底を形成する面のペア) の場合、パスは次のようになります。
顔の中心線。  フラット (2D) ワイヤーの場合、パスはワイヤーに従います。
フルーティング/ランプ タイプ設定によって形成された Z ランプを備えたそれ自体。
どちらの場合も、最終的な深さまで複数のパスでステップダウンします。

サポートされている工具タイプ: フラット、ブルノーズ、V ビット。</translation>
    </message>
  </context>
  <context>
    <name>CAM_RotarySurface</name>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="113"/>
      <source>New property added to</source>
      <translation>追加される新規プロパティ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="115"/>
      <source>Check default value(s).</source>
      <translation>デフォルト値をチェック</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="244"/>
      <source>Climb</source>
      <translation>クライム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="245"/>
      <source>Conventional</source>
      <translation>従来型</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="248"/>
      <source>Spiral</source>
      <translation>渦巻</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="249"/>
      <source>Parallel</source>
      <translation>平行</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="250"/>
      <source>Rings</source>
      <translation>円環</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="253"/>
      <source>Surface Speed</source>
      <translation>表面速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/RotarySurface.py" line="254"/>
      <source>Axial Only</source>
      <translation>軸方向のみ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/RotarySurface.py" line="155"/>
      <source>Rotary Surface</source>
      <translation>回転面</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/RotarySurface.py" line="159"/>
      <source>Continuous 4-axis rotary surfacing on a part mounted on a single rotary.</source>
      <translation>単一ロータリーに取り付けられた部品の連続 4 軸ロータリー表面仕上げ。</translation>
    </message>
  </context>
  <context>
    <name>CAM_PlanarSurface</name>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="45"/>
      <source>This operation requires OpenCamLib to be installed.</source>
      <translation>この工程ではOpenCamLibをインストールする必要があります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="639"/>
      <source>Surface Scan</source>
      <translation>表面スキャン</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="640"/>
      <source>Waterline</source>
      <translation>ウォーターライン</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="641"/>
      <source>Z-Level Hybrid</source>
      <translation>Zレベルハイブリッド</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="644"/>
      <source>BaseBoundBox</source>
      <translation>ベースバウンディングボックス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="645"/>
      <source>Stock</source>
      <translation>ストック</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="648"/>
      <source>Center of Boundary</source>
      <translation>境界の中心</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="649"/>
      <source>Custom</source>
      <translation>カスタム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="652"/>
      <source>Conventional</source>
      <translation>従来型</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="653"/>
      <source>Climb</source>
      <translation>クライム</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="656"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="665"/>
      <source>Line</source>
      <translation>直線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="657"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="666"/>
      <source>ZigZag</source>
      <translation>ジグザグ線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="658"/>
      <source>Circular</source>
      <translation>円形</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="659"/>
      <source>CircularZigZag</source>
      <translation>円形ジグザグ線</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="660"/>
      <source>Spiral</source>
      <translation>渦巻</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="661"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="667"/>
      <source>Offset</source>
      <translation>オフセット</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="664"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="686"/>
      <source>None</source>
      <translation>なし</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="668"/>
      <source>Adaptive</source>
      <translation>自動</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="669"/>
      <source>Grid</source>
      <translation>グリッド</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="672"/>
      <source>Single-pass</source>
      <translation>単一パス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="673"/>
      <source>Multi-pass</source>
      <translation>マルチパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="676"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="694"/>
      <source>Standard</source>
      <translation>標準</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="677"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="695"/>
      <source>High</source>
      <translation>高</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="678"/>
      <location filename="../../../Path/Op/PlanarSurface.py" line="696"/>
      <source>Very High</source>
      <translation>非常に高い</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="679"/>
      <source>Ultra</source>
      <translation>ウルトラ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="682"/>
      <source>Collectively</source>
      <translation>総合</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="683"/>
      <source>Individually</source>
      <translation>個別</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="687"/>
      <source>First</source>
      <translation>第1</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="688"/>
      <source>Last</source>
      <translation>最後</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="689"/>
      <source>Only</source>
      <translation>のみ</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="692"/>
      <source>Very Low</source>
      <translation>非常に低い</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="693"/>
      <source>Low</source>
      <translation>低</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="1604"/>
      <source>Mesh base objects are not supported with a rotated Workplane.</source>
      <translation>メッシュ ベース オブジェクトは、回転されたワークプレーンではサポートされません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="1659"/>
      <source>No JOB</source>
      <translation>ジョブがありません。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/PlanarSurface.py" line="1793"/>
      <source>Error creating OCL cutter from tool parameters.</source>
      <translation>ツール パラメータから OCL カッターを作成中にエラーが発生しました。</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PlanarSurface.py" line="568"/>
      <source>Planar Surface</source>
      <translation>平面</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PlanarSurface.py" line="569"/>
      <source>Creates a Planar Surface operation from a model</source>
      <translation>モデルから平面工程を作成</translation>
    </message>
  </context>
  <context>
    <name>PathShape</name>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="417"/>
      <source>Tool controller not selected for operation %s</source>
      <translation>ツール コントローラが操作%sに選択されていません</translation>
    </message>
  </context>
  <context>
    <name>CAM_PathShape</name>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="674"/>
      <source>Path from Shape</source>
      <translation>シェイプからパス</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/PathShape.py" line="677"/>
      <source>Creates path from selected shapes with tool controller</source>
      <translation>ツールコントローラーで選択した形状からパスを作成</translation>
    </message>
  </context>
  <context>
    <name>CAM_SetStartPoint</name>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1834"/>
      <source>Start Point Selection</source>
      <translation>開始点の選択</translation>
    </message>
    <message>
      <location filename="../../../Path/Op/Gui/Base.py" line="1835"/>
      <source>Selects the start point</source>
      <translation>開始点を選択します</translation>
    </message>
  </context>
  <context>
    <name>CAM_FeedsSpeeds</name>
    <message>
      <location filename="../../../Path/Tool/Gui/MaterialPicker.py" line="58"/>
      <source>Choose material</source>
      <translation>素材を選ぶ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="330"/>
      <source>Suggest Feeds &amp; Speeds</source>
      <translation>フィードと速度を提案</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="352"/>
      <source>(no tool)</source>
      <translation>(工具なし)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="353"/>
      <source>Tool:</source>
      <translation>ツール:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="357"/>
      <source>(none — generic resolution)</source>
      <translation>(なし - 一般的な解決策)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="357"/>
      <source>Material:</source>
      <translation>材料:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="360"/>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="248"/>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="613"/>
      <source>(any)</source>
      <translation>(どれでも)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="369"/>
      <source>Op type:</source>
      <translation>操作タイプ:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="377"/>
      <source>Apply preset:</source>
      <translation>プリセットを適用:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="381"/>
      <source>Suggestion</source>
      <translation>提案</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="385"/>
      <source>Source:</source>
      <translation>出典:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="391"/>
      <source>Confidence:</source>
      <translation>自信:</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="396"/>
      <source>Current</source>
      <translation>現在の</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="398"/>
      <source>Suggested</source>
      <translation>提案された</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="400"/>
      <source>Δ</source>
      <translation>Δ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="436"/>
      <source>Auto (use resolver)</source>
      <translation>自動 (リゾルバを使用)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="530"/>
      <source>No suggestion available</source>
      <translation>利用可能な提案はありません</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/Gui/FeedsSpeedsDialog.py" line="541"/>
      <source>No matching preset on this tool. Open the tool from the library to add presets.</source>
      <translation>このツールには一致するプリセットがありません。ライブラリからツールを開いてプリセットを追加します。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="220"/>
      <source>e.g. &apos;Aluminum aggressive&apos;</source>
      <translation>例:&apos;アグレッシブなアルミニウム&apos;</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="443"/>
      <source>(none)</source>
      <translation>(なし)</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="449"/>
      <source>Name required</source>
      <translation>名前は必須です</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="450"/>
      <source>Give the preset a name.</source>
      <translation>プリセットに名前を付けます。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="457"/>
      <source>Duplicate preset</source>
      <translation>プリセットの複製</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="462"/>
      <source>This tool already has a preset named &apos;%s&apos; for this material and op type.</source>
      <translation>このツールには、このマテリアルと操作タイプ用の&apos;%s&apos;という名前のプリセットがすでにあります。</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="562"/>
      <source>Name</source>
      <translation>名前</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="563"/>
      <source>Material</source>
      <translation>マテリアル</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="564"/>
      <source>Op type</source>
      <translation>オペタイプ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="565"/>
      <source>Surface speed</source>
      <translation>表面速度</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="566"/>
      <source>Chipload</source>
      <translation>一刃当たりの送り</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="567"/>
      <source>Notes</source>
      <translation>メモ</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="579"/>
      <source>Add preset</source>
      <translation>プリセットの追加</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="583"/>
      <source>Edit</source>
      <translation>編集</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="587"/>
      <source>Copy</source>
      <translation>コピー</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="591"/>
      <source>Delete</source>
      <translation>削除</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/toolbit/ui/presets_tab.py" line="610"/>
      <source>(any material)</source>
      <translation>(どんな素材でも)</translation>
    </message>
  </context>
  <context>
    <name>CAM_ToolBitDock</name>
    <message>
      <location filename="../../../Path/Tool/library/ui/cmd.py" line="51"/>
      <source>Add Toolbit…</source>
      <translation>ツールビットを追加…</translation>
    </message>
    <message>
      <location filename="../../../Path/Tool/library/ui/cmd.py" line="52"/>
      <source>Opens the toolbit selection dialog</source>
      <translation>ツールビット選択ダイアログを開く</translation>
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
      <translation>%1- 新しい CAM シミュレーター</translation>
    </message>
  </context>
</TS>
