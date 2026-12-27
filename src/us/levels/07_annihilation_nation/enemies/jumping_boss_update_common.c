#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"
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
    /* 0x030 */ struct DamageRecord damage;
    /* 0x70 */ JumpingBossDamageBlock col;
    /* 0x080 */ struct TargetInfo target_info;
    /* 0x0A0 */ u8 unk_A0[0xF0];
    /* 0x190 */ s32 controller;
    /* 0x194 */ u8 unk_194[0x11C];
    /* 0x2B0 */ u8 bone[0x50];
    /* 0x300 */ s32 child_index;
    /* 0x304 */ u8 pad304[4];
    /* 0x308 */ u8 *child;
    /* 0x30C */ u8 pad30C[0x321 - 0x30C];
    /* 0x321 */ u8 phase;
    /* 0x322 */ u8 pad322[2];
    /* 0x324 */ u8 tracking;
    /* 0x325 */ u8 pad325;
    /* 0x326 */ u8 effect;
    /* 0x327 */ u8 unk_327[0x1];
    /* 0x328 */ u8 unk_328[0x8];
    /* 0x330 */ s16 cooldown;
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
            if (p->cooldown == 0) {
                class_sound_play(0, 0, obj, 0x1A1C);
                p->cooldown = 0x3C;
            }
            p->damage.health = p->damage.health - d;
            item_damage_tally_add(obj, p->damage.weapon, d);
            p->col.b77 = ff;
            func_003BF4F8(obj, pc);
            if ((f32)p->damage.max_health * 0.1f <= d) {
                u8 *e = (u8 *)D_L07_001DF41C_sda + (p->child_index << 8);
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
    timer_tick_short_us(&p->cooldown);
    if (p->phase == 0) {
        k = 0.66f;
        if (p->damage.health < (f32)p->damage.max_health * k) {
            sound_stream_queue_add(6, obj, 0, 0x78);
            jumping_boss_set_state_us(obj, 0x12);
            p->phase = 1;
            p->effect = 3;
            p->damage.health = (f32)p->damage.max_health * k;
        }
    } else if (p->phase == 1) {
        k = 0.33f;
        if (p->damage.health < (f32)p->damage.max_health * k) {
            jumping_boss_set_state_us(obj, 0x12);
            p->phase = 2;
            p->effect = 3;
            p->damage.health = (f32)p->damage.max_health * k;
        }
    }
    if (p->effect != 0) {
        q = p->child;
        if (q != 0) {
            if (q->oclass != 0x1C81) {
                p->child = 0;
            } else if (q->state == 0xFE) {
                p->child = 0;
            } else if (q->state == 0xFD) {
                p->child = 0;
            }
        } else {
            D_L07_001DF41C_003B4518[(p->child_index << 8) + 0xBC] = p->effect;
            p->effect = 0;
        }
    }
    if (p->damage.health <= 0.0f) {
        c = p->col;
        moby_set_colour(obj, c.r, c.g, c.b);
        crate_debris_spawn_us(obj, 0x3FFF, 8.0f, zero_vector_l07_us, 12.0f, 8.0f, 12.0f, 0xFF, 0xB4, -1.0f, -1.0f, 0, 1.0f, 0, 0x23, 0, 3, 1.0f);
        enemy_group_kill(obj);
        return;
    }
    if (p->damage.swallowed != 0) {
        enemy_group_kill(obj);
        p->damage.swallowed = 0;
        return;
    }
    if (p->damage.sucked_in != 0) {
        enemy_group_kill(obj);
        p->damage.sucked_in = 0;
        return;
    }
    if (p->tracking != 0) {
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
    hud_l01_gauge_show(2, 0, D_L07_001E1EC0_003B4518.unk_144 != obj, p->damage.health / (f32)p->damage.max_health);
    enemy_roster_add(obj, 3);
    enemy_find_target(obj, arena_controller_target_zone(p->controller), 0, 0, 0, 0, 1, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    jumping_boss_update_joint_layers_us(obj);
    timer_tick_short_us(p->unk_328);
    joint_layer_scale_by_flag(obj, 0x11, p->bone, 2.5f);
    if (vec_distance_squared(&D_L07_001E1EC0_003B4518, &obj->position) < 5625.0f) {
        moby_ground_probe(obj);
        obj->shadow_range = 0x46;
    }
}
/* localdecomp:end func_L07_003B4518 */
