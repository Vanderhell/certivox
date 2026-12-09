get_filename_component(PRODUCT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)
set(CERTIVOX_SOURCES
    "${PRODUCT_ROOT}/src/certivox_crc8_compute.c"
    "${PRODUCT_ROOT}/src/certivox_crc16_compute.c"
    "${PRODUCT_ROOT}/src/certivox_crc24_compute.c"
    "${PRODUCT_ROOT}/src/certivox_crc32_compute.c"
    "${PRODUCT_ROOT}/src/certivox_crc64_compute.c"
    "${PRODUCT_ROOT}/src/certivox_crc_update_byte_u32.c"
    "${PRODUCT_ROOT}/src/certivox_crc_combine_u32.c"
    "${PRODUCT_ROOT}/src/certivox_crc_reflect_poly_u32.c"
    "${PRODUCT_ROOT}/src/certivox_hamming74_encode.c"
    "${PRODUCT_ROOT}/src/certivox_hamming74_decode.c"
    "${PRODUCT_ROOT}/src/certivox_hamming84_encode.c"
    "${PRODUCT_ROOT}/src/certivox_hamming84_decode.c"
    "${PRODUCT_ROOT}/src/certivox_secded_parity_u32.c"
    "${PRODUCT_ROOT}/src/certivox_secded_check_u32.c")
option(CERTIVOX_HW_TRACE "Instrument Certivox API calls for cycle profiling" ON)
set(CERTIVOX_HW_SUPPORT_SOURCES)
if(CERTIVOX_HW_TRACE)
    list(APPEND CERTIVOX_HW_SUPPORT_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "main.c" ${CERTIVOX_HW_SUPPORT_SOURCES} ${CERTIVOX_SOURCES}
    INCLUDE_DIRS "${PRODUCT_ROOT}/include")
target_compile_options(${COMPONENT_LIB} PRIVATE -O3)
if(CERTIVOX_HW_TRACE)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE CERTIVOX_HW_TRACE=1)
    target_compile_options(${COMPONENT_LIB} PRIVATE -finstrument-functions)
endif()
