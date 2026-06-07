cmake_minimum_required(VERSION 3.15)
project(ProcessSimulator VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

set(IMGUI_DIR vendor/imgui)

add_executable(ProcessSimulator
    src/main.cpp
    src/SimulationEngine.cpp
    src/FCFSScheduler.cpp
    src/RandomScheduler.cpp
    src/SJFScheduler.cpp
    src/PriorityScheduler.cpp
    src/RoundRobinScheduler.cpp
    src/SRTFScheduler.cpp
    src/PreemptivePriorityScheduler.cpp
    src/ProcessGenerator.cpp
    src/MetricsCollector.cpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(ProcessSimulator PRIVATE 
    include 
    ${IMGUI_DIR} 
    ${IMGUI_DIR}/backends
)

target_link_libraries(ProcessSimulator PRIVATE glfw OpenGL::GL)

if (APPLE)
    target_link_libraries(ProcessSimulator PRIVATE "-framework CoreFoundation" "-framework Cocoa" "-framework IOKit" "-framework CoreVideo")
endif()
