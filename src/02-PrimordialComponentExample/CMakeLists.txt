project(02-PrimordialComponentExample)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_SOURCE_DIR}/build/bin)
set(CMAKE_AUTOMOC ON)
add_executable(${PROJECT_NAME}
    main.cpp
)
target_link_libraries( ${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION}::Core
    Qt${QT_VERSION}::Gui
    Qt${QT_VERSION}::Widgets
)