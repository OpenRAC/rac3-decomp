#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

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
    u8 pad00[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x47 - 0x36];
    u8 b47;
    u8 pad48[0x5E - 0x48];
    u8 b5E;
    u8 pad5F;
    u8 b60;
    u8 pad61[0x70 - 0x61];
    JumpingBossDamageBlock col;
    u8 pad80[0x190 - 0x80];
    s32 w190;
    u8 pad194[0x300 - 0x194];
    s32 w300;
    u8 pad304[4];
    u8 *w308;
    u8 pad30C[0x321 - 0x30C];
    u8 b321;
    u8 pad322[2];
    u8 b324;
    u8 pad325;
    u8 b326;
    u8 pad327[0x330 - 0x327];
    s16 h330;
    u8 pad332[0x33C - 0x332];
    s32 w33C;
} JumpingBossChildMoby;

typedef struct {
    u8 pad000[0x144];
    u8 *f144;
    s32 f148;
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
extern s32 func_003883C8(void *);
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern void jumping_boss_set_state(u8 *, s32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void func_L01_0044ED60(void *, s32, f32, u8 *, f32, f32, f32, s32, s32, f32, f32, s32, f32, s32, s32, s32, s32, f32);
extern void enemy_group_kill(void *);
extern void hud_l01_gauge_show(s32, s32, u8, f32);
extern void enemy_roster_add(void *, s32);
extern s32 arena_controller_target_zone(s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void jumping_boss_update_joint_layers_us(u8 *);
extern void joint_layer_scale_by_flag(u8 *, s32, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);

/* Updates a multi-phase enemy moby: applies incoming damage to its health, changes phase at 66 and
 * 33 percent of max health, handles death effects at 0, shares the active-boss slot, and updates
 * its health display. */
void jumping_boss_update_common(u8 *obj) {
    JumpingBossChildMoby *p;
    JumpingBossDamageBlock *pc;
    s32 v;
    u8 ff;
    f32 d;
    f32 k;
    JumpingBossDamageBlock c;
    u8 *g;
    u8 *q;

    p = *(JumpingBossChildMoby **)(obj + 0x68);
    if (obj[0x20] == 1) {
        return;
    }
    ff = 0xFF;
    v = damage_queue_get(obj, -1, 0);
    pc = &p->col;
    d = moby_hit_damage_us(obj, v);
    obj[0xA8] = ff;
    if (*(u16 *)(obj + 0x34) & 0x4000) {
        if (d > 0.0f) {
            if (p->h330 == 0) {
                class_sound_play(0, 0, obj, 0x1A1C);
                p->h330 = 0x3C;
            }
            p->f30 = p->f30 - d;
            item_damage_tally_add(obj, p->b47, d);
            p->col.b77 = ff;
            func_003BF4F8(obj, pc);
            if ((f32)p->h34 * 0.1f <= d) {
                u8 *e = (u8 *)D_L07_001DF41C_sda + (p->w300 << 8);
                if (e[0xBC] == 0) {
                    e[0xBC] = 2;
                }
            }
        }
    }
    moby_colour_pulse_update_us(obj, pc);
    if (p->col.h70 == 0) {
        moby_set_colour_packed(obj, p->w33C);
    }
    func_003883C8(&p->h330);
    if (p->b321 == 0) {
        k = 0.66f;
        if (p->f30 < (f32)p->h34 * k) {
            sound_stream_queue_add(6, obj, 0, 0x78);
            jumping_boss_set_state(obj, 0x12);
            p->b321 = 1;
            p->b326 = 3;
            p->f30 = (f32)p->h34 * k;
        }
    } else if (p->b321 == 1) {
        k = 0.33f;
        if (p->f30 < (f32)p->h34 * k) {
            jumping_boss_set_state(obj, 0x12);
            p->b321 = 2;
            p->b326 = 3;
            p->f30 = (f32)p->h34 * k;
        }
    }
    if (p->b326 != 0) {
        q = p->w308;
        if (q != 0) {
            if (*(s16 *)(q + 0xAA) != 0x1C81) {
                p->w308 = 0;
            } else if (q[0x20] == 0xFE) {
                p->w308 = 0;
            } else if (q[0x20] == 0xFD) {
                p->w308 = 0;
            }
        } else {
            D_L07_001DF41C_003B4518[(p->w300 << 8) + 0xBC] = p->b326;
            p->b326 = 0;
        }
    }
    if (p->f30 <= 0.0f) {
        c = p->col;
        moby_set_colour(obj, c.r, c.g, c.b);
        func_L01_0044ED60(obj, 0x3FFF, 8.0f, zero_vector_l07_us, 12.0f, 8.0f, 12.0f, 0xFF, 0xB4, -1.0f, -1.0f, 0, 1.0f, 0, 0x23, 0, 3, 1.0f);
        enemy_group_kill(obj);
        return;
    }
    if (p->b5E != 0) {
        enemy_group_kill(obj);
        p->b5E = 0;
        return;
    }
    if (p->b60 != 0) {
        enemy_group_kill(obj);
        p->b60 = 0;
        return;
    }
    if (p->b324 != 0) {
        if (D_L07_001E1EC0_003B4518.f144 != obj) {
            if (D_L07_001E1EC0_003B4518.f144 == 0) {
                D_L07_001E1EC0_003B4518.f144 = obj;
                D_L07_001E1EC0_003B4518.f148 = 0;
            }
        }
    } else {
        if (D_L07_001E1EC0_003B4518.f144 == obj) {
            D_L07_001E1EC0_003B4518.f144 = 0;
        }
    }
    hud_l01_gauge_show(2, 0, D_L07_001E1EC0_003B4518.f144 != obj, p->f30 / (f32)p->h34);
    enemy_roster_add(obj, 3);
    enemy_find_target(obj, arena_controller_target_zone(p->w190), 0, 0, 0, 0, 1, 0, 0, 0, 0.0f, 0.0f, 1.0f);
    jumping_boss_update_joint_layers_us(obj);
    func_003883C8((u8 *)p + 0x328);
    joint_layer_scale_by_flag(obj, 0x11, (u8 *)p + 0x2B0, 2.5f);
    if (vec_distance_squared(&D_L07_001E1EC0_003B4518, obj + 0x10) < 5625.0f) {
        moby_ground_probe(obj);
        obj[0x6F] = 0x46;
    }
}
/* localdecomp:end func_L07_003B4518 */
