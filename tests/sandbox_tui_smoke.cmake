function(check_eval expression expected_code expected_text)
    execute_process(
        COMMAND "${SANDBOX_TUI}" --eval "${expression}"
        RESULT_VARIABLE code
        OUTPUT_VARIABLE output
        ERROR_VARIABLE error
        TIMEOUT 3
    )
    string(STRIP "${output}${error}" actual)
    if(NOT code STREQUAL "${expected_code}" OR NOT actual STREQUAL "${expected_text}")
        message(FATAL_ERROR "'${expression}': exit=${code}, output='${actual}'")
    endif()
endfunction()

check_eval("2 + 2 * 3" 0 "Result: 8")
check_eval("(2 + 3) * 4" 0 "Result: 20")
check_eval("3.5 * (2 + 1)" 0 "Result: 10.5")
check_eval("2 / 0" 1 "Error: Math error: division by zero!")
check_eval("2 + * 3" 1 "Error: Expected numbers and binary operators; check the parentheses.")
check_eval("2 + (3 *" 1 "Error: Expected numbers and binary operators; check the parentheses.")
check_eval("2 @ 3" 1 "Error: Enter a numeric expression, e.g. (2 + 3) * 4.")
