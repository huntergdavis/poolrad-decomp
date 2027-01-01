# The original has one text cursor, the printer's. struct ecl_vm still has two fields of that
# name, unused until the shared header changes. No game file may read or write them.
file(GLOB_RECURSE files "${GAME}/*.c")
foreach(file IN LISTS files)
    file(STRINGS "${file}" hits REGEX "(->|[.])[ ]*text_cursor_[xy]")
    if(hits)
        message(SEND_ERROR "${file} uses the unused cursor of struct ecl_vm: ${hits}")
    endif()
endforeach()
