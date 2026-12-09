# Two tests per case, the second one with EXT_NO_BUILTINS: the case is
# compiled with -fsyntax-only and checked against its EXPECT header by the
# check.cmake of the State Machine cases.
if(MSVC OR NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    return()
endif()

set(check "${CMAKE_CURRENT_SOURCE_DIR}/../../compile_fail/check.cmake")

get_target_property(include_dirs TypeList INTERFACE_INCLUDE_DIRECTORIES)
list(APPEND include_dirs "${CMAKE_CURRENT_SOURCE_DIR}")
list(JOIN include_dirs "|" include_dirs)

separate_arguments(flags NATIVE_COMMAND "${CMAKE_CXX_FLAGS}")
list(APPEND flags ${CMAKE_CXX23_STANDARD_COMPILE_OPTION})
set(flags_no_builtins ${flags} -DEXT_NO_BUILTINS)
list(JOIN flags "|" flags)
list(JOIN flags_no_builtins "|" flags_no_builtins)

file(GLOB cases CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
foreach(case ${cases})
    get_filename_component(name "${case}" NAME_WE)
    foreach(variant "" "no_builtins.")
        if(variant STREQUAL "")
            set(variant_flags "${flags}")
        else()
            set(variant_flags "${flags_no_builtins}")
        endif()
        add_test(NAME sm2.compile_fail.${variant}${name}
            COMMAND ${CMAKE_COMMAND}
                "-DCXX=${CMAKE_CXX_COMPILER}"
                "-DFLAGS=${variant_flags}"
                "-DINCLUDE_DIRS=${include_dirs}"
                "-DCASE=${case}"
                -P "${check}"
        )
        set_tests_properties(sm2.compile_fail.${variant}${name} PROPERTIES
            LABELS compile_fail
        )
    endforeach()
endforeach()
