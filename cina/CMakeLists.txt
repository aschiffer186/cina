add_library(${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/static_string.cpp
)
target_include_directories(${PROJECT_NAME} PUBLIC ${CINA_INCLUDE_DIR})