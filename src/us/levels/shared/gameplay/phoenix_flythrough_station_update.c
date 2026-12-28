#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
/* localdecomp:start func_L03_003C6338 */
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern u8 sound_slots_base_us[];
extern u8 item_weapon_rows_us[];
extern s32 item_ammo_us[];
extern s16 armor_worn_us[];
extern s32 D_L03_00242940[];
extern s32 help_state_phoenix_us[];
extern f32 phoenix_station_stand_offset_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEE0, 4");
extern PhoenixFlythroughStationUpdateView weapon_table_l03_us[];

extern void moby_set_state(void *, s32, s32);
extern s32 hero_change_state_us(s32, s32);
extern s32 timer_tick_us(void *);
extern f32 dist2_xy(void *, void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern f32 shield_charger_points_get(void);
extern void shield_charger_clear(void);
extern s32 moby_state_entered(void *);
extern void phoenix_station_hold_hero(void);
extern void phoenix_station_ring_particles_us(struct Moby *m);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void hero_move_to(void *, s32, f32);
extern s32 hero_move_to_status(void);
extern void hero_change_to_idle(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 skin_get_us(void);
extern s32 skin_set(s32);
extern void armor_change(s32);
extern void func_0039BEC0_003C6338(s32, s32, s32, s32, s32);
extern void camera_flythrough_reset(s32);
extern void camera_flythrough_start(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

/* Updates a station the hero can use: a prompt (text 0x8BB) near it, then he is walked into
   place, the worn skin is removed and screen 5 (page 3) opens. Picking one of the four entries
   switches on the linked effect for that entry and plays a spray of sparks; otherwise the skin is
   restored. Pressing the button while he holds Shield Charger points also turns them back into
   one round of item 0x16. */
void phoenix_flythrough_station_update_us(struct Moby *a0) {
    struct PhoenixFlythroughStationVars *m = a0->pvar;
    s32 r;
    s32 t;
    u8 *e;
    s32 idx;
    f32 f;

    switch (a0->state) {
    case 0:
        a0->scale = a0->pclass->scale * 1.65f;
        a0->anim_speed = 0.5f;
        m->timer = 0;
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (m->unk_14 != 0 && hero_us.state != 0x74) {
            m->unk_14 = 0;
            hero_change_state_us(0, 0);
            hero_us.pending_item_0 = m->hand_item_request_;
            hero_us.pending_item_3 = m->unk_20;
        }
        if (hero_us.body_kind == 0 && hero_us.guise_timer == 0 && timer_tick_us(&m->timer) &&
            help_state_phoenix_us[0] == 0 && help_state_phoenix_us[9] == -1 &&
            dist2_xy(&a0->position, &hero_us.pos) < 1.5f && hero_us.ground_frames != 0) {
            f = hero_us.rot.z;
            if (-1.5707964f < f && f < 1.5707964f) {
                message_slot_show(0, 1, 0x8BB, 1, 0, 0, 0);
                if (hero_pad_us->pressed & 0x10) {
                    if (shield_charger_points_get() != 0.0f) {
                        PhoenixFlythroughStationUpdateView t;
                        shield_charger_clear();
                        item_ammo_us[0x16]++;
                        t = weapon_table_l03_us[item_weapon_rows_us[0x16]];
                        if (t.max < item_ammo_us[0x16]) {
                            item_ammo_us[0x16] = t.max;
                        }
                    }
                    moby_set_state(a0, 3, -1);
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(a0)) {
            *(vu0_v4 *)(&hero_us.pos) = a0->position;
            hero_us.pos.z += 0.2f;
            hero_change_state_us(0x74, 1);
            m->timer = 0x32;
        }
        ((void (*)(u8 *))phoenix_station_hold_hero)(a0);
        if (timer_tick_us(&m->timer)) {
            moby_set_state(a0, 3, -1);
        }
        break;
    case 3:
        hero_us.look_lockout = 0x25;
        if (moby_state_entered(a0)) {
            vu0_v4 v;
            m->hand_item_request_ = hero_us.item_slots[0].item;
            m->unk_20 = hero_us.item_slots[3].item;
            vec_rotate_by_matrix_us(&v, phoenix_station_stand_offset_us, a0->matrix);
            vec_add_ab(&v, &v, &a0->position);
            hero_move_to(&v, 0, a0->rotation.z);
        }
        r = hero_move_to_status();
        if (r == 2 && hero_us.body_moby->prev_seq == hero_us.body_moby->cur_seq) {
            hero_us.pending_item_3 = r;
            hero_us.pending_item_0 = 1;
            moby_set_state(a0, 4, -1);
            break;
        }
        if ((a0->state_time)++ >= 0x12D) {
            hero_change_to_idle(0);
            hero_us.pending_item_0 = m->hand_item_request_;
            hero_us.pending_item_3 = m->unk_20;
            moby_set_state(a0, 1, -1);
        } else if (r == 0) {
            hero_us.pending_item_0 = m->hand_item_request_;
            hero_us.pending_item_3 = m->unk_20;
            moby_set_state(a0, 1, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0)) {
            hero_change_state_us(0x74, 1);
            if (a0->cur_seq != 1) {
                moby_anim_blend_us(a0, 1, 0, 0);
            }
            a0->class_byte = 0;
        }
        ((void (*)(u8 *))phoenix_station_hold_hero)(a0);
        if (a0->anim_flags & 2) {
            if (a0->cur_seq != 2) {
                moby_anim_blend_us(a0, 2, 0, 0);
            }
            m->skin = skin_get_us();
            skin_set(0);
            if (skin_get_us() != m->skin) {
                armor_change(armor_worn_us[0]);
            }
            ((s32 (*)(s32, s32, s32, s32, s32))func_0039BEC0_003C6338)(5, 1, 3, 0, 0);
            a0->class_byte = 1;
        } else if ((t = a0->class_byte) == 1) {
            hero_change_state_us(0x74, 1);
            if (D_L03_00242940[0x768 / 4] != 0) {
                camera_flythrough_reset(((PhoenixStationVars *)m)->list[D_L03_00242940[0x768 / 4] - 1]);
                camera_flythrough_start(((PhoenixStationVars *)m)->list[D_L03_00242940[0x768 / 4] - 1]);
                D_L03_00242940[0x768 / 4] = 0;
                m->unk_14 = t;
                if (m->sound_slot == -1 || ((struct SoundSlot *)(e = sound_slots_base_us + (m->sound_slot << 7)))->owner != a0 || e[0xD0] == 0) {
                    m->sound_slot = moby_play_sound_us(4, 4, a0);
                }
                moby_play_sound_us(5, 0, a0);
                moby_set_state(a0, 5, -1);
            } else {
                if (a0->cur_seq != 3) {
                    moby_anim_blend_us(a0, 3, 0, 0);
                }
                m->unk_14 = 0;
                if (skin_get_us() != m->skin) {
                    skin_set(m->skin);
                    armor_change(armor_worn_us[0]);
                }
                moby_set_state(a0, 6, -1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(a0)) {
            armor_change(armor_worn_us[0]);
            m->timer = 0xDC;
        }
        ((void (*)(u8 *))phoenix_station_hold_hero)(a0);
        phoenix_station_ring_particles_us(a0);
        if (timer_tick_us(&m->timer)) {
            idx = m->sound_slot;
            if (idx != -1 && ((struct SoundSlot *)(e = sound_slots_base_us + (idx << 7)))->owner == a0 && e[0xD0] != 0) {
                sound_stop_us(idx);
            }
            m->sound_slot = -1;
            if (a0->cur_seq != 3) {
                moby_anim_blend_us(a0, 3, 0, 0);
            }
            moby_set_state(a0, 6, -1);
        }
        break;
    case 6:
        ((void (*)(u8 *))phoenix_station_hold_hero)(a0);
        if (a0->anim_flags & 2) {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 0);
            }
            m->timer = m->unk_14 ? 240 : 120;
            if (m->unk_14 == 0) {
                hero_change_state_us(0, 0);
                hero_us.pending_item_0 = m->hand_item_request_;
                hero_us.pending_item_3 = m->unk_20;
            }
            moby_set_state(a0, 1, -1);
        }
        break;
    }
    if (a0->in_view != 0) {
        moby_colour_pulse(a0, m->phase, 0x7FA0A0A0, 0x7F505050, DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME);
    }
}
/* localdecomp:end func_L03_003C6338 */
