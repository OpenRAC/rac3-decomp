#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034E040 */
#include "vu0.h"
typedef struct { s16 a, b; f32 c; s32 d, e, f; void *g; } ParticleEmitter;
extern ParticleEmitter vidcomic_pickup_sparkle_emitter __attribute__((section(".sdata")));
extern ParticleEmitter vidcomic_pickup_streak_emitter __attribute__((section(".sdata")));
extern s32 vidcomic_pickup_streak_max_life; __asm__(".extern D_L30_001DD568, 4");
extern f32 vidcomic_pickup_collect_radius; __asm__(".extern D_L30_001DD584, 4");
extern f32 vidcomic_pickup_gravity; __asm__(".extern D_L30_001DD588, 4");
extern f32 vidcomic_pickup_speed_limit; __asm__(".extern D_L30_001DD590, 4");
extern s32 vidcomic_pickup_glow_use_third_list; __asm__(".extern D_L30_001DD5C4, 4");
extern u8 hero[];
extern u8 hero_position[];
extern u8 help_slots[];
extern s32 hero_vidcomic_weapon_ammo[];
extern void vidcomic_pickup_glow_draw(void *);
extern void vidcomic_weapon_pickup_init(u8 *);
extern s32 moby_state_entered(void *);
extern void draw_callback3_add(void *, void *);
extern void draw_callback_add(void *, void *);
extern void sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 vec_distance(void *, void *);
extern s32 help_show(s32, s32);
extern void help_queue_add(s32, s32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern int vidcomic_point_in_view(void *, float);
extern void particle_l03_emitter_update(void *, void *);
extern void particle_emitter_update(void *, void *);
extern void moby_sounds_stop(void *, s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
/* Update of a vid-comic weapon pickup. It glows and, if set to, falls until the hero is close,
   then gives him its weapon type and ammo; it then hides until it respawns, or is removed after
   a delay if it never does. */
void vidcomic_weapon_pickup_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *help_entries;
    u8 *ratchet;
    f32 gravity[4] __attribute__((aligned(16)));
    switch (moby[0x20]) {
    case 0:
        vidcomic_weapon_pickup_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            *(u16 *)(moby + 0x34) &= ~0x41;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        if (vidcomic_pickup_glow_use_third_list) {
            draw_callback3_add(vidcomic_pickup_glow_draw, moby);
        } else {
            draw_callback_add(vidcomic_pickup_glow_draw, moby);
        }
        if (*(s32 *)(pvars + 0x1C)) {
            qzero(gravity);
            gravity[2] = vidcomic_pickup_gravity;
            sphere_move_collide(moby, moby + 0x10, pvars, gravity, vidcomic_pickup_speed_limit, vidcomic_pickup_speed_limit, 1.0f, 0.0f, 0.08f, 0.0f, 1, 1, 0, 0);
        }
        if (vec_distance(hero_position, moby + 0x10) < vidcomic_pickup_collect_radius) {
            help_entries = help_slots;
            if (*(u16 *)(help_entries + 0x9714) == 0) {
                if (help_show(0xC97, 0x5A) == 0) {
                    help_queue_add(0xC97, 0x5A);
                }
                if (*(u16 *)(help_entries + 0x9714) == 0) {
                    *(u16 *)(help_entries + 0x9714) = 1;
                }
            }
            class_sound_play(0, 0, (s32)moby, 0x1677);
            ratchet = hero;
            if (*(s32 *)(ratchet + 0x1B04) != *(s32 *)(pvars + 0x14)) {
                *(s32 *)(ratchet + 0x1B04) = *(s32 *)(pvars + 0x14);
                *(s32 *)(ratchet + 0x1B08) = *(s32 *)(pvars + 0x18);
            } else {
                *(s32 *)(ratchet + 0x1B08) += *(s32 *)(pvars + 0x18);
            }
            if (*(s32 *)(pvars + 0x24) >= 0) {
                moby_set_state(moby, 2, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
        if (vidcomic_point_in_view(moby + 0x10, 1.5f)) {
            particle_l03_emitter_update(&vidcomic_pickup_streak_emitter, moby);
            particle_emitter_update(&vidcomic_pickup_sparkle_emitter, moby);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            *(s32 *)(pvars + 0x20) = *(s32 *)(pvars + 0x24);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        if (timer_tick(pvars + 0x20) && hero_vidcomic_weapon_ammo[0] < *(s32 *)(pvars + 0x28)) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            *(s32 *)(pvars + 0x20) = vidcomic_pickup_streak_max_life;
        }
        if (timer_tick(pvars + 0x20)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L30_0034E040 */
