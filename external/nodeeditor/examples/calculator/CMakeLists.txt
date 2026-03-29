file(GLOB_RECURSE CPPS  ./*.cpp)
file(GLOB_RECURSE HS  ./*.hpp)

add_executable(calculator ${CPPS} ${HS})

target_link_libraries(calculator nodes)
