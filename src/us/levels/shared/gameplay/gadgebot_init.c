#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `gadgebot_init` in src/levels/shared/gameplay/gadgebot_update.c: f16C = 1/180
 * (60 Hz) in place of 0.008.
 */
/* localdecomp:start func_L19_00332788 */
extern void moby_set_state(u8 *, s32, s32);


extern s32 gadgebot_next_respawn_frame_us __attribute__((section(".sdata")));
extern s32 gadgebot_last_destroy_frame_us __attribute__((section(".sdata")));
extern s32 gadgebot_spawn_serial_us __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DCC20, 4");
__asm__(".extern D_L19_001DCC14, 4");
__asm__(".extern D_L19_001DCC10, 4");
extern s32 rand_below_us(s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void gadgebot_spawn_attachment(u8 *);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_anim_blend_us(u8 *, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 unk_10;
} GadgebotInitAnimSpeed;


/* Sets up a Gadgebot: snaps it to the ground, spawns its attached moby, sets walker values and
   per-class speed and height, clears its pvars and puts it in state 1. */
void gadgebot_init_us(u8 *moby) {
    struct Moby *a = (struct Moby *)moby;
    GadgebotInitVars *s = *(GadgebotInitVars **)&a->pvar;
    vu0_v4 v;
    f32 y;

    if (rand_below_us(2)) {
        a->mode_flags |= 0x8000;
    } else {
        a->mode_flags &= 0x7FFF;
    }
    a->armor_tint |= 1;
    gadgebot_next_respawn_frame_us = 0;
    gadgebot_last_destroy_frame_us = 0;
    a->position.z = raycast_down_height_us(&a->position, 0, 0, 0.5f);
    if (s->unk_350 == 0) {
        gadgebot_spawn_attachment(moby);
    }
    s->unk_30 = 1.0f;
    s->unk_34 = 1;
    s->unk_38 = 3;
    s->unk_174 = 0.5f;
    s->unk_140 = 0.1f;
    s->unk_144 = 0.1f;
    s->unk_148 = 0.5f;
    s->unk_14C = 0.5f;
    s->unk_150 = DEG_TO_RAD(91.0f);
    s->unk_170 = DEG_TO_RAD(30.0f);
    s->unk_188 = s->unk_230;
    s->unk_18C = s->unk_2B0;
    s->unk_16C = 0.0055555557f;
    switch (a->oclass) {
    case 0x93C:
        s->unk_140 = 0.42f;
        a->position.z += 0.089f;
        break;
    case 0x940:
        s->unk_140 = 0.39f;
        a->position.z += 0.089f;
        vec_set_length_us(&v, &a->matrix[0], -0.2f);
        vec_add_ba(&a->position, &v, &a->position);
        break;
    case 0xA59:
        s->unk_140 = 0.42f;
        a->position.z += 0.089f;
        break;
    default:
        s->unk_140 = 0.1f;
        a->position.z += 0.089f;
        break;
    }
    s->unk_358[0] = 0;
    s->unk_358[1] = 0;
    s->unk_358[2] = 0;
    s->unk_358[3] = 0;
    s->unk_358[4] = 0;
    s->unk_358[5] = 0;
    s->unk_358[6] = 0;
    s->unk_358[7] = 0;
    s->unk_358[8] = 0;
    s->unk_358[9] = 0;
    s->unk_358[10] = 0;
    s->unk_358[11] = 0;
    s->unk_358[12] = 0;
    s->unk_358[13] = 0;
    s->unk_3A0 = 0;
    y = a->position.z;
    s->height = y;
    s->unk_3A8 = -1;
    s->unk_3B0 = gadgebot_spawn_serial_us++;
    s->unk_3B4 = 0;
    if (s->unk_3BC <= -999.0f) {
        s->unk_3BC = y - 10.0f;
    }
    qzero(&s->unk_3C0);
    qzero(&s->unk_3D0);
    moby_set_state(moby, 1, 0);
    if (a->oclass == 0xA59) {
        if (a->cur_seq != 6) {
            moby_anim_blend_us(moby, 6, 0, 0);
        }
    } else if (a->cur_seq != 0) {
        moby_anim_blend_us(moby, 0, rand_below_us(((GadgebotInitAnimSpeed *)(*(u8 **)&a->pclass->sequences[0]))->unk_10), 0);
    }
}
/* localdecomp:end func_L19_00332788 */
