#include "common.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_ring_boss_update_common.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A0E20 */
extern u8 hero[];
extern u8 *moby_array;
extern s32 vidcomic4_ring_boss_hit_cooldown_frames;
extern f32 vidcomic4_ring_boss_knockback_speed;
__asm__(".extern D_L32_001DE6F0, 4");
__asm__(".extern D_L32_001DE6B0, 4");
extern s32 timer_tick(void *);
extern s32 vidcomic_point_in_view(void *, f32);
extern void bomb_target_note(void *);
extern void moby_colour_pulse_update(void *, void *);
extern void get_moby_color(void *, s32 *, s32 *, s32 *);
extern void moby_set_colour(void *, s32, s32, s32);
extern void vidcomic_view_bounds(f32 *, f32 *, f32 *, f32 *, f32);
extern void vidcomic4_ring_boss_set_camera_weights(void *, s32);
extern void moby_set_triggered(void *, s32);
extern void vidcomic4_ring_boss_set_state(void *, s32);
extern void *damage_queue_get(void *, u32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);

/* Per-frame update shared by the ring boss's states: keeps the orbiters tinted like the boss,
   and, while the camera weight is full, keeps the hero inside the view (resetting the fight if
   he drops out of the bottom). Hits on any orbiter damage the boss, knock it back and, at zero
   health, put it in moby state 0x42. */
void vidcomic4_ring_boss_update_common(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    vu0_v4 knockback;
    s32 red, green, blue;
    f32 left, right, top, bottom;
    u8 **q;
    u8 **orbiters;
    s32 *p;
    s32 i;
    u8 *hit;
    f32 damage;
    u8 *h;

    timer_tick(pvars + 0x74);
    if (vidcomic_point_in_view((u8 *)moby + 0x10, 1.0f) != 0) {
        bomb_target_note(moby);
    }
    moby_colour_pulse_update(moby, pvars + 0x40);
    orbiters = (u8 **)(pvars + 0x200);
    /* Copy the boss's color to the orbiters. */
    get_moby_color(moby, &red, &green, &blue);
    for (i = 0; i < 6; i++) {
        if (orbiters[i] != 0) {
            moby_set_colour(orbiters[i], red, green, blue);
        }
    }
    if (*(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x218) + 0x68) + (*(s32 *)(pvars + 0xE8) << 5) + 0x4C) >= 1.0f) {
        vidcomic_view_bounds(&left, &right, 0, &top, 0.93f);
        vidcomic_view_bounds(0, 0, &bottom, 0, 1.0f);
        {
            u8 *h = hero;
            if ((left >= *(f32 *)(h + 0x80) && *(f32 *)(h + 0xF0) < 0.0f) ||
                (right <= *(f32 *)(h + 0x80) && *(f32 *)(h + 0xF0) > 0.0f)) {
                u8 *g = hero;
                *(f32 *)(g + 0x100) -= *(f32 *)(g + 0xF0);
            }
        }
        {
            u8 *h = hero;
            if (top <= *(f32 *)(h + 0x88) && *(f32 *)(h + 0xF8) > 0.0f) {
                *(f32 *)(h + 0x108) -= *(f32 *)(h + 0xF8);
            }
        }
        h = hero;
        if (bottom >= *(f32 *)(h + 0x88) && *(f32 *)(h + 0xF8) < 0.0f) {
            vidcomic4_ring_boss_set_camera_weights(moby, 0);
            p = (s32 *)(pvars + 0xE0);
            for (i = 0; i < 2; i++) {
                if (p[i] != -1) {
                    moby_set_triggered(moby_array + (p[i] << 8), 0);
                }
            }
            vidcomic4_ring_boss_set_state(moby, 3);
        }
    }
    for (i = 0; i < 6; i++) {
        q = &orbiters[i];
        if (*q != 0) {
            hit = damage_queue_get(*q, 0x10000, 0);
            if (hit != 0) {
                (*q)[0xA8] = 0xFF;
                damage = *(f32 *)(hit + 0x2C);
                if (damage > 0.0f && *(u8 *)((u8 *)moby + 0x20) != 0x42 &&
                    *(s32 *)(pvars + 0x74) <= 0) {
                    *(s32 *)(pvars + 0x74) = vidcomic4_ring_boss_hit_cooldown_frames;
                    *(f32 *)pvars -= damage;
                    moby_hit_flash_start_front(moby, pvars + 0x40);
                    vec_set_length(&knockback, hit + 0x10, vidcomic4_ring_boss_knockback_speed);
                    vec_add_ab(pvars + 0x60, pvars + 0x60, &knockback);
                    if (*(f32 *)pvars <= 0.0f) {
                        vidcomic4_ring_boss_set_state(moby, 0x42);
                        moby_play_sound(5, 0, moby);
                    } else {
                        moby_play_sound(4, 0, moby);
                        *(s16 *)(pvars + 0x22A) = *(s32 *)(pvars + 0xF0);
                    }
                }
            }
        }
    }
    h = hero;
    *(f32 *)((u8 *)moby + 0x14) = *(f32 *)(h + 0x84);
    *(s32 *)(pvars + 0x64) = 0;
}
/* localdecomp:end func_L32_003A0E20 */

/* localdecomp:start func_L32_003A11C8 */
extern void vidcomic_motion_reset(void *, void *);
extern void moby_remove(void *);
extern s32 vidcomic_enemy_1946_spawn(void *, s32, s32, f32 *, f32 *);
extern void moby_sounds_stop(void *, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic4_ring_boss_arc_particle_update(void);
extern void vidcomic4_ring_boss_glow_particle_update(void);
extern void vidcomic4_ring_boss_particle_update(void);
extern u8 *moby_list_head;
extern s32 vidcomic4_ring_boss_emitters_registered;
__asm__(".extern D_L32_001DE704, 4");
extern s32 ring_arc_texture_index;
__asm__(".extern D_L32_001DE7AC, 4");
extern s32 ring_glow_particle_max_life;
__asm__(".extern D_L32_001DE718, 4");
extern s32 ring_glow_particle_min_life;
__asm__(".extern D_L32_001DE71C, 4");
extern f32 ring_glow_particle_rate;
__asm__(".extern D_L32_001DE72C, 4");
extern s32 ring_glow_particle_texture_index;
__asm__(".extern D_L32_001DE730, 4");
extern s32 ring_particle_max_life;
__asm__(".extern D_L32_001DE760, 4");
extern s32 ring_particle_min_life;
__asm__(".extern D_L32_001DE764, 4");
extern f32 ring_particle_rate;
__asm__(".extern D_L32_001DE768, 4");
extern s32 ring_particle_emitter_texture;
__asm__(".extern D_L32_001DE76C, 4");
extern f32 D_L32_001DE6A8;
__asm__(".extern D_L32_001DE6A8, 4");
extern u8 ring_arc_emitter[] __attribute__((section(".sdata")));
extern u8 ring_glow_particle_emitter[] __attribute__((section(".sdata")));
extern u8 ring_particle_emitter[] __attribute__((section(".sdata")));
extern vu0_v4 D_L32_001E2230 __attribute__((section(".sdata")));

/* Sets up the ring boss: fills its health from pvars +4, removes it if any linked point is
   missing (-1), clears the beam point tables, spawns the six orbiters, finds the moby of class
   0x1B55 and registers its three particle emitters once per level. */
void vidcomic4_ring_boss_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 j;
    s32 *orbiters;
    u8 *position;
    u8 *other;

    pvars[0x49] = 0;
    pvars[0x48] = 0;
    *(s16 *)(pvars + 0x4C) = 4;
    *(s16 *)(pvars + 0x4E) = 0xF;
    *(f32 *)pvars = *(s16 *)(pvars + 4);
    pvars[0x47] = 0xFF;
    vidcomic_motion_reset(moby, pvars + 0x50);
    if (*(s32 *)(pvars + 0x80) == -1 || *(s32 *)(pvars + 0x90) == -1 || *(s32 *)(pvars + 0xA0) == -1 ||
        *(s32 *)(pvars + 0xC0) == -1 || *(s32 *)(pvars + 0xE8) == -1 || *(s32 *)(pvars + 0xEC) == -1 ||
        *(s32 *)(pvars + 0xF0) == -1) {
        moby_remove(moby);
        return;
    }
    position = moby + 0x10;
    orbiters = (s32 *)(pvars + 0x200);
    {
        f32 *p100 = (f32 *)(pvars + 0x100);
        f32 *p110 = (f32 *)(pvars + 0x110);
        f32 *p120 = (f32 *)(pvars + 0x120);
        f32 *p130 = (f32 *)(pvars + 0x130);
        f32 *p140 = (f32 *)(pvars + 0x140);
        f32 *p150 = (f32 *)(pvars + 0x150);
        f32 *p160 = (f32 *)(pvars + 0x160);
        f32 *p170 = (f32 *)(pvars + 0x170);
        f32 *p180 = (f32 *)(pvars + 0x180);
        f32 *p190 = (f32 *)(pvars + 0x190);
        f32 *p1A0 = (f32 *)(pvars + 0x1A0);
        f32 *p1B0 = (f32 *)(pvars + 0x1B0);
        for (i = 0; i < 4; i++) {
            p100[i] = p110[i] = p120[i] = p130[i] = p140[i] = p150[i] = p160[i] = p170[i] = p180[i] = p190[i] = p1A0[i] = p1B0[i] = 0.0f;
        }
    }
    *(s32 *)(pvars + 0x1F4) = -1;
    qzero(pvars + 0x1C0);
    *(f32 *)(pvars + 0x1F0) = *(f32 *)(pvars + 0x1E4) = *(f32 *)(pvars + 0x1E0) = *(f32 *)(pvars + 0x1DC) = *(f32 *)(pvars + 0x1D0) = *(f32 *)(pvars + 0x1D4) = *(f32 *)(pvars + 0x1D8) = 0.0f;
    pvars[0x1F8] = 0;
    pvars[0x1F9] = 0;
    *(s16 *)(pvars + 0x1FA) = 0;
    for (j = 0; j < 6; j++) {
        orbiters[j] = vidcomic_enemy_1946_spawn(position, 0, 0x10, 0, 0);
    }
    for (other = moby_list_head; other != 0; other = *(u8 **)(other + 0x28)) {
        if (*(s16 *)(other + 0xAA) == 0x1B55) {
            *(u8 **)(pvars + 0x218) = other;
        }
    }
    *(s32 *)(pvars + 0x21C) = 4;
    pvars[0x229] = 1;
    *(s32 *)(pvars + 0x224) = 0;
    pvars[0x228] = 0;
    *(s16 *)(pvars + 0x22A) = 0;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    if (vidcomic4_ring_boss_emitters_registered == 0) {
        vidcomic4_ring_boss_emitters_registered = 1;
        particle_emitter_init(ring_arc_emitter, 2, 2, 1.0f, ring_arc_texture_index, vidcomic4_ring_boss_arc_particle_update);
        particle_emitter_init(ring_glow_particle_emitter, ring_glow_particle_max_life, ring_glow_particle_min_life, ring_glow_particle_rate, ring_glow_particle_texture_index, vidcomic4_ring_boss_glow_particle_update);
        particle_emitter_init(ring_particle_emitter, ring_particle_max_life, ring_particle_min_life, ring_particle_rate, ring_particle_emitter_texture, vidcomic4_ring_boss_particle_update);
        qzero(&D_L32_001E2230);
        D_L32_001E2230.z = D_L32_001DE6A8;
    }
}
/* localdecomp:end func_L32_003A11C8 */
