#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_0032F698 */
typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} ArenaObjective;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 pad5[3];
} ArenaRulesVars;
typedef struct {
    u8 pad0[0x9E];
    u8 challenge;
    u8 round;
    u8 padA0[4];
    s16 unk_A4;
    u8 padA6[2];
    u8 unk_A8;
    u8 padA9;
    u8 unk_AA;
    u8 unk_AB;
    f32 unk_AC;
    u8 unk_B0;
    u8 padB1;
    s16 unk_B2;
    s16 unk_B4;
    s16 unk_B6;
    f32 angle;
    u16 unk_BC;
    u8 unk_BE;
    u8 padBF[0x1D];
    u8 unk_DC;
    u8 unk_DD;
    u8 health;
    u8 padDF;
    s32 unk_E0;
} ArenaRouletteWeapon;

extern struct Hero hero_us;
extern u8 D_001DD144_sda;
__asm__(".extern D_001DD144_sda, 1");
extern s32 hero_max_health_us[];
extern s32 item_ammo_us[];
extern u8 arena_roulette_weapons_us[];
extern s32 play_time_ticks_us;
extern s32 D_L07_001D7B20_0032F698;
extern s32 D_L07_001DF518;
extern void arena_camera_volume_update(void *);
extern ArenaObjective *arena_objective_get(s32, s32);
extern void arena_challenge_end(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void arena_hud_text_update(void *);
extern s32 timer_tick_short_us(void *);
extern s32 sound_stream_queue_add(s32, void *, s32, s32);
extern s32 rand_below_us(s32);
extern void hud_health_show_us(s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void gui_element_set_colour(s32, s32);
extern s32 fast_subtract_rotations_cf(void *);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void arena_roulette_hud_update_us(void *);
extern s32 hero_item_request(s32);
extern s32 arena_roulette_next_weapon(void *);
extern void arena_announce_weapon_change_us(void *, s32);
extern s32 arena_weapon_exhausted_us(void *, s32);
extern void arena_announcer_update_us(void *);

/* Per-frame update of a shop-like moby in states 4 to 7: counts down its timer, trickles a counter
 * into the hero's total, handles purchase checks and table rows, sets hero flags, and switches
 * state via `arena_challenge_end` when done. */
void arena_challenge_rules_update_us(struct Moby *a) {
    ArenaRouletteWeapon *s;
    ArenaObjective *e;
    ArenaRulesVars *row;
    s32 *p;
    s32 id;
    s32 got;
    s32 lim;
    s32 h4;
    s32 color;
    s32 i;
    f32 t;

    s = a->pvar;
    arena_camera_volume_update(a);
    if (a->state >= 4 && a->state <= 7) {
        e = arena_objective_get(s->challenge, s->round);
        if (hero_us.state == 0x39) {
            if (e->unk_03 != 0) {
                D_001DD144_sda = 1;
            }
            arena_challenge_end(a);
        }
        if (hero_us.state != 0x74) {
            if (s->unk_A4 != -1) {
                if (s->unk_A4 % 60 == 0) {
                    if (s->unk_A4 < 0x259) {
                        moby_play_sound_us(3, 0, a);
                    }
                    arena_hud_text_update(a);
                }
                if (timer_tick_short_us(&s->unk_A4) != 0) {
                    sound_stream_queue_add(0x2C, a, 0, 0x78);
                    s->unk_A8 = 1;
                    arena_challenge_end(a);
                }
            }
            if (e->unk_02 != 0) {
                t = s->unk_AC + 0.0050000004f;
                s->unk_AC = t;
                if (t >= 1.0f) {
                    if (hero_us.health > 0) {
                        got = 0;
                        if ((hero_max_health_us[0] >> 2) >= hero_us.health && !(s->unk_E0 & 0x800)) {
                            sound_stream_queue_add(0x39, a, 0, 0x78);
                            s->unk_E0 |= 0x800;
                            got = 1;
                        }
                        if (got == 0 && !(s->unk_E0 & 0x400) && rand_below_us(8) == 0) {
                            sound_stream_queue_add(0x38, a, 0, 0x78);
                            s->unk_E0 |= 0x400;
                        }
                        hero_us.health = hero_us.health - 1;
                        s->unk_AC = s->unk_AC - 1.0f;
                        s->unk_AB = s->unk_AB + 1;
                    }
                }
                hud_health_show_us(3);
            }
            if (s->unk_BE != 0) {
                s->angle = angle_add_us(s->angle, 0.20943953f);
                color = colour_lerp_us(0x8066CCFF, 0x80FFFFFF, (1.0f - fast_cos_us(s->angle)) * 0.5f);
                for (i = 0; i < 8; i++) {
                    if ((s->unk_BE >> i) & 1) {
                        gui_element_set_colour(i + 0x150008, color);
                    }
                }
                if (timer_tick_short_us(&s->unk_BC) != 0) {
                    s->unk_BE = 0;
                }
            }
            if (s->unk_DC != 0) {
                if (fast_subtract_rotations_cf(&s->unk_DD) != 0) {
                    if (hero_us.health < hero_max_health_us[0]) {
                        hero_us.health = hero_us.health + 1;
                    }
                    s->unk_DD = 4;
                    s->unk_DC = s->unk_DC - 1;
                    hud_health_show_us(0x1E);
                }
            }
        }
        if (e->unk_03 != 0) {
            message_slot_show(0, 5, 0, 1, 0, 0, 0);
            arena_roulette_hud_update_us(a);
            row = (ArenaRulesVars *)((s->unk_B0 << 3) + arena_roulette_weapons_us);
            id = row->unk_00;
            p = &item_ammo_us[id];
            if (s->unk_B2 < *p) {
                s->unk_B2 = *p;
            } else {
                s->unk_B4 = s->unk_B4 - (s->unk_B2 - *p);
                *p = s->unk_B2;
                lim = row->unk_04 >> 3;
                h4 = s->unk_B4;
                if (lim != 0 ? h4 == lim : h4 == 1) {
                    if (!(s->unk_E0 & 0x8000)) {
                        if (rand_below_us(4) == 0) {
                            sound_stream_queue_add(0x31, a, 0, 0x78);
                            s->unk_E0 |= 0x10000;
                        }
                    }
                    s->unk_E0 |= 0x8000;
                }
                if (s->unk_B4 <= 0) {
                    s->unk_B6 = s->unk_B6 + 1;
                    hero_us.no_firing = 1;
                    if (s->unk_B6 >= 0x1F) {
                        id = arena_roulette_next_weapon(a);
                        hero_us.no_firing = 0;
                        arena_announce_weapon_change_us(a, id);
                    }
                } else {
                    s->unk_B6 = 0;
                }
            }
            if (hero_us.item_slots[0].moby == 0 || hero_us.item_slots[0].item != id) {
                hero_us.unk_28C9 = 0;
                hero_us.unk_28CA[0] = 1;
                hero_item_request(id);
            } else {
                hero_us.unk_28C9 = 1;
            }
        } else if (e->unk_08 != -1) {
            message_slot_show(0, 5, 0, 1, 0, 0, 0);
            if (hero_us.item_slots[0].moby == 0 || hero_us.item_slots[0].item != e->unk_08) {
                hero_us.unk_28C9 = 0;
                hero_item_request(e->unk_08);
            } else {
                hero_us.unk_28C9 = 1;
            }
            if (arena_weapon_exhausted_us(a, e->unk_08) != 0) {
                s->unk_A8 = 2;
                arena_challenge_end(a);
            }
        } else {
            hero_us.unk_28C9 = 0;
        }
        if (e->unk_00 == 0) {
            if (s->health < hero_us.health) {
                s->health = hero_us.health;
            }
            if (hero_us.health < s->health) {
                s->unk_A8 = 3;
                arena_challenge_end(a);
            }
        }
        arena_announcer_update_us(a);
        D_L07_001D7B20_0032F698 = s->challenge + 10;
        D_L07_001DF518 = play_time_ticks_us;
    }
}
/* localdecomp:end func_L07_0032F698 */
