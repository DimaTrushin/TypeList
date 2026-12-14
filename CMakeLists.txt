cmake_minimum_required(VERSION 3.21)

project(TypeList LANGUAGES CXX)

add_library(TypeList INTERFACE)
add_library(TypeList::TypeList ALIAS TypeList)

target_include_directories(TypeList INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)
target_compile_features(TypeList INTERFACE cxx_std_23)

if(PROJECT_IS_TOP_LEVEL)
    set(CMAKE_CXX_STANDARD 23)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    add_executable(CppPlayground4
        main.cpp
        test1.cpp
    )

    target_sources(CppPlayground4 PRIVATE
        Lists/Alias.h
        Lists/AListBasic.h
        Lists/AnyFunction.h
        Lists/AnyObject.h
        Lists/AnyPtr.h
        Lists/Builtins.h
        Lists/Callable.h
        Lists/ArgDispatcher.h
        Lists/CascadeCall.h
        Lists/EListBasic.h
        Lists/LContainers.h
        Lists/Lists.h
        Lists/Logic.h
        Lists/Loop.h
        Lists/Print.h
        Lists/Signature.h
        Lists/SM2/Any.h
        Lists/SM2/Checks.h
        Lists/SM2/Core.h
        Lists/SM2/Cout.h
        Lists/SM2/Front.h
        Lists/SM2/Layout.h
        Lists/SM2/Logger.h
        Lists/SM2/Node.h
        Lists/SM2/Object.h
        Lists/SM2/Parallel.h
        Lists/SM2/Queue.h
        Lists/SM2/StateMachine.h
        Lists/SM2/Table.h
        Lists/SM2/Variant.h
        Lists/SMBack.h
        Lists/SMConverter.h
        Lists/SMCout.h
        Lists/SMCore.h
        Lists/SMFront.h
        Lists/SMLogger.h
        Lists/StateMachine.h
        Lists/StringLiteral.h
        Lists/TFunction.h
        Lists/TListBasic.h
        Lists/Tuple.h
        Lists/TypeName.h
        Lists/Values.h
        Lists/ValuesBasic.h
        test1.h
    )

    target_link_libraries(CppPlayground4 PRIVATE TypeList::TypeList)

    if(MSVC)
        target_compile_options(CppPlayground4 PRIVATE /permissive-)
    endif()

    include(GNUInstallDirs)
    install(TARGETS CppPlayground4
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )

    include(CTest)
    if(BUILD_TESTING)
        add_subdirectory(tests)
    endif()

    option(TYPELIST_BUILD_DEMOS "Build SM2 demos under demos/" ON)
    if(TYPELIST_BUILD_DEMOS)
        add_subdirectory(demos)
    endif()
endif()
