project(01-frameless)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/bin)
file(GLOB SRC ${PROJECT_SOURCE_DIR}/*.cpp ${PROJECT_SOURCE_DIR}/components/*.cpp)
file(GLOB HEAD ${PROJECT_SOURCE_DIR}/*.h ${PROJECT_SOURCE_DIR}/components/*.h)    
# 1. 创建app
add_executable(${PROJECT_NAME} 
    ${SRC}
    ${HEAD}
    resources.qrc
)

# 2. 链接Qt库（和其他依赖）
# 使用 PRIVATE 因为Qt Core是core_lib的私有依赖，
# 意味着使用core_lib的目标不需要知道它用了Qt Core。
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION}::Core
    Qt${QT_VERSION}::Gui
    Qt${QT_VERSION}::Widgets
    Qt${QT_VERSION}::Svg
)

# 3. 如果有模块特定的头文件目录，可以在这里添加
# target_include_directories(core_lib PUBLIC include)
# 对于旧版GCC，添加文件系统库支持
# 设置Windows子系统为GUI（避免控制台窗口）
if(WIN32)
    if(MSVC)
        set_target_properties(${PROJECT_NAME} PROPERTIES
            WIN32_EXECUTABLE TRUE
        )
    else()
        # MinGW/GCC 使用链接器选项
        target_link_options(${PROJECT_NAME} PRIVATE
            "LINKER:-subsystem,windows"
        )
    endif()
endif()

# 对于MinGW，可能需要文件系统库
if(MINGW)
    target_link_libraries(${PROJECT_NAME} PRIVATE stdc++fs)
endif()
