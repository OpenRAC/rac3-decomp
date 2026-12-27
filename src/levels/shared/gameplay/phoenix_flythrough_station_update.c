#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/phoenix_flythrough_station_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003C81D0 */
extern struct Hero hero_003C81D0;
extern struct Pad *hero_pad;
extern u8 sound_slots_base[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern s16 armor_worn[];
extern s32 station_screen_state_phoenix[];
extern s32 help_state[];
extern f32 phoenix_station_stand_offset[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEA0, 4");
extern PhoenixFlythroughStationUpdateView weapon_table_l03[];

extern void moby_set_state(void *, s32, s32);
extern s32 hero_change_state(s32, s32);
extern s32 timer_tick(void *);
extern f32 dist2_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern f32 shield_charger_points_get(void);
extern void shield_charger_clear(void);
extern s32 moby_state_entered(void *);
extern void phoenix_station_hold_hero(void);
extern void phoenix_station_ring_particles(struct Moby *m);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void hero_move_to(void *, s32, f32);
extern s32 hero_move_to_status(void);
extern void hero_change_to_idle(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 skin_get(void);
extern s32 skin_set(s32);
extern void armor_change(s32);
extern void game_mode_push(s32, s32, s32, s32, s32);
extern void camera_flythrough_reset(s32);
extern void camera_flythrough_start(s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Updates a station the hero can use: a prompt (text 0x8BB) near it, then he is walked into
   place, the worn skin is removed and screen 5 (page 3) opens. Picking one of the four entries
   switches on the linked effect for that entry and plays a spray of sparks; otherwise the skin
   is restored. Pressing the button while he holds Shield Charger points also turns them back
   into one round of item 0x16. */
void phoenix_flythrough_station_update(struct Moby *moby) {
    struct PhoenixFlythroughStationVars *pvars = moby->pvar;
    s32 walk_status;
    s32 t;
    u8 *slot;
    s32 sound_slot;
    f32 ratchet_yaw;

    switch (moby->state) {
    case 0:
        moby->scale = moby->pclass->scale * 1.65f;
        moby->anim_speed = 0.5f;
        pvars->timer = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->unk_14 != 0 && hero_003C81D0.state != 0x74) {
            pvars->unk_14 = 0;
            hero_change_state(0, 0);
            hero_003C81D0.pending_item_0 = pvars->hand_item_request_;
            hero_003C81D0.pending_item_3 = pvars->unk_20;
        }
        if (hero_003C81D0.body_kind == 0 && hero_003C81D0.guise_timer == 0 && timer_tick(&pvars->timer) &&
            help_state[0] == 0 && help_state[9] == -1 &&
            dist2_xy(&moby->position, &hero_003C81D0.pos) < 1.5f && hero_003C81D0.ground_frames != 0) {
            ratchet_yaw = hero_003C81D0.rot.z;
            if (-1.5707964f < ratchet_yaw && ratchet_yaw < 1.5707964f) {
                message_slot_show(0, 1, 0x8BB, 1, 0, 0, 0);
                if (hero_pad->pressed & 0x10) {
                    if (shield_charger_points_get() != 0.0f) {
                        PhoenixFlythroughStationUpdateView t;
                        shield_charger_clear();
                        item_ammo[0x16]++;
                        t = weapon_table_l03[item_weapon_rows[0x16]];
                        if (t.max < item_ammo[0x16]) {
                            item_ammo[0x16] = t.max;
                        }
                    }
                    moby_set_state(moby, 3, -1);
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            *(vu0_v4 *)(&hero_003C81D0.pos) = moby->position;
            hero_003C81D0.pos.z += 0.2f;
            hero_change_state(0x74, 1);
            pvars->timer = 0x2A;
        }
        ((void (*)(u8 *))phoenix_station_hold_hero)(moby);
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        hero_003C81D0.look_lockout = 0x25;
        if (moby_state_entered(moby)) {
            vu0_v4 goal;
            pvars->hand_item_request_ = hero_003C81D0.item_slots[0].item;
            pvars->unk_20 = hero_003C81D0.item_slots[3].item;
            vec_rotate_by_matrix(&goal, phoenix_station_stand_offset, moby->matrix);
            vec_add_ab(&goal, &goal, &moby->position);
            hero_move_to(&goal, 0, moby->rotation.z);
        }
        walk_status = hero_move_to_status();
        if (walk_status == 2 && hero_003C81D0.body_moby->prev_seq == hero_003C81D0.body_moby->cur_seq) {
            hero_003C81D0.pending_item_3 = walk_status;
            hero_003C81D0.pending_item_0 = 1;
            moby_set_state(moby, 4, -1);
            break;
        }
        if ((moby->state_time)++ >= 0xFB) {
            hero_change_to_idle(0);
            hero_003C81D0.pending_item_0 = pvars->hand_item_request_;
            hero_003C81D0.pending_item_3 = pvars->unk_20;
            moby_set_state(moby, 1, -1);
        } else if (walk_status == 0) {
            hero_003C81D0.pending_item_0 = pvars->hand_item_request_;
            hero_003C81D0.pending_item_3 = pvars->unk_20;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            hero_change_state(0x74, 1);
            if (moby->cur_seq != 1) {
                moby_anim_blend(moby, 1, 0, 0);
            }
            moby->class_byte = 0;
        }
        ((void (*)(u8 *))phoenix_station_hold_hero)(moby);
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 0);
            }
            pvars->skin = skin_get();
            skin_set(0);
            if (skin_get() != pvars->skin) {
                armor_change(armor_worn[0]);
            }
            ((s32 (*)(s32, s32, s32, s32, s32))game_mode_push)(5, 1, 3, 0, 0);
            moby->class_byte = 1;
        } else if ((t = moby->class_byte) == 1) {
            hero_change_state(0x74, 1);
            if (station_screen_state_phoenix[0x768 / 4] != 0) {
                camera_flythrough_reset(((PhoenixStationVars *)pvars)->list[station_screen_state_phoenix[0x768 / 4] - 1]);
                camera_flythrough_start(((PhoenixStationVars *)pvars)->list[station_screen_state_phoenix[0x768 / 4] - 1]);
                station_screen_state_phoenix[0x768 / 4] = 0;
                pvars->unk_14 = t;
                if (pvars->sound_slot == -1 || ((struct SoundSlot *)(slot = sound_slots_base + (pvars->sound_slot << 7)))->owner != moby || slot[0xD0] == 0) {
                    pvars->sound_slot = moby_play_sound(4, 4, moby);
                }
                moby_play_sound(5, 0, moby);
                moby_set_state(moby, 5, -1);
            } else {
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 0);
                }
                pvars->unk_14 = 0;
                if (skin_get() != pvars->skin) {
                    skin_set(pvars->skin);
                    armor_change(armor_worn[0]);
                }
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            armor_change(armor_worn[0]);
            pvars->timer = 0xB7;
        }
        ((void (*)(u8 *))phoenix_station_hold_hero)(moby);
        phoenix_station_ring_particles(moby);
        if (timer_tick(&pvars->timer)) {
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1 && ((struct SoundSlot *)(slot = sound_slots_base + (sound_slot << 7)))->owner == moby && slot[0xD0] != 0) {
                sound_stop(sound_slot);
            }
            pvars->sound_slot = -1;
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, 0);
            }
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        ((void (*)(u8 *))phoenix_station_hold_hero)(moby);
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0) {
                moby_anim_blend(moby, 0, 0, 0);
            }
            pvars->timer = pvars->unk_14 ? 200 : 100;
            if (pvars->unk_14 == 0) {
                hero_change_state(0, 0);
                hero_003C81D0.pending_item_0 = pvars->hand_item_request_;
                hero_003C81D0.pending_item_3 = pvars->unk_20;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if (moby->in_view != 0) {
        moby_colour_pulse(moby, pvars->phase, 0x7FA0A0A0, 0x7F505050, 0.16755162f);
    }
}
/* localdecomp:end func_L03_003C81D0 */

/* localdecomp:start func_L03_003C8900 */
extern struct Hero hero;
/* Writes 2 to the hero's word and halfword; the station calls it every frame while it holds him. */
void phoenix_station_hold_hero(void) {
    struct Hero *p = &hero;
    s32 v = 2;
    p->look_lockout = v;
    p->unk_222 = v;
}
/* localdecomp:end func_L03_003C8900 */

/* localdecomp:start func_L03_003C8918 */
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spin(void *, void *, f32, s32, s32, s32);
extern s32 level_frame_count;

/* Emits rising particles from a ring of radius 1.05 around the moby, filling a quarter of its 16
   points each frame. */
void phoenix_station_ring_particles(struct Moby *moby) {
    s32 i;
    f32 angle;
    f32 size;
    s32 life;
    vu0_v4 pos;
    vu0_v4 velocity;

    for (i = 0; i < 16; i++) {
        angle = 0.0f;
        if ((level_frame_count & 3) != (i & 3)) {
            continue;
        }
        angle = angle_add(angle, (f32)i * 6.2831855f * 0.0625f);
        pos.x = fast_cos(angle) * 1.05f;
        pos.y = fast_sin(angle) * 1.05f;
        *(s32 *)&pos.z = 0;
        vec_add_ab(&pos, &moby->position, &pos);
        rand_direction(&velocity, 0.004f, 0.008f);
        velocity.z += rand_range(0.026f, 0.032f);
        size = rand_range(0.1f, 0.25f);
        life = (rand_int(15, 30) * 5 + 2) / 6;
        particle_spawn_spin(&pos, &velocity, size, life, rand_int(-8, 8), 0x60FFFFFF);
    }
}
/* localdecomp:end func_L03_003C8918 */

/* localdecomp:start func_L03_003C8AC0 */
extern s32 station_screen_state_phoenix_003C8AC0[];
extern f32 D_L03_001DEED0_003C8AC0;
extern f32 D_L03_001DEED4_003C8AC0;
extern f32 D_L03_001DEED8_003C8AC0;
extern void moby_point_local(void *, void *, f32, f32, f32);
extern f32 dist2_xy_003C8AC0(void *, void *);
extern void message_slot_show_003C8AC0(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state_003C8AC0(void *, s32, s32);
extern s32 moby_state_entered_003C8AC0(void *);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 vec_length_xy(void *);
extern s32 rand_below(s32);
extern s32 colour_lerp(s32, s32, f32);
extern u8 *particle_spawn_spin_003C8AC0(void *, void *, f32, s32, s32, s32);
extern void moby_colour_pulse_003C8AC0(void *, void *, s32, s32, f32);
extern void phoenix_station_glints_update_003C8AC0(struct Moby *o);

/* Updates a second usable station: near it a prompt (text 0x8BC) opens screen 5 (page 2). When
   that screen signals back, it sprays drifting colored particles around itself, 30 on the first
   frame and then 5 a frame until its 100-frame timer runs out. */
void phoenix_spray_station_update(struct Moby *moby) {
    struct Phoenix2Vars *pvars;
    vu0_v4 p;
    vu0_v4 velocity;
    vu0_v4 prompt_pos;
    s32 count;
    s32 i;
    f32 len;
    f32 x;
    f32 y;
    f32 ratchet_yaw;
    s32 color;
    s32 blue;
    s32 green;
    s32 life;
    f32 size;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby_set_state_003C8AC0(moby, 1, -1);
        break;
    case 1:
        moby_point_local(moby, &prompt_pos, D_L03_001DEED0_003C8AC0, D_L03_001DEED4_003C8AC0, D_L03_001DEED8_003C8AC0);
        if (hero.body_kind == 0 && hero.guise_timer == 0 &&
            dist2_xy_003C8AC0(&prompt_pos, &hero.pos) < 1.44f && hero.ground_frames != 0) {
            ratchet_yaw = hero.rot.z;
            if (-3.1415927f < ratchet_yaw && ratchet_yaw < 0.0f) {
                message_slot_show_003C8AC0(0, 1, 0x8BC, 1, 0, 0, 0);
                if (hero_pad->pressed & 0x10) {
                    game_mode_push(5, 1, 2, 0, 0);
                }
            }
        }
        if (station_screen_state_phoenix_003C8AC0[0x76C / 4] != 0) {
            station_screen_state_phoenix_003C8AC0[0x76C / 4] = 0;
            moby_set_state_003C8AC0(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered_003C8AC0(moby)) {
            count = 30;
            pvars->timer = 100;
        } else {
            count = 5;
            if (timer_tick(pvars)) {
                moby_set_state_003C8AC0(moby, 1, -1);
            }
        }
        for (i = 0; i < count; i++) {
            vec_random_direction_length(&velocity, 0.020000001f, 0.040000002f);
            len = vec_length_xy(&velocity);
            if (rand_below(2)) {
                p.x = rand_range(-3.0f, 3.0f) + rand_range(0.3f, 1.0f) * velocity.x / len + 2.4f;
                p.y = rand_range(0.3f, 1.0f) * velocity.y / len + -1.4f;
            } else {
                p.x = rand_range(0.3f, 1.0f) * velocity.x / len + 2.4f;
                x = rand_range(-0.5f, 3.0f);
                y = rand_range(-0.5f, 4.0f);
                p.y = x + y + rand_range(0.3f, 1.0f) * velocity.y / len;
            }
            p.z = rand_range(0.5f, 3.0f);
            vec_add_ba(&p, &p, &moby->position);
            blue = rand_below(0x7F);
            green = rand_below(0x7F);
            color = colour_lerp(0x7F000000 | (blue << 16) | (green << 8) | rand_below(0x7F), 0x7FB0B0B0, 0.8f);
            size = rand_range(1.2f, 2.4f);
            life = (rand_int(30, 80) * 5 + 2) / 6;
            particle_spawn_spin_003C8AC0(&p, &velocity, size, life, rand_int(-4, 4), color);
        }
        break;
    }
    if (moby->in_view != 0) {
        moby_colour_pulse_003C8AC0(moby, pvars->phase, 0x7FA0A0A0, 0x7F505050, 0.16755162f);
    }
    phoenix_station_glints_update_003C8AC0(moby);
}
/* localdecomp:end func_L03_003C8AC0 */

/* localdecomp:start func_L03_003C8F78 */
#include "vu0.h"

extern void vec3_lerp(void *, void *, void *, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern f32 D_L03_001DEEB0_003C8F78[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEB0_003C8F78, 4");
extern f32 D_L03_001DEEC0_003C8F78[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEC0_003C8F78, 4");
extern u8 zero_vector[] __attribute__((section(".sdata")));


/* Drives two glints that each travel along the line between two fixed points, the second offset
   in y, restarting at random intervals with a random speed. */
void phoenix_station_glints_update(struct Moby *moby) {
    PhoenixGlintVars *pvars = moby->pvar;
    s32 i;
    f32 progress;
    f32 size;
    vu0_v4 pos;

    for (i = 0; i < 2; i++) {
        if (timer_tick(&pvars->tm[i])) {
            pvars->tm[i] = rand_int(0xA7, 0x14D);
            pvars->pos[i] = 0.0f;
            pvars->vel[i] = rand_range(0.020000001f, 0.060000002f);
        }
        progress = pvars->pos[i] += pvars->vel[i];
        if (progress > 0.0f && progress <= 1.0f) {
            vec3_lerp(&pos, D_L03_001DEEB0_003C8F78, D_L03_001DEEC0_003C8F78, progress);
            pos.y += (f32)i * 0.3f;
            size = rand_range(0.3f, 0.7f);
            particle_spawn_drift(&pos, zero_vector, 0x4010A090, size, 2, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
}
/* localdecomp:end func_L03_003C8F78 */
