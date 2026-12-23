#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_boss_projectiles_draw.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void moby_set_state(s32, s32, s32);
s32 moby_state_entered(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern u8 *moby_array;

/* localdecomp:start func_L32_003A44A8 */
extern u8 *vidcomic4_boss_projectiles[];
extern s32 vidcomic4_boss_bomb_texture;
extern s32 vidcomic4_boss_bomb_glow_texture;
__asm__(".extern D_L32_001DED30, 16");
__asm__(".extern D_L32_001DED34, 16");
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern void lobbed_bomb_trail_draw(u8 *);
extern void lobbed_bomb_offset_trail_draw(u8 *);

/* Draw callback for the boss's thrown projectiles: forgets removed ones from the list of 32,
   then draws the rest in two passes with different textures and blending. */
void vidcomic4_boss_projectiles_draw(void) {
    s32 i;
    s32 j;
    u8 **slot;

    for (i = 31, slot = vidcomic4_boss_projectiles; i >= 0; i--, slot++) {
        if (*slot != 0 && (*slot)[0x20] >= 0xFD) {
            *slot = 0;
        }
    }
    packet_set_gs_register(6, fx_tex0(vidcomic4_boss_bomb_texture));
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x42, 0x8000000044UL);
    fx_strip_vu1_setup();
    for (j = 0; j < 32; j++) {
        if (vidcomic4_boss_projectiles[j] != 0) {
            lobbed_bomb_trail_draw(vidcomic4_boss_projectiles[j]);
        }
    }
    packet_set_gs_register(6, fx_tex0(vidcomic4_boss_bomb_glow_texture));
    packet_set_gs_register(0x42, 0x8000000048UL);
    for (j = 0; j < 32; j++) {
        if (vidcomic4_boss_projectiles[j] != 0) {
            lobbed_bomb_offset_trail_draw(vidcomic4_boss_projectiles[j]);
        }
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L32_003A44A8 */

/* localdecomp:start func_L32_003A45D8 */
extern f32 vidcomic4_boss_yaw_facing_neg_x;
extern f32 vidcomic4_boss_yaw_facing_pos_x;
extern f32 vidcomic4_boss_body_height;
extern f32 vidcomic4_boss_height_margin;
extern f32 vidcomic4_boss_body_radius;
extern f32 vidcomic4_boss_hero_radius;
extern s32 D_L32_001DE908;
extern const s32 vidcomic4_boss_pickup_delay_max;
extern const s32 vidcomic4_boss_pickup_delay_min;
extern f32 vidcomic4_boss_wall_margin;
extern s32 vidcomic4_boss_top_section_health;
extern s32 vidcomic4_boss_middle_section_health;
extern s32 vidcomic4_boss_bottom_section_health;
extern f32 vidcomic4_boss_jump_height_max;
extern s32 vidcomic4_boss_flinch_cooldown;
extern f32 vidcomic4_boss_pickup_edge_margin;
extern u8 vidcomic4_boss_phase_used[2];
extern f32 D_L32_001E1AF0;
extern f32 D_L32_001E1AF8;
extern f32 D_L32_001E1B00;
__asm__(".extern D_L32_001DE8E4, 4");
__asm__(".extern D_L32_001DE8E8, 4");
__asm__(".extern D_L32_001DE8F8, 4");
__asm__(".extern D_L32_001DE8FC, 4");
__asm__(".extern D_L32_001DE900, 4");
__asm__(".extern D_L32_001DE904, 4");
__asm__(".extern D_L32_001DE908, 4");
__asm__(".extern D_L32_001DE954, 4");
__asm__(".extern D_L32_001DE958, 4");
__asm__(".extern D_L32_001DE968, 4");
__asm__(".extern D_L32_001DE980, 4");
__asm__(".extern D_L32_001DE9A8, 4");
__asm__(".extern D_L32_001DE9C8, 4");
__asm__(".extern D_L32_001DEA90, 4");
__asm__(".extern D_L32_001DEB30, 2");
typedef struct {
    f32 x, y, z, w;
} VidcomicBossVector;
typedef struct {
    u8 pad0[0x80];
    VidcomicBossVector pos;
    u8 pad90[0xF0 - 0x90];
    VidcomicBossVector vel;
    VidcomicBossVector carry;
    u8 pad110[0x1B08 - 0x110];
    s32 f1B08;
    u8 pad1B0C[0x1B38 - 0x1B0C];
    s32 f1B38;
    u8 pad1B3C[0x25C0 - 0x1B3C];
    u8 *moby;
    s32 state;
} VidcomicBossHeroView;
extern s32 hero[];
extern u8 player_bolts[];
extern void *damage_queue_get(void *, u32, s32);
extern void vidcomic4_boss_sense_hero(void *);
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_play_sound(s32, s32, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern void vidcomic4_boss_set_state(void *, s32);
extern f32 moby_target_size(void *);
extern void vidcomic_move_with_gravity(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern f32 lerp(f32, f32, f32);
extern void *vidcomic_weapon_pickup_spawn(void *, s32, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern void draw_callback_add(void (*)(void *), void *);
extern void vidcomic4_boss_projectiles_draw(void);

/* Everything the boss does each frame whatever its state: takes hits and updates the three
   health bar sections and the phase, chooses the reaction, keeps the hero from walking through
   it, spawns a pickup on a timer, and records the hero's deaths so a retry gets an easier boss. */
void vidcomic4_boss_update_common(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);

    u8 *hit;
    VidcomicBossHeroView *h0;
    VidcomicBossHeroView *h1;
    VidcomicBossHeroView *h2;
    VidcomicBossHeroView *h3;
    VidcomicBossHeroView *h4;
    u8 *pickup;
    s32 new_phase = 0;
    s32 flinch;
    f32 scale;
    f32 value;
    s16 id;
    u8 state;

    hit = damage_queue_get(moby, 0x10000, 0);
    vidcomic4_boss_sense_hero(moby);
    timer_tick(pvars + 0xA4);
    timer_tick(pvars + 0x128);
    /* retail loads the timer and both paths run the same block */
    if (*(s32 *)(pvars + 0x128) != 0) {
        if (*(s32 *)(pvars + 0x124) == -1) {
            moby[0x23] = 0x80;
            *(u16 *)(moby + 0x34) &= ~8;
        }
    } else {
        if (*(s32 *)(pvars + 0x124) == -1) {
            moby[0x23] = 0x80;
            *(u16 *)(moby + 0x34) &= ~8;
        }
    }
    moby_colour_pulse_update(moby, pvars + 0x70);
    if (hit != 0 && 0.0f < *(f32 *)(hit + 0x2C) && moby[0x20] != 3 && moby[0x20] != 0x42 &&
        *(s32 *)(pvars + 0xA4) == 0 && *(u8 **)(hit + 0x20) != 0) {
        h0 = (VidcomicBossHeroView *)hero;
        id = *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA);
        if (id == *(s16 *)(h0->moby + 0xAA) || id == 0x1678 || id == 0x1E9B) {
            if (id == 0x1678) {
                moby_play_sound(0xD, 0, moby);
            }
            if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1E9B) {
                *(f32 *)(hit + 0x2C) /= 3.0f;
            }
            if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1678) {
                *(f32 *)(hit + 0x2C) = 2.0f;
            }
            *(f32 *)(pvars + 0x30) -= *(f32 *)(hit + 0x2C);

            D_L32_001E1AF0 = *(f32 *)(pvars + 0x30) - (f32)vidcomic4_boss_middle_section_health - (f32)vidcomic4_boss_bottom_section_health;
            if (D_L32_001E1AF0 > (f32)vidcomic4_boss_top_section_health) {
                D_L32_001E1AF0 = vidcomic4_boss_top_section_health;
            } else if (D_L32_001E1AF0 < 0.0f) {
                D_L32_001E1AF0 = 0.0f;
            }
            D_L32_001E1AF8 = *(f32 *)(pvars + 0x30) - (f32)vidcomic4_boss_bottom_section_health;
            if (D_L32_001E1AF8 > (f32)vidcomic4_boss_middle_section_health) {
                D_L32_001E1AF8 = vidcomic4_boss_middle_section_health;
            } else if (D_L32_001E1AF8 < 0.0f) {
                D_L32_001E1AF8 = 0.0f;
            }
            D_L32_001E1B00 = *(f32 *)(pvars + 0x30);
            if (D_L32_001E1B00 > (f32)vidcomic4_boss_bottom_section_health) {
                D_L32_001E1B00 = vidcomic4_boss_bottom_section_health;
            } else if (D_L32_001E1B00 < 0.0f) {
                D_L32_001E1B00 = 0.0f;
            }
            if (D_L32_001E1AF0 > 0.0f) {
                *(s32 *)(pvars + 0xF8) = 0;
            } else if (D_L32_001E1AF8 > 0.0f) {
                *(s32 *)(pvars + 0xF8) = 1;
            } else {
                *(s32 *)(pvars + 0xF8) = 2;
            }
            *(s32 *)(pvars + 0xA4) = 0xC;
            pvars[0x77] = 0xFF;
            moby_hit_flash_start_front(moby, pvars + 0x70);
            if ((*(s32 *)(pvars + 0xF8) == 1 && vidcomic4_boss_phase_used[0] == 0) ||
                (*(s32 *)(pvars + 0xF8) == 2 && vidcomic4_boss_phase_used[1] == 0)) {
                if (*(s32 *)(pvars + 0xF4) != -1) {
                    new_phase = 1;
                    if (*(f32 *)(pvars + 0x98) > 0.0f) {
                        *(f32 *)(pvars + 0x98) = 0.0f;
                    }
                    *(s32 *)(pvars + 0xF4) = -1;
                }
            }
            state = moby[0x20];
            flinch = 0;
            if (state != 1 && state != 0x42 && state != 3 && state != 4 &&
                (state != 7 || (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1678 && *(f32 *)(pvars + 0x98) <= 0.0f)) &&
                state != 8 && state != 9 && state != 10 && state != 11 && state != 12 && state != 0x14 && state != 0x15 && state != 0x16 &&
                *(s32 *)(pvars + 0xF4) != -1 && *(s32 *)(pvars + 0xF4) != 0 && *(s32 *)(pvars + 0xF4) != 2) {
                flinch = 1;
            }
            if (*(f32 *)(pvars + 0x30) <= 0.0f) {
                *(f32 *)(moby + 0xF8) = *(f32 *)(hit + 0x10) < 0.0f ? vidcomic4_boss_yaw_facing_pos_x : vidcomic4_boss_yaw_facing_neg_x;
                vidcomic4_boss_set_state(moby, 3);
            } else if (new_phase) {
                *(f32 *)(moby + 0xF8) = *(f32 *)(hit + 0x10) < 0.0f ? vidcomic4_boss_yaw_facing_pos_x : vidcomic4_boss_yaw_facing_neg_x;
                vidcomic4_boss_set_state(moby, 4);
            } else if ((flinch && *(s32 *)(pvars + 0x128) == 0) ||
                       *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1E9B) {
                *(f32 *)(moby + 0xF8) = *(f32 *)(hit + 0x10) < 0.0f ? vidcomic4_boss_yaw_facing_pos_x : vidcomic4_boss_yaw_facing_neg_x;
                vidcomic4_boss_set_state(moby, 5);
            } else {
                *(s32 *)(pvars + 0x128) = vidcomic4_boss_flinch_cooldown;
            }
        }
    }
    if (*(u8 **)(pvars + 0x168) != 0 && (*(u8 **)(pvars + 0x168))[0x20] >= 0xFD) {
        *(u8 **)(pvars + 0x168) = 0;
    }
    h2 = (VidcomicBossHeroView *)hero;
    scale = 1.0f;
    if (!(h2->pos.z <= *(f32 *)(moby + 0x18))) {
        value = (h2->pos.z - *(f32 *)(moby + 0x18)) / vidcomic4_boss_body_height;
        if (!(value < 0.0f)) {
            scale -= value;
        }
    }
    h1 = (VidcomicBossHeroView *)hero;
    value = moby_target_size(h1->moby);
    if (h1->pos.z + value > *(f32 *)(moby + 0x18) - vidcomic4_boss_height_margin &&
        h1->pos.z < *(f32 *)(moby + 0x18) + vidcomic4_boss_body_height + vidcomic4_boss_height_margin &&
        fabs_asm(h1->pos.x - *(f32 *)(moby + 0x10)) < vidcomic4_boss_hero_radius + scale * vidcomic4_boss_body_radius &&
        moby[0x20] != 8 && moby[0x20] != 9 && moby[0x23] != 0) {
        if (h1->pos.x < *(f32 *)(moby + 0x10)) {
            if (h1->vel.x > 0.0f) {
                h1->carry.x -= h1->vel.x;
            }
            if (h1->pos.x <= *(f32 *)(pvars + 0x178) + vidcomic4_boss_wall_margin) {
                value = *(f32 *)(pvars + 0x178) + vidcomic4_boss_hero_radius;
                if (h1->pos.x < value) {
                    h1->pos.x = value;
                }
                value = h1->pos.x + vidcomic4_boss_hero_radius + scale * vidcomic4_boss_body_radius;
                if (*(f32 *)(moby + 0x10) < value) {
                    *(f32 *)(moby + 0x10) = value;
                }
            } else {
                value = *(f32 *)(moby + 0x10) - scale * vidcomic4_boss_body_radius - vidcomic4_boss_hero_radius;
                if (value < h1->pos.x) {
                    h1->pos.x = value;
                }
            }
        } else {
            if (h1->vel.x < 0.0f) {
                h1->carry.x -= h1->vel.x;
            }
            if (*(f32 *)(pvars + 0x180) - vidcomic4_boss_wall_margin <= h1->pos.x) {
                value = *(f32 *)(pvars + 0x180) - vidcomic4_boss_hero_radius;
                if (value < h1->pos.x) {
                    h1->pos.x = value;
                }
                value = h1->pos.x - scale * vidcomic4_boss_body_radius - vidcomic4_boss_hero_radius;
                if (value < *(f32 *)(moby + 0x10)) {
                    *(f32 *)(moby + 0x10) = value;
                }
            } else {
                value = *(f32 *)(moby + 0x10) + scale * vidcomic4_boss_body_radius + vidcomic4_boss_hero_radius;
                if (h1->pos.x < value) {
                    h1->pos.x = value;
                }
            }
        }
    }
    if (hit != 0) {
        moby[0xA8] = 0xFF;
    }
    pickup = *(u8 **)(pvars + 0x188);
    if (pickup != 0) {
        if ((u8)(pickup[0x20] + 3) < 2) {
            *(u8 **)(pvars + 0x188) = 0;
        } else {
            vidcomic_move_with_gravity(pickup, pickup + 0x10, pvars + 0x150, -0.0095f, 0.5f, 0.07f, 0.05f, 0.05f, 0.08f, 0.0f, 0);
        }
        if (*(u8 **)(pvars + 0x188) != 0) {
            goto end;
        }
    }
    h3 = (VidcomicBossHeroView *)hero;
    if (h3->f1B08 <= 0 && moby[0x20] != 0x13 && timer_tick(pvars + 0x10C) != 0) {
        vu0_v4 v = *(vu0_v4 *)&h3->pos;

        if (*(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0x17C)) {
            v.x = lerp(*(f32 *)(pvars + 0x17C), *(f32 *)(pvars + 0x180) - vidcomic4_boss_pickup_edge_margin, 0.33f);
        } else {
            v.x = lerp(*(f32 *)(pvars + 0x178) + vidcomic4_boss_pickup_edge_margin, *(f32 *)(pvars + 0x17C), 0.66f);
        }
        v.z = *(f32 *)(pvars + 0x174) + (vidcomic4_boss_jump_height_max + vidcomic4_boss_jump_height_max);
        *(u8 **)(pvars + 0x188) = vidcomic_weapon_pickup_spawn(&v, 3, D_L32_001DE908, 0, -1);
        *(s32 *)(pvars + 0x10C) = rand_int(vidcomic4_boss_pickup_delay_min, vidcomic4_boss_pickup_delay_max);
        qzero(pvars + 0x150);
    }
end:
    draw_callback_add((void (*)(void *))vidcomic4_boss_projectiles_draw, moby);

    h4 = (VidcomicBossHeroView *)hero;
    /* Hero state 0x9F is probably his death; each one sets the next of the three easing bits. */
    if (h4->state == 0x9F) {
        u8 *g = player_bolts;

        if (g[0x77] == h4->f1B38 && moby[0x20] != 0x42 && moby[0x20] != 3 && moby[0x20] != 0x13) {
            if (!(g[0x77] & 8)) {
                g[0x77] |= 8;
            } else if (!(g[0x77] & 0x10)) {
                g[0x77] |= 0x10;
            } else {
                g[0x77] |= 0x20;
            }
        }
    }
}
/* localdecomp:end func_L32_003A45D8 */

/* localdecomp:start func_L32_003A4F18 */
__asm__(".extern D_L32_001DE970, 4");
__asm__(".extern D_L32_001DE980, 4");
__asm__(".extern D_L32_001DE94C, 4");
__asm__(".extern D_L32_001DE98C, 4");
__asm__(".extern D_L32_001DE8B4, 4");
__asm__(".extern D_L32_001DE8B8, 4");
__asm__(".extern D_L32_001DE8BC, 4");
__asm__(".extern D_L32_001DE8CC, 4");
__asm__(".extern D_L32_001DEB30, 2");
__asm__(".extern D_L32_001DFE28, 16");
__asm__(".extern D_L32_001DFF00, 16");
extern s32 vidcomic4_boss_base_section_health;
extern s32 vidcomic4_boss_top_section_health;
extern f32 vidcomic4_boss_gravity;
extern s32 D_L32_001DE98C;
extern f32 vidcomic4_boss_particle_rate;
extern s32 vidcomic4_boss_particle_life_max;
extern s32 vidcomic4_boss_particle_life_min;
extern s32 vidcomic4_boss_particle_texture;
extern u8 vidcomic4_boss_phase_used[2];
extern u8 *moby_list_head;
extern u8 *cuboid_table;
extern s32 vidcomic4_boss_emitter;
__asm__(".extern D_L32_001E2320, 16");
extern s32 D_L32_001E2330;
extern u8 player_bolts[];
extern u8 *vidcomic4_boss_projectiles[];
extern void vidcomic_motion_reset(void *, void *);
extern u8 *moby_spawn(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void cuboid_xz_bounds(void *, f32 *, f32 *, f32 *, f32 *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic4_boss_particle_update(void);

typedef struct {
    f32 x, y, z, w;
} V_003A4F18 __attribute__((aligned(16)));

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x4A];
    u8 b80[0x54];
    s32 fD4;
    u8 padD8[0x18];
    s32 fF0, fF4, fF8, fFC, f100, f104, f108, f10C, f110, f114, f118, f11C;
    s32 f120, f124, f128, f12C, f130, f134, f138, f13C;
    V_003A4F18 v140;
    u8 pad150[0x10];
    u8 *m160;
    u8 *m164;
    u8 pad168[4];
    u8 *p16C[2];
    f32 f174;
    f32 f178;
    f32 f17C;
    f32 f180;
    u8 *m184;
    s32 f188;
    s32 f18C;
    s32 f190;
} VidcomicBossVars;

/* Sets up the boss: its health from three sections (each reduced for earlier deaths), arena
   bounds, ground height, the linked mobys of classes 0x1B55, 0x184C and 0x1E17, two platform
   mobys, a particle emitter and an empty projectile list. */
void vidcomic4_boss_init(u8 *moby) {
    VidcomicBossVars *pvars = *(VidcomicBossVars **)(moby + 0x68);
    s32 i;
    u8 *other;

    for (i = 0; i < 3; i++) {
        (&vidcomic4_boss_top_section_health)[i] = (&vidcomic4_boss_base_section_health)[i];
    }
    if (player_bolts[0x77] & 8) {
        for (i = 0; i < 3; i++) {
            (&vidcomic4_boss_top_section_health)[i] -= 2;
        }
    }
    if (player_bolts[0x77] & 0x10) {
        for (i = 0; i < 3; i++) {
            (&vidcomic4_boss_top_section_health)[i] -= 2;
        }
    }
    if (player_bolts[0x77] & 0x20) {
        for (i = 0; i < 3; i++) {
            (&vidcomic4_boss_top_section_health)[i] -= 4;
        }
    }
    pvars->h34 = (&vidcomic4_boss_top_section_health)[0] + (&vidcomic4_boss_top_section_health)[1] + (&vidcomic4_boss_top_section_health)[2];
    pvars->f30 = pvars->h34;
    vidcomic_motion_reset(moby, pvars->b80);
    qzero(&pvars->v140);
    pvars->fF0 = 1;
    pvars->fF8 = 0;
    pvars->fFC = 0;
    pvars->f100 = 1;
    pvars->f108 = 0;
    pvars->f10C = 0;
    pvars->f110 = 0;
    pvars->f118 = -1;
    pvars->f18C = 0;
    pvars->f190 = 0;
    pvars->f128 = 0;
    pvars->f114 = -1;
    pvars->f11C = 0;
    pvars->f120 = 0;
    pvars->f134 = 0;
    pvars->f138 = 0;
    pvars->f13C = 0;
    pvars->fF4 = -3;
    pvars->f124 = -1;
    pvars->f12C = 1;
    pvars->v140.z = vidcomic4_boss_gravity;
    pvars->m160 = 0;
    for (other = moby_list_head; other != 0; other = *(u8 **)(other + 0x28)) {
        if (*(s16 *)(other + 0xAA) == 0x1B55) {
            pvars->m160 = other;
        }
    }
    pvars->m164 = 0;
    {
        u8 *m2;
        for (m2 = moby_list_head; m2 != 0; m2 = *(u8 **)(m2 + 0x28)) {
            if (*(s16 *)(m2 + 0xAA) == 0x184C) {
                pvars->m164 = m2;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        pvars->p16C[i] = moby_spawn(0x1C1B, 0x80);
        *(u16 *)(pvars->p16C[i] + 0x34) |= 0x41;
        *(u16 *)(pvars->p16C[i] + 0x34) &= 0xEFFF;
        *(s32 *)(pvars->p16C[i] + 0x98) = 0;
        moby_sounds_stop(pvars->p16C[i], 1);
        *(u16 *)(pvars->p16C[i] + 0x32) = 0x40;
    }
    pvars->f174 = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
    if (pvars->fD4 != -1) {
        cuboid_xz_bounds(cuboid_table + (pvars->fD4 << 7), &pvars->f178, &pvars->f180, 0, 0);
        pvars->f17C = (pvars->f178 + pvars->f180) * 0.5f;
    }
    {
        u8 *m3;
        for (m3 = moby_list_head; m3 != 0; m3 = *(u8 **)(m3 + 0x28)) {
            if (*(s16 *)(m3 + 0xAA) == 0x1E17) {
                pvars->m184 = m3;
            }
        }
    }
    pvars->f188 = 0;
    vidcomic4_boss_phase_used[1] = 0;
    vidcomic4_boss_phase_used[0] = 0;
    if (D_L32_001DE98C == 0) {
        particle_emitter_init((u8 *)&vidcomic4_boss_emitter, vidcomic4_boss_particle_life_max, vidcomic4_boss_particle_life_min, vidcomic4_boss_particle_rate, vidcomic4_boss_particle_texture, vidcomic4_boss_particle_update);
        D_L32_001E2330 = 0x44;
    }
    {
        s32 k;
        for (k = 31; k >= 0; k--) {
            vidcomic4_boss_projectiles[k] = 0;
        }
    }
}
/* localdecomp:end func_L32_003A4F18 */

/* localdecomp:start func_L32_003A52A8 */
typedef struct {
    u8 pad0[0x20]; u8 state; u8 pad21[0x22]; u8 anim;
    f32 frame, speed, inc; u8 pad50[0x18]; VidcomicBossVars *p;
    u8 pad6C[0x28]; u8 prev;
} VidcomicBossMoby;
extern s32 vidcomic4_boss_anim_blend_ticks;
extern s32 vidcomic4_boss_hit_blend_ticks;
extern s32 vidcomic4_boss_fall_blend_ticks;
extern f32 vidcomic4_boss_defeat_start_keyframe;
extern f32 vidcomic4_boss_flinch_start_keyframe;
extern f32 vidcomic4_boss_swing1_chain_keyframe;
extern f32 vidcomic4_boss_swing_chain_blend_ticks;
extern f32 vidcomic4_boss_swing1_start_keyframe;
extern f32 vidcomic4_boss_swing_anim_speed;
extern f32 vidcomic4_boss_swing2_chain_keyframe;
extern f32 vidcomic4_boss_swing2_start_keyframe;
extern f32 D_L32_001DEA94;
__asm__(".extern D_L32_001DEA74, 4");
__asm__(".extern D_L32_001DEA6C, 4");
__asm__(".extern D_L32_001DEA70, 4");
__asm__(".extern D_L32_001DE924, 4");
__asm__(".extern D_L32_001DE948, 4");
__asm__(".extern D_L32_001DE9F0, 4");
__asm__(".extern D_L32_001DE9E4, 4");
__asm__(".extern D_L32_001DEA00, 4");
__asm__(".extern D_L32_001DE9DC, 4");
__asm__(".extern D_L32_001DEA1C, 4");
__asm__(".extern D_L32_001DEA2C, 4");
__asm__(".extern D_L32_001DEA94, 4");
/* Puts the boss into a state and starts the animation and animation speed that go with it. */
void vidcomic4_boss_set_state(void *moby_ptr, s32 state) {
    extern void moby_set_state(s32, s32, s32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    VidcomicBossMoby *moby = moby_ptr;
    moby->p->f108 = 0;
    moby_set_state((s32)moby_ptr, state, -1);
    switch (moby->state) {
    case 1:
        if (moby->anim != 19) moby_anim_blend(moby, 19, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 2:
        if (moby->anim != 10) moby_anim_blend(moby, 10, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 3:
        if (moby->anim != 20) moby_anim_blend(moby, 20, (s32)vidcomic4_boss_defeat_start_keyframe, vidcomic4_boss_hit_blend_ticks);
        moby->frame += moby->inc;
        moby->speed = 1.0f;
        break;
    case 4:
    case 5:
        moby_anim_blend(moby, 17, (s32)vidcomic4_boss_flinch_start_keyframe, vidcomic4_boss_hit_blend_ticks);
        moby->frame += moby->inc;
        moby->speed = 1.0f;
        break;
    case 6:
        if (moby->anim != 2) moby_anim_blend(moby, 2, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 7:
        if (moby->anim != 5) moby_anim_blend(moby, 5, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 8:
        if (moby->anim != 6) moby_anim_blend(moby, 6, 0, 0);
        moby->speed = 1.0f;
        break;
    case 9:
        if (moby->anim != 7) moby_anim_blend(moby, 7, 0, vidcomic4_boss_fall_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 10:
        if (moby->anim != 14) moby_anim_blend(moby, 14, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 11:
        if (moby->anim != 15) moby_anim_blend(moby, 15, 0, 0);
        moby->speed = 1.0f;
        break;
    case 12:
        if (moby->anim != 16) moby_anim_blend(moby, 16, 0, 0);
        moby->speed = 1.0f;
        break;
    case 13:
        if (moby->anim != 4) moby_anim_blend(moby, 4, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 14:
        if (moby->anim != 3) moby_anim_blend(moby, 3, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 15:
        if (moby->prev == 16) {
            if (moby->anim != 8) moby_anim_blend(moby, 8, (s32)vidcomic4_boss_swing1_chain_keyframe, (s32)vidcomic4_boss_swing_chain_blend_ticks);
        } else {
            if (moby->anim != 8) moby_anim_blend(moby, 8, (s32)vidcomic4_boss_swing1_start_keyframe, vidcomic4_boss_anim_blend_ticks);
        }
        moby->speed = vidcomic4_boss_swing_anim_speed;
        break;
    case 16:
        if (moby->prev == 15) {
            if (moby->anim != 9) moby_anim_blend(moby, 9, (s32)vidcomic4_boss_swing2_chain_keyframe, (s32)vidcomic4_boss_swing_chain_blend_ticks);
        } else {
            if (moby->anim != 9) moby_anim_blend(moby, 9, (s32)vidcomic4_boss_swing2_start_keyframe, vidcomic4_boss_anim_blend_ticks);
        }
        moby->speed = vidcomic4_boss_swing_anim_speed;
        break;
    case 17:
        if (moby->anim != 2) moby_anim_blend(moby, 2, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 18:
        if (moby->anim != 3) moby_anim_blend(moby, 3, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = 1.0f;
        break;
    case 19:
        break;
    case 20:
        if (moby->anim != 11) moby_anim_blend(moby, 11, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = D_L32_001DEA94;
        break;
    case 21:
        if (moby->anim != 12) moby_anim_blend(moby, 12, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = D_L32_001DEA94;
        break;
    case 22:
        if (moby->anim != 13) moby_anim_blend(moby, 13, 0, vidcomic4_boss_anim_blend_ticks);
        moby->speed = D_L32_001DEA94;
        break;
    }
}
/* localdecomp:end func_L32_003A52A8 */

/* localdecomp:start func_L32_003A5720 */
extern s32 vidcomic4_boss_iris_frames;
extern void draw_callback_add(void (*)(void *), void *);
void vidcomic_edge_bands_draw(void *);

typedef struct {
    u8 pad0[0xF4];
    s32 fF4;
    u8 padF8[0x24];
    s32 f11C;
    u8 pad120[0x44];
    u8 *f164;
} VidcomicBossIrisVars;

/* Drives the iris transition moby at pvars +0x164: closes it gradually during the intro (mode
   -3) and opens it again in mode 1. */
void vidcomic4_boss_iris_update(void *moby) {
    VidcomicBossIrisVars *pvars = *(VidcomicBossIrisVars **)((u8 *)moby + 0x68);
    u8 *iris_pvars;
    f32 amount;

    switch (pvars->fF4) {
    case -3:
        if (*(u8 *)((u8 *)moby + 0x20) == 0x13) {
            break;
        }
        pvars->f11C++;
        if (vidcomic4_boss_iris_frames < pvars->f11C) {
            pvars->f11C = vidcomic4_boss_iris_frames;
        }
        *(f32 *)(*(u8 **)(pvars->f164 + 0x68) + 0xD0) = (f32)pvars->f11C / (f32)vidcomic4_boss_iris_frames;
        draw_callback_add(vidcomic_edge_bands_draw, pvars->f164);
        break;
    case 1:
        iris_pvars = *(u8 **)(pvars->f164 + 0x68);
        amount = *(f32 *)(iris_pvars + 0xD0);
        if (0.0f < amount) {
            *(f32 *)(iris_pvars + 0xD0) = amount - 1.0f / (f32)vidcomic4_boss_iris_frames;
            iris_pvars = *(u8 **)(pvars->f164 + 0x68);
            if (*(f32 *)(iris_pvars + 0xD0) < 0.0f) {
                *(f32 *)(iris_pvars + 0xD0) = 0.0f;
            }
            draw_callback_add(vidcomic_edge_bands_draw, pvars->f164);
        }
        break;
    case -2:
    case -1:
    case 0:
    case 2:
        break;
    }
}
/* localdecomp:end func_L32_003A5720 */

/* localdecomp:start func_L32_003A5850 */
extern u8 vidcomic4_boss_melee_hit_hero;
extern f32 vidcomic4_boss_attack_weights[][3] __attribute__((section(".sdata")));
extern f32 vidcomic4_boss_repeat_attack_weights[][3] __attribute__((section(".sdata")));
extern f32 hero_position __attribute__((section(".data")));
__asm__(".extern D_L32_001DE964, 1");
__asm__(".extern D_L32_001DEAE0, 0");
__asm__(".extern D_L32_001DEB08, 0");
extern void vidcomic_iris_stop(u8 *);
extern f32 rand_range(f32, f32);
void vidcomic4_boss_set_state(void *, s32);

typedef struct {
    u8 padE0[0xF0];
    s32 fF0;
    s32 fF4;
    s32 fF8;
    s32 fFC;
    s32 f100;
    u8 pad104[0x10];
    s32 f114;
    u8 pad118[4];
    s32 f11C;
    u8 pad120[0xC];
    s32 f12C;
    u8 pad130[4];
    s32 f134;
    s32 f138;
    u8 pad13C[0x28];
    u8 *f164;
    s32 f168;
    u8 pad16C[0xC];
    f32 f178;
    f32 f17C;
} VidcomicBossAttackVars;

/* Chooses the boss's next attack mode (pvars +0xF4) by weighted chance for the health phase,
   with separate weights for repeating the last one, and enters the first state of that attack
   according to where the hero is. */
void vidcomic4_boss_choose_attack(void *moby) {
    VidcomicBossAttackVars *pvars = *(VidcomicBossAttackVars **)((u8 *)moby + 0x68);
    s32 chosen = 0;
    f32 total;
    f32 roll;
    f32 weight;
    s32 i;

    vidcomic4_boss_melee_hit_hero = 0;
    total = 0.0f;
    pvars->f114 = pvars->fF4;
    if (pvars->fF4 == -3 && pvars->f164 != 0) {
        vidcomic_iris_stop(pvars->f164);
    }
    if (pvars->f114 == -1 || pvars->f168 != 0) {
        pvars->fF4 = 1;
    } else {
        for (i = 0; i < 3; i++) {
            if (pvars->f114 != i) {
                total += vidcomic4_boss_attack_weights[pvars->fF8][i];
            } else {
                total += vidcomic4_boss_repeat_attack_weights[pvars->fF8][i];
            }
        }
        roll = rand_range(0.0f, total - 0.001f);
        for (i = 0; !chosen && i < 3; i++) {
            if (pvars->f114 != i) {
                weight = vidcomic4_boss_attack_weights[pvars->fF8][i];
            } else {
                weight = vidcomic4_boss_repeat_attack_weights[pvars->fF8][i];
            }
            if (roll < weight) {
                pvars->fF4 = i;
                chosen = 1;
            } else {
                roll -= weight;
            }
        }
    }
    switch (pvars->fF4) {
    case 1:
        pvars->f11C = 0;
        if (pvars->f114 == -1) {
            vidcomic4_boss_set_state(moby, 0xE);
        } else if (pvars->f134 != 0 && pvars->f138 != 0 && pvars->fF0 != 0) {
            vidcomic4_boss_set_state(moby, pvars->f100 != 0 ? 16 : 15);
        } else if (pvars->fFC == 0 || pvars->f12C == 0) {
            vidcomic4_boss_set_state(moby, 0x12);
        } else if ((u8)(*(u8 *)((u8 *)moby + 0x20) - 4) < 2 || pvars->fF0 == 0) {
            vidcomic4_boss_set_state(moby, 7);
        } else {
            vidcomic4_boss_set_state(moby, 0xE);
        }
        break;
    case 0:
    case 2:
        if (pvars->fFC != 0 ? fabs_asm(*(f32 *)((u8 *)moby + 0x10) - hero_position) < fabs_asm(*(f32 *)((u8 *)moby + 0x10) - pvars->f17C)
                        : fabs_asm(*(f32 *)((u8 *)moby + 0x10) - pvars->f17C) < fabs_asm(pvars->f178 - pvars->f17C) * 0.5f) {
            vidcomic4_boss_set_state(moby, 7);
        } else {
            vidcomic4_boss_set_state(moby, 0xD);
        }
        break;
    }
}
/* localdecomp:end func_L32_003A5850 */
