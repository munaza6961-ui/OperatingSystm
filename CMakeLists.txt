cmake_minimum_required(VERSION 3.16)

project(NovaOS VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Qt 6 installation path used on the development computer.
# If Qt is installed elsewhere, update this path or remove this block
# and let CMake locate Qt from the system environment.
set(Qt6_DIR "C:/Qt/6.12.1/mingw_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(NovaOS
    main.cpp

    # Main application and page navigation
    src/ui/dashboard.cpp
    src/ui/dashboard.h
    src/ui/simulator_page.cpp
    src/ui/simulator_page.h

    # Operating-system algorithm implementations
    src/algorithms/cpu_scheduling.cpp
    src/algorithms/disk_scheduling.cpp
    src/algorithms/synchronization.cpp
    src/algorithms/memory_management.cpp
    src/algorithms/page_replacement.cpp
    src/algorithms/bankers_algorithm.cpp
)

target_include_directories(NovaOS PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(NovaOS PRIVATE Qt6::Widgets)
