# Runs the demo core through the SDL adapter (under a virtual X display, dummy audio) and
# through the headless backend with the same script; the frame hash lines must be equal
# and the SDL window readback must show no pixel mismatch.
file(MAKE_DIRECTORY "${WORK_DIR}/save_sdl" "${WORK_DIR}/save_hl")
file(WRITE "${WORK_DIR}/parity.script" "0 key RIGHT\n100 key DOWN\n200 key s\n300 key ENTER\n900 key q\n")
set(ENV{SDL_AUDIODRIVER} dummy)
execute_process(COMMAND "${XVFB_RUN}" -a "${SDL_DEMO}" --script "${WORK_DIR}/parity.script"
    --save "${WORK_DIR}/save_sdl" OUTPUT_VARIABLE sdl_out RESULT_VARIABLE sdl_rc)
execute_process(COMMAND "${HEADLESS_DEMO}" "${WORK_DIR}/parity.script" "${WORK_DIR}/save_hl"
    OUTPUT_VARIABLE hl_out RESULT_VARIABLE hl_rc)
if(NOT sdl_rc EQUAL 0 OR NOT hl_rc EQUAL 0)
    message(FATAL_ERROR "run failed (sdl ${sdl_rc}, headless ${hl_rc})\n${sdl_out}\n${hl_out}")
endif()
string(REGEX MATCHALL "frame [0-9]+ [0-9a-f]+" sdl_frames "${sdl_out}")
string(REGEX MATCHALL "frame [0-9]+ [0-9a-f]+" hl_frames "${hl_out}")
if(NOT sdl_frames OR NOT "${sdl_frames}" STREQUAL "${hl_frames}")
    message(FATAL_ERROR "frame hashes differ:\nsdl: ${sdl_frames}\nheadless: ${hl_frames}")
endif()
if(NOT sdl_out MATCHES "[1-9][0-9]* frames checked, 0 pixel mismatches")
    message(FATAL_ERROR "readback check failed:\n${sdl_out}")
endif()
message(STATUS "SDL adapter matches headless: ${sdl_frames}")
