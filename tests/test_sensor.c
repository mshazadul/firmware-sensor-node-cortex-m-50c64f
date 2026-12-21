#include "check.h"
#include "hw.h"
#include "plant.h"
#include "sensor.h"

int main(void) {
    uint16_t raw = 0;
    plant_init(PLANT_CLEAN, 0);
    plant_step(10);
    CHECK(!sensor_read(&raw));                 /* not enabled: the sensor stays silent */

    sensor_init();
    CHECK(SENSOR->CTRL & SENSOR_CTRL_EN);
    plant_step(10);                            /* sample 1: 1000 + 0 + 1 - 2 = 999 */
    CHECK(sensor_read(&raw) == 1);
    CHECK(raw == 999);
    CHECK(!sensor_read(&raw));                 /* DRDY was cleared: nothing new */

    plant_step(20);
    plant_step(30);                            /* two samples, no read in between */
    CHECK(sensor_read(&raw) == 1);
    CHECK(raw == 1001);                        /* we get the newest... */
    CHECK(sensor_overruns() == 1);             /* ...and the driver counted the lost one */
    return CHECK_DONE();
}
