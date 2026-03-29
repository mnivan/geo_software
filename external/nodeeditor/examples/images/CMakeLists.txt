file(GLOB_RECURSE CPPS  ./*.cpp)
file(GLOB_RECURSE HS  ./*.hpp)

add_executable(images ${CPPS} ${HS})

target_link_libraries(images nodes)
