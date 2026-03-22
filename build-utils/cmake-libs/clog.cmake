function(fetch_clog)
    include(FetchContent)
    set(ENV{GIT_SSL_NO_VERIFY} "true")
    FetchContent_Declare(clog
            GIT_REPOSITORY https://code.levelup.cce.af.mil/abasagoitia-utils/clog.git
            GIT_TAG main
            CMAKE_ARGS
            -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
            -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
    )
    FetchContent_MakeAvailable(clog)
endfunction()