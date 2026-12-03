
#include <alt_printf.h>
#include "bridges.hpp"
#include "fpga_image.hpp"
#include "fpga_loader.hpp"
#include "h2f_reg32.hpp"


int main( void )
{
    const FpgaImage &image = fpga_image_get();

    printf("INFO: FPGA image at %p, size = %u bytes.\n",
            image.data, static_cast<unsigned int>(image.size));

    if (fpga_load(image.data, image.size) != ALT_E_SUCCESS) {
        printf("ERROR: FPGA loading failed.\n");
        goto error;
    }

    if (bridges_remap() != ALT_E_SUCCESS) {
        printf("ERROR: Bridge address space remap failed.\n");
        goto error;
    }

    if (bridge_enable(ALT_BRIDGE_H2F) != ALT_E_SUCCESS) {
        printf("ERROR: H2F bridge initialization failed.\n");
        goto error;
    }

    printf("INFO: Initialization complete.\n\n");

    if (h2f_reg32_run() != ALT_E_SUCCESS) {
        printf("ERROR: H2F register example failed.\n");
        goto error;
    }

error:

    while(1);

    return 0;
}
