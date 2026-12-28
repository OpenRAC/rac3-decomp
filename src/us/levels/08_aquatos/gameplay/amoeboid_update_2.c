#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003A56E8 */
typedef struct {
    u8 unk_00[0x24];
    f32 unk_24;
} AquatosWalkerClass;

typedef struct {
    u8 unk_00[0x30];
    f32 unk_30;
    s16 unk_34;
    u8 unk_36[0x3];
    u8 unk_39;
    u8 unk_3A[0x4];
    u8 unk_3E;
    u8 unk_3F;
    f32 unk_40;
    u8 unk_44[0x14];
    u8 unk_58;
    u8 unk_59[0x1];
    u8 unk_5A;
    u8 unk_5B[0x15];
    f32 unk_70;
    f32 unk_74;
    f32 unk_78;
    f32 unk_7C;
    f32 unk_80;
    u8 unk_84[0x18];
    s32 unk_9C;
    f32 unk_A0;
    u8 unk_A4[0x4];
    s32 unk_A8;
    u8 unk_AC[0xC4];
    u8 unk_170;
    u8 unk_171;
    u8 unk_172[0x4];
    u8 unk_176;
    u8 unk_177[0x19];
    f32 unk_190;
    f32 unk_194;
    u8 unk_198[0x4];
    f32 unk_19C;
    u8 unk_1A0[0x8];
    u8 unk_1A8;
    u8 unk_1A9[0x2E];
    u8 unk_1D7;
    u8 unk_1D8;
    u8 unk_1D9;
    u8 unk_1DA;
    u8 unk_1DB;
    u8 unk_1DC[0x100];
    s32 unk_2DC;
    vu0_v4 position;
    u8 unk_2F0[0x20];
    f32 angle;
    u8 unk_314[0x10];
    s32 unk_324;
    u8 unk_328[0x4];
    s32 unk_32C;
    u8 unk_330[0x1C];
    s32 unk_34C;
} AquatosWalkerVars;


extern f32 D_001DE2DC_sda;
__asm__(".extern D_001DE2DC_sda, 4");
extern f32 rand_angle_us(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Initialises a walking enemy moby's state block: sets default speeds, angles and flags, calls
 * walker_set_params, scales the moby from its class, blends to animation 5 and sets state 0xD (or 1
 * when flagged); returns 0. */
s32 aquatos_walker_enemy_init_us(struct Moby *m) {
    AquatosWalkerVars *p;

    p = m->pvar;
    p->angle = rand_angle_us();
    p->unk_32C = 0;
    p->unk_34C = 0;
    m->class_byte = 0;
    p->unk_170 = 0x10;
    p->unk_1A8 = 3;
    p->unk_171 = 0xE;
    p->unk_190 = 0.5f;
    p->unk_194 = 0.5f;
    p->unk_176 = 0x12;
    p->unk_1D7 = 1;
    p->unk_19C = 0.15f;
    p->unk_1D8 = 0;
    p->unk_1D9 = 0;
    p->unk_1DA = 0;
    p->unk_1DB = 0xFF;
    p->position = m->position;
    p->unk_74 = 0.5f;
    p->unk_70 = 1.25f;
    p->unk_9C = 0;
    p->unk_78 = 0.5f;
    p->unk_7C = 1.0f;
    p->unk_80 = DEG_TO_RAD(85.0f);
    p->unk_A0 = DEG_TO_RAD(20.0f);
    p->unk_A8 |= 5;
    walker_set_params(m, 0.0044444446f, 0.125f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    p->unk_58 = 0x14;
    p->unk_5A = 0xE;
    if (p->unk_34 == 0) {
        p->unk_34 = 10;
        p->unk_30 = 10.0f;
    }
    p->unk_39 = 1;
    p->unk_3F = 0;
    p->unk_40 = 2.0f;
    m->scale = ((AquatosWalkerClass *)m->pclass)->unk_24 * D_001DE2DC_sda;
    p->unk_3E = 1;
    if (m->cur_seq != 5) {
        moby_anim_blend_us(m, 5, 0, 10);
    }
    moby_set_state(m, 0xD, -1);
    if (p->unk_324 != -1) {
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    if (p->unk_2DC != 0) {
        moby_set_state(m, 1, 0);
        if (m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, 0, 10);
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003A56E8 */
