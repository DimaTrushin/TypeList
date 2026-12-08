# Compiles one case with -fsyntax-only and checks the result against the
# header of the case:
#   // EXPECT: compile        the case compiles;
#   // EXPECT: fail           the case does not compile, the output has
#   // EXPECT-ERROR: <text>   exactly one line containing "error:" and this
#                             line contains <text>.
# Usage: cmake -DCXX=<compiler> -DFLAGS=<flags> -DINCLUDE_DIRS=<dirs>
#              -DCASE=<file> -P check.cmake
# FLAGS and INCLUDE_DIRS are lists joined with "|".

file(STRINGS "${CASE}" expect REGEX "^// EXPECT: " LIMIT_COUNT 1)
string(REGEX REPLACE "^// EXPECT: " "" expect "${expect}")
file(STRINGS "${CASE}" expected_error REGEX "^// EXPECT-ERROR: "
     LIMIT_COUNT 1)
string(REGEX REPLACE "^// EXPECT-ERROR: " "" expected_error
       "${expected_error}")

if(expect STREQUAL "fail")
    if(expected_error STREQUAL "")
        message(FATAL_ERROR "${CASE}: EXPECT: fail needs EXPECT-ERROR")
    endif()
elseif(expect STREQUAL "compile")
    if(NOT expected_error STREQUAL "")
        message(FATAL_ERROR "${CASE}: EXPECT: compile with EXPECT-ERROR")
    endif()
else()
    message(FATAL_ERROR "${CASE}: no EXPECT: compile or EXPECT: fail")
endif()

string(REPLACE "|" ";" flags "${FLAGS}")
string(REPLACE "|" ";" include_dirs "${INCLUDE_DIRS}")
list(TRANSFORM include_dirs PREPEND "-I")
execute_process(
    COMMAND "${CXX}" ${flags} ${include_dirs} -fsyntax-only "${CASE}"
    RESULT_VARIABLE status
    OUTPUT_VARIABLE output
    ERROR_VARIABLE output
)

if(NOT status MATCHES "^[0-9]+$")
    message(FATAL_ERROR "${CASE}: the compiler failed: ${status}\n${output}")
endif()

# The output is not split into a list: diagnostics may contain ';'.
set(error_lines 0)
set(rest "${output}")
string(FIND "${rest}" "error:" position)
while(position GREATER -1)
    math(EXPR error_lines "${error_lines} + 1")
    string(SUBSTRING "${rest}" ${position} -1 rest)
    string(FIND "${rest}" "\n" line_end)
    if(line_end EQUAL -1)
        set(rest "")
    else()
        math(EXPR line_end "${line_end} + 1")
        string(SUBSTRING "${rest}" ${line_end} -1 rest)
    endif()
    string(FIND "${rest}" "error:" position)
endwhile()

if(expect STREQUAL "compile")
    if(NOT status EQUAL 0 OR NOT error_lines EQUAL 0)
        message(FATAL_ERROR "${CASE}: expected to compile\n${output}")
    endif()
    return()
endif()

if(status EQUAL 0)
    message(FATAL_ERROR "${CASE}: expected to fail, but compiles\n${output}")
endif()
if(NOT error_lines EQUAL 1)
    message(FATAL_ERROR
            "${CASE}: expected 1 error line, got ${error_lines}\n${output}")
endif()
string(REGEX MATCH "[^\n]*error:[^\n]*" error_line "${output}")
string(FIND "${error_line}" "${expected_error}" found)
if(found EQUAL -1)
    message(FATAL_ERROR
            "${CASE}: the error does not contain \"${expected_error}\"\n"
            "${output}")
endif()
