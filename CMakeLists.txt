cmake_minimum_required(VERSION 3.28)

project(cpack
        VERSION 1.0.0
        DESCRIPTION "CPack Serialization Library"
        LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
include(build-utils/cmake-libs/codechecker.cmake)
include(build-utils/cmake-libs/cunit.cmake)
include(build-utils/cmake-libs/general_utils.cmake)

# Component Features
option("ENABLE_CPACK_TESTS" "Enable Testing" OFF)
option("ENABLE_CPACK_DOCS" "Enable Documentation" OFF)

set(CPACK_GENERATOR "")
set_crosscompile()

if ("${CMAKE_BUILD_TYPE}" STREQUAL "Release" )
    include(CPack)
    set(CPACK_PACKAGE_NAME "ccrypt")
    set(CPACK_PACKAGE_VERSION ${CMAKE_PROJECT_VERSION})
endif ()


add_subdirectory(src)

if (ENABLE_CPACK_DOCS)
    message(STATUS "Docs: ${ENABLE_CPACK_DOCS} building documentation")

    find_package(Doxygen
            REQUIRED dot
            OPTIONAL_COMPONENTS mscgen dia)

    set(DOXYGEN_GENERATE_HTML YES)
    set(DOXYGEN_GENERATE_MAN YES)
    set(DOXYGEN_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/output/docs/)
    set(DOXYGEN_EXCLUDE_PATTERNS "*/build*")
    doxygen_add_docs(doxygen ${PROJECT_SOURCE_DIR}
            COMMENT "Generating Documentation"
            ALL
    )

    install(DIRECTORY ${DOXYGEN_OUTPUT_DIRECTORY}/html DESTINATION docs/)
    install(DIRECTORY ${DOXYGEN_OUTPUT_DIRECTORY}/man DESTINATION usr/share/)
endif ()

if (ENABLE_CPACK_TESTS)
    message(STATUS "Tests: ${ENABLE_CPACK_TESTS} Fetching cunit")
    fetch_cunit()
    enable_testing()
    add_subdirectory(tests)
endif ()

if (ENABLE_CPACK_CODECHECKER)
    run_codechecker()
endif ()