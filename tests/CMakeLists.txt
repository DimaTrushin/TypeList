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

add_executable(typelist_tests
    ValuesBasic_test.cpp
    Values_test.cpp
    Logic_test.cpp
    TListBasic_test.cpp
    EListBasic_test.cpp
    AListBasic_test.cpp
    Lists_test.cpp
    Loop_test.cpp
    Tuple_test.cpp
    StringLiteral_test.cpp
    TypeName_test.cpp
    Signature_test.cpp
    ArgDispatcher_test.cpp
    CascadeCall_test.cpp
    AnyPtr_test.cpp
)

target_include_directories(typelist_tests PRIVATE
    "${CMAKE_SOURCE_DIR}"
)

target_link_libraries(typelist_tests PRIVATE
    GTest::gtest_main
)

if(MSVC)
    target_compile_options(typelist_tests PRIVATE /permissive-)
endif()

include(GoogleTest)
gtest_discover_tests(typelist_tests)
