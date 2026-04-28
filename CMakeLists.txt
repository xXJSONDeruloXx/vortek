cmake_minimum_required(VERSION 3.22.1)

project(Vortek C)
message("Building ${PROJECT_NAME}")

set(CMAKE_VERBOSE_MAKEFILE on)
set(WARNS "-Wall -Wno-unused-function")
if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    list(APPEND WARNS "-Wno-discarded-qualifiers")
else()
    list(APPEND WARNS "-Wno-incompatible-pointer-types-discards-qualifiers")
endif()
string(JOIN " " WARNS_STR ${WARNS})
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 ${WARNS_STR} -DVK_USE_PLATFORM_XLIB_KHR")

include_directories(include)

add_library(vulkan_vortek SHARED 
            src/main.c
            src/vulkan_calls.c
            src/vk_object.c
            src/vk_object_pool.c
            src/arrays.c
            src/descriptor_update_template.c
            src/ring_buffer.c)

if(ANDROID)
    target_compile_definitions(vulkan_vortek PRIVATE VORTEK_CLIENT)
    target_compile_definitions(vulkan_vortek PRIVATE VK_USE_PLATFORM_ANDROID_KHR=1)
    string(REGEX REPLACE "-Wl,--no-undefined( |$)" "" CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS}")
    find_library(log-lib log)
    find_library(android-lib android)
    target_link_libraries(vulkan_vortek ${log-lib} ${android-lib})
endif()