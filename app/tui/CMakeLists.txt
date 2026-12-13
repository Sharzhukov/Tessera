include(FetchContent)

# Keep the terminal library out of the installed Tessera SDK.
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
set(FTXUI_ENABLE_INSTALL OFF)
FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG        5cfed50702f52d51c1b189b5f97f8beaf5eaa2a6 # v6.1.9
)
FetchContent_MakeAvailable(ftxui)

add_executable(tessera_tui main.cpp)
target_link_libraries(tessera_tui PRIVATE ftxui::component)
tessera_apply_warnings(tessera_tui)
tessera_apply_sanitizers(tessera_tui)
set_target_properties(tessera_tui PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>"
)
