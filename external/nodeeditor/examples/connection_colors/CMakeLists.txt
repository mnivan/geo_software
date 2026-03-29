file(GLOB_RECURSE CPPS  ./*.cpp)
file(GLOB_RECURSE HS  ./*.hpp)

add_executable(connection_colors ${CPPS} ${HS})

target_link_libraries(connection_colors nodes)
