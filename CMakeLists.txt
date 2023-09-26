cmake_minimum_required(VERSION 2.6...3.26)
project(libha)

include(ExternalProject)

option(HA_CLI "Build HA client" OFF)
option(LIBHA_TEST "Build libha tests" OFF)
option(SYSTEM_ZLOG "Use system zlog" ON)

if (NOT SYSTEM_ZLOG)
message(WARNING "Not recommended! Always prefer distribution package whenever it is possible!")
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
    DESTINATION "/"
    USE_SOURCE_PERMISSIONS
)
endif()

find_package(OpenSSL)

if (OPENSSL_FOUND)
    message (STATUS "OPENSSL found")

    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DOPENSSL")
    if(CMAKE_VERSION VERSION_LESS 3.4)
        include_directories(${OPENSSL_INCLUDE_DIR})
        include_directories(${OPENSSL_INCLUDE_DIRS})
        link_directories(${OPENSSL_LIBRARIES})
    endif()

    message(STATUS "Using OpenSSL ${OPENSSL_VERSION}")
else()
    message (STATUS "OpenSSL Not found.")
endif()

if( (DEFINED CURL_INCLUDE_DIR) AND (DEFINED CURL_LIBRARIES))
    include_directories(${CURL_INCLUDE_DIR})
    set(PLATFORM_LIBRARIES ${PLATFORM_LIBRARIES} ${CURL_LIBRARIES} )
else()
    find_package(CURL 7.58.0 REQUIRED)
    if(CURL_FOUND)
        include_directories(${CURL_INCLUDE_DIR})
        set(PLATFORM_LIBRARIES ${PLATFORM_LIBRARIES} ${CURL_LIBRARIES} )
    else(CURL_FOUND)
        message(FATAL_ERROR "Could not find the CURL library and development files.")
    endif()
endif()

include_directories(
        ${CMAKE_CURRENT_BINARY_DIR}/include/
        ${CMAKE_CURRENT_SOURCE_DIR}/src/
        ${CMAKE_CURRENT_SOURCE_DIR}/src/generated/
        ${CMAKE_CURRENT_SOURCE_DIR}/src/generated/include/
)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/src)

if (LIBHA_TEST)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/test)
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
