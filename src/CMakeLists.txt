add_library(
    monray
    ${CMAKE_CURRENT_SOURCE_DIR}/features/tuple.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/color.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/canvas.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/matrix.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/transform.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/ray.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/intersection.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/objects/object.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/objects/test_shape.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/objects/sphere.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/objects/plane.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/light.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/material.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/world.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/features/camera.cc
)

target_include_directories(
    monray
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/features
    ${CMAKE_CURRENT_SOURCE_DIR}/features/objects
    ${CMAKE_CURRENT_SOURCE_DIR}/utils
)

add_executable(
    app
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cc
)

target_link_libraries(
   app
   monray
)
