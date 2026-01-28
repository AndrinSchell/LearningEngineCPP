

# Create a library from all source files
file(GLOB_RECURSE LIB_SOURCES 
    "utils/*.cpp"
)

add_library(TestProjLib STATIC ${LIB_SOURCES})

target_include_directories(TestProjLib PUBLIC 
    ${PROJECT_SOURCE_DIR}/include
)