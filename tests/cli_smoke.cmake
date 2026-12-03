function(check_cli label feed expected_answers)
    set(input "${CMAKE_CURRENT_BINARY_DIR}/tessera-cli-smoke-${label}.txt")
    file(WRITE "${input}" "${feed}")
    execute_process(
        COMMAND "${TESSERA_CLI}"
        INPUT_FILE "${input}"
        OUTPUT_VARIABLE output
        ERROR_VARIABLE error
        RESULT_VARIABLE status
        TIMEOUT 5
    )
    file(REMOVE "${input}")
    string(FIND "${output}" "Tessera v${TESSERA_VERSION}" banner)
    string(FIND "${output}" "Bye." farewell)
    string(REGEX MATCHALL "= " answers "${output}")
    list(LENGTH answers count)
    if(NOT status STREQUAL "0" OR NOT error STREQUAL "" OR banner EQUAL -1
        OR farewell EQUAL -1 OR NOT count EQUAL expected_answers)
        message(FATAL_ERROR "${label} failed (${status}, ${count} responses): ${output}${error}")
    endif()
endfunction()

check_cli(exit "exit\n" 0)
check_cli(eof "" 0)
check_cli(ignores_blank_line "\n1 + 1\nexit\n" 1)
check_cli(stops_reading_at_exit "1 + 1\nexit\n2 + 2\n" 1)
