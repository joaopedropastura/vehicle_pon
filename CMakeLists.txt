cmake_minimum_required(VERSION 3.18)
project(first_nop)

include(FetchContent)
set(FETCHCONTENT_UPDATES_DISCONNECTED ON)
FetchContent_Declare(libnop
    GIT_REPOSITORY https://nop.dainf.ct.utfpr.edu.br/nop-implementations/frameworks/nop-framework-cpp-4/nop-framework-cpp-4-kernel.git
    GIT_TAG master
)

set(LIBNOP_ENABLE_TBB OFF CACHE BOOL "" FORCE)
add_compile_definitions(LIBNOP_DISABLE_PARALLEL)
FetchContent_MakeAvailable(libnop)

include_directories(include/)

add_executable(first_nop src/main.cpp)
set_target_properties(first_nop PROPERTIES CXX_STANDARD 20)
target_link_libraries(first_nop libnop)
target_include_directories(first_nop PRIVATE ${libnop_SOURCE_DIR}/include)
