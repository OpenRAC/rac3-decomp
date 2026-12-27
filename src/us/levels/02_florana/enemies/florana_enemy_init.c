#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"

#include "vu0.h"
typedef struct FloranaEnemyVarsLocal FloranaEnemyVars;
struct FloranaEnemyVarsLocal {
     u8 pad0[0x40];
     f32 unk_40;
     u8 unk_44;
     u8 pad45[0x5F - 0x45];
     u8 unk_5F;
     u8 pad60[0x78 - 0x60];
     f32 unk_78;
     f32 unk_7C;
     f32 unk_80;
     u8 pad84[0x98 - 0x84];
     f32 unk_98;
     u8 pad9C[0xA4 - 0x9C];
     f32 unk_A4;
     s32 unk_A8;
     u8 padAC[0x120 - 0xAC];
     f32 unk_120;
     u8 pad124[0x160 - 0x124];
     u8 unk_160[0x17B - 0x160];
     u8 unk_17B;
     u8 pad17C[0x220 - 0x17C];
     vu0_v4 unk_220;
     struct Moby *unk_230;
     s16 unk_234;
     u8 pad236[0x2D0 - 0x236];
     s32 unk_2D0;
     u8 pad2D4[2];
     s16 unk_2D6;
     s32 unk_2D8;
     s32 unk_2DC;
     struct Moby *unk_2E0;
     u8 pad2E4[0x958 - 0x2E4];
     f32 unk_958;
     u8 pad95C[0x9D8 - 0x95C];
     f32 unk_9D8;
     u8 pad9DC[0x9F0 - 0x9DC];
     vu0_v4 unk_9F0;
     vu0_v4 unk_A00;
     vu0_v4 unk_A10;
     s32 unk_A20;
     u8 unk_A24[8];
     s32 unk_A2C;
     s32 unk_A30;
     u8 padA34[4];
     s32 unk_A38;
     f32 unk_A3C;
     u8 padA40[4];
     s32 unk_A44;
     s32 unk_A48;
     s32 unk_A4C;
     s32 unk_A50;
     s32 unk_A54;
     s32 unk_A58;
     s32 unk_A5C;
     s32 unk_A60;
     s32 unk_A64;
     s32 unk_A68;
     u8 padA6C[4];
     s32 unk_A70;
     s32 unk_A74;
     s32 unk_A78;
     u8 padA7C[4];
     vu0_v4 unk_A80;
     vu0_v4 unk_A90;
     vu0_v4 unk_AA0;
     u8 padAB0[0x10];
     s32 unk_AC0;
     u8 padAC4[0xAD0 - 0xAC4];
     struct Moby *unk_AD0;
     u8 padAD4[0xAF0 - 0xAD4];
     vu0_v4 unk_AF0;
     s32 unk_B00;
     s32 unk_B04;
     s32 unk_B08;
     s32 unk_B0C;
     u8 padB10[4];
     u8 *unk_B14;
     s32 unk_B18;
     s32 unk_B1C;
     u8 padB20[4];
     s32 unk_B24;
};
extern struct Moby *moby_array_base_l02_us;
extern f32 D_L02_001DCFB0_0034B348;
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
s32 florana_enemy_init_us(void *);
void moby_attach_to_joint(void *, void *, s32, s32);

/* localdecomp:start func_L02_0034B348 */

extern void *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern u8 coll_hit_point_florana_us[];
__asm__(".extern D_L02_001E80E0, 16");
__asm__(".extern D_L02_001DCFB0_0034B348, 4");

/* Sets up the level 2 enemy: hit and walker parameters, its held moby of class 0x175C, a starting
   state from its path or flags, and optionally snaps it to the ground. Always returns 0. */
s32 florana_enemy_init_us(void *arg) {
    struct Moby *o = arg;
    struct FloranaEnemyVars *p = o->pvar;
    vu0_v4 v;
    f32 a;

    if (rand_below_us(2) != 0) o->mode_flags |= 0x8000;
    if (p->unk_B10 != -1) {
        p->linked_moby = (u8 *)moby_array_base_l02_us + (p->unk_B10 << 8);
        ((struct Moby *)p->linked_moby)->mode_flags |= 0x41;
        ((struct Moby *)p->linked_moby)->mode_flags &= 0xEFFF;
        ((struct Moby *)p->linked_moby)->collision = 0;
        moby_sounds_stop(p->linked_moby, 1);
    }
    p->ignore_hero_state = o->position;
    p->unk_170 = 0x1E;
    p->unk_1A8 = 3;
    p->unk_171 = 0x18;
    p->unk_172 = 0x18;
    p->unk_176 = 0x1A;
    p->unk_1D2 = 9;
    a = 1.0f;
    p->unk_190 = 0.5f;
    p->unk_194 = 0.75f;
    p->unk_19C = 0.15f;
    p->unk_1D8 = 2;
    p->unk_1DB = 0x16;
    p->unk_1CC = 8;
    p->unk_1D3 = 0x10;
    p->unk_1CD = 0x10;
    p->unk_17C = 0.25f;
    p->unk_184 = 0.0069444445f;
    p->unk_188 = 0.009722223f;
    p->unk_18C = 0.00055555557f;
    p->unk_70 = 0.6f;
    p->unk_74 = 0.25f;
    p->unk_78 = 0.4f;
    p->unk_A4 = 0.1f;
    p->unk_80 = 1.4835298f;
    p->unk_A0 = 0.34906584f;
    p->unk_9C = 0.0027222224f;
    p->unk_B8 = &p->layer_970;
    p->unk_BC = &p->layer_8F0;
    p->unk_180 = 0.016666668f;
    p->unk_1D9 = 0;
    p->unk_1DA = 0;
    p->unk_7C = a;
    p->unk_AC = p->unk_B20;
    walker_set_params(o, 0.011111111f, D_L02_001DCFB0_0034B348 * 0.016666668f, 0.0069813174f, 0.20943953f);
    p->damage.unk_28 = 0x14;
    p->damage.unk_2A = 0xE;
    o->bangles = 1 << rand_below_us(3);
    if (p->damage.max_health == 0) {
        p->damage.max_health = 4;
        p->damage.health = 4.0f;
    }
    p->damage.aim_height = a;
    p->damage.unk_09 = 1;
    p->damage.unk_0F = 0;
    p->damage.life_state = 1;
    p->part = moby_spawn_us(0x175C, 0x80);
    moby_follow_parent(&p->part->bsphere, o);
    p->part->parent = o;
    moby_attach_to_joint(o, &p->part->bsphere, 0, 0);
    p->part->draw_dist = o->draw_dist;
    moby_set_state(o, 4, 0);
    if (o->cur_seq != 5) moby_anim_blend_us(o, 5, rand_int_us(0, 10), 0);
    if (p->unk_A30 != -1) {
        p->unk_A34 = 1;
        if (p->unk_A74 == -1) p->unk_A78 = 0;
    }
    if (p->unk_A34 != 0) {
        s32 r;
        moby_set_state(o, 1, -1);
        r = rand_int_us(1, 4) * 3;
        if (o->cur_seq != 0x1C) moby_anim_blend_us(o, 0x1C, r, rand_int_us(0, 10));
    }
    if (p->unk_A54 != -1) {
        moby_set_state(o, 5, -1);
        if (o->cur_seq != 5) moby_anim_blend_us(o, 5, rand_int_us(0, 10), 0);
    }
    if (p->unk_A60 != 0) {
        if (o->cur_seq != 0xD) moby_anim_blend_us(o, 0xD, 0, 0);
        moby_set_state(o, 0x17, -1);
        vec_set_length_us(&v, &o->matrix[2], -1.0f);
        vec_add_ab(&v, &v, &o->position);
        if (coll_line_us(&o->position, &v, 0, o, 0) != 0) o->position = *(vu0_v4 *)coll_hit_point_florana_us;
    }
    if (p->unk_A58 != 0) {
        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
        o->collision = 0;
        moby_sounds_stop(o, 1);
        moby_set_state(o, 0x1A, -1);
    }
    return 0;
}
/* localdecomp:end func_L02_0034B348 */
