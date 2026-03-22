add_library(cpack STATIC cpack.c)
target_include_directories(cpack PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(cpack PRIVATE -static)

install(
        TARGETS cpack
        ARCHIVE DESTINATION lib
)

install(
        FILES cpack.h
        DESTINATION include
)