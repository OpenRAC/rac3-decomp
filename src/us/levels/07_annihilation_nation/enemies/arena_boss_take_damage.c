#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003B6690 */
typedef struct {
    u8 pad_00[0x30];
    f32 f30;
    s16 h34;
    u8 pad_36[0x11];
    u8 b47;
    u8 pad_48[0x16];
    u8 b5E;
    u8 pad_5F;
    u8 b60;
    u8 pad_61[0x11F];
    s16 h180;
    u8 pad_182[5];
    u8 b187;
    u8 pad_188[8];
    s32 w190;
    u8 pad_194[0x9C];
    s32 f230;
    u8 pad_234[0x48];
    s32 w27C;
    s32 w280;
    u8 pad_284[4];
    s32 w288;
    u8 pad_28C[0xA];
    u8 b296;
    u8 pad_297[2];
    u8 b299;
    u8 pad_29A[2];
    s16 h29C;
    s16 h29E;
    u8 pad_2A0[4];
    s32 w2A4;
} CameraClaimSlot;

typedef struct {
    u8 pad_00[0x144];
    u8 *w144;
    s32 w148;
} ArenaBossHelperMoby;

extern u8 *D_L07_001DF41C_003B6690;
__asm__(".extern D_L07_001DF41C_003B6690, 16");
extern ArenaBossHelperMoby D_L07_001E1EC0_003B6690;
__asm__(".extern D_L07_001E1EC0_003B6690, 16");

extern u8 *damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage_us(void *, void *);
extern void item_damage_tally_add(void *, s32, f32);
extern void func_003BF4F8(void *, void *);
extern void moby_colour_pulse_update_us(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern void func_L07_003A5CA8_003B6690(s32, s32, s32);
extern void arena_boss_set_state(void *, s32);
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern void enemy_group_kill(void *);
extern void hud_l01_gauge_show(s32, s32, s32, f32);
extern void enemy_roster_add(void *, s32);
extern s32 arena_controller_target_zone(s32);
extern void enemy_find_target(f32, f32, f32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void arena_boss_drive_joints_us(void *);
extern s32 moby_is_triggered(void *);
extern s32 func_0037E1D8(s32);
extern void moby_set_triggered(void *, s32);
extern s32 func_003883C8(void *);
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* Per-frame update of an enemy with health at f30: applies damage taken, advances health-phase
 * thresholds (65% and 30%) with sounds and flags, handles death, boss-bar and shield effects, and
 * starts the contact-damage check near the hero. */
void arena_boss_take_damage(u8 *obj) {
    CameraClaimSlot *s = *(CameraClaimSlot **)(obj + 0x68);
    u8 *t;
    u8 *hit;
    f32 f20;
    s32 pool;

    if (obj[0x20] == 1) {
        return;
    }
    t = damage_queue_get(obj, -1, 0);
    f20 = moby_hit_damage_us(obj, t);
    obj[0xA8] = 0xFF;
    if ((*(u16 *)(obj + 0x34) & 0x4000) != 0 && 0.0f < f20) {
        if (t != 0 && *(u8 **)(t + 0x20) != 0 && *(s16 *)(*(u8 **)(t + 0x20) + 0xAA) == 0x1A1C) {
            f20 = 1.0f;
        }
        s->f30 = s->f30 - f20;
        item_damage_tally_add(obj, s->b47, f20);
        s->b187 = 0xFF;
        func_003BF4F8(obj, (u8 *)s + 0x180);
        if ((f32)s->h34 * 0.1f <= f20) {
            hit = D_L07_001DF41C_003B6690 + (s->w280 << 8);
            if (hit[0xBC] == 0) {
                hit[0xBC] = 2;
            }
        }
    }
    moby_colour_pulse_update_us(obj, (u8 *)s + 0x180);
    if (s->h180 == 0) {
        moby_set_colour_packed(obj, s->w2A4);
    }
    if (s->b296 == 0) {
        if (s->f30 < (f32)s->h34 * 0.65f) {
            func_L07_003A5CA8_003B6690(s->w288, 0, 0xA);
            arena_boss_set_state(obj, 0xD);
            s->b296 = 1;
            s->f30 = (f32)s->h34 * 0.65f;
            D_L07_001DF41C_003B6690[(s->w280 << 8) + 0xBC] = 3;
        }
    } else if (s->b296 == 1) {
        if (s->f30 < (f32)s->h34 * 0.3f) {
            func_L07_003A5CA8_003B6690(s->w288, 0, 0xA);
            s->b296 = 2;
            s->f30 = (f32)s->h34 * 0.3f;
            D_L07_001DF41C_003B6690[(s->w280 << 8) + 0xBC] = 4;
            sound_stream_queue_add(0xA, obj, 0, 0x78);
        }
    }
    if (s->f30 <= 0.0f) {
        s->b299 = 0;
        func_L07_003A5CA8_003B6690(s->w288, 0, 0xA);
        arena_boss_set_state(obj, 0x11);
        return;
    }
    if (s->b5E != 0) {
        enemy_group_kill(obj);
        s->b5E = 0;
        return;
    }
    if (s->b60 != 0) {
        enemy_group_kill(obj);
        s->b60 = 0;
        return;
    }
    if (s->b299 != 0) {
        if (D_L07_001E1EC0_003B6690.w144 != obj && D_L07_001E1EC0_003B6690.w144 == 0) {
            D_L07_001E1EC0_003B6690.w144 = obj;
            D_L07_001E1EC0_003B6690.w148 = 0;
        }
    } else {
        if (D_L07_001E1EC0_003B6690.w144 == obj) {
            D_L07_001E1EC0_003B6690.w144 = 0;
        }
    }
    hud_l01_gauge_show(3, 2, D_L07_001E1EC0_003B6690.w144 != obj, s->f30 / (f32)s->h34);
    enemy_roster_add(obj, 3);
    pool = arena_controller_target_zone(s->w190);
    enemy_find_target(0.0f, 0.0f, 1.0f, obj, pool, 0, 0, 0, 0, 1, 0, 0, 0);
    arena_boss_drive_joints_us(obj);
    if (moby_is_triggered(obj) != 0) {
        if (s->h29E == 0) {
            hit = D_L07_001DF41C_003B6690 + (s->w280 << 8);
            if (hit[0xBC] == 0) {
                hit[0xBC] = 1;
            }
            if (func_0037E1D8(2) != 0) {
                sound_stream_queue_add(0, obj, 0, 0x78);
            } else {
                sound_stream_queue_add(1, obj, 0, 0x78);
            }
            s->h29E = 0x4B0;
        }
        moby_set_triggered(obj, 0);
    }
    func_003883C8(&s->h29C);
    joint_layer_scale_by_flag(obj, 4, &s->f230, 2.5f);
    if (vec_distance_squared(&D_L07_001E1EC0_003B6690, obj + 0x10) < 5625.0f) {
        moby_ground_probe(obj);
        obj[0x6F] = 0x46;
    }
}
/* localdecomp:end func_L07_003B6690 */
