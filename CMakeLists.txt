cmake_minimum_required(VERSION 3.16)
project(mjavascript CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(WEB_SHELL_FILE "" CACHE FILEPATH "Optional Emscripten shell file")

if(EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX .html)
endif()

set(MJAVASCRIPT_SOURCES
    src/array.cpp
    src/ast.cpp
    src/compiler.cpp
    src/date.cpp
    src/function.cpp
    src/jsfunctions.cpp
    src/object.cpp
    src/virtualmachine.cpp
)

add_library(mjavascript_lib STATIC ${MJAVASCRIPT_SOURCES})
target_include_directories(mjavascript_lib PUBLIC src)

add_executable(mjavascript src/main.cpp)
target_link_libraries(mjavascript PRIVATE mjavascript_lib)

if(EMSCRIPTEN)
    # The prompt catches the interpreter's exceptions, which Emscripten
    # does not do by default
    target_compile_options(mjavascript_lib PUBLIC -fexceptions)
    target_link_options(mjavascript PRIVATE -fexceptions)
    target_link_options(mjavascript PRIVATE
        -sALLOW_MEMORY_GROWTH=1
        -sASYNCIFY
        "-sEXPORTED_RUNTIME_METHODS=[\"stringToNewUTF8\"]")
    if(WEB_SHELL_FILE)
        target_link_options(mjavascript PRIVATE --shell-file ${WEB_SHELL_FILE})
    endif()
else()
    enable_testing()
    foreach(test ast compiler gc lexer vm)
        add_executable(${test}_test src/tests/${test}_test.cpp)
        target_link_libraries(${test}_test PRIVATE mjavascript_lib)
        add_test(NAME ${test}_test COMMAND ${test}_test)
    endforeach()
endif()
