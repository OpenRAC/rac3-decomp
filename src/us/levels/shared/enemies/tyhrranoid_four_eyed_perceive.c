#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003ADE00 (src/levels/shared/L13_003ADE00.c): 0.4 -> 0.333333; 0.02 -> 0.0166667; 0.0432 -> 0.03; 0.432 -> 0.3 */
/* localdecomp:start func_L13_003AC018 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003ADE00;

typedef struct TyhrranoidPerceiveVars {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x8];
    u8 b3E;
    u8 pad3F[0x1F];
    u8 b5E;
    u8 b5F;
    u8 pad60[0x68];
    f32 fC8;
    f32 fCC;
    u8 padD0[0x2A0];
    s32 w370;
    f32 f374;
    s32 w378;
    f32 f37C;
    u8 pad380[0x44];
    f32 f3C4;
    u8 pad3C8[0x8];
    s32 w3D0;
    u8 pad3D4[0xC];
    u8 *p3E0;
    s32 w3E4;
    s32 w3E8;
} TyhrranoidPerceiveVars;

typedef struct TyhrranoidPerceiveMoby {
    u8 pad0[0x10];
    V_003ADE00 pos;
    u8 b20;
    u8 pad21[0x10];
    u8 b31;
    u8 pad32[0x36];
    TyhrranoidPerceiveVars *pv;
    u8 pad6C[0x3];
    u8 b6F;
    u8 pad70[0xC];
    u16 h7C;
    u8 pad7E[0x17];
    u8 b95;
    u8 pad96[0x2A];
    V_003ADE00 vC0;
    u8 padD0[0x10];
    V_003ADE00 vE0;
} TyhrranoidPerceiveMoby;

extern u8 D_L13_001E21C0[];
extern f32 death_height_holostar_us;
extern s32 tyhrranoid_pack_puff_count_us;
extern f32 D_L13_001DE7C4_003AC018;
extern f32 tyhrranoid_pack_puff_speed_min_us;
extern f32 tyhrranoid_pack_puff_speed_max_us;
extern u8 D_L13_001DE790_003AC018[] __attribute__((section(".sdata")));
extern u8 tyhrranoid_pack_side_puff_spec_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L13_001DE790_003AC018, 8");
__asm__(".extern D_L13_001DE7A8, 8");
__asm__(".extern D_L13_001DE7C0, 4");
__asm__(".extern D_L13_001DE7C4_003AC018, 4");
__asm__(".extern D_L13_001DE7D0, 4");
__asm__(".extern D_L13_001DE7D4, 4");
__asm__(".extern D_L13_001DF230, 4");
__asm__(".extern D_L13_001D67C4_003AC018, 4");
__asm__(".extern D_001D545C, 4");
extern s32 level_current_us;
extern s32 D_L13_001D67C4_003AC018;

extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 func_L01_0044FCD0(void *, void *, s32, s32, s32);
extern void moby_l13_group_alert(u8 *);
extern void func_00388830(void *, void *, f32);
extern void tyhrranoid_missile_spawn(void *, void *, void *);
extern void func_003BD360(void *);
extern void func_003C0188(void *, void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void tyhrranoid_start_move_seq2_us(void *);
extern void tyhrranoid_die(u8 *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003BF6A8(void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void skill_point_award(s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, f32, s32);

s32 tyhrranoid_four_eyed_perceive_us(TyhrranoidPerceiveMoby *m) {
    TyhrranoidPerceiveVars *p = m->pv;
    s32 hit;
    s32 anim;
    f32 speed;
    V_003ADE00 pos;
    V_003ADE00 dir;
    V_003ADE00 mat[4];
    V_003ADE00 off;

    if (m->b31 != 0 && vec_distance_squared(D_L13_001E21C0, &m->pos) < 1024.0f) {
        moby_ground_probe(m);
        m->b6F = 30;
    }
    if (m->b95 == 1) {
        p->fCC = 0.2f;
        p->fC8 = 0.75f;
        if (func_L01_0044FCD0(m, (u8 *)p + 0x70, 0, 0, 0) != 0) {
            p->w3E4 = 1;
            moby_l13_group_alert((u8 *)m);
        }
    } else {
        p->fCC = 2.0f;
        p->fC8 = 2.0f;
        hit = 0;
        if (func_L01_0044FCD0(m, (u8 *)p + 0x70, 0, 0, 1) != 0) {
            hit = 1;
        }
        if (m->b95 == 0 && 0.0f < p->f30) {
            if (p->f30 <= (f32)p->h34 * p->f3C4) {
                if (p->p3E0 != 0) {
                    func_00388830(&pos, &m->vE0, 0.333333343f);
                    dir = *(V_003ADE00 *)(p->p3E0 + 0x10);
                    tyhrranoid_missile_spawn(m, &dir, &pos);
                    func_003BD360(p->p3E0);
                    p->p3E0 = 0;
                }
                func_00388830(&pos, &m->vC0, -1.0f);
                func_003C0188(m, (u8 *)p + 0x70, &pos, 3, -1);
                moby_set_state(m, 16, 1);
            }
        } else if (m->b95 == 2 && 0.0f < p->f30 && hit != 0) {
            tyhrranoid_start_move_seq2_us(m);
            moby_set_state(m, 22, -1);
        }
    }
    if (p->b5E != 0) {
        tyhrranoid_die((u8 *)m);
        return 0;
    }
    if (m->pos.z < death_height_holostar_us - 5.0f) {
        tyhrranoid_die((u8 *)m);
        return 0;
    }
    if (p->b3E == 2) {
        tyhrranoid_die((u8 *)m);
        return 0;
    }
    if (p->p3E0 != 0) {
        moby_attach_to_joint(m, p->p3E0, 4, 0);
        func_003BD9A0(p->p3E0, 0, mat);
        pos = mat[3];
        {
            s32 i;
            for (i = 0; i < tyhrranoid_pack_puff_count_us; i++) {
                func_003BF6A8(&pos, D_L13_001DE7C4_003AC018);
                func_00388830(&dir, &mat[2], func_0037E250(tyhrranoid_pack_puff_speed_min_us, tyhrranoid_pack_puff_speed_max_us) * 0.0166666675f);
                particle_spawn_type_56(&pos, &dir, D_L13_001DE790_003AC018, func_0037E1D8(2), func_0037E1D8(3) - 1);
            }
        }
        func_00388830(&off, &mat[0], 0.5f);
        vec_add_ab(&pos, &off, &mat[3]);
        {
            s32 i;
            for (i = 0; i < tyhrranoid_pack_puff_count_us; i++) {
                func_003BF6A8(&pos, D_L13_001DE7C4_003AC018);
                func_00388830(&dir, &mat[2], func_0037E250(tyhrranoid_pack_puff_speed_min_us, tyhrranoid_pack_puff_speed_max_us) * 0.0166666675f);
                particle_spawn_type_56(&pos, &dir, tyhrranoid_pack_side_puff_spec_us, func_0037E1D8(2), func_0037E1D8(3) - 1);
            }
        }
        func_00388830(&off, &mat[0], -0.5f);
        vec_add_ab(&pos, &off, &mat[3]);
        {
            s32 i;
            for (i = 0; i < tyhrranoid_pack_puff_count_us; i++) {
                func_003BF6A8(&pos, D_L13_001DE7C4_003AC018);
                func_00388830(&dir, &mat[2], func_0037E250(tyhrranoid_pack_puff_speed_min_us, tyhrranoid_pack_puff_speed_max_us) * 0.0166666675f);
                particle_spawn_type_56(&pos, &dir, tyhrranoid_pack_side_puff_spec_us, func_0037E1D8(2), func_0037E1D8(3) - 1);
            }
        }
    }
    enemy_infection_update_us(m, (u8 *)p + 0x30, 0);
    if (p->b5F != 0) {
        if (level_current_us == 22 && p->w3E8 == 0) {
            p->w3E8 = 1;
            if (++D_L13_001D67C4_003AC018 >= 15) {
                skill_point_award(23);
            }
        }
        enemy_roster_add(m, 5);
        anim = m->b20 >= 8 ? p->w378 : p->w370;
        speed = m->b20 >= 8 ? p->f37C : p->f374;
        enemy_find_target(m, anim, 0, 0, 0, 0, 3, 0, 0, 0, speed, 10.0f, 1.0f);
    } else {
        enemy_roster_add(m, 3);
        anim = m->b20 >= 8 ? p->w378 : p->w370;
        speed = m->b20 >= 8 ? p->f37C : p->f374;
        enemy_find_target(m, anim, 0, 0, 0, 0, 1, p->w3D0 != 0, 0, 0, speed, 10.0f, 1.0f);
    }
    m->h7C |= 0xE0;
    joint_layer_drive(m, (u8 *)p + 0x270, 0, 0.0299999993f, 0.300000012f);
    joint_layer_drive(m, (u8 *)p + 0x2F0, 1, 0.0299999993f, 0.300000012f);
    joint_layer_target_scale_by_flag_us(m, (u8 *)p + 0x3F0, 5, 2.5f, 1);
    joint_layer_target_scale_by_flag_us(m, (u8 *)p + 0x470, 6, 2.5f, 1);
    joint_layer_target_scale_by_flag_us(m, (u8 *)p + 0x4F0, 7, 2.5f, 1);
    joint_layer_target_scale_by_flag_us(m, (u8 *)p + 0x570, 8, 2.5f, 1);
    return 1;
}
/* localdecomp:end func_L13_003AC018 */
