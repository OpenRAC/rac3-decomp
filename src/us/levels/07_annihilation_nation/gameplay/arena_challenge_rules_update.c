#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_0032F698 */
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; s32 w4; s32 w8; } ArenaObjective;
typedef struct { s32 w0; u8 b4; u8 pad5[3]; } ArenaRulesVars;
typedef struct {
    u8 pad0[0x9E];
    u8 b9E;
    u8 b9F;
    u8 padA0[4];
    s16 hA4;
    u8 padA6[2];
    u8 bA8;
    u8 padA9;
    u8 bAA;
    u8 bAB;
    f32 fAC;
    u8 bB0;
    u8 padB1;
    s16 hB2;
    s16 hB4;
    s16 hB6;
    f32 fB8;
    u16 hBC;
    u8 bBE;
    u8 padBF[0x1D];
    u8 bDC;
    u8 bDD;
    u8 bDE;
    u8 padDF;
    s32 wE0;
} ArenaRouletteWeapon;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x47];
    ArenaRouletteWeapon *p68;
} Obj_0032F698;
typedef struct {
    u8 pad0[0x1200];
    s32 w1200;
    u8 pad1204[0x24];
    s32 w1228;
    u8 pad122C[0x25C4 - 0x122C];
    s32 w25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 b25ED;
    u8 pad25EE[0x2850 - 0x25EE];
    union {
        s32 w;
        u8 b;
    } u2850;
    u8 pad2854[0x28C9 - 0x2854];
    u8 b28C9;
    u8 b28CA;
} Hero_0032F698;

extern Hero_0032F698 hero_us;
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
extern s32 func_0039FE80(s32, s32, void *);
extern void arena_hud_text_update(void *);
extern s32 func_003883C8(void *);
extern s32 sound_stream_queue_add(s32, void *, s32, s32);
extern s32 func_0037E1D8(s32);
extern void func_003DF7C0(s32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern s32 func_003894A0(s32, s32, f32);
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
void arena_challenge_rules_update_us(Obj_0032F698 *a) {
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

    s = a->p68;
    arena_camera_volume_update(a);
    if (a->b20 >= 4 && a->b20 <= 7) {
        e = arena_objective_get(s->b9E, s->b9F);
        if (hero_us.w25C4 == 0x39) {
            if (e->b3 != 0) {
                D_001DD144_sda = 1;
            }
            arena_challenge_end(a);
        }
        if (hero_us.w25C4 != 0x74) {
            if (s->hA4 != -1) {
                if (s->hA4 % 60 == 0) {
                    if (s->hA4 < 0x259) {
                        func_0039FE80(3, 0, a);
                    }
                    arena_hud_text_update(a);
                }
                if (func_003883C8(&s->hA4) != 0) {
                    sound_stream_queue_add(0x2C, a, 0, 0x78);
                    s->bA8 = 1;
                    arena_challenge_end(a);
                }
            }
            if (e->b2 != 0) {
                t = s->fAC + 0.0050000004f;
                s->fAC = t;
                if (t >= 1.0f) {
                    if (hero_us.u2850.w > 0) {
                        got = 0;
                        if ((hero_max_health_us[0] >> 2) >= hero_us.u2850.w && !(s->wE0 & 0x800)) {
                            sound_stream_queue_add(0x39, a, 0, 0x78);
                            s->wE0 |= 0x800;
                            got = 1;
                        }
                        if (got == 0 && !(s->wE0 & 0x400) && func_0037E1D8(8) == 0) {
                            sound_stream_queue_add(0x38, a, 0, 0x78);
                            s->wE0 |= 0x400;
                        }
                        hero_us.u2850.w = hero_us.u2850.w - 1;
                        s->fAC = s->fAC - 1.0f;
                        s->bAB = s->bAB + 1;
                    }
                }
                func_003DF7C0(3);
            }
            if (s->bBE != 0) {
                s->fB8 = func_00389380(s->fB8, 0.20943953f);
                color = func_003894A0(0x8066CCFF, 0x80FFFFFF, (1.0f - func_00388960(s->fB8)) * 0.5f);
                for (i = 0; i < 8; i++) {
                    if ((s->bBE >> i) & 1) {
                        gui_element_set_colour(i + 0x150008, color);
                    }
                }
                if (func_003883C8(&s->hBC) != 0) {
                    s->bBE = 0;
                }
            }
            if (s->bDC != 0) {
                if (fast_subtract_rotations_cf(&s->bDD) != 0) {
                    if (hero_us.u2850.w < hero_max_health_us[0]) {
                        hero_us.u2850.w = hero_us.u2850.w + 1;
                    }
                    s->bDD = 4;
                    s->bDC = s->bDC - 1;
                    func_003DF7C0(0x1E);
                }
            }
        }
        if (e->b3 != 0) {
            message_slot_show(0, 5, 0, 1, 0, 0, 0);
            arena_roulette_hud_update_us(a);
            row = (ArenaRulesVars *)((s->bB0 << 3) + (s32)arena_roulette_weapons_us);
            id = row->w0;
            p = &item_ammo_us[id];
            if (s->hB2 < *p) {
                s->hB2 = *p;
            } else {
                s->hB4 = s->hB4 - (s->hB2 - *p);
                *p = s->hB2;
                lim = row->b4 >> 3;
                h4 = s->hB4;
                if (lim != 0 ? h4 == lim : h4 == 1) {
                    if (!(s->wE0 & 0x8000)) {
                        if (func_0037E1D8(4) == 0) {
                            sound_stream_queue_add(0x31, a, 0, 0x78);
                            s->wE0 |= 0x10000;
                        }
                    }
                    s->wE0 |= 0x8000;
                }
                if (s->hB4 <= 0) {
                    s->hB6 = s->hB6 + 1;
                    hero_us.b25ED = 1;
                    if (s->hB6 >= 0x1F) {
                        id = arena_roulette_next_weapon(a);
                        hero_us.b25ED = 0;
                        arena_announce_weapon_change_us(a, id);
                    }
                } else {
                    s->hB6 = 0;
                }
            }
            if (hero_us.w1200 == 0 || hero_us.w1228 != id) {
                hero_us.b28C9 = 0;
                hero_us.b28CA = 1;
                hero_item_request(id);
            } else {
                hero_us.b28C9 = 1;
            }
        } else if (e->w8 != -1) {
            message_slot_show(0, 5, 0, 1, 0, 0, 0);
            if (hero_us.w1200 == 0 || hero_us.w1228 != e->w8) {
                hero_us.b28C9 = 0;
                hero_item_request(e->w8);
            } else {
                hero_us.b28C9 = 1;
            }
            if (arena_weapon_exhausted_us(a, e->w8) != 0) {
                s->bA8 = 2;
                arena_challenge_end(a);
            }
        } else {
            hero_us.b28C9 = 0;
        }
        if (e->b0 == 0) {
            if (s->bDE < hero_us.u2850.w) {
                s->bDE = hero_us.u2850.b;
            }
            if (hero_us.u2850.w < s->bDE) {
                s->bA8 = 3;
                arena_challenge_end(a);
            }
        }
        arena_announcer_update_us(a);
        D_L07_001D7B20_0032F698 = s->b9E + 10;
        D_L07_001DF518 = play_time_ticks_us;
    }
}
/* localdecomp:end func_L07_0032F698 */
