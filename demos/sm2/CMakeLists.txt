# SM2 demos: one executable per .cpp. Build target sm2_demos for all.

set(TYPELIST_SM2_DEMOS
    01-flat-door
    02-data
    03-nested
    04-parallel
    05-context
)

set(TYPELIST_SM2_DEMO_TARGETS)

foreach(demo ${TYPELIST_SM2_DEMOS})
    string(REPLACE "-" "_" target_stem "${demo}")
    set(target "sm2_demo_${target_stem}")
    add_executable(${target} "${demo}.cpp")
    target_link_libraries(${target} PRIVATE TypeList::TypeList)
    if(MSVC)
        target_compile_options(${target} PRIVATE /permissive-)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE -Wall -Wextra)
    endif()
    list(APPEND TYPELIST_SM2_DEMO_TARGETS ${target})
endforeach()

add_custom_target(sm2_demos DEPENDS ${TYPELIST_SM2_DEMO_TARGETS})
