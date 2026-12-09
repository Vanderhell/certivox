#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <esp_cpu.h>
#include <sdkconfig.h>
#include <certivox/crc8_compute.h>
#include <certivox/crc16_compute.h>
#include <certivox/crc24_compute.h>
#include <certivox/crc32_compute.h>
#include <certivox/crc64_compute.h>
#include <certivox/crc_update_byte_u32.h>
#include <certivox/crc_combine_u32.h>
#include <certivox/crc_reflect_poly_u32.h>
#include <certivox/hamming74_encode.h>
#include <certivox/hamming74_decode.h>
#include <certivox/hamming84_encode.h>
#include <certivox/hamming84_decode.h>
#include <certivox/secded_parity_u32.h>
#include <certivox/secded_check_u32.h>
void hw_trace_dump(void);
#ifdef CERTIVOX_HW_TRACE
void hw_trace_reset(void);
#endif

static volatile uint64_t sink;
static uint8_t bytes[32];
static uint8_t c8,c74,c84,check;
static uint16_t c16;
static uint32_t c24,c32,reflected,corrected;
static uint64_t c64;

static bool verify_once(void){
    static const uint8_t known[]="123456789";
    uint8_t nibble=0u;
    bool ok=true;
    ok &= certivox_crc8_compute(known,9u,&c8) && c8==UINT8_C(0xF4);
    ok &= certivox_crc16_compute(known,9u,&c16) && c16==UINT16_C(0x4B37);
    ok &= certivox_crc24_compute(known,9u,&c24) && c24==UINT32_C(0x21CF02);
    ok &= certivox_crc32_compute(known,9u,&c32) && c32==UINT32_C(0xCBF43926);
    ok &= certivox_crc64_compute(known,9u,&c64) && c64==UINT64_C(0x6C40DF5F0B497347);
    ok &= certivox_crc_update_byte_u32(UINT32_MAX,(uint8_t)'1',UINT32_C(0xEDB88320))==UINT32_C(0x7C231048);
    ok &= certivox_crc32_compute((const uint8_t*)"1234",4u,&c32);
    uint32_t right=0u,whole=0u;
    ok &= certivox_crc32_compute((const uint8_t*)"56789",5u,&right);
    ok &= certivox_crc32_compute(known,9u,&whole);
    ok &= certivox_crc_combine_u32(c32,right,5u)==whole;
    ok &= certivox_crc_reflect_poly_u32(UINT32_C(0x04C11DB7),32u,&reflected)&&reflected==UINT32_C(0xEDB88320);
    ok &= certivox_hamming74_encode(UINT8_C(0x0B),&c74);
    ok &= certivox_hamming74_decode(c74,&nibble)==CERTIVOX_HAMMING74_SYNDROME_ZERO&&nibble==UINT8_C(0x0B);
    ok &= certivox_hamming84_encode(UINT8_C(0x0B),&c84);
    ok &= certivox_hamming84_decode(c84,&nibble)==CERTIVOX_HAMMING84_CLEAN&&nibble==UINT8_C(0x0B);
    ok &= certivox_secded_parity_u32(UINT32_C(0xA55A1234),&check);
    ok &= certivox_secded_check_u32(UINT32_C(0xA55A1234),check,&corrected)==CERTIVOX_SECDED_CLEAN&&corrected==UINT32_C(0xA55A1234);
    return ok;
}

void app_main(void){
    const uint32_t t0=esp_cpu_get_cycle_count();
    bool ok=verify_once();
    const uint32_t setup_cycles=esp_cpu_get_cycle_count()-t0;
#ifdef CERTIVOX_HW_TRACE
    hw_trace_reset();
#endif
    uint8_t decoded_nibble=0u;
    for(unsigned i=0u;i<sizeof(bytes);++i)bytes[i]=(uint8_t)(i*37u+11u);
    for(unsigned n=0u;n<64u;++n){
      (void)certivox_crc8_compute(bytes,sizeof(bytes),&c8);sink^=c8;
      (void)certivox_crc16_compute(bytes,sizeof(bytes),&c16);sink^=c16;
      (void)certivox_crc24_compute(bytes,sizeof(bytes),&c24);sink^=c24;
      (void)certivox_crc32_compute(bytes,sizeof(bytes),&c32);sink^=c32;
      (void)certivox_crc64_compute(bytes,sizeof(bytes),&c64);sink^=c64;
      sink^=certivox_crc_update_byte_u32(UINT32_C(0x12345678),(uint8_t)n,UINT32_C(0xEDB88320));
      sink^=certivox_crc_combine_u32(UINT32_C(0xCBF43926),UINT32_C(0x12345678),UINT32_C(32));
      (void)certivox_crc_reflect_poly_u32(UINT32_C(0x04C11DB7),32u,&reflected);sink^=reflected;
      (void)certivox_hamming74_encode((uint8_t)(n&15u),&c74);sink^=c74;
      (void)certivox_hamming74_decode(c74,&decoded_nibble);sink^=decoded_nibble;
      (void)certivox_hamming84_encode((uint8_t)(n&15u),&c84);sink^=c84;
      (void)certivox_hamming84_decode(c84,&decoded_nibble);sink^=decoded_nibble;
      const uint32_t secded_data=UINT32_C(0xA55A1234)+n;
      (void)certivox_secded_parity_u32(secded_data,&check);sink^=check;
      (void)certivox_secded_check_u32(secded_data,check,&corrected);sink^=corrected;
    }
    printf("CERTIVOX_ALL14_%s|passed=%u/14|setup_cycles=%lu|cpu_mhz=%u\n",ok?"PASS":"FAIL",ok?14u:0u,(unsigned long)setup_cycles,(unsigned)CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ);
#ifdef CERTIVOX_HW_TRACE
    hw_trace_dump();
#endif
}
