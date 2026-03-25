cmake_minimum_required(VERSION 3.18 FATAL_ERROR)

project(edamame VERSION 0.1.0)

find_package(PythonLibs REQUIRED)
include_directories(${PYTHON_INCLUDE_DIRS})

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS True)

set(pybind11_DIR ${PybindInstall})
find_package(pybind11 REQUIRED)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include_directories("app")
include_directories("core")
include_directories("test")
include_directories("bind")

file(GLOB AppSrcs "app/*.cpp")
file(GLOB CoreSrcs "core/*.cpp")
file(GLOB TestSrcs "test/*.cpp")
file(GLOB BindSrcs "bind/*.cpp")

add_compile_options(-fvisibility=hidden)
add_executable(edamame ${CoreSrcs} ${AppSrcs})
target_link_libraries(edamame ${PYTHON_LIBRARIES})
target_link_libraries(edamame pybind11::embed)

pybind11_add_module(edamamecore ${BindSrcs} ${CoreSrcs})

add_executable(testnetworks ${CoreSrcs} "test/testnetworks.cpp")
add_executable(testdata ${CoreSrcs} "test/testdata.cpp")
add_executable(testrng ${CoreSrcs} "test/testrng.cpp")
