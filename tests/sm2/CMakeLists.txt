# The tests of the State Machine v2 (Lists/SM2, namespace ext::SM2).

set(TYPELIST_SM2_HEADERS
    Core
    Front
    Table
    Checks
    Variant
    Layout
    Node
    StateMachine
    Parallel
    Logger
    Cout
    Queue
    Object
    Any
)

set(TYPELIST_SM2_TEST_SOURCES
    Front_test.cpp
    Table_test.cpp
    Checks_test.cpp
    Variant_test.cpp
    Flat_test.cpp
    Object_test.cpp
)

# One translation unit per header, the header first: it MUST compile alone.
foreach(header ${TYPELIST_SM2_HEADERS})
    set(source "${CMAKE_CURRENT_BINARY_DIR}/include/${header}_include.cpp")
    file(CONFIGURE OUTPUT "${source}" CONTENT
"#include \"Lists/SM2/@header@.h\"

#include <gtest/gtest.h>

TEST(SM2Include, @header@) {
}
" @ONLY)
    list(APPEND TYPELIST_SM2_TEST_SOURCES "${source}")
endforeach()

# The same tests with the standard fallbacks instead of compiler builtins.
foreach(target typelist_sm2_tests typelist_sm2_tests_no_builtins)
    add_executable(${target} ${TYPELIST_SM2_TEST_SOURCES})
    target_link_libraries(${target} PRIVATE
        TypeList::TypeList
        GTest::gtest_main
    )
    if(MSVC)
        target_compile_options(${target} PRIVATE /permissive-)
    endif()
endforeach()

target_compile_definitions(typelist_sm2_tests_no_builtins PRIVATE
    EXT_NO_BUILTINS
)

gtest_discover_tests(typelist_sm2_tests)
gtest_discover_tests(typelist_sm2_tests_no_builtins
    TEST_PREFIX "no_builtins."
)

add_subdirectory(compile_fail)
