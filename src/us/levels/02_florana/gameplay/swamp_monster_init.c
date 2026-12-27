#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `swamp_monster_init`. Constants changed from PAL to NTSC-U: 0.0024 ->
 * 0.00166667; 0.04 -> 0.0333333; 0.00251327 -> 0.00174533; 0.0418879 -> 0.0349066.
 */
void moby_sounds_stop(void *, s32);
void moby_anim_blend_us(void *, s32, s32, s32);

/* localdecomp:start func_L02_003503C0 */
extern void moby_sounds_stop(void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/* Initialises a walker-type moby: fills its state block with default movement and animation
 * parameters, calls walker_set_params and moby_set_state, stops its sounds, and starts animation
 * 0xE. Returns 0. */
s32 swamp_monster_init_us(struct Moby *a0)
{
    struct SwampMonsterVars *p;
    f32 zero = 0.0f;

    a0->position.z = a0->position.z - zero;
    a0->collision = 0;
    a0->mode_flags = (a0->mode_flags | 0x41) & 0xEFFF;
    p = a0->pvar;
    moby_sounds_stop(a0, 1);
    p->unk_190 = 0.5f;
    p->unk_1A8 = 3;
    p->unk_170 = 0xB;
    p->unk_194 = 0.5f;
    p->unk_1D8 = 1;
    p->unk_1D9 = 1;
    p->unk_171 = 3;
    p->unk_19C = 0.15f;
    p->unk_1DB = 0x1C;
    p->unk_1DA = 0;
    p->unk_176 = 0x10;
    p->unk_70 = 0.7f;
    p->unk_74 = 3.0f;
    p->unk_9C = zero;
    p->unk_78 = 1.0f;
    p->unk_7C = 1.0f;
    p->unk_80 = 1.5707964f;
    p->unk_A0 = 0.34906584f;
    p->unk_172 = 3;
    walker_set_params(a0, 0.00166666671f, 0.0333333351f, 0.00174532935f, 0.0349065885f);
    p->damage.unk_28 = 0x14;
    p->damage.unk_2A = 0xE;
    if (p->damage.max_health == 0) {
        p->damage.max_health = 5;
        p->damage.health = 5.0f;
    }
    p->damage.unk_09 = 1;
    p->damage.aim_height = 2.0f;
    p->damage.unk_0F = 0;
    a0->scale = a0->pclass->scale * 1.5f;
    p->damage.life_state = 1;
    moby_set_state(a0, 1, 0);
    if (a0->cur_seq != 0xE) {
        moby_anim_blend_us(a0, 0xE, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L02_003503C0 */
