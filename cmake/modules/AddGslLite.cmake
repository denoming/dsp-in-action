include(FetchContent)

FetchContent_Declare(gsl-lite
    GIT_REPOSITORY https://github.com/gsl-lite/gsl-lite.git
    GIT_TAG v1.1.0
    EXCLUDE_FROM_ALL
)

FetchContent_MakeAvailable(gsl-lite)
