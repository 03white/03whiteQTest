project(QTProject VERSION 1.0.0 LANGUAGES CXX)

# 1. 设置C++标准（可选，但推荐）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. 查找并配置Qt库
# 假设你的项目需要Qt Core, Gui, Widgets 和 Concurrent
set(QT_VERSION 6) # 或者 5， 根据你的需求
set(REQUIRED_LIBS Core Gui Widgets Sql Svg)
set(CMAKE_PREFIX_PATH "D:/Qt/6.5.3/mingw_64;${CMAKE_PREFIX_PATH}") 
# 使用CMake的find_package来定位Qt
find_package(Qt${QT_VERSION} REQUIRED COMPONENTS ${REQUIRED_LIBS})

# 3. 设置Qt的自动处理功能（现代CMake推荐方式）
# 这行命令会自动为所有后续的 target 设置
# AUTOMOC, AUTOUIC, AUTORCC 等属性，极大简化开发。
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 4. 添加包含路径（可选，现代CMake通常通过target_link_libraries自动传递）
# include_directories(${Qt6Core_INCLUDE_DIRS}) # 通常不需要手动设置

# 5. 添加子模块
add_subdirectory(01-Music)
add_subdirectory(02-PrimordialComponentExample)
add_subdirectory(03-CustomComponentExample)
add_subdirectory(04-snake)
add_subdirectory(05-JinShanLessons)
