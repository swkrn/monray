add_library(
    monray
    ${CMAKE_CURRENT_SOURCE_DIR}/features/tuple.cc
)

target_include_directories(
    monray
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/features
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
