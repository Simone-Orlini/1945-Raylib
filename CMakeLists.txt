cmake_minimum_required(VERSION 4.0)
project(1945-Raylib LANGUAGES C)

file(GLOB_RECURSE SOURCES src/*.c)
add_executable(1945 ${SOURCES})

target_include_directories(1945 PRIVATE "${CMAKE_SOURCE_DIR}/include")

# Windows configuration
if(WIN32)
    target_link_libraries(1945 PRIVATE "${CMAKE_SOURCE_DIR}/lib/win/raylibdll.lib")

    add_custom_command(
        TARGET 1945 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/lib/win/raylib.dll"
            "$<TARGET_FILE_DIR:1945>/raylib.dll"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/lib/win/raylibdll.lib"
            "$<TARGET_FILE_DIR:1945>/raylibdll.lib"
    )
elseif(UNIX AND NOT APPLE)
    set(RAYLIB_LINUX_LIB "${CMAKE_SOURCE_DIR}/lib/linux/libraylib.a")
    
    target_link_libraries(1945 PRIVATE "${RAYLIB_LINUX_LIB}" m pthread dl GL X11)
endif()

add_custom_command(
    TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:1945>/assets"   
)