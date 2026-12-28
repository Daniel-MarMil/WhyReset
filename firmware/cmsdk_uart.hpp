// Registers of the CMSDK APB UART.
//
// Layout: Cortex-M System Design Kit Technical Reference Manual
// (Arm DDI 0479C), Table 4-7.

#ifndef CMSDK_UART_HPP
#define CMSDK_UART_HPP

#include <cstddef>  // offsetof
#include <cstdint>  // std::uint32_t

// One field per 32-bit register, in address order.
struct CmsdkUart {
    std::uint32_t data;     // 0x000
    std::uint32_t state;    // 0x004
    std::uint32_t ctrl;     // 0x008
    std::uint32_t intstatus;  // 0x00C
    std::uint32_t bauddiv;  // 0x010
};

// Offsets checked against Table 4-7.
static_assert(offsetof(CmsdkUart, data) == 0x000);
static_assert(offsetof(CmsdkUart, state) == 0x004);
static_assert(offsetof(CmsdkUart, ctrl) == 0x008);
static_assert(offsetof(CmsdkUart, intstatus) == 0x00C);
static_assert(offsetof(CmsdkUart, bauddiv) == 0x010);

#endif  // CMSDK_UART_HPP