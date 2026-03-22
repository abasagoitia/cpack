function(fetch_cconfigs)
    include(FetchContent)
    set(ENV{GIT_SSL_NO_VERIFY} "true")
    FetchContent_Declare(cconfigs
            GIT_REPOSITORY https://code.levelup.cce.af.mil/abasagoitia-utils/cconfigs.git
            GIT_TAG main
    )
    FetchContent_MakeAvailable(cconfigs)
    file(COPY ${CMAKE_BINARY_DIR}/_deps/cconfigs-src/.clang-tidy
         DESTINATION ${PROJECT_SOURCE_DIR}/
    )
    file(COPY ${CMAKE_BINARY_DIR}/_deps/cconfigs-src/.clang-format
            DESTINATION ${PROJECT_SOURCE_DIR}/
    )
endfunction()