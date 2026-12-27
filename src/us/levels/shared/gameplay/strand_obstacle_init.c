#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "pvars/shared_gameplay.h"

/* localdecomp:start func_L19_00335808 */

extern s32 random_vector_table_frame_us;
__asm__(".extern D_L19_001DCD60, 4");

/* Fills the strand obstacle's pvars with defaults and colors, and converts its phase times from
   60 to 50 frames a second. */
void strand_obstacle_init_us(struct Moby *obj)
{
    struct StrandObstacleVars *p = obj->pvar;

    p->unk_94 = 0;
    if (p->unk_9C < 0) {
        p->unk_9C = 0xE;
    }
    if (p->unk_80 < 0) {
        p->unk_80 = 0x10;
    }
    p->unk_A8 = 0;
    p->unk_BC = 0x80402080;
    p->unk_C0 = 0x80004880;
    p->unk_A4 = 1.0f;
    p->unk_A0 = 0.25f;
    p->unk_60 = 0x807F0000;
    p->unk_64 = 0x8000007F;
    p->unk_68 = 0x807F0000;
    p->unk_6C = 0x8000007F;
    p->matrix = obj->position;
    p->sound_slot = -1;
    p->unk_DC = p->unk_DC << 3;
    p->matrix.z = p->matrix.z + 1.1f;
    random_vector_table_frame_us = 0;
}
/* localdecomp:end func_L19_00335808 */
