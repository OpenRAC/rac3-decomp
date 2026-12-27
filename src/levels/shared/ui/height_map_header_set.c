#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"


/* localdecomp:start func_L01_00425218 */
/* sweep3 base */
__asm__(".extern D_L01_GP_3650, 4");
extern vu0_q height_map_origin;
extern vu0_q D_L01_001DFED0;
extern vu0_q D_L01_001DFEE0;
extern vu0_q height_map_cell_size;
extern s32 D_L01_GP_3650;

/* Copies four quadwords from data into the globals at `height_map_origin` to `height_map_cell_size` and keeps
   the address just past them in D_L01_GP_3650. */
void height_map_header_set(vu0_q *data) {
    vu0_q a;
    vu0_q b;
    vu0_q c;
    vu0_q d;
    a = data[0];
    data = data + 1;
    height_map_origin = a;
    b = data[0];
    data = data + 1;
    D_L01_001DFED0 = b;
    c = data[0];
    data = data + 1;
    D_L01_001DFEE0 = c;
    d = data[0];
    data = data + 1;
    height_map_cell_size = d;
    D_L01_GP_3650 = (s32)data;
}
/* localdecomp:end func_L01_00425218 */
