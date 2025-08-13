cmake_minimum_required(VERSION 3.27)
project(MemoryManagement)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Define Windows-specific settings
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)  # Windows 7 or later
    set(PLATFORM_LIBS psapi)  # For memory functions on Windows
endif()

add_executable(MemoryManagement 
    mmap_demo.c
)

# Link libraries after the target is defined
if(WIN32)
    target_link_libraries(MemoryManagement ${PLATFORM_LIBS})
endif()
