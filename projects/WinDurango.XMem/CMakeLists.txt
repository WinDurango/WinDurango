cmake_minimum_required(VERSION 4.0)
project(WinDurango.XMem VERSION 1.0.0)

set(VERSION_SUFFIX "-dev.1") # used for non-stable versions, otherwise blank
set(CMAKE_CXX_STANDARD 20)

set(FILES
    include/WinDurango.XMem/WinDurango.XMem.h
    src/WinDurango.XMem.cpp
    Exports.def
)

add_library(WinDurango.XMem SHARED ${FILES})

target_link_libraries(WinDurango.XMem PRIVATE WinDurango.Common)

target_include_directories(WinDurango.XMem PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include/WinDurango.XMem/
    ../WinDurango.Common/include/
)

target_link_options(WinDurango.XMem
    PUBLIC 
    $<$<CXX_COMPILER_ID:MSVC>:/FORCE:MULTIPLE>
)

set_target_properties(WinDurango.XMem PROPERTIES
    OUTPUT_NAME "xmem"
)
