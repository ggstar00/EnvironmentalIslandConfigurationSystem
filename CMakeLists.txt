cmake_minimum_required(VERSION 3.20)

project(IndustrialSCADA VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Qt automatic processing
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# MSVC specific settings for Qt6 C++17 compatibility
if(MSVC)
    add_compile_options(/Zc:__cplusplus)
    add_compile_options(/permissive-)
    add_compile_options(/utf-8)
endif()

# Find required Qt6 components
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Widgets
    Gui
    Network
    SerialPort
    Sql
    Charts
    PrintSupport
    Qml
    Quick
    QuickControls2
    Svg
    Concurrent
    WebSockets
    Multimedia
)

# Python integration (optional for Windows)
find_package(Python3 COMPONENTS Interpreter Development)
if(Python3_FOUND)
    message(STATUS "Python3 found: ${Python3_VERSION}")
    set(PYTHON_ENABLED ON)
else()
    message(WARNING "Python3 not found, Python scripting will be disabled")
    set(PYTHON_ENABLED OFF)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)
if(PYTHON_ENABLED)
    include_directories(${Python3_INCLUDE_DIRS})
endif()

# 共享的核心源文件
set(SHARED_SOURCES
    src/core/ApplicationManager.cpp
    src/core/DatabaseManager.cpp
    src/core/ConfigManager.cpp
    src/core/ProjectFile.cpp
    src/core/ProjectManager.cpp
    src/modules/designer/HMIDesigner.cpp
    src/modules/designer/GraphicElement.cpp
    src/modules/designer/ToolboxWidget.cpp
    src/modules/designer/DesignerGraphicsView.cpp
    src/modules/designer/DevicePropertiesPanel.cpp
    src/modules/designer/toolbox/ToolboxManager.cpp
    src/modules/designer/toolbox/ToolboxCategory.cpp
    src/modules/designer/toolbox/DesulfurizationToolbox.cpp
    src/modules/designer/toolbox/DenitrificationToolbox.cpp
    src/modules/designer/toolbox/DustRemovalToolbox.cpp
    src/modules/designer/toolbox/MonitoringInstrumentsToolbox.cpp
    src/modules/designer/commands/BaseCommand.cpp
    src/modules/designer/commands/MoveCommand.cpp
    src/modules/designer/commands/AlignCommand.cpp
    src/modules/designer/commands/DeleteCommand.cpp
    src/modules/designer/commands/CreateCommand.cpp
    src/modules/designer/commands/DragMoveCommand.cpp
    src/modules/designer/commands/DistributeCommand.cpp
    src/modules/designer/commands/KeyboardMoveCommand.cpp
    src/modules/communication/CommunicationManager.cpp
    src/modules/historian/HistorianManager.cpp
    src/modules/reporting/ReportDesigner.cpp
    src/modules/alarm/AlarmManager.cpp
    src/modules/control/ReverseControlManager.cpp
    src/modules/algorithm/AlgorithmScheduler.cpp
    src/modules/algorithm/ScriptEngine.cpp
    src/ui/NewProjectWizard.cpp
    src/stub_implementations.cpp
)

# Qt资源文件
qt_add_resources(RESOURCE_FILES
    resources/resources.qrc
)

# 开发端专用源文件
set(DESIGNER_SOURCES
    src/designer_main.cpp
    src/ui/DesignerWindow.cpp
)

# 运行端专用源文件
set(RUNTIME_SOURCES
    src/runtime_main.cpp
    src/ui/RuntimeWindow.cpp
)

# 创建开发端可执行文件 - SCADA Designer
add_executable(SCADADesigner ${SHARED_SOURCES} ${DESIGNER_SOURCES} ${RESOURCE_FILES})

# 创建运行端可执行文件 - SCADA Runtime  
add_executable(SCADARuntime ${SHARED_SOURCES} ${RUNTIME_SOURCES} ${RESOURCE_FILES})

# 为两个程序链接相同的Qt库
foreach(TARGET SCADADesigner SCADARuntime)
    target_link_libraries(${TARGET}
        Qt6::Core
        Qt6::Widgets
        Qt6::Gui
        Qt6::Network
        Qt6::SerialPort
        Qt6::Sql
        Qt6::Charts
        Qt6::PrintSupport
        Qt6::Qml
        Qt6::Quick
        Qt6::QuickControls2
        Qt6::Svg
        Qt6::Concurrent
        Qt6::WebSockets
        Qt6::Multimedia
    )

    # Link optional libraries
    if(PYTHON_ENABLED)
        target_link_libraries(${TARGET} ${Python3_LIBRARIES})
        target_compile_definitions(${TARGET} PRIVATE PYTHON_ENABLED)
    endif()

    # Platform-specific libraries
    if(WIN32)
        target_link_libraries(${TARGET} ws2_32 winmm)
    endif()

    # Compiler flags
    target_compile_definitions(${TARGET} PRIVATE
        QT_DISABLE_DEPRECATED_BEFORE=0x060000
    )
endforeach()

# 设置开发端特定定义
target_compile_definitions(SCADADesigner PRIVATE SCADA_DESIGNER_MODE)

# 设置运行端特定定义
target_compile_definitions(SCADARuntime PRIVATE SCADA_RUNTIME_MODE)

# Translation files
set(TS_FILES
    translations/scada_designer_zh_CN.ts
    translations/scada_designer_en_US.ts
)

# Find Qt6 LinguistTools for translation processing
find_package(Qt6 REQUIRED COMPONENTS LinguistTools)

# Generate .qm files from .ts files using qt6_add_lrelease
qt6_add_lrelease(SCADADesigner
    TS_FILES ${TS_FILES}
    QM_FILES_OUTPUT_VARIABLE QM_FILES
)

# Create translations directory in build
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/translations)

# Copy .qm files to build/translations directory
foreach(qm_file ${QM_FILES})
    get_filename_component(qm_filename ${qm_file} NAME)
    add_custom_command(TARGET SCADADesigner POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy ${qm_file} ${CMAKE_BINARY_DIR}/translations/${qm_filename}
        COMMENT "Copying ${qm_filename} to translations directory"
    )
endforeach()

# Install translation files to build directory
install(FILES ${QM_FILES}
    DESTINATION translations
)

# Install
install(TARGETS SCADADesigner SCADARuntime
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

message(STATUS "Building Industrial SCADA System with:")
message(STATUS "  - Designer Application: SCADADesigner.exe")
message(STATUS "  - Runtime Application: SCADARuntime.exe")
message(STATUS "  - Python Support: ${PYTHON_ENABLED}")
message(STATUS "  - Translation Files: ${TS_FILES}")
