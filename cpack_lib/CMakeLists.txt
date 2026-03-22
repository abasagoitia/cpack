
add_library(cpack src/cpack.c)
target_include_directories(cpack
        PUBLIC include
        PRIVATE ${CMAKE_SOURCE_DIR}/common)
set_target_properties(cpack PROPERTIES PUBLIC_HEADER include/cpack.h)

if (ENABLE_CPACK_TESTS)
    add_subdirectory(tests)
endif ()

install(
        TARGETS cpack
        CONFIGURATIONS Debug
        ARCHIVE DESTINATION ${CMAKE_SOURCE_DIR}/release-debug/bin/
        PUBLIC_HEADER DESTINATION ${CMAKE_SOURCE_DIR}/release-debug/include/
)

install(
        TARGETS cpack
        CONFIGURATIONS Release
        ARCHIVE DESTINATION ${CMAKE_SOURCE_DIR}/release/bin/
        PUBLIC_HEADER DESTINATION ${CMAKE_SOURCE_DIR}/release/include/
)