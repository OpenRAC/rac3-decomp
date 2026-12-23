#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_003D7210 */
typedef int U128_003D7210 __attribute__((mode(TI)));
typedef union { U128_003D7210 q; f32 f[4]; } TeleportVec4;
typedef struct { u8 *a; u8 *b; u8 *c; u8 pad[0x44]; } TeleportHeroPartRow;
typedef struct {
    u8 pad0[0x35C];
    u8 *w35C;
    u8 pad360[0x1200 - 0x360];
    TeleportHeroPartRow row[7];
    u8 pad1430[0x25C0 - 0x1430];
    u8 *moby;
} TeleportHeroView;
typedef struct { u8 pad0[0x5A4]; u32 w5A4; } TeleportHelpSlots;
typedef struct { u8 pad0[0x1F]; u8 b1F; } TeleportItemOwned;
typedef struct { u8 pad0[0x1A4]; s32 w1A4; } TeleportPadInput;

extern TeleportHeroView hero;
extern TeleportHelpSlots help_slots;
extern TeleportItemOwned item_owned;
extern s32 play_time_ticks;
extern TeleportPadInput *hero_pad;
extern u16 D_001A8CC4[];
typedef struct { u8 pad0[0x18]; u8 *w18; } TeleportCollHit;
extern TeleportCollHit coll_hit_result;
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
extern void func_L19_003DF530(s32);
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
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void (*)(void *), void *);
extern void teleport_pad_draw_beams(void *);
extern void func_L01_004DB8A8(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern void sound_stop(s32);

/* Update of what is probably a teleport pad. It settles on the ground and follows a moving
   floor; with item 0x1F owned the hero can activate it. When a teleport is requested, it hides
   the hero and what he carries, moves him to the active pad and shows him again. It also pulses
   its color, throws sparkles and loops a sound while active. */
void teleport_pad_update(u8 *moby) {
    u8 *pvars;
    u8 *particle;
    u8 *ratchet_moby;
    s32 i;
    s32 n;
    s32 m;
    s32 rise;
    s32 last;
    s32 t;
    s32 sound_slot;
    u8 *slot_ptr;
    u8 *textures;
    u8 *previous_pad;
    s32 slot_addr;
    s32 slot_end;
    TeleportVec4 floor_delta;
    TeleportVec4 sphere;
    TeleportVec4 pos;
    TeleportVec4 velocity;
    TeleportVec4 pos2;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        *(s32 *)(pvars + 0x1C) = 0;
        *(s32 *)(pvars + 0x24) = 0x19;
        moby[0x20] = 1;
        teleport_fan_glow_level = 0;
    }
    if (moby[0x20] == 1) {
        if (timer_tick(pvars + 0x24)) {
            moby[0x20] = 2;
        }
        *(s32 *)(hero.moby + 0x98) = 0;
        if (coll_sphere_push(moby + 0x10, 0, moby, 0.5f)) {
            ratchet_moby = hero.moby;
            *(s32 *)(ratchet_moby + 0x98) = *(s32 *)(*(u8 **)(ratchet_moby + 0x24) + 0x10);
            if (coll_hit_result.w18 != 0) {
                moby[0x20] = 2;
                *(u8 **)(pvars + 0x18) = coll_hit_result.w18;
                *(U128_003D7210 *)pvars = *(U128_003D7210 *)(*(u8 **)(pvars + 0x18) + 0x10);
            }
        }
        ratchet_moby = hero.moby;
        *(s32 *)(ratchet_moby + 0x98) = *(s32 *)(*(u8 **)(ratchet_moby + 0x24) + 0x10);
    }
    if (moby[0x20] == 2) {
        if (*(u8 **)(pvars + 0x18) != 0) {
            vec_sub_ab(&floor_delta, *(u8 **)(pvars + 0x18) + 0x10, pvars);
            *(U128_003D7210 *)pvars = *(U128_003D7210 *)(*(u8 **)(pvars + 0x18) + 0x10);
            vec_add_ab(moby + 0x10, moby + 0x10, &floor_delta);
        }
        if (hero.w35C != 0 && hero.w35C == moby) {
            *(s32 *)(pvars + 0x38) = *(s32 *)(pvars + 0x38) + 1;
        } else {
            *(s32 *)(pvars + 0x38) = 0;
        }
        if (*(s32 *)(pvars + 0x38) != 0) {
            if (item_owned.b1F == 0) {
                s32 cur = (play_time_ticks * 5 + 2) / 6;
                if ((u32)(cur - help_slots.w5A4) >= 0x385 || help_slots.w5A4 == 0) {
                    help_show(0xCCE, 0x78);
                } else if (help_slots.w5A4 < (u32)cur) {
                    help_slots.w5A4 = cur;
                }
            }
            if (item_owned.b1F != 0 && *(s32 *)(pvars + 0x1C) == 0) {
                if (D_001A8CC4[0] == 0) {
                    help_show(0x162C, 0x139);
                }
                message_slot_show(0, 0xD, 0x15F4, 1, 0, 0, 0);
                if (hero_pad->w1A4 & 0x10) {
                    moby_play_sound(2, 0, moby);
                    previous_pad = teleport_active_pad;
                    *(s32 *)(pvars + 0x1C) = 1;
                    teleport_fan_glow_level = 0;
                    if (previous_pad != 0) {
                        *(s32 *)(*(u8 **)(previous_pad + 0x68) + 0x1C) = 0;
                    }
                    teleport_active_pad = moby;
                    *(U128_003D7210 *)&teleport_arrival_rotation = *(U128_003D7210 *)(moby + 0xF0);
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
                hero.moby[0x23] = 0;
                slot_addr = (s32)&hero;
                slot_end = slot_addr + 0x230;
                do {
                    if (*(u8 **)(slot_addr + 0x1200)) (*(u8 **)(slot_addr + 0x1200))[0x23] = 0;
                    if (*(u8 **)(slot_addr + 0x1204)) (*(u8 **)(slot_addr + 0x1204))[0x23] = 0;
                    if (*(u8 **)(slot_addr + 0x1208)) (*(u8 **)(slot_addr + 0x1208))[0x23] = 0;
                    slot_addr += 0x50;
                } while (slot_addr < slot_end);
                if (teleport_active_pad) {
                    hero_teleport(teleport_active_pad + 0x10, &teleport_arrival_rotation, 0, 1);
                }
                func_L19_003DF530(0);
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
                hero.moby[0x23] = 0x80;
                slot_ptr = (u8 *)&hero;
                do {
                    if (*(u8 **)(slot_ptr + 0x1200)) (*(u8 **)(slot_ptr + 0x1200))[0x23] = 0x80;
                    if (*(u8 **)(slot_ptr + 0x1204)) (*(u8 **)(slot_ptr + 0x1204))[0x23] = 0x80;
                    if (*(u8 **)(slot_ptr + 0x1208)) (*(u8 **)(slot_ptr + 0x1208))[0x23] = 0x80;
                    slot_ptr += 0x50;
                } while ((s32)slot_ptr < (s32)((u8 *)&hero + 0x230));
                teleport_phase = 0;
            }
        }
after:
        m = *(s32 *)(pvars + 0x38);
        if (m != 0 && m < 4) {
            if (item_owned.b1F != 0) {
                hero_item_request(0x1F);
            }
        }
        {
            s32 a1 = *(s32 *)(pvars + 0x30);
            if (a1 >= 0) {
                if (teleport_active_pad == moby) {
                    if (point_in_cuboid(hero_position, a1, 0) == 0) {
                        *(s32 *)(pvars + 0x1C) = 0;
                        teleport_active_pad = 0;
                    }
                }
            }
        }
        t = *(s32 *)(pvars + 0x1C) ? 0xA0 : 0x64;
        *(f32 *)(pvars + 0x20) = angle_add(*(f32 *)(pvars + 0x20), (f32)t * 0.0174532924f * 0.0200000014f);
        *(s32 *)(moby + 0x78) = colour_lerp(0x5F4F4F4F, -1, fast_sin(*(f32 *)(pvars + 0x20)) * 0.5f + 0.5f);
        sphere.q = *(U128_003D7210 *)(moby + 0x10);
        sphere.f[3] = 1.0f;
        if (sphere_frustum_classify(&sphere, 96.0f) > 0) {
            textures = thran_particle_texture_table;
            for (n = 0; n < 2; n++) {
                pos.q = *(U128_003D7210 *)(moby + 0x10);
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
                    particle[2] = **(u8 **)(textures + 0xD4);
                }
            }
            draw_callback_add(teleport_pad_draw_beams, moby);
            if (*(s32 *)(pvars + 0x1C)) {
                teleport_fan_glow_level = teleport_fan_glow_level + 1;
                if (teleport_fan_glow_level >= 0x15) teleport_fan_glow_level = 0x14;
                func_L01_004DB8A8(moby);
            }
        }
        if (*(s32 *)(pvars + 0x1C)) {
            if (sound_slot_active_for_moby(moby, *(s32 *)(pvars + 0x34)) == 0) {
                *(s32 *)(pvars + 0x34) = moby_play_sound(3, 4, moby);
            }
            return;
        }
    }
    sound_slot = *(s32 *)(pvars + 0x34);
    if (sound_slot != -1) {
        u8 *sound_entry = sound_slots_base + (sound_slot << 7);
        if (*(u8 **)(sound_entry + 0xDC) == moby && sound_entry[0xD0] != 0) {
            sound_stop(sound_slot);
        }
    }
    *(s32 *)(pvars + 0x34) = -1;
}
/* localdecomp:end func_L19_003D7210 */
