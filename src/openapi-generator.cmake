set(CMAKE_ROOT_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../)
set(CMAKE_ROOT_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR}/../)

set(OPENAPI_GENERATOR_CMD java -jar ${CMAKE_ROOT_SOURCE_DIR}/external/openapi-generator-cli.jar
        generate -i ${CMAKE_ROOT_SOURCE_DIR}/hass.yaml -g c -o ${CMAKE_ROOT_BINARY_DIR}/generated)

if(NOT EXISTS ${CMAKE_ROOT_BINARY_DIR}/generated)
        execute_process(COMMAND ${OPENAPI_GENERATOR_CMD})
endif()

add_custom_target(openapi-generator
  DEPENDS ${CMAKE_ROOT_SOURCE_DIR}/hass.yaml
  COMMAND ${OPENAPI_GENERATOR_CMD}
)

file(GLOB_RECURSE OPENAPI_GENERATOR_HDR ${CMAKE_ROOT_BINARY_DIR}/generated/include/*.h)
file(GLOB_RECURSE OPENAPI_GENERATOR_MODEL_HDR ${CMAKE_ROOT_BINARY_DIR}/generated/model/*.h)
file(GLOB_RECURSE OPENAPI_GENERATOR_API_HDR ${CMAKE_ROOT_BINARY_DIR}/generated/api/*.h)
file(GLOB_RECURSE OPENAPI_GENERATOR_EXT_HDR ${CMAKE_ROOT_BINARY_DIR}/generated/external/*.h)
file(GLOB_RECURSE OPENAPI_GENERATOR_SRC
        ${CMAKE_ROOT_BINARY_DIR}/generated/model/*.c
        ${CMAKE_ROOT_BINARY_DIR}/generated/api/*.c
        ${CMAKE_ROOT_BINARY_DIR}/generated/external/*.c
        ${CMAKE_ROOT_BINARY_DIR}/generated/src/*.c
)

install(FILES ${OPENAPI_GENERATOR_HDR} DESTINATION "include/libha/include")
install(FILES ${OPENAPI_GENERATOR_MODEL_HDR} DESTINATION "include/libha/model")
install(FILES ${OPENAPI_GENERATOR_API_HDR} DESTINATION "include/libha/api")
install(FILES ${OPENAPI_GENERATOR_EXT_HDR} DESTINATION "include/libha/external")
