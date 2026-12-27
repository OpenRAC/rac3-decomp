#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/system_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L19_003D7210 */

extern struct Hero hero;
extern TeleportHelpSlots help_slots;
extern struct ItemOwned item_owned;
extern s32 play_time_ticks;
extern struct Pad *hero_pad;
extern u16 D_001A8CC4[];
extern struct CollResult coll_hit_result;
extern u8 *teleport_active_pad;
extern s32 teleport_phase;
extern s32 teleport_phase_timer;
extern s32 teleport_fan_glow_level;
extern s32 teleport_arrival_rotation;
extern s32 teleport_dissolve_colors;
extern u8 thran_particle_texture_table[];
extern u8 sound_slots_base[];
extern u8 hero_position[];

extern s32 timer_tick(void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void help_show(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void game_mode_cooldown_start(s32);
extern void teleport_hero_fade_add(s32);
extern void teleport_dissolve_update(void *, void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void teleport_camera_request_exit(s32);
extern void hero_item_request(s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 sphere_frustum_classify(void *, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void (*)(void *), void *);
extern void teleport_pad_draw_beams(void *);
extern void message_screen_moby_queue_draw(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void sound_stop(s32);


/* Update of what is probably a teleport pad. It settles on the ground and follows a moving
   floor; with item 0x1F owned the hero can activate it. When a teleport is requested, it hides
   the hero and what he carries, moves him to the active pad and shows him again. It also pulses
   its color, throws sparkles and loops a sound while active. */
void teleport_pad_update(struct Moby *moby) {
    struct TeleportDissolveVars *pvars;
    struct Particle *particle;
    struct Moby *ratchet_moby;
    s32 i;
    s32 n;
    s32 m;
    s32 rise;
    s32 last;
    s32 t;
    s32 sound_slot;
    struct Hero *slot_ptr;
    TeleportPadUpdateTextures *textures;
    struct Moby *previous_pad;
    s32 slot_addr;
    s32 slot_end;
    TeleportVec4 floor_delta;
    TeleportVec4 sphere;
    TeleportVec4 pos;
    TeleportVec4 velocity;
    TeleportVec4 pos2;

    pvars = moby->pvar;
    if (moby->state == 0) {
        pvars->unk_1C = 0;
        pvars->timer = 0x19;
        moby->state = 1;
        teleport_fan_glow_level = 0;
    }
    if (moby->state == 1) {
        if (timer_tick(&pvars->timer)) {
            moby->state = 2;
        }
        hero.body_moby->collision = 0;
        if (coll_sphere_push(&moby->position, 0, moby, 0.5f)) {
            ratchet_moby = hero.body_moby;
            ratchet_moby->collision = ratchet_moby->pclass->collision;
            if (coll_hit_result.moby != 0) {
                moby->state = 2;
                pvars->moby = coll_hit_result.moby;
                *(vu0_q *)&pvars->unk_00 = ((TeleportDissolveVarsMoby *)pvars->moby)->unk_10;
            }
        }
        ratchet_moby = hero.body_moby;
        ratchet_moby->collision = ratchet_moby->pclass->collision;
    }
    if (moby->state == 2) {
        if (pvars->moby != 0) {
            vec_sub_ab(&floor_delta, (u8 *)pvars->moby + 0x10, pvars);
            *(vu0_q *)&pvars->unk_00 = ((TeleportDissolveVarsMoby *)pvars->moby)->unk_10;
            vec_add_ab(&moby->position, &moby->position, &floor_delta);
        }
        if (hero.ground_moby != 0 && hero.ground_moby == moby) {
            pvars->unk_38 = pvars->unk_38 + 1;
        } else {
            pvars->unk_38 = 0;
        }
        if (pvars->unk_38 != 0) {
            if (item_owned.unk_1F == 0) {
                s32 cur = (play_time_ticks * 5 + 2) / 6;
                if ((u32)(cur - help_slots.unk_5A4) >= 0x385 || help_slots.unk_5A4 == 0) {
                    help_show(0xCCE, 0x78);
                } else if (help_slots.unk_5A4 < cur) {
                    help_slots.unk_5A4 = cur;
                }
            }
            if (item_owned.unk_1F != 0 && pvars->unk_1C == 0) {
                if (D_001A8CC4[0] == 0) {
                    help_show(0x162C, 0x139);
                }
                message_slot_show(0, 0xD, 0x15F4, 1, 0, 0, 0);
                if (hero_pad->pressed & 0x10) {
                    moby_play_sound(2, 0, moby);
                    previous_pad = teleport_active_pad;
                    pvars->unk_1C = 1;
                    teleport_fan_glow_level = 0;
                    if (previous_pad != 0) {
                        ((TeleportPadUpdateVars *)previous_pad->pvar)->unk_1C = 0;
                    }
                    teleport_active_pad = moby;
                    *(vu0_q *)&teleport_arrival_rotation = *(vu0_q *)&moby->rotation;
                }
            }
        }
        if (timer_tick(&teleport_phase_timer) == 0) {
            if (teleport_phase == 1) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start(0xA);
                teleport_hero_fade_add(-3);
                teleport_dissolve_update(moby, &teleport_dissolve_colors);
                goto after;
            }
        } else {
            if (teleport_phase == 1) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start(0xA);
                hero.body_moby->opacity = 0;
                slot_addr = (s32)&(*(struct Hero *)&hero);
                slot_end = slot_addr + 0x230;
                do {
                    if (((TeleportPadUpdateSlotAddr *)slot_addr)->unk_1200) (((TeleportPadUpdateSlotAddr *)slot_addr)->unk_1200)[0x23] = 0;
                    if (((TeleportPadUpdateSlotAddr *)slot_addr)->unk_1204) (((TeleportPadUpdateSlotAddr *)slot_addr)->unk_1204)[0x23] = 0;
                    if (((TeleportPadUpdateSlotAddr *)slot_addr)->unk_1208) (((TeleportPadUpdateSlotAddr *)slot_addr)->unk_1208)[0x23] = 0;
                    slot_addr += 0x50;
                } while (slot_addr < slot_end);
                if (teleport_active_pad) {
                    hero_teleport(teleport_active_pad + 0x10, &teleport_arrival_rotation, 0, 1);
                }
                teleport_camera_request_exit(0);
                teleport_phase = 2;
                teleport_phase_timer = 0x25;
                moby_play_sound(2, 0, moby);
                goto after;
            }
        }
        if (timer_tick(&teleport_phase_timer) == 0) {
            if (teleport_phase == 2) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start(0xA);
                teleport_hero_fade_add(2);
                teleport_dissolve_update(moby, &teleport_dissolve_colors);
                goto after;
            }
        } else {
            if (teleport_phase == 2) {
                message_slot_show(0, 5, 0, 1, 0, 0, 0);
                game_mode_cooldown_start(0xA);
                hero.body_moby->opacity = 0x80;
                slot_ptr = &hero;
                do {
                    if (slot_ptr->item_slots[0].moby) (((u8 *)slot_ptr->item_slots[0].moby))[0x23] = 0x80;
                    if (slot_ptr->item_slots[0].moby2) (((u8 *)slot_ptr->item_slots[0].moby2))[0x23] = 0x80;
                    if (slot_ptr->item_slots[0].moby3) (((u8 *)slot_ptr->item_slots[0].moby3))[0x23] = 0x80;
                    slot_ptr = (slot_ptr->unk_50);
                } while ((s32)slot_ptr < (s32)&hero.bolt_mult_timer);
                teleport_phase = 0;
            }
        }
after:
        m = pvars->unk_38;
        if (m != 0 && m < 4) {
            if (item_owned.unk_1F != 0) {
                hero_item_request(0x1F);
            }
        }
        {
            s32 a1 = pvars->unk_30;
            if (a1 >= 0) {
                if (teleport_active_pad == moby) {
                    if (point_in_cuboid(hero_position, a1, 0) == 0) {
                        pvars->unk_1C = 0;
                        teleport_active_pad = 0;
                    }
                }
            }
        }
        t = pvars->unk_1C ? 0xA0 : 0x64;
        pvars->angle = angle_add(pvars->angle, (f32)t * 0.0174532924f * 0.0200000014f);
        moby->glow_color = colour_lerp(0x5F4F4F4F, -1, fast_sin(pvars->angle) * 0.5f + 0.5f);
        sphere.q = *(vu0_q *)&moby->position;
        sphere.f[3] = 1.0f;
        if (sphere_frustum_classify(&sphere, 96.0f) > 0) {
            textures = thran_particle_texture_table;
            for (n = 0; n < 2; n++) {
                pos.q = *(vu0_q *)&moby->position;
                rise = (s32)rand_range_signed(2.0f, 5.0f);
                pos.f[0] += rand_range(-0.6f, 0.6f);
                pos.f[1] += rand_range(-0.6f, 0.6f);
                pos2.q = pos.q;
                pos2.f[2] += 1.0f;
                vec_sub_ab(&velocity, &pos2, &pos);
                vec_set_length(&velocity, &velocity, rand_range(2.0f, 3.0f) * 0.0200000014f);
                particle_spawn_sprite(&pos, &velocity, (rand_int(10, 20) * 5 + 2) / 6, 0x204060, rise, 0x7F, 0x7F, 54599.996f, 6300.0f, -0.0012f, 1);
                rise = -(rise << 1);
                particle = particle_spawn_sprite(&pos, &velocity, (rand_int(10, 20) * 5 + 2) / 6, 0x505070, rise, 0x30, 0x30, 218399.984375f, 6300.0f, -0.0012f, 0);
                if (particle) {
                    particle->texture = *textures->unk_D4;
                }
            }
            draw_callback_add(teleport_pad_draw_beams, moby);
            if (pvars->unk_1C) {
                teleport_fan_glow_level = teleport_fan_glow_level + 1;
                if (teleport_fan_glow_level >= 0x15) teleport_fan_glow_level = 0x14;
                message_screen_moby_queue_draw(moby);
            }
        }
        if (pvars->unk_1C) {
            if (sound_slot_active_for_moby(moby, pvars->sound_slot) == 0) {
                pvars->sound_slot = moby_play_sound(3, 4, moby);
            }
            return;
        }
    }
    sound_slot = pvars->sound_slot;
    if (sound_slot != -1) {
        struct SoundSlot *sound_entry = sound_slots_base + (sound_slot << 7);
        if (sound_entry->owner == moby && sound_entry->state != 0) {
            sound_stop(sound_slot);
        }
    }
    pvars->sound_slot = -1;
}
/* localdecomp:end func_L19_003D7210 */
