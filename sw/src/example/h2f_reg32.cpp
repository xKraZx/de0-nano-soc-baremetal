extern "C" {
#include <alt_printf.h>
#include <socal/socal.h>
}

#include <hps_0.h>

#include <cstdint>

#include "bridges.hpp"
#include "h2f_reg32.hpp"

ALT_STATUS_CODE h2f_reg32_run()
{
    const uint32_t address = H2F_WINDOW_BASE + REG32_PIO_BASE;
    const uint32_t pattern = 0xA5A5A5A5u;
    const uint32_t patterns[] = {pattern, ~pattern};

    for (const uint32_t written : patterns) {
        alt_write_word(address, written);
        const uint32_t read = alt_read_word(address);

        printf("INFO: H2F reg32 at 0x%x: wrote 0x%x, read 0x%x\n",
               address, written, read);

        if (read != written) {
            printf("ERROR: H2F reg32 readback mismatch.\n");
            return ALT_E_ERROR;
        }
    }

    printf("INFO: H2F register access successful.\n\n");

    return ALT_E_SUCCESS;
}
