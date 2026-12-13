if(TESSERA_BUILD_LEGACY AND TARGET TesseraCore)
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.5.2
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(tessera_core_tests test_smoke.cpp)
    target_link_libraries(tessera_core_tests PRIVATE Tessera::Core Catch2::Catch2WithMain)
    tessera_apply_warnings(tessera_core_tests)
    tessera_apply_sanitizers(tessera_core_tests)

    set_target_properties(tessera_core_tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY         "${CMAKE_BINARY_DIR}/bin"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${CMAKE_BINARY_DIR}/bin"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin"
    )

    include(Catch)
    catch_discover_tests(tessera_core_tests)
endif()

if(TARGET tessera)
    add_test(NAME tessera.cli_starts_and_exits
        COMMAND "${CMAKE_COMMAND}"
            "-DTESSERA_CLI=$<TARGET_FILE:tessera>"
            "-DTESSERA_VERSION=${PROJECT_VERSION}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cli_smoke.cmake"
    )
endif()

if(TARGET tessera_tui)
    add_test(NAME tessera.tui_help
        COMMAND $<TARGET_FILE:tessera_tui> --help
    )
    set_tests_properties(tessera.tui_help PROPERTIES
        PASS_REGULAR_EXPRESSION "Tessera TUI"
        TIMEOUT 5
    )
endif()

if(TARGET tessera_sandbox_tui)
    add_test(NAME tessera.sandbox_tui_legacy_eval
        COMMAND "${CMAKE_COMMAND}"
            "-DSANDBOX_TUI=$<TARGET_FILE:tessera_sandbox_tui>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/sandbox_tui_smoke.cmake"
    )
    set_tests_properties(tessera.sandbox_tui_legacy_eval PROPERTIES TIMEOUT 10)
endif()
