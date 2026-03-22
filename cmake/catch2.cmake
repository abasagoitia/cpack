function(fetch_catch2)
    FetchContent_Declare(catch2
            GIT_REPOSITORY git@github.com:catchorg/Catch2.git
            GIT_TAG v3.6.0
    )
    FetchContent_MakeAvailable(catch2)
    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
    include(CTest)
    include(Catch)
endfunction()