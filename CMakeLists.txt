cmake_minimum_required(VERSION 3.20)
project(okn-math LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Build tests" ON)
option(BUILD_SAMPLES "Build samples" ON)

# 递归收集 src 下所有 .cpp
file(GLOB_RECURSE ${PROJECT_NAME}_SRC
        CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(${PROJECT_NAME} STATIC ${${PROJECT_NAME}_SRC})
target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

# 示例可执行（递归 samples）
if(BUILD_SAMPLES)
    file(GLOB_RECURSE ${PROJECT_NAME}_SAMPLES
            CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/samples/*.cpp"
    )
    if(${PROJECT_NAME}_SAMPLES)
        add_executable(${PROJECT_NAME}_sample ${${PROJECT_NAME}_SAMPLES})
        target_link_libraries(${PROJECT_NAME}_sample PRIVATE ${PROJECT_NAME})
    endif()
endif()

# 测试（递归 tests）
if(BUILD_TESTS)
    enable_testing()
    file(GLOB_RECURSE ${PROJECT_NAME}_TESTS
            CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp"
    )
    if(${PROJECT_NAME}_TESTS)
        add_executable(${PROJECT_NAME}_tests ${${PROJECT_NAME}_TESTS})
        target_link_libraries(${PROJECT_NAME}_tests PRIVATE ${PROJECT_NAME})
        add_test(NAME ${PROJECT_NAME}_tests COMMAND ${PROJECT_NAME}_tests)
    endif()
endif()