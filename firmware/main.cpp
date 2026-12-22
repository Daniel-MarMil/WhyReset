// Entry point of the application. For now it only lets GDB check that the
// reset handler prepared the RAM: on entry to main, increment is 5 and
// counter is 0.

#include <cstdint>

namespace {

// constinit: a value that needed code to compute it at startup would be a
// compile error.
// volatile: GDB reads and writes these variables and the compiler cannot see
// it, so every access in main has to stay, in Release too.
constinit volatile std::uint32_t increment = 5;  // .data: copied from rom
constinit volatile std::uint32_t counter;        // .bss: zeroed at startup

}  // namespace

int main() {
    for (;;) {  // main never returns
        counter = counter + increment;
    }
}
