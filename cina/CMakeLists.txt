add_library(${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/skills.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/static_string.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/strong_type.cpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/type_factory.cpp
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

function(add_test test_name)
    add_executable(${test_name} ${CMAKE_CURRENT_SOURCE_DIR}/${test_name}.test.cpp)
    target_include_directories(${test_name} PRIVATE ${CINA_INCLUDE_DIR})
    target_link_libraries(${test_name} PRIVATE ${PROJECT_NAME} GTest::gtest_main)
    gtest_discover_tests(${test_name})
endfunction()

add_test(skills)
add_test(strong_type)
add_test(type_factory)