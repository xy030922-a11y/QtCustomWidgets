# QFilterComboBox

`QFilterComboBox` 是一个基于 Qt Widgets 的可搜索下拉框。用户在编辑框中输入文字时，`QCompleter` 候选窗口会立即缩小到包含该文字的项目；匹配不区分大小写，并且可以发生在字符串的任意位置。

`QFilterComboBox` is a searchable combo box built with Qt Widgets. As the user types, its `QCompleter` popup immediately narrows to items containing the entered text. Matching is case-insensitive and may occur anywhere in the string.

## 功能 / Features

- 实时过滤：编辑框的每次文本变化都会重新计算候选项。  
  Live filtering: every editor text change refreshes the candidate list.
- 子串匹配：输入 `alp` 可匹配 `Alpha`、`alphabet` 和 `Alpine`。  
  Substring matching: `alp` matches `Alpha`, `alphabet`, and `Alpine`.
- 忽略大小写：`ALP` 与 `alp` 的结果相同。  
  Case-insensitive matching: `ALP` and `alp` produce the same results.
- 空文本恢复完整列表；没有匹配项时显示空候选列表。  
  Empty text restores all items; an unmatched query produces an empty popup.
- 支持整体替换、单项追加、批量追加和清空字符串项目。  
  Supports replacing, appending one or many, and clearing string items.
- 追加项目时保留当前搜索词，新项目会立即接受同一过滤规则。  
  Appending preserves the active query, and new rows are filtered immediately.
- 候选窗口显示期间编辑框继续接收键盘输入，无需重新点击。  
  The editor keeps receiving keyboard input while the completion popup is visible.
- 同时支持 Qt 5/Qt 6，使用 Qt 的对象父子关系自动管理内部模型生命周期。  
  Supports both Qt 5 and Qt 6 and uses Qt parent ownership for internal models.

## 工作原理 / How it works

控件采用 Qt 的模型/视图结构：

1. `QStringListModel` 保存全部字符串，并同时作为 `QComboBox` 和 `QCompleter` 的模型。
2. `QCompleter` 使用 `Qt::MatchContains` 和 `Qt::CaseInsensitive` 生成候选项。
3. 补全弹窗使用 `PopupCompletion`，显示候选时仍将普通按键转发给编辑框。
4. `QSignalBlocker` 只在替换、追加或清空数据时保护编辑框状态；匹配过程完全由 `QCompleter` 完成。

The widget follows Qt's model/view architecture:

1. `QStringListModel` stores every string and serves as the model for both `QComboBox` and `QCompleter`.
2. `QCompleter` produces candidates with `Qt::MatchContains` and `Qt::CaseInsensitive`.
3. `PopupCompletion` keeps forwarding ordinary keys to the editor while candidates are visible.
4. `QSignalBlocker` protects editor state only while replacing, appending, or clearing data; matching is handled entirely by `QCompleter`.

## 公共接口 / Public API

| 接口 / API | 中文说明 | English description |
|---|---|---|
| `QFilterComboBox(QWidget *parent = nullptr)` | 创建空的可编辑过滤下拉框，初始不选择任何项目 | Creates an empty editable filtering combo box with no initial selection |
| `setItems(const QStringList &items)` | 替换全部项目，并清空搜索词与选择 | Replaces all items and clears the query and selection |
| `addItem(const QString &item)` | 向完整源列表末尾追加一个字符串 | Appends one string to the full source list |
| `addItems(const QStringList &items)` | 按原顺序批量追加，并保留活动搜索词 | Appends strings in order while preserving the active query |
| `clear()` | 清空项目、搜索词和选择 | Clears all items, the query, and the selection |

`QFilterComboBox` 仍然继承 `QComboBox`，因此可以使用 `currentText()`、`currentIndexChanged`、`setPlaceholderText()`、样式表等常规 Qt API。项目维护接口专门面向纯字符串；如果需要图标、自定义数据角色或多列模型，应扩展源模型接口。

Because `QFilterComboBox` derives from `QComboBox`, normal Qt APIs such as `currentText()`, `currentIndexChanged`, `setPlaceholderText()`, and style sheets remain available. Its item-management API intentionally targets plain strings; extend the source-model interface for icons, custom data roles, or multi-column data.

`count()` 和 `itemText()` 始终访问完整的 `QStringListModel`；当前过滤结果位于 `completer()->completionModel()`。因此输入时只显示匹配候选，而点击右侧箭头仍会打开完整列表。

`count()` and `itemText()` always address the complete `QStringListModel`; current matches are exposed by `completer()->completionModel()`. Typing therefore shows only matching completions, while the arrow button opens the full list.

## 使用示例 / Usage example

```cpp
#include "FilterComboBox.hpp"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);

    QFilterComboBox comboBox;
    comboBox.setWindowTitle(QStringLiteral("QFilterComboBox Demo"));
    comboBox.setPlaceholderText(QStringLiteral("输入内容进行过滤 / Type to filter"));
    comboBox.setItems({QStringLiteral("Alpha"),
                       QStringLiteral("Beta"),
                       QStringLiteral("Gamma"),
                       QStringLiteral("Alpine")});
    comboBox.resize(320, comboBox.sizeHint().height());
    comboBox.show();

    return application.exec();
}
```

仓库中的 `exampleFilterComboBox.cpp` 使用中国 34 个省级行政区作为示例数据，包括 23 个省、5 个自治区、4 个直辖市和 2 个特别行政区，条目同时提供中文名和英文名。

The included `exampleFilterComboBox.cpp` uses China's 34 provincial-level regions as sample data: 23 provinces, 5 autonomous regions, 4 municipalities, and 2 special administrative regions, with Chinese and English names.

在其他 CMake 目标中复用控件时，将 `FilterComboBox.cpp` 和 `FilterComboBox.hpp` 加入该目标，并链接 `Qt::Widgets`：

To reuse the widget in another CMake target, add `FilterComboBox.cpp` and `FilterComboBox.hpp` and link Qt Widgets:

```cmake
add_executable(myApplication
    main.cpp
    FilterComboBox.cpp
    FilterComboBox.hpp
)

target_link_libraries(myApplication PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
```

## 构建与测试 / Build and test

要求 / Requirements:

- CMake 3.22 或更高版本 / CMake 3.22 or newer
- 支持 C++17 的编译器 / A C++17 compiler
- Qt 5 或 Qt 6，包含 `Widgets` 和 `Test` 模块 / Qt 5 or Qt 6 with `Widgets` and `Test`

本机所用环境为 Qt 6.5.3 + MinGW 11.2.0。若 Qt 安装在其他位置，请修改 `CMAKE_PREFIX_PATH`：

The local example below uses Qt 6.5.3 with MinGW 11.2.0. Change `CMAKE_PREFIX_PATH` if Qt is installed elsewhere:

```powershell
$env:Path = "C:\Qt\Tools\mingw1120_64\bin;$env:Path"

cmake -S . -B build -G "MinGW Makefiles" `
  -DCMAKE_BUILD_TYPE=Debug `
  -DCMAKE_PREFIX_PATH=C:/Qt/6.5.3/mingw_64

cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

编译完成后可直接运行交互示例：

After building, run the interactive example directly:

```powershell
$env:Path = "C:\Qt\6.5.3\mingw_64\bin;$env:Path"
.\build\exampleFilterComboBox.exe
```

将 MinGW 的 `bin` 目录加入 `PATH` 不只是为了找到 `mingw32-make.exe`：`g++.exe` 启动内部编译程序时也需要从该目录加载运行库。关闭当前 PowerShell 窗口后，这项环境变量修改会自动失效。

Adding MinGW's `bin` directory to `PATH` is required not only for `mingw32-make.exe`; internal compiler processes started by `g++.exe` also load runtime libraries from that directory. This environment change is temporary and disappears when the current PowerShell session closes.

也可以直接运行生成的测试程序。Windows 上需要让系统能找到 Qt DLL：

The generated test executable can also be run directly. On Windows, Qt DLLs must be discoverable:

```powershell
$env:Path = "C:\Qt\6.5.3\mingw_64\bin;$env:Path"
$env:QT_QPA_PLATFORM = "offscreen"
.\build\testFilterComboBox.exe
```

自动化测试覆盖构造状态、替换/追加/清空操作、大小写无关的首部/中部/尾部子串、空查询、无匹配结果、恢复完整候选列表、活动查询期间追加新项目，以及 Windows 弹窗取得键盘后仍可连续输入。

The automated suite covers initial state, replacement/appending/clearing, case-insensitive prefix/middle/suffix matches, empty and unmatched queries, full completion-list restoration, appending during an active query, and uninterrupted typing after the Windows popup grabs the keyboard.

## VS Code C++ 配置 / VS Code C++ configuration

项目包含 `.vscode/c_cpp_properties.json` 和 `.vscode/settings.json`。前者将 VS Code C/C++ 扩展连接到 `build/compile_commands.json`；后者为当前本机指定 MinGW Makefiles、Qt 6.5.3、MinGW 11.2.0 和构建进程的 `PATH`。首次运行 CMake 配置后才会生成编译数据库。

The included `.vscode/c_cpp_properties.json` connects the VS Code C/C++ extension to `build/compile_commands.json`. `.vscode/settings.json` selects MinGW Makefiles, Qt 6.5.3, MinGW 11.2.0, and the build-process `PATH` for this machine. The compilation database appears after the first CMake configure step.

如果使用不同编译器，请同时更新 CMake 生成器/工具链和 JSON 中的 `compilerPath`，避免 IntelliSense 与实际构建环境不一致。

When using another compiler, update both the CMake generator/toolchain and `compilerPath` in the JSON file so IntelliSense matches the real build.

## 文件结构 / Project layout

```text
QFilterComboBox/
├── .vscode/c_cpp_properties.json  # VS Code C/C++ IntelliSense 配置 / configuration
├── .vscode/settings.json          # CMake Tools 与本机 Qt/MinGW 配置 / local CMake Tools configuration
├── CMakeLists.txt                 # Qt 5/6 构建与 CTest 配置 / build and test setup
├── FilterComboBox.hpp             # 控件声明 / widget declaration
├── FilterComboBox.cpp             # 控件与过滤逻辑实现 / widget and filtering implementation
├── exampleFilterComboBox.cpp      # 可交互使用示例 / interactive usage example
├── testFilterComboBox.cpp         # Qt Test 自动化测试 / automated Qt Test suite
└── README.md                      # 本文档 / this document
```

## 当前边界 / Current limitations

- 补全候选固定读取第 0 列文本，适合 `QStringListModel`。
- 匹配规则固定为“不区分大小写的纯文本子串”，尚未提供正则表达式或模糊匹配选项。
- 输入时补全窗口显示匹配项；点击右侧下拉箭头仍显示完整源列表。
- 非常大的列表会在每次输入时重新检查可见行；若数据量巨大，可增加防抖或后台搜索策略。

- Completion reads text from column 0 and is designed for `QStringListModel`.
- Matching is fixed to case-insensitive plain-text substrings; regex and fuzzy modes are not exposed.
- Typing shows matching completions; the arrow button still opens the full source list.
- Very large lists are re-evaluated on every edit; huge datasets may benefit from debounce or background search.
