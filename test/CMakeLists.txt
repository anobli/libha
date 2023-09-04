project(test_libha)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/ha_client.conf ${CMAKE_CURRENT_BINARY_DIR}/ha_client.conf COPYONLY)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/zlog_ha.conf ${CMAKE_CURRENT_BINARY_DIR}/zlog_ha.conf COPYONLY)

add_executable(test_libha munit/munit.c ha_test.c)
target_link_libraries(test_libha libha confuse zlog)
