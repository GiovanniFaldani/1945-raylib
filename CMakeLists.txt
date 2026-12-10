cmake_minimum_required(VERSION 3.20)
project(1945-raylib LANGUAGES C)

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.c")
file(GLOB_RECURSE PROJECT_HEADERS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/include/*.h")

add_executable(1945 ${PROJECT_SOURCES} ${PROJECT_HEADERS})
target_include_directories(1945 PRIVATE "${CMAKE_SOURCE_DIR}/include")

if(WIN32)
    set(RAYLIB_DLL "${CMAKE_SOURCE_DIR}/lib/raylib.dll")
    set(RAYLIB_IMPLIB "${CMAKE_SOURCE_DIR}/lib/raylibdll.lib")

    if(NOT EXISTS "${RAYLIB_IMPLIB}")
        message(FATAL_ERROR "Missing raylib import library in ${CMAKE_SOURCE_DIR}/lib")
    endif()

    if(NOT EXISTS "${RAYLIB_DLL}")
        message(FATAL_ERROR "Missing dynamic library: ${RAYLIB_DLL}")
    endif()

    add_library(raylib_dynamic SHARED IMPORTED)
    set_target_properties(raylib_dynamic PROPERTIES
        IMPORTED_LOCATION "${RAYLIB_DLL}"
        IMPORTED_IMPLIB "${RAYLIB_IMPLIB}"
    )
    target_link_libraries(1945 PRIVATE raylib_dynamic)
else()
    message(FATAL_ERROR "This project is configured for the Windows raylib.dll build")
endif()

set_target_properties(1945 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/debug"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Release"
)

add_custom_command(TARGET 1945 POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${RAYLIB_DLL}" "$<TARGET_FILE_DIR:1945>"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:1945>/assets"
)
