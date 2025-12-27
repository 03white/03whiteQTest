
project(04-snake VERSION 0.1 LANGUAGES CXX)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/bin)
set(PROJECT_SOURCES
        main.cpp
        mainWindow.cpp
        mainWindow.h
)
add_executable(${PROJECT_NAME}
            ${PROJECT_SOURCES}
)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
