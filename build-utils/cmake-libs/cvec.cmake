function(fetch_cvec)
    include(FetchContent)
    set(ENV{GIT_SSL_NO_VERIFY} "true")
    FetchContent_Declare(cvec
            GIT_REPOSITORY https://code.levelup.cce.af.mil/abasagoitia-utils/cvec.git
            GIT_TAG main
            CMAKE_ARGS
            -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
            -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
    )
    FetchContent_MakeAvailable(cvec)
endfunction()