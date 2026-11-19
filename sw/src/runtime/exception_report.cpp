/*
 * Opis wyjątków procesora na UART (wywoływany z src/runtime/startup.s).
 *
 * type – numer wektora (1 undefined, 2 SVC, 3 prefetch abort, 4 data abort,
 *        5 wektor nieużywany, 7 FIQ),
 * regs – r0-r12 i lr trybu wyjątku zapisane na jego stosie,
 * spsr – stan procesora (CPSR) w chwili wyjątku.
 *
 * Adres instrukcji wyznaczany jest z lr według ARMv7-A (B1.8): data abort
 * lr - 8, prefetch abort lr - 4, undefined i SVC lr - 4 (ARM) lub lr - 2
 * (Thumb), FIQ – adres instrukcji, do której nastąpiłby powrót (lr - 4).
 */

#include <alt_printf.h>
#include <stdint.h>

namespace {

const char *exception_name(uint32_t type)
{
    switch (type) {
    case 1: return "undefined instruction";
    case 2: return "SVC";
    case 3: return "prefetch abort";
    case 4: return "data abort";
    case 5: return "unused vector";
    case 7: return "FIQ";
    default: return "unknown";
    }
}

const char *fault_status_name(uint32_t fs)
{
    switch (fs) {
    case 0x01: return "alignment fault";
    case 0x02: return "debug event";
    case 0x03: return "access flag fault (section)";
    case 0x04: return "instruction cache maintenance fault";
    case 0x05: return "translation fault (section)";
    case 0x06: return "access flag fault (page)";
    case 0x07: return "translation fault (page)";
    case 0x08: return "synchronous external abort";
    case 0x09: return "domain fault (section)";
    case 0x0b: return "domain fault (page)";
    case 0x0d: return "permission fault (section)";
    case 0x0f: return "permission fault (page)";
    case 0x16: return "asynchronous external abort";
    default:   return "other";
    }
}

uint32_t fault_status(uint32_t fsr)
{
    return ((fsr >> 6) & 0x10) | (fsr & 0x0f);
}

} // namespace

extern "C" [[noreturn]] void exception_report(uint32_t type,
                                              const uint32_t *regs,
                                              uint32_t spsr)
{
    const uint32_t lr = regs[13];
    const bool thumb = (spsr & (1u << 5)) != 0;
    uint32_t pc;

    switch (type) {
    case 4:  pc = lr - 8; break;
    case 1:
    case 2:  pc = lr - (thumb ? 2 : 4); break;
    default: pc = lr - 4; break;
    }

    printf("\nEXCEPTION: %s\n", exception_name(type));
    printf("  PC   = 0x%08x%s\n", (unsigned int)pc, thumb ? " (Thumb)" : "");
    printf("  CPSR = 0x%08x\n", (unsigned int)spsr);

    if (type == 4) {
        uint32_t dfsr;
        uint32_t dfar;
        __asm volatile("mrc p15, 0, %0, c5, c0, 0" : "=r"(dfsr));
        __asm volatile("mrc p15, 0, %0, c6, c0, 0" : "=r"(dfar));
        const uint32_t fs = fault_status(dfsr);
        printf("  DFSR = 0x%08x (%s, %s%s)\n", (unsigned int)dfsr,
               fault_status_name(fs),
               (dfsr & (1u << 11)) ? "write" : "read",
               (dfsr & (1u << 12)) ? ", ExT=1" : "");
        if (fs != 0x16) {
            printf("  DFAR = 0x%08x\n", (unsigned int)dfar);
        } else {
            printf("  DFAR = (nieokreslony dla bledu asynchronicznego)\n");
        }
    } else if (type == 3) {
        uint32_t ifsr;
        uint32_t ifar;
        __asm volatile("mrc p15, 0, %0, c5, c0, 1" : "=r"(ifsr));
        __asm volatile("mrc p15, 0, %0, c6, c0, 2" : "=r"(ifar));
        printf("  IFSR = 0x%08x (%s)\n", (unsigned int)ifsr,
               fault_status_name(fault_status(ifsr)));
        printf("  IFAR = 0x%08x\n", (unsigned int)ifar);
    }

    for (int i = 0; i < 13; i += 4) {
        printf("  ");
        for (int j = i; j < i + 4 && j < 13; ++j) {
            printf("r%d%s = 0x%08x  ", j, j < 10 ? " " : "",
                   (unsigned int)regs[j]);
        }
        printf("\n");
    }

    printf("Program zatrzymany.\n");

    while (true) {
    }
}
