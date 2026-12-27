#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    s16 h70;
    u8 pad72[2];
    u8 r;
    u8 g;
    u8 b;
    u8 b77;
    u8 pad78[8];
} JumpingBossDamageBlock;

typedef struct {
    /* 0x00 */ u8 pad00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
    /* 0x36 */ u8 pad36[0x47 - 0x36];
    /* 0x47 */ u8 unk_47;
    /* 0x48 */ u8 pad48[0x5E - 0x48];
    /* 0x5E */ u8 unk_5E;
    /* 0x5F */ u8 pad5F;
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 pad61[0x70 - 0x61];
    /* 0x70 */ JumpingBossDamageBlock col;
    /* 0x80 */ u8 pad80[0x190 - 0x80];
    /* 0x190 */ s32 controller;
    /* 0x194 */ u8 unk_194[0x11C];
    /* 0x2B0 */ u8 unk_2B0[0x50];
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ u8 pad304[4];
    /* 0x308 */ u8 *unk_308;
    /* 0x30C */ u8 pad30C[0x321 - 0x30C];
    /* 0x321 */ u8 unk_321;
    /* 0x322 */ u8 pad322[2];
    /* 0x324 */ u8 unk_324;
    /* 0x325 */ u8 pad325;
    /* 0x326 */ u8 unk_326;
    /* 0x327 */ u8 unk_327[0x1];
    /* 0x328 */ u8 unk_328[0x8];
    /* 0x330 */ s16 unk_330;
    /* 0x332 */ u8 pad332[0x33C - 0x332];
    /* 0x33C */ s32 colour;
} JumpingBossChildMoby;

typedef struct {
    u8 pad000[0x144];
    u8 *unk_144;
    s32 unk_148;
} JumpingBossVars;

/* localdecomp:start func_L07_003B4518 */
extern s32 D_L07_001DF41C_sda;
__asm__(".extern D_L07_001DF41C_sda, 4");
extern u8 *D_L07_001DF41C_003B4518;
extern u8 zero_vector_l07_us[8];
__asm__(".extern D_L07_001D66B0, 16");
extern JumpingBossVars D_L07_001E1EC0_003B4518;
extern s32 damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage_us(void *, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void item_damage_tally_add(void *, s32, f32);
extern void func_003BF4F8(void *, void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern s32 timer_tick_short_us(void *);
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern void jumping_boss_set_state_us(struct Moby *, s32);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, f32, u8 *, f32, f32, f32, s32, s32, f32, f32, s32, f32, s32, s32, s32, s32, f32);
extern void enemy_group_kill(void *);
extern void hud_l01_gauge_show(s32, s32, u8, f32);
extern void enemy_roster_add(void *, s32);
extern s32 arena_controller_target_zone(s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void jumping_boss_update_joint_layers_us(struct Moby *);
extern void joint_layer_scale_by_flag(struct Moby *, s32, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* Updates a multi-phase enemy moby: applies incoming damage to its health, changes phase at 66 and
 * 33 percent of max health, handles death effects at 0, shares the active-boss slot, and updates
 * its health display. */
void jumping_boss_update_common_us(struct Moby *obj) {
    JumpingBossChildMoby *p;
    JumpingBossDamageBlock *pc;
    s32 v;
    u8 ff;
    f32 d;
    f32 k;
    JumpingBossDamageBlock c;
    u8 *g;
    struct Moby *q;

    p = obj->pvar;
    if (obj->state == 1) {
        return;
    }
    ff = 0xFF;
    v = damage_queue_get(obj, -1, 0);
    pc = &p->col;
    d = moby_hit_damage_us(obj, v);
    obj->hit = ff;
    if (obj->mode_flags & 0x4000) {
        if (d > 0.0f) {
            if (p->unk_330 == 0) {
                class_sound_play(0, 0, obj, 0x1A1C);
                p->unk_330 = 0x3C;
            }
            p->unk_30 = p->unk_30 - d;
            item_damage_tally_add(obj, p->unk_47, d);
            p->col.b77 = ff;
            func_003BF4F8(obj, pc);
            if ((f32)p->unk_34 * 0.1f <= d) {
                u8 *e = (u8 *)D_L07_001DF41C_sda + (p->unk_300 << 8);
                if (e[0xBC] == 0) {
                    e[0xBC] = 2;
                }
            }
        }
    }
    moby_colour_pulse_update_us(obj, pc);
    if (p->col.h70 == 0) {
        moby_set_colour_packed(obj, p->colour);
    }
    timer_tick_short_us(&p->unk_330);
    if (p->unk_321 == 0) {
        k = 0.66f;
        if (p->unk_30 < (f32)p->unk_34 * k) {
            sound_stream_queue_add(6, obj, 0, 0x78);
            jumping_boss_set_state_us(obj, 0x12);
            p->unk_321 = 1;
            p->unk_326 = 3;
            p->unk_30 = (f32)p->unk_34 * k;
        }
    } else if (p->unk_321 == 1) {
        k = 0.33f;
        if (p->unk_30 < (f32)p->unk_34 * k) {
            jumping_boss_set_state_us(obj, 0x12);
            p->unk_321 = 2;
            p->unk_326 = 3;
            p->unk_30 = (f32)p->unk_34 * k;
        }
    }
    if (p->unk_326 != 0) {
        q = p->unk_308;
        if (q != 0) {
            if (q->oclass != 0x1C81) {
                p->unk_308 = 0;
            } else if (q->state == 0xFE) {
                p->unk_308 = 0;
            } else if (q->state == 0xFD) {
                p->unk_308 = 0;
            }
        } else {
            D_L07_001DF41C_003B4518[(p->unk_300 << 8) + 0xBC] = p->unk_326;
            p->unk_326 = 0;
        }
    }
    if (p->unk_30 <= 0.0f) {
        c = p->col;
        moby_set_colour(obj, c.r, c.g, c.b);
        crate_debris_spawn_us(obj, 0x3FFF, 8.0f, zero_vector_l07_us, 12.0f, 8.0f, 12.0f, 0xFF, 0xB4, -1.0f, -1.0f, 0, 1.0f, 0, 0x23, 0, 3, 1.0f);
        enemy_group_kill(obj);
        return;
    }
    if (p->unk_5E != 0) {
        enemy_group_kill(obj);
        p->unk_5E = 0;
        return;
    }
    if (p->unk_60 != 0) {
        enemy_group_kill(obj);
        p->unk_60 = 0;
        return;
    }
    if (p->unk_324 != 0) {
        if (D_L07_001E1EC0_003B4518.unk_144 != obj) {
            if (D_L07_001E1EC0_003B4518.unk_144 == 0) {
                D_L07_001E1EC0_003B4518.unk_144 = obj;
                D_L07_001E1EC0_003B4518.unk_148 = 0;
            }
        }
    } else {
        if (D_L07_001E1EC0_003B4518.unk_144 == obj) {
            D_L07_001E1EC0_003B4518.unk_144 = 0;
        }
    }
    hud_l01_gauge_show(2, 0, D_L07_001E1EC0_003B4518.unk_144 != obj, p->unk_30 / (f32)p->unk_34);
    enemy_roster_add(obj, 3);
    enemy_find_target(obj, arena_controller_target_zone(p->controller), 0, 0, 0, 0, 1, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    jumping_boss_update_joint_layers_us(obj);
    timer_tick_short_us(p->unk_328);
    joint_layer_scale_by_flag(obj, 0x11, p->unk_2B0, 2.5f);
    if (vec_distance_squared(&D_L07_001E1EC0_003B4518, &obj->position) < 5625.0f) {
        moby_ground_probe(obj);
        obj->shadow_range = 0x46;
    }
}
/* localdecomp:end func_L07_003B4518 */
