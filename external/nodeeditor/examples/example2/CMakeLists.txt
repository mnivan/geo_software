file(GLOB_RECURSE CPPS  ./*.cpp)
file(GLOB_RECURSE HS  ./*.hpp)

add_executable(example2 ${CPPS} ${HS})

target_link_libraries(example2 nodes)
