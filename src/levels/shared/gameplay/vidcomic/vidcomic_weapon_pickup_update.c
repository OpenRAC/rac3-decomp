#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L30_0034E040 */
#include "vu0.h"
extern ParticleEmitter vidcomic_pickup_sparkle_emitter __attribute__((section(".sdata")));
extern ParticleEmitter vidcomic_pickup_streak_emitter __attribute__((section(".sdata")));
extern s32 vidcomic_pickup_streak_max_life; __asm__(".extern D_L30_001DD568, 4");
extern f32 vidcomic_pickup_collect_radius; __asm__(".extern D_L30_001DD584, 4");
extern f32 vidcomic_pickup_gravity; __asm__(".extern D_L30_001DD588, 4");
extern f32 vidcomic_pickup_speed_limit; __asm__(".extern D_L30_001DD590, 4");
extern s32 vidcomic_pickup_glow_use_third_list; __asm__(".extern D_L30_001DD5C4, 4");
extern struct Hero hero;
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

typedef struct {
    /* 0x0000 */ u8 pad_00[0x9714];
    /* 0x9714 */ u16 unk_9714;
} VidcomicWeaponPickupUpdateHelpEntries;

/* Update of a vid-comic weapon pickup. It glows and, if set to, falls until the hero is close,
   then gives him its weapon type and ammo; it then hides until it respawns, or is removed after
   a delay if it never does. */
void vidcomic_weapon_pickup_update(struct Moby *moby) {
    struct VidcomicWeaponPickupVars *pvars = moby->pvar;
    struct HelpSlots *help_entries;
    struct Hero *ratchet;
    f32 gravity[4] __attribute__((aligned(16)));
    switch (moby->state) {
    case 0:
        vidcomic_weapon_pickup_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            moby->mode_flags &= ~0x41;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
        }
        if (vidcomic_pickup_glow_use_third_list) {
            draw_callback3_add(vidcomic_pickup_glow_draw, moby);
        } else {
            draw_callback_add(vidcomic_pickup_glow_draw, moby);
        }
        if (pvars->unk_1C) {
            qzero(gravity);
            gravity[2] = vidcomic_pickup_gravity;
            sphere_move_collide(moby, &moby->position, pvars, gravity, vidcomic_pickup_speed_limit, vidcomic_pickup_speed_limit, 1.0f, 0.0f, 0.08f, 0.0f, 1, 1, 0, 0);
        }
        if (vec_distance(hero_position, &moby->position) < vidcomic_pickup_collect_radius) {
            help_entries = help_slots;
            if (((VidcomicWeaponPickupUpdateHelpEntries *)help_entries)->unk_9714 == 0) {
                if (help_show(0xC97, 0x5A) == 0) {
                    help_queue_add(0xC97, 0x5A);
                }
                if (((VidcomicWeaponPickupUpdateHelpEntries *)help_entries)->unk_9714 == 0) {
                    ((VidcomicWeaponPickupUpdateHelpEntries *)help_entries)->unk_9714 = 1;
                }
            }
            class_sound_play(0, 0, (s32)moby, 0x1677);
            ratchet = &hero;
            if (ratchet->vidcomic_weapon != pvars->type) {
                ratchet->vidcomic_weapon = pvars->type;
                ratchet->vidcomic_ammo = pvars->vidcomic_ammo;
            } else {
                ratchet->vidcomic_ammo += pvars->vidcomic_ammo;
            }
            if (pvars->timer2 >= 0) {
                moby_set_state(moby, 2, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
        if (vidcomic_point_in_view(&moby->position, 1.5f)) {
            particle_l03_emitter_update(&vidcomic_pickup_streak_emitter, moby);
            particle_emitter_update(&vidcomic_pickup_sparkle_emitter, moby);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->timer = pvars->timer2;
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        if (timer_tick(&pvars->timer) && hero_vidcomic_weapon_ammo[0] < pvars->unk_28) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            pvars->timer = vidcomic_pickup_streak_max_life;
        }
        if (timer_tick(&pvars->timer)) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L30_0034E040 */
