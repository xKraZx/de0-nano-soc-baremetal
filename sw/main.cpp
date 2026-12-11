#include <alt_printf.h>
#include <socal/socal.h>

#include <hps_0.h>

#include <cstdint>

#include "bridges.hpp"
#include "fpga_image.hpp"
#include "fpga_loader.hpp"

int main(void)
{
    // FPGA access initialization
    const FpgaImage &image = fpga_image_get();
    if (fpga_load(image.data, image.size) != ALT_E_SUCCESS) {
        printf("ERROR: FPGA loading failed.\n");
        while (1) {}
    }
    if (bridges_remap() != ALT_E_SUCCESS
        || bridge_enable(ALT_BRIDGE_H2F) != ALT_E_SUCCESS) {
        printf("ERROR: H2F bridge initialization failed.\n");
        while (1) {}
    }

    // application logic
    const uint32_t reg = H2F_WINDOW_BASE + REG32_PIO_BASE;
    while (1) {
        const uint32_t value = alt_read_word(reg);
        alt_write_word(reg, ~value);
    }
}
