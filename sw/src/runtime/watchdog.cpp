/*
 * Wyłączenie watchdogów na starcie programu i raport zapasu czasu.
 *
 * BootROM włącza watchdog L4WD0, a SPL go nie obsługuje, więc BootROM i SPL
 * muszą przekazać sterowanie do programu przed upływem jego okresu
 * (ZMIANY.md 3.4). Funkcja wywoływana z hardware_init_hook()
 * (src/runtime/startup.s) odczytuje stan licznika, wyłącza watchdogi
 * (alt_wdog_uninit()) i dopiero potem wypisuje, ile czasu zostało do resetu.
 */

extern "C" {
#include <alt_clock_manager.h>
#include <alt_watchdog.h>
#include <socal/alt_l4wd.h>
#include <socal/alt_rstmgr.h>
#include <socal/hps.h>
#include <socal/socal.h>
}
#include <alt_printf.h>
#include <stdint.h>

namespace {

constexpr uint32_t margin_warning_ms = 200;

} // namespace

extern "C" void watchdog_disable_and_report(void)
{
    const bool in_reset = (alt_read_word(ALT_RSTMGR_PERMODRST_ADDR) &
                           ALT_RSTMGR_PERMODRST_L4WD0_SET_MSK) != 0;

    bool running = false;
    uint32_t counter = 0;
    uint32_t top = 0;

    if (!in_reset) {
        running = (alt_read_word(ALT_L4WD0_WDT_CR_ADDR) & 1u) != 0;
        counter = alt_read_word(ALT_L4WD0_WDT_CCVR_ADDR);
        top = alt_read_word(ALT_L4WD0_WDT_TORR_ADDR) & 0xfu;
    }

    alt_wdog_uninit();

    if (!running) {
        printf("INFO: Watchdog L4WD0 was not running at startup.\n");
        return;
    }

    alt_freq_t osc1 = 0;
    if (alt_clk_freq_get(ALT_CLK_OSC1, &osc1) != ALT_E_SUCCESS || osc1 == 0) {
        printf("INFO: Watchdog L4WD0 disabled (counter %u, osc1 unknown).\n",
               static_cast<unsigned int>(counter));
        return;
    }

    const uint32_t left_ms =
        static_cast<uint32_t>(static_cast<uint64_t>(counter) * 1000 / osc1);
    const uint32_t period_ms =
        static_cast<uint32_t>((1ull << (16 + top)) * 1000 / osc1);

    printf("INFO: Watchdog L4WD0 disabled, %u ms of %u ms left at startup.\n",
           static_cast<unsigned int>(left_ms), static_cast<unsigned int>(period_ms));

    if (left_ms < margin_warning_ms) {
        printf("WARNING: Watchdog margin below %u ms - BootROM and SPL are close "
               "to the watchdog timeout.\n",
               static_cast<unsigned int>(margin_warning_ms));
    }
}
