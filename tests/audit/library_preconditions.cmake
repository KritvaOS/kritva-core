# Requirements: CORE-ERR-004
#
# Library precondition guard (CORE-ERR-004, audit finding KCI-CORE-03): a precondition or
# invariant check in the library must hold in every build, so it may not depend on NDEBUG.
#
# Inputs (-D): SOURCE_DIR, CXX_COMPILER, WORK_DIR (scratch directory for generated files)
#
# Two layers:
#   1. static: no file under include/ or src/ uses assert() or includes <cassert>, because
#      assert() compiles to nothing when NDEBUG is defined (every Release build);
#   2. compile: Result<T> and Result<void> are [[nodiscard]]. Ignoring a returned Result fails
#      to compile with -Werror=unused-result, and the same code with a (void) cast compiles
#      (the control, so a failure for any other reason is not mistaken for the diagnostic).

foreach(var SOURCE_DIR CXX_COMPILER WORK_DIR)
  if(NOT DEFINED ${var})
    message(FATAL_ERROR "library_preconditions.cmake: -D${var}=... is required")
  endif()
endforeach()

# 1. static scan
file(GLOB_RECURSE library_files "${SOURCE_DIR}/include/*.hpp" "${SOURCE_DIR}/src/*.cpp" "${SOURCE_DIR}/src/*.hpp")
list(LENGTH library_files library_count)
if(library_count LESS 20)
  message(FATAL_ERROR "precondition guard found only ${library_count} library files: wrong SOURCE_DIR?")
endif()
set(found "")
foreach(file IN LISTS library_files)
  # static_assert is not matched: the character before "assert" must not be part of a name.
  file(STRINGS "${file}" lines REGEX "(^|[^_A-Za-z0-9])assert[ \t]*\\(|#[ \t]*include[ \t]*<cassert>")
  foreach(line IN LISTS lines)
    string(STRIP "${line}" line)
    if(line STREQUAL "")
      continue()  # a ';' in the source line splits it into list items
    endif()
    file(RELATIVE_PATH rel "${SOURCE_DIR}" "${file}")
    string(APPEND found "\n  ${rel}: ${line}")
  endforeach()
endforeach()
if(NOT found STREQUAL "")
  message(FATAL_ERROR "library code uses assert(), which is removed when NDEBUG is defined; check the condition in every build instead:${found}")
endif()

# 2. [[nodiscard]] Result
file(MAKE_DIRECTORY "${WORK_DIR}")
set(prelude "#include <kritva/core/error/result.hpp>\nusing kritva::core::Result;\nResult<int> make_int();\nResult<void> make_void();\n")
file(WRITE "${WORK_DIR}/discard_int.cpp" "${prelude}void use() { make_int(); }\n")
file(WRITE "${WORK_DIR}/discard_void.cpp" "${prelude}void use() { make_void(); }\n")
file(WRITE "${WORK_DIR}/discard_control.cpp" "${prelude}void use() { (void)make_int(); (void)make_void(); }\n")
foreach(name control int void)
  execute_process(
    COMMAND "${CXX_COMPILER}" -std=c++20 -fsyntax-only -Werror=unused-result "-I${SOURCE_DIR}/include" "${WORK_DIR}/discard_${name}.cpp"
    RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE err)
  if(name STREQUAL "control")
    if(NOT rc EQUAL 0)
      message(FATAL_ERROR "control: a Result discarded with a (void) cast does not compile:\n${err}")
    endif()
  elseif(rc EQUAL 0)
    message(FATAL_ERROR "ignoring a returned Result<${name}> compiles without a diagnostic: Result<${name}> is not [[nodiscard]]")
  elseif(NOT err MATCHES "nodiscard|unused-result")
    message(FATAL_ERROR "ignoring a returned Result<${name}> failed for a reason other than [[nodiscard]]:\n${err}")
  endif()
endforeach()

message(STATUS "library preconditions: ${library_count} library files without assert(); Result is [[nodiscard]] (${CXX_COMPILER})")
