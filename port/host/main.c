/* Host port: the firmware against the simulated board.
 * Usage: ./build/node [clean|spikes|stuck|hog] */
#include <stdio.h>
#include <string.h>
#include "app.h"
#include "board.h"
#include "plant.h"

int main(int argc, char **argv) {
    const char *scenario = argc > 1 ? argv[1] : "clean";
    plant_mode_t mode = PLANT_CLEAN;
    uint32_t flash_ms = 2;
    if (strcmp(scenario, "spikes") == 0) mode = PLANT_SPIKES;
    else if (strcmp(scenario, "stuck") == 0) mode = PLANT_STUCK;
    else if (strcmp(scenario, "hog") == 0) flash_ms = 200;
    else if (strcmp(scenario, "clean") != 0) {
        fprintf(stderr, "unknown scenario: %s\n", scenario);
        return 2;
    }
    plant_init(mode, 1000);          /* the fault, if any, starts at 1000 ms */
    app_init();
    app_set_flash_cost(flash_ms);
    board_run_until(3000);
    app_summary();
    return 0;
}
