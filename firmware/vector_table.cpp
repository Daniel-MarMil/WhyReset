// Cortex-M3 vector table for the MPS2 AN385 board (QEMU mps2-an385).
//
// At reset the core reads entry 0 (initial main stack pointer) and entry 1
// (Reset_Handler). For any other exception n it reads the handler address at
// offset 4 * n. The linker script places section .isr_vector at address 0.
//
// Layout: Cortex-M3 Devices Generic User Guide (Arm DUI 0552A),
// section 2.3.4, Figure 2-2.

#include <cstddef>  // offsetof
#include <cstdint>  // std::uint32_t

// Top of the stack, defined by the linker script. It has no storage:
// only its address is used (GNU ld manual, 3.5.5 Source Code Reference).
extern "C" const std::uint32_t _estack;

// An exception handler is an ordinary function with no arguments and no
// result: the core stacks R0-R3, R12, LR, PC and xPSR before calling it.
using Handler = void (*)();

extern "C" {
[[noreturn]] void Reset_Handler();  // defined in reset_handler.c
void Default_Handler();             // defined at the end of this file

// Weak aliases of Default_Handler: a normal (strong) definition with the
// same name in another object file replaces them at link time.
[[gnu::weak, gnu::alias("Default_Handler")]] void NMI_Handler();
[[gnu::weak, gnu::alias("Default_Handler")]] void HardFault_Handler();
[[gnu::weak, gnu::alias("Default_Handler")]] void MemManage_Handler();
[[gnu::weak, gnu::alias("Default_Handler")]] void BusFault_Handler();
[[gnu::weak, gnu::alias("Default_Handler")]] void UsageFault_Handler();
[[gnu::weak, gnu::alias("Default_Handler")]] void SVC_Handler();
[[gnu::weak, gnu::alias("Default_Handler")]] void DebugMon_Handler();
[[gnu::weak, gnu::alias("Default_Handler")]] void PendSV_Handler();
[[gnu::weak, gnu::alias("Default_Handler")]] void SysTick_Handler();
}

// One field per 32-bit word of Figure 2-2, in address order.
// No external interrupts (IRQ0 and up): phase 1 enables none.
struct VectorTable {
    const std::uint32_t* initial_sp;  // 0x00
    Handler reset;                    // 0x04  exception 1
    Handler nmi;                      // 0x08  exception 2
    Handler hard_fault;               // 0x0C  exception 3
    Handler mem_manage;               // 0x10  exception 4
    Handler bus_fault;                // 0x14  exception 5
    Handler usage_fault;              // 0x18  exception 6
    std::uint32_t reserved_7_10[4];   // 0x1C-0x28
    Handler sv_call;                  // 0x2C  exception 11
    Handler debug_monitor;            // 0x30  exception 12
    std::uint32_t reserved_13;        // 0x34
    Handler pend_sv;                  // 0x38  exception 14
    Handler sys_tick;                 // 0x3C  exception 15
};

// Offsets checked against Figure 2-2.
static_assert(offsetof(VectorTable, initial_sp) == 0x00);
static_assert(offsetof(VectorTable, reset) == 0x04);
static_assert(offsetof(VectorTable, nmi) == 0x08);
static_assert(offsetof(VectorTable, hard_fault) == 0x0C);
static_assert(offsetof(VectorTable, mem_manage) == 0x10);
static_assert(offsetof(VectorTable, bus_fault) == 0x14);
static_assert(offsetof(VectorTable, usage_fault) == 0x18);
static_assert(offsetof(VectorTable, reserved_7_10) == 0x1C);
static_assert(offsetof(VectorTable, sv_call) == 0x2C);
static_assert(offsetof(VectorTable, debug_monitor) == 0x30);
static_assert(offsetof(VectorTable, reserved_13) == 0x34);
static_assert(offsetof(VectorTable, pend_sv) == 0x38);
static_assert(offsetof(VectorTable, sys_tick) == 0x3C);
static_assert(sizeof(VectorTable) == 0x40);

// constexpr: the table must be fixed data in flash. An entry that needed
// code to compute it is a compile error.
// gnu::used: a namespace-scope const has internal linkage and nothing
// references the table, so without it GCC drops it at -Og and above.
// gnu::section: KEEP(*(.isr_vector)) in the linker script puts it at 0x0.
[[gnu::used, gnu::section(".isr_vector")]]
constexpr VectorTable vector_table{
    &_estack,            // initial_sp
    Reset_Handler,       // reset
    NMI_Handler,         // nmi
    HardFault_Handler,   // hard_fault
    MemManage_Handler,   // mem_manage
    BusFault_Handler,    // bus_fault
    UsageFault_Handler,  // usage_fault
    {},                  // reserved_7_10
    SVC_Handler,         // sv_call
    DebugMon_Handler,    // debug_monitor
    0,                   // reserved_13
    PendSV_Handler,      // pend_sv
    SysTick_Handler,     // sys_tick
};

// Any exception without its own handler ends here. Phase 1: stay here so
// that GDB shows it; the exception number is in IPSR (xPSR bits 8:0).
// Not [[noreturn]]: the weak aliases above must not promise less than their
// target (GCC -Wmissing-attributes).
extern "C" void Default_Handler() {
    for (;;) {  // trivial infinite loop: well-defined since P2809R3 (DR, GCC 14)
    }
}
