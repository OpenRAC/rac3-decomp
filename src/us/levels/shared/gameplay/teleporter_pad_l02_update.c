#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_00317D28 (src/levels/shared/L02_00317D28.c) */
typedef struct { char pad[0x10]; unsigned int kind; } B;
typedef struct { char pad[0x68]; B *b; } A;

/* localdecomp:start func_L02_00317890 */
/* `teleporter_pad_l02_update_us` log:
 * v1: written from the PAL asm, with the NTSC-U draft (`teleporter_pad_l02_update_us`) as the skeleton: 580 diff.
 * $gp slots 0x1DC6B0-0x1DC6E8: section(".sdata") + .extern size hints (ps2as gave lui $at without): 361.
 * case 1 store order, case 3 x/y/z store order, divs row 2 0: 353.
 * case 4: the 0x21E0D8 table pointer in a local, set in the loop (loop.c hoists the full address): 108.
 * case 5: if/else around the two `level_chunk_load` calls instead of ?: : 2.
 * case 4: life * 0.0004f at each argument instead of life *= 0.0004f: MATCH (needs -mvu0-use-vf0-vf2).
 */
#include "vu0.h"

typedef union { s32 i[24]; f32 f[24]; } TeleporterPadVars;
typedef struct TeleporterPadMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    u8 *data;
    u8 pad28[8];
    u8 opacity;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x32];
    TeleporterPadVars *vars;
    u8 pad6c[0xC];
    s32 color;
    u8 pad7c[0x1C];
    s32 f98;
    u8 pad9c[0x24];
    u8 matrix[0x20];
    vu0_v4 rot;
    u8 padf0[8];
    f32 angle;
} TeleporterPadMoby;

extern void *hero_moby[];
extern u8 hero_volume_table_florana_us[];
extern u8 progress_flags_us[];
extern s32 level_current_us;
extern u8 hero_us[];
extern u8 *hero_pad_us;
extern s32 message_slot0_owner_florana_us[];
extern s32 D_L02_001D6694_00317890;
extern s32 D_L02_001D673C_00317890;
extern u8 *moby_array_base_l02_us;
extern vu0_v4 teleporter_gravity_point_florana_us __attribute__((section(".sdata")));
extern vu0_v4 hero_gravity_center;
extern f32 teleport_arrival_fade_florana_us;
extern u8 particle_type_textures_florana_us[];
extern u8 look_ready_us[];
extern u8 teleporter_pad_spark_colors_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6F0, 8");
extern s32 teleporter_arrival_particle_count_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6F8, 4");
extern s32 teleporter_arrival_particle_life_min_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6FC, 4");
extern s32 teleporter_arrival_particle_life_max_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC700, 4");
extern f32 teleporter_arrival_particle_speed_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC704, 4");
extern f32 teleporter_arrival_particle_speed_spread_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC708, 4");
extern f32 teleporter_arrival_particle_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC70C, 4");
extern f32 teleporter_arrival_particle_size_spread_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC710, 4");
extern f32 D_L02_001DC714 __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC714, 4");
extern f32 D_L02_001DC718 __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC718, 4");
extern f32 D_L02_001DC71C __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC71C, 4");
extern f32 D_L02_001DC720 __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC720, 4");
extern f32 teleporter_arrival_glow_size_scale_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC724, 4");

extern void moby_volume_table_build(void *, void *);
extern void moby_sounds_stop(void *, s32);
extern f32 func_00388800(void *, void *);
extern void teleporter_show_prompt(A *);
extern void func_0039FE80(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 func_0037E2A8(void);
extern void hero_move_to_with_vector(void *, void *, s32);
extern void hero_move_to(void *, s32, f32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void teleporter_pad_departure_effect_us(void *);
extern void hero_fade_step(s32);
extern void teleporter_pad_hero_sparks_us(void *, void *);
extern s32 hero_move_to_status(void);
extern void hero_change_state_florana_us(s32, s32);
extern void func_003BFC18(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 func_00389380(f32, f32);
extern void teleporter_pad_arrival_effect_us(void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_L02_00318910_00317890(void);
extern void hero_reset_state(s32);
extern void func_L01_004026A0_00317890(void *, void *);
extern void teleporter_pad_chunk_fade_draw();
extern void level_chunk_load(s32, s32);
extern s32 func_00388398(void *);
extern s32 func_003894A0(s32, s32, f32);

void teleporter_pad_l02_update_us(TeleporterPadMoby *m) {
    vu0_v4 pos, temp;
    f32 matrix[12] __attribute__((aligned(16)));
    TeleporterPadVars *p = m->vars;
    TeleporterPadVars *q;

    switch (m->state) {
    case 0:
        m->opacity = 255;
        moby_volume_table_build(hero_moby[0], hero_volume_table_florana_us);
        moby_set_state(m, 1, -1);
        break;
    case 1: {
        u8 *hero;
        if ((p->i[2] >= 0 && !(progress_flags_us[p->i[2] + level_current_us * 16] & 0x80)) ||
            (p->i[3] >= 0 && (progress_flags_us[p->i[3] + level_current_us * 16] & 0x80) && p->i[1] == -1)) {
            m->f98 = 0;
            m->flags = (m->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            break;
        }
        m->flags &= 0xFFBE;
        m->flags |= *(u16 *)(m->data + 0x44) & 0x1000;
        m->f98 = *(s32 *)(m->data + 0x10);
        if (p->i[0] == -1) break;
        hero = hero_us;
        if (*(TeleporterPadMoby **)(hero + 0x35C) != m || *(s16 *)(hero + 0x36E) != 0 ||
            *(s32 *)(hero + 0x25C4) == 20 || hero[0x25E4] != 0) break;
        if (!(func_00388800(&m->pos, hero + 0x80) < 0.5f) || *(s32 *)(hero + 0x25C4) == 128) break;
        teleporter_show_prompt((A *)m);
        if (!(*(s32 *)(hero_pad_us + 0x1A4) & 0x10) || message_slot0_owner_florana_us[0] != 12 || D_L02_001D6694_00317890 == 2) break;
        func_0039FE80(0, 0, m);
        *(u16 *)(*(u8 **)(hero + 0x25C0) + 0x34) |= 0x2000;
        moby_set_state(m, 2, -1);
        p->f[0x44 / 4] = func_0037E2A8();
        p->f[0x48 / 4] = 0.029088823f;
        p->f[0x4C / 4] = 0.8f;
        p->f[0x18 / 4] = 0.8f;
        p->f[0x1C / 4] = 1.0f;
        p->f[0x14 / 4] = 0.3f;
        if (D_L02_001D673C_00317890) {
            vec_sub_ba(&pos, &m->pos, hero + 0x80);
            hero_move_to_with_vector(&m->pos, &pos, 0);
        } else {
            hero_move_to(&m->pos, 0, m->angle);
        }
        ball_damage_pushed((u8 *)m, (u8 *)&m->pos, 0x10000, 0, 1, 0, 1.5f, 20.0f, 1.0f);
        break;
    }
    case 2: {
        s32 n;
        teleporter_pad_departure_effect_us(m);
        hero_fade_step(-1);
        teleporter_pad_hero_sparks_us(m, teleporter_pad_spark_colors_us);
        n = hero_move_to_status();
        if (n == 2) {
            hero_change_state_florana_us(0x74, 1);
            p->f[0x24 / 4] = 1.95f;
            moby_set_state(m, 3, -1);
        } else if (n == 0) {
            moby_set_state(m, 4, -1);
        }
        break;
    }
    case 3: {
        u8 *hero;
        u8 *target;
        vu0_v4 *targetpos;
        hero = hero_us;
        if (*(*(u8 **)(hero + 0x25C0) + 0x23) >= 13) {
            hero_fade_step(-1);
            teleporter_pad_hero_sparks_us(m, teleporter_pad_spark_colors_us);
            teleporter_pad_departure_effect_us(m);
            break;
        }
        hero[0x25E5] = 1;
        if (p->i[0x28 / 4] >= 0) {
            moby_set_state(m, 5, -1);
            break;
        }
        target = moby_array_base_l02_us + p->i[0] * 256;
        if (p->i[1] != -1 && (progress_flags_us[p->i[3] + level_current_us * 16] & 0x80)) {
            target = moby_array_base_l02_us + p->i[1] * 256;
        }
        q = *(TeleporterPadVars **)(target + 0x68);
        targetpos = (vu0_v4 *)(target + 0x10);
        pos = *targetpos;
        if (p->i[0x50 / 4] == 1) {
            teleporter_gravity_point_florana_us.x = 200.0f;
            teleporter_gravity_point_florana_us.y = 400.0f;
            teleporter_gravity_point_florana_us.z = 200.0f;
            hero_gravity_center = teleporter_gravity_point_florana_us;
            func_003BFC18(&m->pos, &temp, 0);
            matrix_align_to_down(m->matrix, &temp, matrix);
            func_003BFC18(targetpos, &temp, 0);
            matrix_align_to_down(target + 0xC0, &temp, matrix);
        } else if (p->i[0x50 / 4] == 2) {
            teleporter_gravity_point_florana_us.x = 526.922f;
            teleporter_gravity_point_florana_us.y = 200.0f;
            teleporter_gravity_point_florana_us.z = 819.262f;
            hero_gravity_center = teleporter_gravity_point_florana_us;
            func_003BFC18(&m->pos, &temp, 0);
            matrix_align_to_down(m->matrix, &temp, matrix);
            func_003BFC18(targetpos, &temp, 0);
            matrix_align_to_down(target + 0xC0, &temp, matrix);
        }
        if (!D_L02_001D673C_00317890) {
            pos.z += 0.2f;
        } else {
            func_00388830(&temp, target + 0xE0, 0.75f);
            vec_add_ab(&pos, &temp, &pos);
        }
        hero_teleport(&pos, target + 0xF0, 0, 1);
        p->f[0x40 / 4] = 0.6f;
        if (p->i[0x28 / 4] < 0) teleport_arrival_fade_florana_us = 0.6f;
        target[0x20] = 4;
        q->i[0x24 / 4] = 0;
        q->f[0x44 / 4] = p->f[0x44 / 4];
        q->f[0x48 / 4] = p->f[0x48 / 4];
        q->f[0x4C / 4] = p->f[0x4C / 4];
        q->f[0x14 / 4] = p->f[0x14 / 4];
        q->f[0x18 / 4] = p->f[0x18 / 4];
        q->f[0x1C / 4] = p->f[0x1C / 4];
        func_0039FE80(1, 0, target);
        moby_set_state(m, 1, -1);
        p->f[0x24 / 4] = 1.95f;
        break;
    }
    case 4: {
        u8 *particle;
        f32 angle, step, size, life;
        s32 i, n, extra;
        u8 *fx;
        if (moby_state_entered(m)) {
            p->f[0x40 / 4] = 0.6f;
            angle = 0.0f;
            step = 6.2831855f / (f32)teleporter_arrival_particle_count_us;
            for (i = 0; i < teleporter_arrival_particle_count_us; i++) {
                *(vu0_q *)&temp = 0;
                extra = 0;
                temp.x = D_L02_001DC71C * func_00388978(angle);
                temp.y = D_L02_001DC71C * func_00388960(angle);
                temp.z = D_L02_001DC720;
                pos = temp;
                temp = m->pos;
                temp.z += func_0037E250(0.3f, 1.6f);
                pos.z = 0.0f;
                func_00388830(&pos, &pos, (teleporter_arrival_particle_speed_us + func_0037E250(-teleporter_arrival_particle_speed_spread_us, teleporter_arrival_particle_speed_spread_us)) * 0.016666668f);
                n = func_0037E208(teleporter_arrival_particle_life_min_us, teleporter_arrival_particle_life_max_us);
                size = teleporter_arrival_particle_size_us + func_0037E250(-teleporter_arrival_particle_size_spread_us, teleporter_arrival_particle_size_spread_us);
                life = D_L02_001DC714 + func_0037E250(-D_L02_001DC718, D_L02_001DC718);
                {
                    s32 variant = func_0037E1D8(2);
                    particle = particle_spawn_flame(&temp, &pos, n, 0x108F10, variant ? -1 : 1, 64, 32,
                                                 size * 210000.0f, size * 210000.0f, life * 0.00027777778f, 0);
                }
                fx = particle_type_textures_florana_us;
                if (particle) {
                    extra = particle[8] + 32;
                    particle[2] = **(u8 **)(fx + 0x164);
                }
                particle = particle_spawn_flame(&temp, &pos, n, 0xF7F7F7, func_0037E1D8(2) ? -1 : 1, 48, 48,
                                             size * teleporter_arrival_glow_size_scale_us * 210000.0f,
                                             size * teleporter_arrival_glow_size_scale_us * 210000.0f, life * 0.00027777778f, 0);
                if (particle) {
                    particle[2] = **(u8 **)(fx + 0x164);
                    particle[8] = extra;
                }
                angle = func_00389380(angle, step);
            }
        }
        p->f[0x40 / 4] -= 0.075f;
        if (p->f[0x40 / 4] < 0.0f) p->f[0x40 / 4] = 0.0f;
        if (p->i[0x28 / 4] < 0) teleport_arrival_fade_florana_us = p->f[0x40 / 4];
        if (p->f[0x24 / 4] < 1.95f && *((u8 *)hero_moby[0] + 0x23) < 110) {
            hero_fade_step(1);
            teleporter_pad_hero_sparks_us(m, teleporter_pad_spark_colors_us);
            teleporter_pad_arrival_effect_us(m);
            func_003BEBF8(&p->f[0x24 / 4], 1.95f, 0.016666668f);
        } else {
            func_L02_00318910_00317890();
            moby_set_state(m, 1, -1);
        }
        break;
    }
    case 6:
        if (moby_state_entered(m)) p->i[0x2C / 4] = 0;
        p->f[0x2C / 4] += 0.02f;
        look_ready_us[0] = 1;
        if (p->f[0x2C / 4] >= 1.2f) {
            hero_reset_state(0);
            moby_set_state(m, 4, -1);
            p->i[0x24 / 4] = 0;
            func_0039FE80(1, 0, m);
        }
        func_L01_004026A0_00317890(teleporter_pad_chunk_fade_draw, m);
        break;
    case 5: {
        u8 *target;
        if (moby_state_entered(m)) p->f[0x2C / 4] = 1.0f;
        p->f[0x2C / 4] -= 0.02f;
        look_ready_us[0] = 1;
        if (p->f[0x2C / 4] <= -0.2f) {
            target = moby_array_base_l02_us + p->i[0] * 256;
            target[0x20] = 6;
            moby_set_state(m, 1, -1);
            p->f[0x24 / 4] = 1.95f;
            if (p->i[0x30 / 4] >= 0) {
                level_chunk_load(p->i[0x28 / 4], p->i[0x30 / 4]);
            } else {
                level_chunk_load(p->i[0x28 / 4], 0);
            }
            pos = *(vu0_v4 *)(target + 0x10);
            pos.z += 0.2f;
            hero_teleport(&pos, target + 0xF0, 0x74, 1);
            moby_set_state(m, 1, -1);
        }
        func_L01_004026A0_00317890(teleporter_pad_chunk_fade_draw, m);
        break;
    }
    }
    if (func_00388398(&p->i[0x38 / 4])) p->i[0x38 / 4] = 60;
    m->color = func_003894A0(0x80B0B0B0, 0x80505050,
                             func_00388978((f32)p->i[0x38 / 4] * 6.2831855f / 60.0f) * 0.5f + 0.5f);
}
/* localdecomp:end func_L02_00317890 */
