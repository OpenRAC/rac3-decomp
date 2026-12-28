#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
typedef struct {
    /* 0x00 */ u8 pad[0x44];
    /* 0x44 */ s32 active;
    /* 0x48 */ u8 pad48[8];
} E_L01_00272780;
#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern s32 rand_int_us(s32, s32);
extern f32 rand_angle_us(void);
#include "vu0.h"
#include "vu0.h"
extern E_L01_00272780 D_L01_00272800[];
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_U_L01_003186A8 */
#include "vu0.h"
typedef struct {
    vu0_q pos;
    vu0_q vel;
    f32 unk_20, unk_24, unk_28, angle;
    s32 value;
    s32 pad34;
    s32 color;
    s32 time, duration;
    s32 owner;
    u8 pad48[8];
} LevelUpSpark;

/* Takes a free slot of the 64 burst sparks: sets its position relative to the hero, starting
   opacity `alpha`, random sizes, roll and life, and a color by whether the increase is minor, and
   counts it in pvars[0]. */
void level_up_spark_spawn_us(struct Moby *obj, vu0_q *position, s32 value)
{
    s32 *vars = obj->pvar;
    s32 i;

    for (i = 0; i < 64; i++) {
        if (((LevelUpSpark *)D_L01_00272800)[i].owner == 0) {
            LevelUpSpark *p = &((LevelUpSpark *)D_L01_00272800)[i];
            p->owner = (s32)obj;
            p->value = value;
            p->pos = *position;
            qzero(&p->vel);
            if (vars[6] != 0)
                p->color = 0x204060;
            else
                p->color = 0x800000;
            p->unk_20 = rand_range_us(0.1f, 0.3f);
            p->unk_24 = rand_range_us(0.4f, 0.5f);
            p->duration = p->time = (rand_int_us(25, 40));
            p->angle = rand_angle_us();
            p->unk_28 = rand_range_signed_us(180.0f, 360.0f) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME;
            vars[0]++;
            return;
        }
    }
}
/* localdecomp:end func_U_L01_003186A8 */
