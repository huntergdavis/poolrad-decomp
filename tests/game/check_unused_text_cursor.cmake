# The original has one text cursor, the printer's. struct ecl_vm still has two fields of that
# name, unused until the shared header changes. No game file may read or write them.
file(GLOB_RECURSE files "${GAME}/*.c" "${GAME}/*.h")
if(NOT files)
    message(FATAL_ERROR "no game files in '${GAME}'")
endif()
foreach(file IN LISTS files)
    file(READ "${file}" text)
    string(REGEX REPLACE "[ \t\r\n]+" "" text "${text}")
    if(text MATCHES "(->|[.])text_cursor_[xy]")
        message(SEND_ERROR "${file} uses the unused cursor of struct ecl_vm")
    endif()
endforeach()
