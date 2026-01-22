cmake_minimum_required(VERSION 4.0)
project(TriChainCompiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置Qt路径
set(QT_PATH "C:/Qt/6.10.1/mingw_64")
set(CMAKE_PREFIX_PATH ${QT_PATH})

# 启用Qt自动处理
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 查找Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# 包含项目目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/gui)

# 明确列出所有源文件（而不是使用GLOB）
set(SOURCE_FILES
    src/main.cpp
    src/TriChain.hpp.cpp
    src/CodonTable.cpp
    src/CompilerEngine.cpp
    gui/mainwindow.cpp
    gui/gateitem.cpp
    gui/connection.cpp  # 确保这一行存在！
)

# UI文件
set(UI_FILES gui/mainwindow.ui)

# 创建可执行文件
add_executable(TriChainCompiler ${SOURCE_FILES} ${UI_FILES})

# 链接Qt库
target_link_libraries(TriChainCompiler
    Qt6::Core
    Qt6::Widgets
)

# Windows: 复制DLL文件
if(WIN32)
    add_custom_command(TARGET TriChainCompiler POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${QT_PATH}/bin/Qt6Core.dll"
        $<TARGET_FILE_DIR:TriChainCompiler>
        COMMENT "Copying Qt6Core.dll"
    )
    add_custom_command(TARGET TriChainCompiler POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${QT_PATH}/bin/Qt6Widgets.dll"
        $<TARGET_FILE_DIR:TriChainCompiler>
        COMMENT "Copying Qt6Widgets.dll"
    )
    add_custom_command(TARGET TriChainCompiler POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${QT_PATH}/bin/Qt6Gui.dll"
        $<TARGET_FILE_DIR:TriChainCompiler>
        COMMENT "Copying Qt6Gui.dll"
    )
endif()