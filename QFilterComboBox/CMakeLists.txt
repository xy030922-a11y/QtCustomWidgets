# 本项目使用 CMake 3.22 及以上版本，以获得稳定的 Qt 自动 MOC 和测试支持。
# CMake 3.22 or newer provides reliable Qt automatic-MOC and test integration.
cmake_minimum_required(VERSION 3.22)

# 这里只编译 C++；控件同时兼容 Qt 5 和 Qt 6 的 Widgets/Test 模块。
# Only C++ is compiled; the widget supports the Qt 5 and Qt 6 Widgets/Test modules.
project(QtCustomWidgets LANGUAGES CXX)

# 控件使用 C++17，并禁止静默降级到编译器专有扩展模式。
# The widget uses C++17 and does not silently fall back to compiler-specific extensions.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 为包含 Q_OBJECT 的类自动运行 moc，避免手工维护元对象生成命令。
# Run moc automatically for classes containing Q_OBJECT.
set(CMAKE_AUTOMOC ON)

# 生成 compile_commands.json，供 .vscode/c_cpp_properties.json 的 IntelliSense 使用。
# Generate compile_commands.json for IntelliSense via .vscode/c_cpp_properties.json.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# QT 变量先选择可用的大版本，再用相同版本查找具体组件。
# First select an available Qt major version, then locate its required components.
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Test Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test Widgets)

# 构建覆盖控件公开行为和焦点交互的 Qt Test 测试程序。
# Build the Qt Test suite covering public behavior and focus interaction.
add_executable(testFilterComboBox
    FilterComboBox.cpp
    FilterComboBox.hpp
    testFilterComboBox.cpp
)

target_link_libraries(testFilterComboBox PRIVATE
    Qt${QT_VERSION_MAJOR}::Test
    Qt${QT_VERSION_MAJOR}::Widgets
)

# 构建一个可交互的使用示例；它只依赖 Qt Widgets，不依赖 Qt Test。
# Build an interactive usage example that depends only on Qt Widgets, not Qt Test.
add_executable(exampleFilterComboBox
    FilterComboBox.cpp
    FilterComboBox.hpp
    exampleFilterComboBox.cpp
)

target_link_libraries(exampleFilterComboBox PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
)

# 向 CTest 注册测试，之后可通过 ctest --test-dir build 统一执行。
# Register with CTest so it can be run through ctest --test-dir build.
enable_testing()
add_test(NAME FilterComboBoxTests COMMAND testFilterComboBox)

# 自动化测试不需要真实显示器；offscreen 平台也适用于无桌面的 CI 环境。
# The test needs no physical display; the offscreen platform also works in headless CI.
set_tests_properties(FilterComboBoxTests PROPERTIES
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)

if(WIN32)
    # Windows 默认不会从 Qt 的安装目录查找运行库。由导入的 qmake 目标定位
    # Qt bin 目录，并仅为测试进程把它临时加到 PATH 开头。
    # Windows does not normally search the Qt installation for runtime DLLs. Locate
    # Qt's bin directory from the imported qmake target and prepend it to PATH only
    # for the test process.
    get_target_property(QT_QMAKE_EXECUTABLE
        Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
    get_filename_component(QT_RUNTIME_DIRECTORY
        "${QT_QMAKE_EXECUTABLE}" DIRECTORY)
    set_tests_properties(FilterComboBoxTests PROPERTIES
        ENVIRONMENT_MODIFICATION
            "PATH=path_list_prepend:${QT_RUNTIME_DIRECTORY}"
    )
endif()
