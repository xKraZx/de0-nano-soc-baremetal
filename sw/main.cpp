
#include <alt_printf.h>
#include "bridges.hpp"
#include "fpga_image.hpp"
#include "fpga_loader.hpp"
#include "pmu.hpp"
#include "runner.hpp"
#include "sysinfo.hpp"


int main( void )
{
    sysinfo_print_build();

    const FpgaImage &image = fpga_image_get();

    printf("INFO: FPGA image at %p, size = %u bytes.\n",
            image.data, static_cast<unsigned int>(image.size));

    if (fpga_load(image.data, image.size) != ALT_E_SUCCESS) {
        printf("ERROR: FPGA loading failed.\n");
        goto error;
    }

    if (bridges_remap() != ALT_E_SUCCESS
        || bridge_enable(ALT_BRIDGE_H2F) != ALT_E_SUCCESS
        || bridge_enable(ALT_BRIDGE_LWH2F) != ALT_E_SUCCESS) {
        printf("ERROR: Bridge initialization failed.\n");
        goto error;
    }

    printf("INFO: Initialization complete.\n\n");

    pmu_init();
    sysinfo_print_conditions();

    runner_run_all();

error:

    while(1);

    return 0;
}
