#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00335F58 */
__asm__(".extern D_L19_001DF240, 16");
extern int frame_counter;
extern int random_vector_table_frame __attribute__((section(".sdata")));
extern float random_vector_table[] __attribute__((section(".data")));
extern float rand_range_signed(float, float);

/* from rac2-decomp's func_L03_0038B238 */
void math_refresh_random_vector_table(void) {
    float *p;
    int i;
    if (random_vector_table_frame >= frame_counter)
        return;
    p = random_vector_table;
    for (i = 15; i >= 0; i--) {
        p[0] = rand_range_signed(0.0f, 1.0f);
        p[1] = rand_range_signed(0.0f, 1.0f);
        p[2] = rand_range_signed(0.0f, 1.0f);
        p[3] = 1.0f;
        p += 4;
    }
    random_vector_table_frame = frame_counter;
}
/* localdecomp:end func_L19_00335F58 */
