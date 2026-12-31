include_guard(GLOBAL)

option(ENABLE_CLANG_TIDY "Run clang-tidy during build" ON)

find_program(CLANG_TIDY_EXE NAMES clang-tidy)
find_program(CPPCHECK_EXE NAMES cppcheck)

# Apply clang-tidy to every compiled target in dir and its subdirectories
function(_apply_clang_tidy dir)
  get_property(targets DIRECTORY "${dir}" PROPERTY BUILDSYSTEM_TARGETS)
  foreach(target IN LISTS targets)
    get_target_property(type ${target} TYPE)
    if(type MATCHES "^(EXECUTABLE|STATIC_LIBRARY|SHARED_LIBRARY|MODULE_LIBRARY|OBJECT_LIBRARY)$")
      set_property(TARGET ${target} PROPERTY CXX_CLANG_TIDY
        "${CLANG_TIDY_EXE};--extra-arg=-Wno-unknown-warning-option;--extra-arg=-Wno-ignored-optimization-argument")
    endif()
  endforeach()

  get_property(subdirs DIRECTORY "${dir}" PROPERTY SUBDIRECTORIES)
  foreach(subdir IN LISTS subdirs)
    _apply_clang_tidy("${subdir}")
  endforeach()
endfunction()

function(setup_static_analysis)
  if(ENABLE_CLANG_TIDY AND CLANG_TIDY_EXE)
    foreach(dir IN LISTS ARGN)
      _apply_clang_tidy("${PROJECT_SOURCE_DIR}/${dir}")
    endforeach()
  elseif(ENABLE_CLANG_TIDY)
    message(WARNING "clang-tidy not found")
  endif()

  if(CPPCHECK_EXE)
    set(cache "${CMAKE_BINARY_DIR}/cppcheck-cache")
    file(MAKE_DIRECTORY "${cache}")
    add_custom_target(cppcheck
      COMMAND "${CPPCHECK_EXE}"
        "--project=${CMAKE_BINARY_DIR}/compile_commands.json"
        "--cppcheck-build-dir=${cache}"
        --enable=warning,style,performance,portability
        --inline-suppr
        --suppress=missingIncludeSystem
        "-i${CMAKE_BINARY_DIR}/_deps"
        "--suppress=*:*/_deps/*"
        "--suppress=constParameterCallback:*/benchmarks/*"
        "--suppress=ctuOneDefinitionRuleViolation:*/examples/*"
        --template=gcc
        --error-exitcode=1
      COMMENT "Running cppcheck"
      USES_TERMINAL
      VERBATIM)
  else()
    message(WARNING "cppcheck not found")
  endif()
endfunction()