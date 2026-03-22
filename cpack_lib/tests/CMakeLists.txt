
add_executable(cpack_test cpack_tests.c)

target_link_libraries(cpack_test PRIVATE cunit cpack)
target_include_directories(cpack_test PRIVATE ${CMAKE_SOURCE_DIR}/common ${CMAKE_CURRENT_SOURCE_DIR})

add_test(cpack_test en_serialization_test)

install(
        TARGETS cpack_test
        CONFIGURATIONS Debug
        RUNTIME DESTINATION ${CMAKE_SOURCE_DIR}/common/tests/
)