cmake_minimum_required(VERSION 3.16)

project(CppPlayground4 LANGUAGES CXX)

add_executable(CppPlayground4 main.cpp
 test1.cpp
)

target_sources(CppPlayground4 PRIVATE
    Lists/Logic.h
    Lists/Print.h
    Lists/EListBasic.h
    Lists/TListBasic.h
    Lists/Lists.h
    Lists/Alias.h
    Lists/Loop.h
    Lists/AListBasic.h
    Lists/Values.h
    Lists/StringLiteral.h
    Lists/ListToStream.h
    Lists/ValuesBasic.h
    Lists/Signature.h
    Lists/AnyPtr.h
    Lists/ArgDispatcher.h
    Lists/MTList.h
    Lists/TFunction.h
    Lists/Tuple.h
    Lists/CascadeCall.h
    Lists/SMFront.h
    Lists/SMConverter.h
    Lists/SMBack.h
    Lists/SMCore.h
    Lists/StateMachine.h
    test1.h
)

target_compile_features(CppPlayground4 PRIVATE cxx_std_23)

include(GNUInstallDirs)
install(TARGETS CppPlayground4
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
