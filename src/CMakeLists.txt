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

set_target_properties(libha PROPERTIES
    PUBLIC_HEADER ${CMAKE_CURRENT_BINARY_DIR}/include/libha/ha.h
)

install(TARGETS libha PUBLIC_HEADER DESTINATION include/libha)

target_link_libraries(libha rest curl json-c)

if(HA_CLI)
add_executable(ha_cli cmdline.c ha_cli.c)
target_link_libraries(ha_cli libha rest confuse zlog)
endif()
