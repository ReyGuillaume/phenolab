cmake_minimum_required(VERSION 3.15)

# Placeholder for tests - will be implemented in Phase 0.2
# For now, just a minimal test structure

add_executable(phenolab-test-stub
    core/test_stub.cpp
)

target_link_libraries(phenolab-test-stub PRIVATE phenolab-core)

add_test(NAME stub_test COMMAND phenolab-test-stub)
