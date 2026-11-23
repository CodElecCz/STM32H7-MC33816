cmake_minimum_required(VERSION 3.22)

# ─────────────────────────────────────────────────────────────────────────────
# Toolchain – set via -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi-toolchain.cmake
# The variables below are fallbacks when the toolchain file is not used.
# ─────────────────────────────────────────────────────────────────────────────
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_SYSTEM_NAME      Generic)
    set(CMAKE_SYSTEM_PROCESSOR arm)
    set(CMAKE_C_COMPILER       arm-none-eabi-gcc)
    set(CMAKE_CXX_COMPILER     arm-none-eabi-g++)
    set(CMAKE_ASM_COMPILER     arm-none-eabi-gcc)
    set(CMAKE_OBJCOPY          arm-none-eabi-objcopy)
    set(CMAKE_SIZE             arm-none-eabi-size)
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
endif()



# ─────────────────────────────────────────────────────────────────────────────
# Project
# ─────────────────────────────────────────────────────────────────────────────
project(STM32H7-MC33816 C CXX ASM)

set(CMAKE_C_STANDARD    11)
set(CMAKE_CXX_STANDARD  17)

# ─────────────────────────────────────────────────────────────────────────────
# MCU flags (STM32H753ZI – Cortex-M7, FPv5-D16, hard-float)
# ─────────────────────────────────────────────────────────────────────────────
set(MCU_FLAGS
    -mcpu=cortex-m7
    -mthumb
    -mfpu=fpv5-d16
    -mfloat-abi=hard
)

# ─────────────────────────────────────────────────────────────────────────────
# Output directories – reuse the existing Debug/ and Release/ folders
# Default to Debug when CMAKE_BUILD_TYPE is not set
# ─────────────────────────────────────────────────────────────────────────────
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(BUILD_OUT_DIR ${CMAKE_SOURCE_DIR}/${CMAKE_BUILD_TYPE})

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BUILD_OUT_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${BUILD_OUT_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${BUILD_OUT_DIR})

# ─────────────────────────────────────────────────────────────────────────────
# Linker script
# ─────────────────────────────────────────────────────────────────────────────
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/STM32H753ZITX_FLASH.ld)

# ─────────────────────────────────────────────────────────────────────────────
# Common compiler defines (both configurations)
# ─────────────────────────────────────────────────────────────────────────────
set(COMMON_DEFINES
    USE_PWR_LDO_SUPPLY
    USE_HAL_DRIVER
    STM32H753xx
    "MBEDTLS_CONFIG_FILE=<mbedtls_config.h>"
)

# ─────────────────────────────────────────────────────────────────────────────
# Include directories
# ─────────────────────────────────────────────────────────────────────────────
set(INCLUDE_DIRS
    Core/Inc
    Drivers/STM32H7xx_HAL_Driver/Inc
    Drivers/STM32H7xx_HAL_Driver/Inc/Legacy
    Drivers/BSP/STM32H7xx_Nucleo
    Drivers/BSP/Components/lan8742
    Drivers/CMSIS/Device/ST/STM32H7xx/Include
    Drivers/CMSIS/Include
    Drivers/CMSIS/RTOS2/Include
    LWIP/App
    LWIP/Target
    LWIP/perf
    LWIP/shell
    MBEDTLS/App
    USB_DEVICE/App
    USB_DEVICE/Target
    Middlewares/Third_Party/LwIP/src/include
    Middlewares/Third_Party/LwIP/src/include/lwip
    Middlewares/Third_Party/LwIP/src/include/lwip/apps
    Middlewares/Third_Party/LwIP/src/include/lwip/priv
    Middlewares/Third_Party/LwIP/src/include/lwip/prot
    Middlewares/Third_Party/LwIP/src/include/netif
    Middlewares/Third_Party/LwIP/src/include/netif/ppp
    Middlewares/Third_Party/LwIP/src/include/compat/posix
    Middlewares/Third_Party/LwIP/src/include/compat/posix/arpa
    Middlewares/Third_Party/LwIP/src/include/compat/posix/net
    Middlewares/Third_Party/LwIP/src/include/compat/posix/sys
    Middlewares/Third_Party/LwIP/src/include/compat/stdc
    Middlewares/Third_Party/LwIP/system
    Middlewares/Third_Party/LwIP/system/arch
    Middlewares/Third_Party/FreeRTOS/Source/include
    Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2
    Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1
    Middlewares/Third_Party/mbedTLS/include
    Middlewares/Third_Party/mbedTLS/include/mbedtls
    Middlewares/Third_Party/mc33816
    Middlewares/ST/STM32_USB_Device_Library/Core/Inc
    Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc
)

# ─────────────────────────────────────────────────────────────────────────────
# Source files
# ─────────────────────────────────────────────────────────────────────────────

# Core
set(CORE_SRCS
    Core/Src/adc.c
    Core/Src/debug.c
    Core/Src/dwt_delay.c
    Core/Src/freertos.c
    Core/Src/main.c
    Core/Src/rtc.c
    Core/Src/stm32h7xx_hal_msp.c
    Core/Src/stm32h7xx_hal_timebase_tim.c
    Core/Src/stm32h7xx_it.c
    Core/Src/syscalls.c
    Core/Src/sysmem.c
    Core/Src/system_stm32h7xx.c
    Core/Src/systime.c
    Core/Startup/startup_stm32h753zitx.s
)

# HAL Driver
set(HAL_SRCS
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_adc.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_adc_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_cortex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_crc.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_crc_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_cryp.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_cryp_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_dma.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_dma_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_eth.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_eth_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_exti.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_flash.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_flash_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_gpio.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_hash.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_hash_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_hsem.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_i2c.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_i2c_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_mdma.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_pcd.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_pcd_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_pwr.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_pwr_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_qspi.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rcc.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rcc_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rng.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rng_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rtc.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_rtc_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_spi.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_spi_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_tim.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_tim_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_uart.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_uart_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_usart.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_hal_usart_ex.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_ll_delayblock.c
    Drivers/STM32H7xx_HAL_Driver/Src/stm32h7xx_ll_usb.c
)

# BSP
set(BSP_SRCS
    Drivers/BSP/STM32H7xx_Nucleo/stm32h7xx_nucleo.c
    Drivers/BSP/Components/lan8742/lan8742.c
)

# FreeRTOS
set(FREERTOS_SRCS
    Middlewares/Third_Party/FreeRTOS/Source/croutine.c
    Middlewares/Third_Party/FreeRTOS/Source/event_groups.c
    Middlewares/Third_Party/FreeRTOS/Source/list.c
    Middlewares/Third_Party/FreeRTOS/Source/queue.c
    Middlewares/Third_Party/FreeRTOS/Source/stream_buffer.c
    Middlewares/Third_Party/FreeRTOS/Source/tasks.c
    Middlewares/Third_Party/FreeRTOS/Source/timers.c
    Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2/cmsis_os2.c
    Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F/port.c
    Middlewares/Third_Party/FreeRTOS/Source/portable/MemMang/heap_4.c
    Middlewares/Third_Party/FreeRTOS/Source/portable/Common/mpu_wrappers_v2.c
)

# LwIP core
set(LWIP_SRCS
    Middlewares/Third_Party/LwIP/src/api/api_lib.c
    Middlewares/Third_Party/LwIP/src/api/api_msg.c
    Middlewares/Third_Party/LwIP/src/api/err.c
    Middlewares/Third_Party/LwIP/src/api/if_api.c
    Middlewares/Third_Party/LwIP/src/api/netbuf.c
    Middlewares/Third_Party/LwIP/src/api/netdb.c
    Middlewares/Third_Party/LwIP/src/api/netifapi.c
    Middlewares/Third_Party/LwIP/src/api/sockets.c
    Middlewares/Third_Party/LwIP/src/api/tcpip.c
    Middlewares/Third_Party/LwIP/src/core/altcp.c
    Middlewares/Third_Party/LwIP/src/core/altcp_alloc.c
    Middlewares/Third_Party/LwIP/src/core/altcp_tcp.c
    Middlewares/Third_Party/LwIP/src/core/def.c
    Middlewares/Third_Party/LwIP/src/core/dns.c
    Middlewares/Third_Party/LwIP/src/core/inet_chksum.c
    Middlewares/Third_Party/LwIP/src/core/init.c
    Middlewares/Third_Party/LwIP/src/core/ip.c
    Middlewares/Third_Party/LwIP/src/core/mem.c
    Middlewares/Third_Party/LwIP/src/core/memp.c
    Middlewares/Third_Party/LwIP/src/core/netif.c
    Middlewares/Third_Party/LwIP/src/core/pbuf.c
    Middlewares/Third_Party/LwIP/src/core/raw.c
    Middlewares/Third_Party/LwIP/src/core/stats.c
    Middlewares/Third_Party/LwIP/src/core/sys.c
    Middlewares/Third_Party/LwIP/src/core/tcp.c
    Middlewares/Third_Party/LwIP/src/core/tcp_in.c
    Middlewares/Third_Party/LwIP/src/core/tcp_out.c
    Middlewares/Third_Party/LwIP/src/core/timeouts.c
    Middlewares/Third_Party/LwIP/src/core/udp.c
    Middlewares/Third_Party/LwIP/src/core/ipv4/acd.c
    Middlewares/Third_Party/LwIP/src/core/ipv4/autoip.c
    Middlewares/Third_Party/LwIP/src/core/ipv4/dhcp.c
    Middlewares/Third_Party/LwIP/src/core/ipv4/etharp.c
    Middlewares/Third_Party/LwIP/src/core/ipv4/icmp.c
    Middlewares/Third_Party/LwIP/src/core/ipv4/igmp.c
    Middlewares/Third_Party/LwIP/src/core/ipv4/ip4.c
    Middlewares/Third_Party/LwIP/src/core/ipv4/ip4_addr.c
    Middlewares/Third_Party/LwIP/src/core/ipv4/ip4_frag.c
    Middlewares/Third_Party/LwIP/src/core/ipv6/dhcp6.c
    Middlewares/Third_Party/LwIP/src/core/ipv6/ethip6.c
    Middlewares/Third_Party/LwIP/src/core/ipv6/icmp6.c
    Middlewares/Third_Party/LwIP/src/core/ipv6/inet6.c
    Middlewares/Third_Party/LwIP/src/core/ipv6/ip6.c
    Middlewares/Third_Party/LwIP/src/core/ipv6/ip6_addr.c
    Middlewares/Third_Party/LwIP/src/core/ipv6/ip6_frag.c
    Middlewares/Third_Party/LwIP/src/core/ipv6/mld6.c
    Middlewares/Third_Party/LwIP/src/core/ipv6/nd6.c
    Middlewares/Third_Party/LwIP/src/netif/bridgeif.c
    Middlewares/Third_Party/LwIP/src/netif/bridgeif_fdb.c
    Middlewares/Third_Party/LwIP/src/netif/ethernet.c
    Middlewares/Third_Party/LwIP/src/netif/lowpan6.c
    Middlewares/Third_Party/LwIP/src/netif/lowpan6_ble.c
    Middlewares/Third_Party/LwIP/src/netif/lowpan6_common.c
    Middlewares/Third_Party/LwIP/src/netif/slipif.c
    Middlewares/Third_Party/LwIP/src/netif/zepif.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/auth.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/ccp.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/chap-md5.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/chap-new.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/chap_ms.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/demand.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/eap.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/ecp.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/eui64.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/fsm.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/ipcp.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/ipv6cp.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/lcp.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/magic.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/mppe.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/multilink.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/ppp.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/pppapi.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/pppcrypt.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/pppoe.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/pppol2tp.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/pppos.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/upap.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/utils.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/vj.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/polarssl/arc4.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/polarssl/des.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/polarssl/md4.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/polarssl/md5.c
    Middlewares/Third_Party/LwIP/src/netif/ppp/polarssl/sha1.c
    Middlewares/Third_Party/LwIP/src/apps/altcp_tls/altcp_tls_mbedtls.c
    Middlewares/Third_Party/LwIP/src/apps/altcp_tls/altcp_tls_mbedtls_mem.c
    Middlewares/Third_Party/LwIP/src/apps/http/altcp_proxyconnect.c
    Middlewares/Third_Party/LwIP/src/apps/http/fs.c
    Middlewares/Third_Party/LwIP/src/apps/http/httpd.c
    Middlewares/Third_Party/LwIP/src/apps/http/http_client.c
    Middlewares/Third_Party/LwIP/src/apps/lwiperf/lwiperf.c
    Middlewares/Third_Party/LwIP/src/apps/mdns/mdns.c
    Middlewares/Third_Party/LwIP/src/apps/mdns/mdns_domain.c
    Middlewares/Third_Party/LwIP/src/apps/mdns/mdns_out.c
    Middlewares/Third_Party/LwIP/src/apps/mqtt/mqtt.c
    Middlewares/Third_Party/LwIP/src/apps/netbiosns/netbiosns.c
    Middlewares/Third_Party/LwIP/src/apps/smtp/smtp.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmpv3.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmpv3_mbedtls.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_asn1.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_core.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_mib2.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_mib2_icmp.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_mib2_interfaces.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_mib2_ip.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_mib2_snmp.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_mib2_system.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_mib2_tcp.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_mib2_udp.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_msg.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_netconn.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_pbuf_stream.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_raw.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_scalar.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_snmpv2_framework.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_snmpv2_usm.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_table.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_threadsync.c
    Middlewares/Third_Party/LwIP/src/apps/snmp/snmp_traps.c
    Middlewares/Third_Party/LwIP/src/apps/sntp/sntp.c
    Middlewares/Third_Party/LwIP/src/apps/tftp/tftp.c
    Middlewares/Third_Party/LwIP/system/OS/sys_arch.c
)

# LwIP application layer (project-specific)
set(LWIP_APP_SRCS
    LWIP/App/lwip.c
    LWIP/Target/ethernetif.c
    LWIP/dns/dns.c
    LWIP/dns/mdns_app.c
    LWIP/ntp/ntp.c
    LWIP/perf/lwiperf_test.c
    LWIP/ping/ping.c
    LWIP/shell/shell.c
    LWIP/sntp/sntp.c
)

# mbedTLS library
set(MBEDTLS_SRCS
    Middlewares/Third_Party/mbedTLS/library/aes.c
    Middlewares/Third_Party/mbedTLS/library/aesni.c
    Middlewares/Third_Party/mbedTLS/library/arc4.c
    Middlewares/Third_Party/mbedTLS/library/asn1parse.c
    Middlewares/Third_Party/mbedTLS/library/asn1write.c
    Middlewares/Third_Party/mbedTLS/library/base64.c
    Middlewares/Third_Party/mbedTLS/library/bignum.c
    Middlewares/Third_Party/mbedTLS/library/blowfish.c
    Middlewares/Third_Party/mbedTLS/library/camellia.c
    Middlewares/Third_Party/mbedTLS/library/ccm.c
    Middlewares/Third_Party/mbedTLS/library/certs.c
    Middlewares/Third_Party/mbedTLS/library/chacha20.c
    Middlewares/Third_Party/mbedTLS/library/chachapoly.c
    Middlewares/Third_Party/mbedTLS/library/cipher.c
    Middlewares/Third_Party/mbedTLS/library/cipher_wrap.c
    Middlewares/Third_Party/mbedTLS/library/ctr_drbg.c
    Middlewares/Third_Party/mbedTLS/library/des.c
    Middlewares/Third_Party/mbedTLS/library/dhm.c
    Middlewares/Third_Party/mbedTLS/library/ecdh.c
    Middlewares/Third_Party/mbedTLS/library/ecdsa.c
    Middlewares/Third_Party/mbedTLS/library/ecp.c
    Middlewares/Third_Party/mbedTLS/library/ecp_curves.c
    Middlewares/Third_Party/mbedTLS/library/entropy.c
    Middlewares/Third_Party/mbedTLS/library/entropy_poll.c
    Middlewares/Third_Party/mbedTLS/library/error.c
    Middlewares/Third_Party/mbedTLS/library/gcm.c
    Middlewares/Third_Party/mbedTLS/library/hkdf.c
    Middlewares/Third_Party/mbedTLS/library/hmac_drbg.c
    Middlewares/Third_Party/mbedTLS/library/md.c
    Middlewares/Third_Party/mbedTLS/library/md5.c
    Middlewares/Third_Party/mbedTLS/library/md_wrap.c
    Middlewares/Third_Party/mbedTLS/library/memory_buffer_alloc.c
    Middlewares/Third_Party/mbedTLS/library/oid.c
    Middlewares/Third_Party/mbedTLS/library/padlock.c
    Middlewares/Third_Party/mbedTLS/library/pem.c
    Middlewares/Third_Party/mbedTLS/library/pk.c
    Middlewares/Third_Party/mbedTLS/library/pkcs12.c
    Middlewares/Third_Party/mbedTLS/library/pkcs5.c
    Middlewares/Third_Party/mbedTLS/library/pkparse.c
    Middlewares/Third_Party/mbedTLS/library/pkwrite.c
    Middlewares/Third_Party/mbedTLS/library/pk_wrap.c
    Middlewares/Third_Party/mbedTLS/library/platform.c
    Middlewares/Third_Party/mbedTLS/library/platform_util.c
    Middlewares/Third_Party/mbedTLS/library/poly1305.c
    Middlewares/Third_Party/mbedTLS/library/ripemd160.c
    Middlewares/Third_Party/mbedTLS/library/rsa.c
    Middlewares/Third_Party/mbedTLS/library/rsa_internal.c
    Middlewares/Third_Party/mbedTLS/library/sha1.c
    Middlewares/Third_Party/mbedTLS/library/sha256.c
    Middlewares/Third_Party/mbedTLS/library/sha512.c
    Middlewares/Third_Party/mbedTLS/library/ssl_cache.c
    Middlewares/Third_Party/mbedTLS/library/ssl_ciphersuites.c
    Middlewares/Third_Party/mbedTLS/library/ssl_cli.c
    Middlewares/Third_Party/mbedTLS/library/ssl_cookie.c
    Middlewares/Third_Party/mbedTLS/library/ssl_srv.c
    Middlewares/Third_Party/mbedTLS/library/ssl_ticket.c
    Middlewares/Third_Party/mbedTLS/library/ssl_tls.c
    Middlewares/Third_Party/mbedTLS/library/version.c
    Middlewares/Third_Party/mbedTLS/library/version_features.c
    Middlewares/Third_Party/mbedTLS/library/x509.c
    Middlewares/Third_Party/mbedTLS/library/x509write_crt.c
    Middlewares/Third_Party/mbedTLS/library/x509write_csr.c
    Middlewares/Third_Party/mbedTLS/library/x509_create.c
    Middlewares/Third_Party/mbedTLS/library/x509_crl.c
    Middlewares/Third_Party/mbedTLS/library/x509_crt.c
    Middlewares/Third_Party/mbedTLS/library/x509_csr.c
    Middlewares/Third_Party/mbedTLS/library/xtea.c
)

# mbedTLS application layer (project-specific)
set(MBEDTLS_APP_SRCS
    MBEDTLS/App/mbedtls.c
    MBEDTLS/App/net_sockets.c
    MBEDTLS/Target/hardware_rng.c
)

# USB Device
set(USB_SRCS
    Middlewares/ST/STM32_USB_Device_Library/Core/Src/usbd_core.c
    Middlewares/ST/STM32_USB_Device_Library/Core/Src/usbd_ctlreq.c
    Middlewares/ST/STM32_USB_Device_Library/Core/Src/usbd_ioreq.c
    Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Src/usbd_cdc.c
    USB_DEVICE/App/usbd_cdc_if.c
    USB_DEVICE/App/usbd_desc.c
    USB_DEVICE/App/usb_device.c
    USB_DEVICE/Target/usbd_conf.c
)

# MC33816 driver
set(MC33816_SRCS
    Middlewares/Third_Party/mc33816/mc33816.c
    Middlewares/Third_Party/mc33816/mc33816_dram.c
    Middlewares/Third_Party/mc33816/mc33816_irq.c
    Middlewares/Third_Party/mc33816/mc33816_main.c
    Middlewares/Third_Party/mc33816/mc33816_spi.c
    Middlewares/Third_Party/mc33816/mc33816_system.c
    Middlewares/Third_Party/mc33816/bin/MC33816_data.c
    Middlewares/Third_Party/mc33816/test/mc33816_sniffer.c
    Middlewares/Third_Party/mc33816/test/mc33816_test.c
)

# All sources combined
set(ALL_SRCS
    ${CORE_SRCS}
    ${HAL_SRCS}
    ${BSP_SRCS}
    ${FREERTOS_SRCS}
    ${LWIP_SRCS}
    ${LWIP_APP_SRCS}
    ${MBEDTLS_SRCS}
    ${MBEDTLS_APP_SRCS}
    ${USB_SRCS}
    ${MC33816_SRCS}
)

# ─────────────────────────────────────────────────────────────────────────────
# Executable target
# ─────────────────────────────────────────────────────────────────────────────
add_executable(${PROJECT_NAME}.elf ${ALL_SRCS})

# ─────────────────────────────────────────────────────────────────────────────
# Include paths
# ─────────────────────────────────────────────────────────────────────────────
target_include_directories(${PROJECT_NAME}.elf PRIVATE ${INCLUDE_DIRS})

# ─────────────────────────────────────────────────────────────────────────────
# Compile definitions  (common + per-configuration)
# Debug adds -DDEBUG; Release has no extra define
# ─────────────────────────────────────────────────────────────────────────────
target_compile_definitions(${PROJECT_NAME}.elf PRIVATE
    ${COMMON_DEFINES}
    "$<$<CONFIG:Debug>:DEBUG>"
)

# ─────────────────────────────────────────────────────────────────────────────
# Compile options
# Debug:   -O0 -g3
# Release: -Os -g0
# ─────────────────────────────────────────────────────────────────────────────
target_compile_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    -std=gnu11
    -ffunction-sections
    -fdata-sections
    -Wall
    -fstack-usage
    --specs=nano.specs
    "$<$<CONFIG:Debug>:-O0>"
    "$<$<CONFIG:Debug>:-g3>"
    "$<$<CONFIG:Release>:-Os>"
    "$<$<CONFIG:Release>:-g0>"
)

# ASM-specific flags (startup file) – pass MCU flags and treat as assembler
list(JOIN MCU_FLAGS " " MCU_FLAGS_STR)
set_source_files_properties(Core/Startup/startup_stm32h753zitx.s
    PROPERTIES
    COMPILE_FLAGS "${MCU_FLAGS_STR} -x assembler-with-cpp"
)

# ─────────────────────────────────────────────────────────────────────────────
# Linker flags
# ─────────────────────────────────────────────────────────────────────────────
target_link_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    --specs=nosys.specs
    --specs=nano.specs
    -T${LINKER_SCRIPT}
    -Wl,-Map=${BUILD_OUT_DIR}/${PROJECT_NAME}.map
    -Wl,--gc-sections
    -static
    -Wl,--start-group
    -lc
    -lm
    -Wl,--end-group
)

# ─────────────────────────────────────────────────────────────────────────────
# Post-build: print size, generate .hex and .bin into Debug/ or Release/
# ─────────────────────────────────────────────────────────────────────────────
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}.elf>
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${PROJECT_NAME}.elf> ${BUILD_OUT_DIR}/${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${BUILD_OUT_DIR}/${PROJECT_NAME}.bin
    COMMENT "Output: ${BUILD_OUT_DIR}/${PROJECT_NAME}.{elf,hex,bin,map}"
)
