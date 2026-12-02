set(input "${CMAKE_CURRENT_BINARY_DIR}/tessera-cli-smoke-input.txt")
file(WRITE "${input}" "exit\n")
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
if(NOT status STREQUAL "0" OR banner EQUAL -1 OR farewell EQUAL -1)
    message(FATAL_ERROR "CLI smoke test failed (${status}): ${output}${error}")
endif()
