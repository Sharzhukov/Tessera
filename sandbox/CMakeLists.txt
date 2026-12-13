if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")
    add_executable(tessera_sandbox main.cpp)
else()
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/_placeholder.cpp"
         "int main() { return 0; }\n")
    add_executable(tessera_sandbox "${CMAKE_CURRENT_BINARY_DIR}/_placeholder.cpp")
endif()

target_link_libraries(tessera_sandbox PRIVATE Tessera::Core)

tessera_apply_warnings(tessera_sandbox)
tessera_apply_sanitizers(tessera_sandbox)

set_target_properties(tessera_sandbox PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin"
)

if(TESSERA_BUILD_TUI)
    add_executable(tessera_sandbox_tui tui.cpp)
    target_link_libraries(tessera_sandbox_tui PRIVATE Tessera::Core ftxui::component)
    tessera_apply_warnings(tessera_sandbox_tui)
    tessera_apply_sanitizers(tessera_sandbox_tui)
    set_target_properties(tessera_sandbox_tui PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>"
    )
endif()
