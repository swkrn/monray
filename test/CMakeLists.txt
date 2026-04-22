# Fetch: GoogleTest
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)


enable_testing()

add_executable(
    test
    ${CMAKE_CURRENT_SOURCE_DIR}/features/tuple_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/color_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/canvas_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/matrix_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/transform_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/ray_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/intersection_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/objects/test_shape_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/objects/sphere_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/objects/plane_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/light_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/material_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/world_test.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/camera_test.cc
)
target_link_libraries(
    test
    GTest::gtest_main
    monray
)

include(GoogleTest)
gtest_discover_tests(test)
