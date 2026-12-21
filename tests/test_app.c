/* Software-in-the-loop: the whole firmware against the simulated board, one
 * scenario at a time. Each run lasts 3 s; the fault, if any, starts at 1 s. */
#include "check.h"
#include "app.h"
#include "board.h"
#include "health.h"
#include "plant.h"
#include "tick.h"

static void scenario(plant_mode_t mode, uint32_t flash_ms) {
    uint32_t start = tick_now();
    plant_init(mode, start + 1000);
    app_init();
    app_set_flash_cost(flash_ms);
    board_run_until(start + 3000);
}

int main(void) {
    int32_t t = 0;
    g_board_quiet = 1;

    scenario(PLANT_CLEAN, 2);
    CHECK(app_faults() == 0);
    CHECK(app_temp_millic(&t) && t > 25000 && t < 30000);

    scenario(PLANT_SPIKES, 2);                 /* glitches are filtered, not faults */
    CHECK(app_faults() == 0);
    CHECK(app_temp_millic(&t) && t < 32000);

    scenario(PLANT_STUCK, 2);                  /* a frozen sensor is caught... */
    CHECK(app_faults() == FAULT_SENSOR_STUCK);
    CHECK(!app_temp_millic(&t));               /* ...and its value is not published */

    scenario(PLANT_CLEAN, 200);                /* a 200 ms flash write starves everything */
    CHECK(app_faults() & FAULT_DEADLINE);
    CHECK(app_faults() & FAULT_SAMPLES_LOST);
    CHECK(app_faults() & FAULT_WATCHDOG);
    CHECK(!(app_faults() & FAULT_SENSOR_STUCK));
    return CHECK_DONE();
}
