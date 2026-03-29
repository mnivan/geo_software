file(GLOB_RECURSE CPPS  ./*.cpp)
file(GLOB_RECURSE HS  ./*.hpp)

add_executable(styles ${CPPS} ${HS})

target_link_libraries(styles nodes)
