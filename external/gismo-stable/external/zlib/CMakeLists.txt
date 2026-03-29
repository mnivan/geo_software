######################################################################
## CMakeLists.txt --- zlib
## This file is part of the G+Smo library. 
## 
## Author: Angelos Mantzaflaris 
######################################################################

project(zlib)

#set(CMAKE_C_FLAGS    "${CMAKE_C_FLAGS} -H")

## #################################################################
## Collect files
## #################################################################

set(ZLIB_SOURCES
${gismo_custom_externals}/zlib/adler32.c
${gismo_custom_externals}/zlib/compress.c
${gismo_custom_externals}/zlib/crc32.c
${gismo_custom_externals}/zlib/deflate.c
${gismo_custom_externals}/zlib/gzclose.c
${gismo_custom_externals}/zlib/gzlib.c
${gismo_custom_externals}/zlib/gzread.c
${gismo_custom_externals}/zlib/gzwrite.c
${gismo_custom_externals}/zlib/infback.c
${gismo_custom_externals}/zlib/inffast.c
${gismo_custom_externals}/zlib/inflate.c
${gismo_custom_externals}/zlib/inftrees.c
${gismo_custom_externals}/zlib/trees.c
${gismo_custom_externals}/zlib/uncompr.c
${gismo_custom_externals}/zlib/zutil.c
)

set(ZLIB_HEADERS
${gismo_custom_externals}/zlib/crc32.h
${gismo_custom_externals}/zlib/deflate.h
${gismo_custom_externals}/zlib/gzguts.h
${gismo_custom_externals}/zlib/inffast.h
${gismo_custom_externals}/zlib/inffixed.h
${gismo_custom_externals}/zlib/inflate.h
${gismo_custom_externals}/zlib/inftrees.h
${gismo_custom_externals}/zlib/trees.h
${gismo_custom_externals}/zlib/zlib.h
${gismo_custom_externals}/zlib/zconf.h
${gismo_custom_externals}/zlib/zutil.h
)

# Apply same configuration as G+Smo
include( gsConfig)

if(CMAKE_C_COMPILER_ID MATCHES "MSVC")
  add_definitions(-D_CRT_NONSTDC_NO_WARNINGS)
  add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

#if(CMAKE_C_COMPILER_ID MATCHES "Clang")
#    STRING(REPLACE "-Wimplicit-function-declaration" "" CMAKE_C_FLAGS ${CMAKE_C_FLAGS})
#endif()

add_definitions(-DZ_PREFIX)   # use prefixed symbols
if (";${GISMO_OPTIONAL};" MATCHES ";gsOpennurbs;")
  add_definitions(-DMY_ZCALLOC) # use oncalloc() and onfree()
endif()

add_library(${PROJECT_NAME} OBJECT ${ZLIB_SOURCES} ${ZLIB_HEADERS})

set_target_properties(${PROJECT_NAME} PROPERTIES
COMPILE_DEFINITIONS "Z_PREFIX"
POSITION_INDEPENDENT_CODE ON
LINKER_LANGUAGE CXX
FOLDER "G+Smo extensions")

set(gismo_custom_EXTENSIONS ${gismo_custom_EXTENSIONS} $<TARGET_OBJECTS:zlib>
    CACHE INTERNAL "Gismo extensions to be included")
