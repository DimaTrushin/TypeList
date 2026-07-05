cmake_minimum_required(VERSION 3.16)

project(CppPlayground4 LANGUAGES CXX)

add_executable(CppPlayground4 main.cpp
 test1.cpp
)

target_sources(CppPlayground4 PRIVATE
    Lists/Alias.h
    Lists/AListBasic.h
    Lists/AnyPtr.h
    Lists/ArgDispatcher.h
    Lists/CascadeCall.h
    Lists/EListBasic.h
    Lists/LContainers.h
    Lists/Lists.h
    Lists/ListToStream.h
    Lists/Logic.h
    Lists/Loop.h
    Lists/MTList.h
    Lists/Print.h
    Lists/Signature.h
    Lists/SMBack.h
    Lists/SMConverter.h
    Lists/SMCore.h
    Lists/SMFront.h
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

if(MSVC)
    target_compile_options(CppPlayground4 PRIVATE /std:c++latest)
    target_compile_options(CppPlayground4 PRIVATE /permissive-)
else()
    target_compile_options(CppPlayground4 PRIVATE -std=c++26)
    # target_compile_options(TList PRIVATE -ftemplate-depth=10000)
endif()

include(GNUInstallDirs)
install(TARGETS CppPlayground4
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
