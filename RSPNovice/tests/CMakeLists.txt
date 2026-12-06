# MARK: - Google Test

include(FetchContent)

FetchContent_Declare(
  GoogleTest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.18.0
)

FetchContent_MakeAvailable(GoogleTest)

add_subdirectory(novice)
