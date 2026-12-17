include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.16.0
    GIT_SHALLOW TRUE
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
get_target_property(TYPELIST_GTEST_INCLUDES gtest INTERFACE_INCLUDE_DIRECTORIES)
set_target_properties(gtest PROPERTIES
    INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${TYPELIST_GTEST_INCLUDES}"
)

set(TYPELIST_TEST_SOURCES
    Builtins_test.cpp
    ValuesBasic_test.cpp
    Values_test.cpp
    Logic_test.cpp
    TListBasic_test.cpp
    EListBasic_test.cpp
    AListBasic_test.cpp
    Lists_test.cpp
    LongSort_test.cpp
    Loop_test.cpp
    Alias_test.cpp
    Tuple_test.cpp
    StringLiteral_test.cpp
    TypeName_test.cpp
    Signature_test.cpp
    ArgDispatcher_test.cpp
    CascadeCall_test.cpp
    AnyPtr_test.cpp
    AnyObject_test.cpp
    Callable_test.cpp
    LongMixed_test.cpp
    StateMachine_test.cpp
)

include(GoogleTest)

# The same tests with the standard fallbacks instead of compiler builtins.
foreach(target typelist_tests typelist_tests_no_builtins)
    add_executable(${target} ${TYPELIST_TEST_SOURCES})
    target_link_libraries(${target} PRIVATE
        TypeList::TypeList
        GTest::gtest_main
    )
    if(MSVC)
        target_compile_options(${target} PRIVATE /permissive-)
    endif()
endforeach()

target_compile_definitions(typelist_tests_no_builtins PRIVATE EXT_NO_BUILTINS)

gtest_discover_tests(typelist_tests)
gtest_discover_tests(typelist_tests_no_builtins TEST_PREFIX "no_builtins.")

add_subdirectory(compile_fail)
add_subdirectory(sm2)
