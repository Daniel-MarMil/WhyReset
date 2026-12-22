// Reset handler: the first code that runs after every reset.
//
// The core has already loaded the stack pointer from the vector table, but
// RAM still holds whatever it had before the reset. This code prepares .data
// and .bss and then calls main. It leaves .noinit untouched on purpose.
//
// It knows nothing about the board: every address comes from the linker
// script. It is C, not C++, because C++ forbids calling main
// ([basic.start.main]).

#include <stdint.h>

// Defined by the linker script. They have no storage: only their address is
// meaningful. Declared as arrays, the name already is that address (GNU ld
// manual, 3.5.5 Source Code Reference).
extern const uint32_t _data_start[];  // initial values of .data, in rom
extern uint32_t _data[];              // .data in ram: first word
extern uint32_t _edata[];             // .data in ram: one past the last word
extern uint32_t _bss[];               // .bss: first word
extern uint32_t _ebss[];              // .bss: one past the last word

int main(void);  // defined in main.cpp; g++ does not mangle its name

[[noreturn]] void Reset_Handler(void) {
    // The loops use != because C does not define < between pointers to
    // different objects. The linker script aligns every symbol above to
    // 4 bytes, so dst always lands exactly on the end.

    // Copy the initial values of .data from rom to ram.
    const uint32_t* src = _data_start;
    for (uint32_t* dst = _data; dst != _edata; ++dst) {
        *dst = *src;
        ++src;
    }

    // Zero .bss.
    for (uint32_t* dst = _bss; dst != _ebss; ++dst) {
        *dst = 0;
    }

    main();

    // main never returns. If it does, it is a bug: fault on purpose, so that
    // it is handled like any other fault.
    __builtin_trap();
}
