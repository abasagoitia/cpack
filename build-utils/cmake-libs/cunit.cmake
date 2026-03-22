function (fetch_cunit)
    set(BACKUP "${CMAKE_BUILD_TYPE}")
    set(CMAKE_BUILD_TYPE "Debug")
    FetchContent_Declare(cunit
            GIT_REPOSITORY https://gitlab.com/cunity/cunit.git
            GIT_TAG 3.2.10
            SOURCE_SUBDIR CUnit/
            CMAKE_ARGS
            -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}
            -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
    )
    FetchContent_MakeAvailable(cunit)
    set(CMAKE_BUILD_TYPE "${BACKUP}")
endfunction ()