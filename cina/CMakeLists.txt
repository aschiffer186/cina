add_library(${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/static_string.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/strong_type.cpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/utility.cpp
)
target_include_directories(${PROJECT_NAME} PUBLIC ${CINA_INCLUDE_DIR})

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        release-1.12.1
)
FetchContent_MakeAvailable(googletest)
include(GoogleTest)

add_executable(strong_type_test ${CMAKE_CURRENT_SOURCE_DIR}/strong_type.test.cpp)
target_include_directories(strong_type_test PRIVATE ${CINA_INCLUDE_DIR})
target_link_libraries(strong_type_test PRIVATE ${PROJECT_NAME} GTest::gtest_main)
gtest_discover_tests(strong_type_test)