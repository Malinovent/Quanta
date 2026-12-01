# The engine is a STATIC library: its compiled code gets copied into each
# program that links it. (Lesson 1 notes explain static vs dynamic.)
add_library(Quanta STATIC
    src/Engine.cpp
)

# "PUBLIC" means: we need these headers, and so does anyone who links us.
target_include_directories(Quanta PUBLIC include)

target_link_libraries(Quanta PRIVATE quanta_warnings)

# Bake the project version into the code.
target_compile_definitions(Quanta PRIVATE
    QUANTA_VERSION="${PROJECT_VERSION}")
