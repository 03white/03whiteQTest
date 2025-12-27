project(03-CustomComponentExample)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/bin)
# 1. 创建app
add_executable(${PROJECT_NAME} 
    customScrollContainer.cpp
    customWidgets.cpp
    pushbutton.cpp
)
# 2. 链接Qt库（和其他依赖）
# 使用 PRIVATE 因为Qt Core是core_lib的私有依赖，
# 意味着使用core_lib的目标不需要知道它用了Qt Core。
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION}::Core
    Qt${QT_VERSION}::Gui # 如果需要的话
    Qt${QT_VERSION}::Widgets 
    Qt${QT_VERSION}::Svg
)
# 3. 如果有模块特定的头文件目录，可以在这里添加
# target_include_directories(core_lib PUBLIC include)