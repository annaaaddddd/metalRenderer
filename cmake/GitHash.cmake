# Run at build time (cmake -P) so the hash in benchmark CSVs is always the
# commit the binary was built from, with "-dirty" for uncommitted changes.
# Only rewrites the header when the value changes, to avoid needless rebuilds.

execute_process(
    COMMAND git rev-parse --short=8 HEAD
    WORKING_DIRECTORY ${SOURCE_DIR}
    OUTPUT_VARIABLE HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET)
if(NOT HASH)
    set(HASH "unknown")
else()
    # Tracked files only: untracked scratch files don't make a build "dirty".
    execute_process(
        COMMAND git diff-index --quiet HEAD --
        WORKING_DIRECTORY ${SOURCE_DIR}
        RESULT_VARIABLE DIRTY)
    if(DIRTY)
        string(APPEND HASH "-dirty")
    endif()
endif()

set(CONTENT "#pragma once\n#define RENDERER_GIT_HASH \"${HASH}\"\n")
if(EXISTS ${OUTPUT})
    file(READ ${OUTPUT} OLD)
endif()
if(NOT "${OLD}" STREQUAL "${CONTENT}")
    file(WRITE ${OUTPUT} "${CONTENT}")
endif()
