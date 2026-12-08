# One test per case: the case is compiled with -fsyntax-only and checked
# against its EXPECT header by check.cmake.
if(MSVC OR NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    return()
endif()

get_target_property(include_dirs TypeList INTERFACE_INCLUDE_DIRECTORIES)
list(APPEND include_dirs "${CMAKE_CURRENT_SOURCE_DIR}")
list(JOIN include_dirs "|" include_dirs)

separate_arguments(flags NATIVE_COMMAND "${CMAKE_CXX_FLAGS}")
list(APPEND flags ${CMAKE_CXX23_STANDARD_COMPILE_OPTION})
list(JOIN flags "|" flags)

file(GLOB cases CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
foreach(case ${cases})
    get_filename_component(name "${case}" NAME_WE)
    add_test(NAME compile_fail.${name}
        COMMAND ${CMAKE_COMMAND}
            "-DCXX=${CMAKE_CXX_COMPILER}"
            "-DFLAGS=${flags}"
            "-DINCLUDE_DIRS=${include_dirs}"
            "-DCASE=${case}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/check.cmake"
    )
    set_tests_properties(compile_fail.${name} PROPERTIES
        LABELS compile_fail
    )
endforeach()
