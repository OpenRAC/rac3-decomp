#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L19_00335808 */

extern s32 random_vector_table_frame_us;
__asm__(".extern D_L19_001DCD60, 4");

/* Fills the strand obstacle's pvars with defaults and colors, and converts its phase times from
   60 to 50 frames a second. */
void strand_obstacle_init_us(struct Moby *obj)
{
    struct Moby *p = obj->pvar;

    *(s32 *)&p->prev_state = 0;
    if (p->ray_coll < 0) {
        p->ray_coll = 0xE;
    }
    if (*(s32 *)&p->bsphere_class.x < 0) {
        *(s32 *)&p->bsphere_class.x = 0x10;
    }
    *(s32 *)&p->hit = 0;
    *(s32 *)&p->class_byte = 0x80402080;
    *(s32 *)&p->matrix[0].x = 0x80004880;
    *(f32 *)p->grid_bounds = 1.0f;
    *(f32 *)&p->free_until = 0.25f;
    *(s32 *)&p->anim_flags = 0x807F0000;
    *(s32 *)&p->update = 0x8000007F;
    *(s32 *)&p->pvar = 0x807F0000;
    *(s32 *)&p->loop_sound = 0x8000007F;
    p->matrix[2] = obj->position;
    *(s32 *)&p->matrix[1].z = -1;
    *(s32 *)&p->matrix[1].w = *(s32 *)&p->matrix[1].w << 3;
    p->matrix[2].z = p->matrix[2].z + 1.1f;
    random_vector_table_frame_us = 0;
}
/* localdecomp:end func_L19_00335808 */
