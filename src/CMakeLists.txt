include(${CMAKE_CURRENT_SOURCE_DIR}/openapi-generator.cmake)

add_library(ha
        ${OPENAPI_GENERATOR_HDR}
        ${OPENAPI_GENERATOR_MODEL_HDR}
        ${OPENAPI_GENERATOR_API_HDR}
        ${OPENAPI_GENERATOR_EXT_HDR}
        ${OPENAPI_GENERATOR_SRC}
        ha.h ha.c climate.c light.c switch.c input_boolean.c utils.c)
target_link_libraries(ha PUBLIC ${CURL_LIBRARIES})
install(TARGETS ha DESTINATION lib)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/ha.h DESTINATION "include/libha/")
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/utils.h DESTINATION "include/libha/")
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/climate.h DESTINATION "include/libha/")
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/light.h DESTINATION "include/libha/")
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/switch.h DESTINATION "include/libha/")
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/input_boolean.h DESTINATION "include/libha/")

install(TARGETS ha
    EXPORT libhaConfig
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
export(TARGETS ha
    NAMESPACE libha::
    FILE "${CMAKE_CURRENT_BINARY_DIR}/libhaConfig.cmake"
)

install(EXPORT libhaConfig DESTINATION lib/cmake/libha
    NAMESPACE libha::
)

if(HA_CLI)
add_executable(ha_cli cmdline.c ha_cli.c)
target_link_libraries(ha_cli ha confuse zlog)
install(TARGETS ha_cli DESTINATION bin)
endif()
