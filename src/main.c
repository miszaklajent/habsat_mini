#include "mesh.h"
#include "GPS.h"
#include "elrs.h"
#include "temp.h"
#include "vtx.h"
void app_main() {
    vTaskDelay(pdMS_TO_TICKS(2000));

    GPS_setup();
    CRSF_setup();
    mesh_setup();
    temp_setup();
    vtx_setup();
}
