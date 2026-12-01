add_executable(Sandbox
    src/main.cpp
)

# Linking pulls in the engine's code and its PUBLIC include folder.
target_link_libraries(Sandbox PRIVATE Quanta quanta_warnings)
