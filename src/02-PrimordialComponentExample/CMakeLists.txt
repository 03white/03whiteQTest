project(02-PrimordialComponentExample)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/bin)
add_executable(${PROJECT_NAME}
    TreeWidget.cpp
)
target_link_libraries( ${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION}::Core
    Qt${QT_VERSION}::Gui
    Qt${QT_VERSION}::Widgets
)