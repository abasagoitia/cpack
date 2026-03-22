function (fetch_cunit)
    FetchContent_Declare(cunit
            GIT_REPOSITORY git@gitlab.com:cunity/cunit.git
            GIT_TAG 3.2.10
            SOURCE_SUBDIR CUnit/
    )
    FetchContent_MakeAvailable(cunit)
endfunction ()