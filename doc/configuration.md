# cmake配置qt项目
```cmake
cmake_minimum_required(VERSION 3.16)
project(QT LANGUAGES CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 自动处理 Qt 的 moc、uic、rcc
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_PREFIX_PATH "D:/Qt/6.5.3/mingw_64;${CMAKE_PREFIX_PATH}")
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/build/bin)
# 查找所需的 Qt6 组件
find_package(Qt6 COMPONENTS
    Core
    Gui
    Widgets
    Sql
    Svg
    REQUIRED # 有一个模块没找到就报错
)
file(GLOB SRC ${CMAKE_SOURCE_DIR}/src/*.cpp) 
file(GLOB HEAD ${CMAKE_SOURCE_DIR}/include/*.h)
include_directories(${CMAKE_SOURCE_DIR}/include)
# 添加可执行文件
add_executable(${PROJECT_NAME}
    ${SRC}
    ${HEAD}
)

# 链接 Qt 库
target_link_libraries(${PROJECT_NAME}
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Svg
)
# 在 add_executable 之后添加
# if(WIN32)
    # set_target_properties(CMsystem PROPERTIES
        # WIN32_EXECUTABLE TRUE
        # LINK_FLAGS "-Wl,-entry=mainCRTStartup"  # 使用MinGW的链接器参数格式，如果用MSVC编译的话，这里需要改动
    # )
# endif()
# 注意：在代码中使用 QUrl("qrc:/cpushbutton.wav") 引用
```