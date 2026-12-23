#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_00330370 */
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; s32 w4; s32 w8; } Ent_00330370;
typedef struct { u8 pad0[0xC]; u8 bC; u8 padD[3]; } Row_00330370;
typedef struct {
    u8 pad0[0x90];
    u16 h90[7];
    u8 b9E;
    u8 b9F;
    u8 padA0[4];
    s16 hA4;
    u8 padA6[4];
    u8 bAA;
    u8 bAB;
    s32 wAC;
    u8 padB0[8];
    s32 wB8;
    u16 hBC;
    u8 bBE;
    u8 padBF[0x1D];
    u8 bDC;
    u8 bDD;
    u8 padDE[2];
    u8 padE0[4];
    s32 wE4;
    s32 wE8;
} St_00330370;
typedef struct { u8 pad0[0x68]; St_00330370 *p68; } Obj_00330370;
typedef struct { u8 pad0[0x234]; s32 w234; } G_001A4BE0_00330370;
typedef struct { u16 v; u16 w; } Pair_00330370;

extern u8 D_L07_002B0D40_00330370[];
extern G_001A4BE0_00330370 hero_us;
extern u8 item_ammo_us[];
extern u8 arena_stashed_item_ammo_us[];
extern u8 D_00142CB6[];
extern Pair_00330370 D_001DCEB8_sda[2];
__asm__(".extern D_001DCEB8_sda, 8");
extern s32 gui_element_set_colour(s32, s32);
extern Ent_00330370 *arena_objective_get(s32, s32);
extern void message_show(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void shield_charger_clear(void);
extern s32 func_0037E1D8(s32);
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern void func_003DF7C0(s32);
extern void arena_roulette_ammo_save(void *);
extern void arena_roulette_ammo_restore(void *);
extern void arena_tracked_mobys_clear(void *);
extern void arena_item_machines_set_status(void *, s32);
extern void arena_hud_text_update(void *);
extern void segment_gauge_set(s32);
extern u8 arena_round_has_boss(s32, s32);
extern void music_request_track(s32, s32);

/* Advances a menu or tutorial entry: moves to the next step of the current list, sets up its slot
 * values, plays message_show and updates the control/button text slots depending on the step's
 * fields. */
void arena_round_setup_us(Obj_00330370 *a) {
    St_00330370 *s = a->p68;
    Ent_00330370 *prev;
    Ent_00330370 *cur;
    s32 n;
    s32 i;
    s32 j;
    u16 *dst;

    if (((Row_00330370 *)((s->b9E << 4) + (s32)D_L07_002B0D40_00330370))->bC != 0 || s->b9F == 0xFF) {
        s->bBE = 0;
        for (i = 0; i < 8; i++) {
            gui_element_set_colour(0x150008 + i, 0x8066CCFF);
        }
        n = 0;
        s->wB8 = 0;
        prev = 0;
        if (s->b9F != 0xFF) {
            prev = arena_objective_get(s->b9E, s->b9F);
        }
        s->b9F = s->b9F + 1;
        cur = arena_objective_get(s->b9E, s->b9F);
        s->hA4 = -1;
        if (cur->w4 != -1) {
            s->hA4 = cur->w4;
        }
        if (s->hA4 != -1) {
            n = 1;
            message_show(0x125E, -1, 0);
            gui_element_set_sprite(0x150008, 0xEC5A);
            s->bBE |= 1;
        }
        if (cur->b0 == 0) {
            {
                u8 *q = item_ammo_us;
                {
                    u8 *q = item_ammo_us;
                    if (*(s32 *)(q + 0x58) != 0) {
                        u8 c = q[0x58];
                        *(s32 *)(q + 0x58) = 0;
                        arena_stashed_item_ammo_us[0] = c + 1;
                    }
                }
            }
            shield_charger_clear();
            gui_element_set_sprite(n + 0x150008, 0xEC56);
            if (prev == 0 || prev->b0 != 0) {
                s->bBE |= 1 << n;
            }
            n++;
        }
        if (cur->w8 != -1) {
            if (D_00142CB6[0] != 0) {
                {
                    u8 *q = item_ammo_us;
                    if (*(s32 *)(q + 0x58) != 0) {
                        u8 c = q[0x58];
                        *(s32 *)(q + 0x58) = 0;
                        arena_stashed_item_ammo_us[0] = c + 1;
                    }
                }
                shield_charger_clear();
            }
            gui_element_set_sprite(n + 0x150008, 0xEC58);
            if (prev == 0 || prev->w8 != cur->w8) {
                s->bBE |= 1 << n;
            }
            n++;
        }
        if (cur->b2 != 0) {
            gui_element_set_sprite(n + 0x150008, 0xEC57);
            if (prev == 0 || prev->b2 == 0) {
                s->bAB = 0;
                s->wAC = 0;
                message_show(0x125F, -1, 0);
                s->bBE |= 1 << n;
            }
            n++;
        }
        if (prev != 0 && prev->b2 != 0 && cur->b2 == 0) {
            s->bDD = 4;
            s->bDC = s->bDC + s->bAB;
            func_003DF7C0(0x1E);
        }
        if (cur->b3 != 0) {
            if (prev == 0 || prev->b3 == 0) {
                if (hero_us.w234 > 2) {
                    hero_us.w234 = 2;
                }
                arena_roulette_ammo_save(a);
                message_show(0x1260, -1, 0);
            }
        } else {
            arena_roulette_ammo_restore(a);
        }
        if (s->bBE != 0) {
            s->hBC = 0xF0;
        }
        if (s->b9F != 0) {
            if (s->bBE != 0) {
                sound_stream_queue_add(0x3B, a, 0, 0x78);
            } else if (func_0037E1D8(0xF) == 0) {
                sound_stream_queue_add(0x2A, a, 0, 0x78);
            }
        }
        segment_gauge_set(n);
    } else {
        s->b9F = s->b9F + 1;
        if (func_0037E1D8(0xF) == 0) {
            sound_stream_queue_add(0x2A, a, 0, 0x78);
        }
    }
    arena_tracked_mobys_clear(a);
    s->bAA = arena_round_has_boss(s->b9E, s->b9F);
    if (s->bAA != 0) {
        if (hero_us.w234 > 2) {
            hero_us.w234 = 2;
        }
        arena_item_machines_set_status(a, 1);
        music_request_track(s->wE8, -1);
    } else {
        music_request_track(s->wE4, -1);
    }
    dst = s->h90;
    for (j = 0; j < 7; j++) {
        dst[j] = D_001DCEB8_sda[j].v;
    }
    arena_hud_text_update(a);
}
/* localdecomp:end func_L07_00330370 */
