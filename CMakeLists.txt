cmake_minimum_required(VERSION 2.6...3.26)

include(ExternalProject)

option(HA_CLI "Build HA client" OFF)
option(LIBHA_TEST "Build libha tests" OFF)
option(SYSTEM_ZLOG "Use system zlog" ON)

if (NOT SYSTEM_ZLOG)
set(ZLOG_INSTALL_DIR ${CMAKE_CURRENT_BINARY_DIR}/zlog/)
set(ZLOG_LIBDIR ${ZLOG_INSTALL_DIR}/${CMAKE_INSTALL_PREFIX}/lib)
set(ZLOG_INCDIR ${ZLOG_INSTALL_DIR}/${CMAKE_INSTALL_PREFIX}/include)
ExternalProject_Add(
	libzlog
	GIT_REPOSITORY "https://github.com/HardySimpson/zlog.git"
	GIT_TAG 21a47854af38e51d63411e66bc249c47f4294901
	INSTALL_DIR ${ZLOG_INSTALL_DIR}
	INSTALL_COMMAND
		DESTDIR=<INSTALL_DIR> make install
)

include_directories(${ZLOG_INCDIR})
link_directories(${ZLOG_LIBDIR})

install(
    DIRECTORY ${ZLOG_INSTALL_DIR}
    DESTINATION ${CMAKE_INSTALL_PREFIX}
    USE_SOURCE_PERMISSIONS
)
endif()

project(libha)

include_directories(
        ${CMAKE_CURRENT_SOURCE_DIR}/
        ${CMAKE_CURRENT_BINARY_DIR}/include/
)

add_custom_target(libha_include
  ALL
  DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/include/libha/ha.h
)

add_custom_command(
  OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/include/libha/ha.h
  COMMAND mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/include/libha
  COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/ha.h ${CMAKE_CURRENT_BINARY_DIR}/include/libha
)

add_library(libha ${CMAKE_CURRENT_BINARY_DIR}/include/libha/ha.h ha.c)
target_link_libraries(libha rest curl json-c)

set_target_properties(libha PROPERTIES
    PUBLIC_HEADER ${CMAKE_CURRENT_BINARY_DIR}/include/libha/ha.h
)

install(TARGETS libha PUBLIC_HEADER DESTINATION include/libha)

if (LIBHA_TEST)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/test)
endif()

if(HA_CLI)
add_executable(ha_cli cmdline.c ha_cli.c)
target_link_libraries(ha_cli libha rest confuse zlog)
endif()

# uninstall target
if(NOT TARGET uninstall)
  configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake_uninstall.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake"
    IMMEDIATE @ONLY)

  add_custom_target(uninstall
    COMMAND ${CMAKE_COMMAND} -P ${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake)
endif()
