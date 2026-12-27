#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_boss_projectiles_draw.h"
#include "pvars/vidcomic_4.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/vidcomic_4_records.h"
#include "vu0.h"
#include "structs/vector.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void moby_set_state(s32, s32, s32);
s32 moby_state_entered(void *);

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
    u8 pad0[0x80];
    Vec4f pos;
    u8 pad90[0xF0 - 0x90];
    Vec4f vel;
    Vec4f carry;
    u8 pad110[0x1B08 - 0x110];
    s32 vidcomic_ammo;
    u8 pad1B0C[0x1B38 - 0x1B0C];
    s32 unk_1B38;
    u8 pad1B3C[0x25C0 - 0x1B3C];
    u8 *moby;
    s32 state;
} VidcomicBossHeroView;
extern struct Hero hero;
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
    struct Moby *moby = moby_ptr;
    struct Vidcomic4BossUpdateCommonVars *pvars = moby->pvar;

    struct Vidcomic4BossUpdateCommonHit *hit;
    VidcomicBossHeroView *h0;
    VidcomicBossHeroView *h1;
    VidcomicBossHeroView *h2;
    VidcomicBossHeroView *h3;
    VidcomicBossHeroView *h4;
    struct Moby *pickup;
    s32 new_phase = 0;
    s32 flinch;
    f32 scale;
    f32 value;
    s16 id;
    u8 state;

    hit = damage_queue_get(moby, 0x10000, 0);
    vidcomic4_boss_sense_hero(moby);
    timer_tick(&pvars->unk_A4);
    timer_tick(&pvars->unk_128);
    /* retail loads the timer and both paths run the same block */
    if (pvars->unk_128 != 0) {
        if (pvars->unk_124 == -1) {
            moby->opacity = 0x80;
            moby->mode_flags &= ~8;
        }
    } else {
        if (pvars->unk_124 == -1) {
            moby->opacity = 0x80;
            moby->mode_flags &= ~8;
        }
    }
    moby_colour_pulse_update(moby, &pvars->unk_34[60]);
    if (hit != 0 && 0.0f < hit->unk_2C && moby->state != 3 && moby->state != 0x42 &&
        pvars->unk_A4 == 0 && hit->unk_20 != 0) {
        h0 = (VidcomicBossHeroView *)(&hero);
        id = ((struct Moby *)hit->unk_20)->oclass;
        if (id == ((struct Moby *)h0->moby)->oclass || id == 0x1678 || id == 0x1E9B) {
            if (id == 0x1678) {
                moby_play_sound(0xD, 0, moby);
            }
            if (((struct Moby *)hit->unk_20)->oclass == 0x1E9B) {
                hit->unk_2C /= 3.0f;
            }
            if (((struct Moby *)hit->unk_20)->oclass == 0x1678) {
                hit->unk_2C = 2.0f;
            }
            *(f32 *)&pvars->unk_30 -= hit->unk_2C;

            D_L32_001E1AF0 = pvars->unk_30 - (f32)vidcomic4_boss_middle_section_health - (f32)vidcomic4_boss_bottom_section_health;
            if (D_L32_001E1AF0 > (f32)vidcomic4_boss_top_section_health) {
                D_L32_001E1AF0 = vidcomic4_boss_top_section_health;
            } else if (D_L32_001E1AF0 < 0.0f) {
                D_L32_001E1AF0 = 0.0f;
            }
            D_L32_001E1AF8 = pvars->unk_30 - (f32)vidcomic4_boss_bottom_section_health;
            if (D_L32_001E1AF8 > (f32)vidcomic4_boss_middle_section_health) {
                D_L32_001E1AF8 = vidcomic4_boss_middle_section_health;
            } else if (D_L32_001E1AF8 < 0.0f) {
                D_L32_001E1AF8 = 0.0f;
            }
            D_L32_001E1B00 = pvars->unk_30;
            if (D_L32_001E1B00 > (f32)vidcomic4_boss_bottom_section_health) {
                D_L32_001E1B00 = vidcomic4_boss_bottom_section_health;
            } else if (D_L32_001E1B00 < 0.0f) {
                D_L32_001E1B00 = 0.0f;
            }
            if (D_L32_001E1AF0 > 0.0f) {
                pvars->unk_F8 = 0;
            } else if (D_L32_001E1AF8 > 0.0f) {
                pvars->unk_F8 = 1;
            } else {
                pvars->unk_F8 = 2;
            }
            pvars->unk_A4 = 0xC;
            pvars->unk_77 = 0xFF;
            moby_hit_flash_start_front(moby, &pvars->unk_34[60]);
            if ((pvars->unk_F8 == 1 && vidcomic4_boss_phase_used[0] == 0) ||
                (pvars->unk_F8 == 2 && vidcomic4_boss_phase_used[1] == 0)) {
                if (pvars->unk_F4 != -1) {
                    new_phase = 1;
                    if (pvars->unk_98 > 0.0f) {
                        pvars->unk_98 = 0.0f;
                    }
                    pvars->unk_F4 = -1;
                }
            }
            state = moby->state;
            flinch = 0;
            if (state != 1 && state != 0x42 && state != 3 && state != 4 &&
                (state != 7 || (((struct Moby *)hit->unk_20)->oclass == 0x1678 && pvars->unk_98 <= 0.0f)) &&
                state != 8 && state != 9 && state != 10 && state != 11 && state != 12 && state != 0x14 && state != 0x15 && state != 0x16 &&
                pvars->unk_F4 != -1 && pvars->unk_F4 != 0 && pvars->unk_F4 != 2) {
                flinch = 1;
            }
            if (pvars->unk_30 <= 0.0f) {
                moby->rotation.z = hit->unk_10 < 0.0f ? vidcomic4_boss_yaw_facing_pos_x : vidcomic4_boss_yaw_facing_neg_x;
                vidcomic4_boss_set_state(moby, 3);
            } else if (new_phase) {
                moby->rotation.z = hit->unk_10 < 0.0f ? vidcomic4_boss_yaw_facing_pos_x : vidcomic4_boss_yaw_facing_neg_x;
                vidcomic4_boss_set_state(moby, 4);
            } else if ((flinch && pvars->unk_128 == 0) ||
                       ((struct Moby *)hit->unk_20)->oclass == 0x1E9B) {
                moby->rotation.z = hit->unk_10 < 0.0f ? vidcomic4_boss_yaw_facing_pos_x : vidcomic4_boss_yaw_facing_neg_x;
                vidcomic4_boss_set_state(moby, 5);
            } else {
                pvars->unk_128 = vidcomic4_boss_flinch_cooldown;
            }
        }
    }
    if (pvars->unk_168 != 0 && (((u8 *)pvars->unk_168))[0x20] >= 0xFD) {
        pvars->unk_168 = 0;
    }
    h2 = (VidcomicBossHeroView *)(&hero);
    scale = 1.0f;
    if (!(h2->pos.z <= moby->position.z)) {
        value = (h2->pos.z - moby->position.z) / vidcomic4_boss_body_height;
        if (!(value < 0.0f)) {
            scale -= value;
        }
    }
    h1 = (VidcomicBossHeroView *)(&hero);
    value = moby_target_size(h1->moby);
    if (h1->pos.z + value > moby->position.z - vidcomic4_boss_height_margin &&
        h1->pos.z < moby->position.z + vidcomic4_boss_body_height + vidcomic4_boss_height_margin &&
        fabs_asm(h1->pos.x - moby->position.x) < vidcomic4_boss_hero_radius + scale * vidcomic4_boss_body_radius &&
        moby->state != 8 && moby->state != 9 && moby->opacity != 0) {
        if (h1->pos.x < moby->position.x) {
            if (h1->vel.x > 0.0f) {
                h1->carry.x -= h1->vel.x;
            }
            if (h1->pos.x <= pvars->unk_178 + vidcomic4_boss_wall_margin) {
                value = pvars->unk_178 + vidcomic4_boss_hero_radius;
                if (h1->pos.x < value) {
                    h1->pos.x = value;
                }
                value = h1->pos.x + vidcomic4_boss_hero_radius + scale * vidcomic4_boss_body_radius;
                if (moby->position.x < value) {
                    moby->position.x = value;
                }
            } else {
                value = moby->position.x - scale * vidcomic4_boss_body_radius - vidcomic4_boss_hero_radius;
                if (value < h1->pos.x) {
                    h1->pos.x = value;
                }
            }
        } else {
            if (h1->vel.x < 0.0f) {
                h1->carry.x -= h1->vel.x;
            }
            if (pvars->unk_180 - vidcomic4_boss_wall_margin <= h1->pos.x) {
                value = pvars->unk_180 - vidcomic4_boss_hero_radius;
                if (value < h1->pos.x) {
                    h1->pos.x = value;
                }
                value = h1->pos.x - scale * vidcomic4_boss_body_radius - vidcomic4_boss_hero_radius;
                if (value < moby->position.x) {
                    moby->position.x = value;
                }
            } else {
                value = moby->position.x + scale * vidcomic4_boss_body_radius + vidcomic4_boss_hero_radius;
                if (h1->pos.x < value) {
                    h1->pos.x = value;
                }
            }
        }
    }
    if (hit != 0) {
        moby->hit = 0xFF;
    }
    pickup = pvars->pickup;
    if (pickup != 0) {
        if ((u8)(pickup->state + 3) < 2) {
            pvars->pickup = 0;
        } else {
            vidcomic_move_with_gravity(pickup, &pickup->position, &pvars->unk_12C[36], -0.0095f, 0.5f, 0.07f, 0.05f, 0.05f, 0.08f, 0.0f, 0);
        }
        if (pvars->pickup != 0) {
            goto end;
        }
    }
    h3 = (VidcomicBossHeroView *)(&hero);
    if (h3->vidcomic_ammo <= 0 && moby->state != 0x13 && timer_tick(&pvars->unk_10C) != 0) {
        vu0_v4 v = *(vu0_v4 *)&h3->pos;

        if (moby->position.x < pvars->unk_17C) {
            v.x = lerp(pvars->unk_17C, pvars->unk_180 - vidcomic4_boss_pickup_edge_margin, 0.33f);
        } else {
            v.x = lerp(pvars->unk_178 + vidcomic4_boss_pickup_edge_margin, pvars->unk_17C, 0.66f);
        }
        v.z = pvars->unk_174 + (vidcomic4_boss_jump_height_max + vidcomic4_boss_jump_height_max);
        pvars->pickup = vidcomic_weapon_pickup_spawn(&v, 3, D_L32_001DE908, 0, -1);
        pvars->unk_10C = rand_int(vidcomic4_boss_pickup_delay_min, vidcomic4_boss_pickup_delay_max);
        qzero(&pvars->unk_12C[36]);
    }
end:
    draw_callback_add((void (*)(void *))vidcomic4_boss_projectiles_draw, moby);

    h4 = (VidcomicBossHeroView *)(&hero);
    /* Hero state 0x9F is probably his death; each one sets the next of the three easing bits. */
    if (h4->state == 0x9F) {
        u8 *g = player_bolts;

        if (g[0x77] == h4->unk_1B38 && moby->state != 0x42 && moby->state != 3 && moby->state != 0x13) {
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
extern f32 vidcomic4_boss_gravity;
extern s32 D_L32_001DE98C;
extern f32 vidcomic4_boss_particle_rate;
extern s32 vidcomic4_boss_particle_life_max;
extern s32 vidcomic4_boss_particle_life_min;
extern s32 vidcomic4_boss_particle_texture;
extern struct Moby *moby_list_head;
extern u8 *cuboid_table;
extern s32 vidcomic4_boss_emitter;
__asm__(".extern D_L32_001E2320, 16");
extern s32 D_L32_001E2330;
extern void vidcomic_motion_reset(void *, void *);
extern u8 *moby_spawn(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void cuboid_xz_bounds(void *, f32 *, f32 *, f32 *, f32 *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic4_boss_particle_update(void);


typedef struct {
    u8 pad0[0x30];
    f32 unk_30;
    s16 unk_34;
    u8 pad36[0x4A];
    u8 motion[0x54];
    s32 unk_D4;
    u8 padD8[0x18];
    s32 unk_F0, unk_F4, unk_F8, unk_FC, unk_100, unk_104, unk_108, unk_10C, unk_110, unk_114, unk_118, unk_11C;
    s32 unk_120, unk_124, unk_128, unk_12C, unk_130, unk_134, unk_138, unk_13C;
    vu0_v4 unk_140;
    u8 pad150[0x10];
    u8 *unk_160;
    u8 *unk_164;
    u8 pad168[4];
    u8 *unk_16C[2];
    f32 ground_z;
    f32 unk_178;
    f32 unk_17C;
    f32 unk_180;
    u8 *unk_184;
    s32 unk_188;
    s32 unk_18C;
    s32 unk_190;
} VidcomicBossVars;

/* Sets up the boss: its health from three sections (each reduced for earlier deaths), arena
   bounds, ground height, the linked mobys of classes 0x1B55, 0x184C and 0x1E17, two platform
   mobys, a particle emitter and an empty projectile list. */
void vidcomic4_boss_init(struct Moby *moby) {
    VidcomicBossVars *pvars = moby->pvar;
    s32 i;
    struct Moby *other;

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
    pvars->unk_34 = (&vidcomic4_boss_top_section_health)[0] + (&vidcomic4_boss_top_section_health)[1] + (&vidcomic4_boss_top_section_health)[2];
    pvars->unk_30 = pvars->unk_34;
    vidcomic_motion_reset(moby, pvars->motion);
    qzero(&pvars->unk_140);
    pvars->unk_F0 = 1;
    pvars->unk_F8 = 0;
    pvars->unk_FC = 0;
    pvars->unk_100 = 1;
    pvars->unk_108 = 0;
    pvars->unk_10C = 0;
    pvars->unk_110 = 0;
    pvars->unk_118 = -1;
    pvars->unk_18C = 0;
    pvars->unk_190 = 0;
    pvars->unk_128 = 0;
    pvars->unk_114 = -1;
    pvars->unk_11C = 0;
    pvars->unk_120 = 0;
    pvars->unk_134 = 0;
    pvars->unk_138 = 0;
    pvars->unk_13C = 0;
    pvars->unk_F4 = -3;
    pvars->unk_124 = -1;
    pvars->unk_12C = 1;
    pvars->unk_140.z = vidcomic4_boss_gravity;
    pvars->unk_160 = 0;
    for (other = moby_list_head; other != 0; other = other->next) {
        if (other->oclass == 0x1B55) {
            pvars->unk_160 = other;
        }
    }
    pvars->unk_164 = 0;
    {
        struct Moby *m2;
        for (m2 = moby_list_head; m2 != 0; m2 = m2->next) {
            if (m2->oclass == 0x184C) {
                pvars->unk_164 = m2;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        pvars->unk_16C[i] = moby_spawn(0x1C1B, 0x80);
        ((struct Vidcomic4BossRecord2 *)pvars->unk_16C[i])->unk_34 |= 0x41;
        ((struct Vidcomic4BossRecord2 *)pvars->unk_16C[i])->unk_34 &= 0xEFFF;
        ((struct Vidcomic4BossRecord2 *)pvars->unk_16C[i])->unk_98 = 0;
        moby_sounds_stop(pvars->unk_16C[i], 1);
        ((struct Vidcomic4BossRecord2 *)pvars->unk_16C[i])->unk_32 = 0x40;
    }
    pvars->ground_z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
    if (pvars->unk_D4 != -1) {
        cuboid_xz_bounds(cuboid_table + (pvars->unk_D4 << 7), &pvars->unk_178, &pvars->unk_180, 0, 0);
        pvars->unk_17C = (pvars->unk_178 + pvars->unk_180) * 0.5f;
    }
    {
        struct Moby *m3;
        for (m3 = moby_list_head; m3 != 0; m3 = m3->next) {
            if (m3->oclass == 0x1E17) {
                pvars->unk_184 = (u8 *)m3;
            }
        }
    }
    pvars->unk_188 = 0;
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
    struct Moby *moby = moby_ptr;
    ((VidcomicBossVars *)moby->pvar)->unk_108 = 0;
    moby_set_state((s32)moby_ptr, state, -1);
    switch (moby->state) {
    case 1:
        if (moby->cur_seq != 19) moby_anim_blend(moby, 19, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 2:
        if (moby->cur_seq != 10) moby_anim_blend(moby, 10, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 3:
        if (moby->cur_seq != 20) moby_anim_blend(moby, 20, (s32)vidcomic4_boss_defeat_start_keyframe, vidcomic4_boss_hit_blend_ticks);
        moby->anim_time += moby->anim_step;
        moby->anim_speed = 1.0f;
        break;
    case 4:
    case 5:
        moby_anim_blend(moby, 17, (s32)vidcomic4_boss_flinch_start_keyframe, vidcomic4_boss_hit_blend_ticks);
        moby->anim_time += moby->anim_step;
        moby->anim_speed = 1.0f;
        break;
    case 6:
        if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 7:
        if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 8:
        if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 0);
        moby->anim_speed = 1.0f;
        break;
    case 9:
        if (moby->cur_seq != 7) moby_anim_blend(moby, 7, 0, vidcomic4_boss_fall_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 10:
        if (moby->cur_seq != 14) moby_anim_blend(moby, 14, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 11:
        if (moby->cur_seq != 15) moby_anim_blend(moby, 15, 0, 0);
        moby->anim_speed = 1.0f;
        break;
    case 12:
        if (moby->cur_seq != 16) moby_anim_blend(moby, 16, 0, 0);
        moby->anim_speed = 1.0f;
        break;
    case 13:
        if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 14:
        if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 15:
        if (moby->prev_state == 16) {
            if (moby->cur_seq != 8) moby_anim_blend(moby, 8, (s32)vidcomic4_boss_swing1_chain_keyframe, (s32)vidcomic4_boss_swing_chain_blend_ticks);
        } else {
            if (moby->cur_seq != 8) moby_anim_blend(moby, 8, (s32)vidcomic4_boss_swing1_start_keyframe, vidcomic4_boss_anim_blend_ticks);
        }
        moby->anim_speed = vidcomic4_boss_swing_anim_speed;
        break;
    case 16:
        if (moby->prev_state == 15) {
            if (moby->cur_seq != 9) moby_anim_blend(moby, 9, (s32)vidcomic4_boss_swing2_chain_keyframe, (s32)vidcomic4_boss_swing_chain_blend_ticks);
        } else {
            if (moby->cur_seq != 9) moby_anim_blend(moby, 9, (s32)vidcomic4_boss_swing2_start_keyframe, vidcomic4_boss_anim_blend_ticks);
        }
        moby->anim_speed = vidcomic4_boss_swing_anim_speed;
        break;
    case 17:
        if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 18:
        if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        break;
    case 19:
        break;
    case 20:
        if (moby->cur_seq != 11) moby_anim_blend(moby, 11, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = D_L32_001DEA94;
        break;
    case 21:
        if (moby->cur_seq != 12) moby_anim_blend(moby, 12, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = D_L32_001DEA94;
        break;
    case 22:
        if (moby->cur_seq != 13) moby_anim_blend(moby, 13, 0, vidcomic4_boss_anim_blend_ticks);
        moby->anim_speed = D_L32_001DEA94;
        break;
    }
}
/* localdecomp:end func_L32_003A52A8 */

/* localdecomp:start func_L32_003A5720 */
extern s32 vidcomic4_boss_iris_frames;

typedef struct {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 unk_D0;
} Vidcomic4BossProjectilesDrawIrisPvars;

typedef struct {
    /* 0x00 */ u8 pad_00[0xD0];
    /* 0xD0 */ f32 unk_D0;
} Vidcomic4BossIrisUpdateVars;


void vidcomic_edge_bands_draw(void *);


/* Drives the iris transition moby at pvars +0x164: closes it gradually during the intro (mode
   -3) and opens it again in mode 1. */
void vidcomic4_boss_iris_update(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    Vidcomic4BossProjectilesDrawIrisPvars *iris_pvars;
    f32 amount;

    switch (pvars->state) {
    case -3:
        if (moby->state == 0x13) {
            break;
        }
        pvars->counter2++;
        if (vidcomic4_boss_iris_frames < pvars->counter2) {
            pvars->counter2 = vidcomic4_boss_iris_frames;
        }
        ((Vidcomic4BossIrisUpdateVars *)pvars->second->pvar)->unk_D0 = (f32)pvars->counter2 / (f32)vidcomic4_boss_iris_frames;
        draw_callback_add(vidcomic_edge_bands_draw, &pvars->second->bsphere);
        break;
    case 1:
        iris_pvars = pvars->second->pvar;
        amount = iris_pvars->unk_D0;
        if (0.0f < amount) {
            iris_pvars->unk_D0 = amount - 1.0f / (f32)vidcomic4_boss_iris_frames;
            iris_pvars = pvars->second->pvar;
            if (iris_pvars->unk_D0 < 0.0f) {
                iris_pvars->unk_D0 = 0.0f;
            }
            draw_callback_add(vidcomic_edge_bands_draw, &pvars->second->bsphere);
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


/* Chooses the boss's next attack mode (pvars +0xF4) by weighted chance for the health phase,
   with separate weights for repeating the last one, and enters the first state of that attack
   according to where the hero is. */
void vidcomic4_boss_choose_attack(struct Moby *moby) {
    struct Vidcomic4BossVars *pvars = moby->pvar;
    s32 chosen = 0;
    f32 total;
    f32 roll;
    f32 weight;
    s32 i;

    vidcomic4_boss_melee_hit_hero = 0;
    total = 0.0f;
    pvars->state2 = pvars->state;
    if (pvars->state == -3 && &pvars->second->bsphere != 0) {
        vidcomic_iris_stop(&pvars->second->bsphere);
    }
    if (pvars->state2 == -1 || pvars->unk_168 != 0) {
        pvars->state = 1;
    } else {
        for (i = 0; i < 3; i++) {
            if (pvars->state2 != i) {
                total += vidcomic4_boss_attack_weights[pvars->unk_F8][i];
            } else {
                total += vidcomic4_boss_repeat_attack_weights[pvars->unk_F8][i];
            }
        }
        roll = rand_range(0.0f, total - 0.001f);
        for (i = 0; !chosen && i < 3; i++) {
            if (pvars->state2 != i) {
                weight = vidcomic4_boss_attack_weights[pvars->unk_F8][i];
            } else {
                weight = vidcomic4_boss_repeat_attack_weights[pvars->unk_F8][i];
            }
            if (roll < weight) {
                pvars->state = i;
                chosen = 1;
            } else {
                roll -= weight;
            }
        }
    }
    switch (pvars->state) {
    case 1:
        pvars->counter2 = 0;
        if (pvars->state2 == -1) {
            vidcomic4_boss_set_state(moby, 0xE);
        } else if (pvars->hero_near_x != 0 && pvars->hero_near_z != 0 && pvars->unk_F0 != 0) {
            vidcomic4_boss_set_state(moby, pvars->facing != 0 ? 16 : 15);
        } else if (pvars->unk_FC == 0 || pvars->unk_12C == 0) {
            vidcomic4_boss_set_state(moby, 0x12);
        } else if ((u8)(moby->state - 4) < 2 || pvars->unk_F0 == 0) {
            vidcomic4_boss_set_state(moby, 7);
        } else {
            vidcomic4_boss_set_state(moby, 0xE);
        }
        break;
    case 0:
    case 2:
        if (pvars->unk_FC != 0 ? fabs_asm(moby->position.x - hero_position) < fabs_asm(moby->position.x - pvars->unk_17C)
                        : fabs_asm(moby->position.x - pvars->unk_17C) < fabs_asm(pvars->x_min - pvars->unk_17C) * 0.5f) {
            vidcomic4_boss_set_state(moby, 7);
        } else {
            vidcomic4_boss_set_state(moby, 0xD);
        }
        break;
    }
}
/* localdecomp:end func_L32_003A5850 */
