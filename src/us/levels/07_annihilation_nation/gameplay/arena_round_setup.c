#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00330370 */
typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} Ent;
typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 padD[3];
} Row;
typedef struct {
    u8 pad0[0x90];
    u16 unk_90[7];
    u8 challenge;
    u8 round;
    u8 padA0[4];
    s16 unk_A4;
    u8 padA6[4];
    u8 unk_AA;
    u8 drained;
    s32 unk_AC;
    u8 padB0[8];
    s32 unk_B8;
    u16 unk_BC;
    u8 unk_BE;
    u8 padBF[0x1D];
    u8 refund;
    u8 unk_DD;
    u8 padDE[2];
    u8 padE0[4];
    s32 track;
    s32 track2;
} St_00330370;
typedef struct {
    /* 0x00 */ u16 v;
    /* 0x02 */ u16 w;
} Pair;

extern u8 D_L07_002B0D40_00330370[];
extern struct Hero hero_us;
extern u8 item_ammo_us[];
extern u8 arena_stashed_item_ammo_us[];
extern u8 D_00142CB6[];
extern Pair D_001DCEB8_sda[2];
__asm__(".extern D_001DCEB8_sda, 8");
extern s32 gui_element_set_colour(s32, s32);
extern Ent *arena_objective_get(s32, s32);
extern void message_show(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern void shield_charger_clear(void);
extern s32 rand_below_us(s32);
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern void hud_health_show_us(s32);
extern void arena_roulette_ammo_save(void *);
extern void arena_roulette_ammo_restore(void *);
extern void arena_tracked_mobys_clear(void *);
extern void arena_item_machines_set_status(void *, s32);
extern void arena_hud_text_update(void *);
extern void segment_gauge_set(s32);
extern u8 arena_round_has_boss(s32, s32);
extern void music_request_track(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x58];
    /* 0x58 */ s32 unk_58;
} ArenaRoundSetupData;


/* Advances a menu or tutorial entry: moves to the next step of the current list, sets up its slot
 * values, plays message_show and updates the control/button text slots depending on the step's
 * fields. */
void arena_round_setup_us(struct Moby *a) {
    St_00330370 *s = a->pvar;
    Ent *prev;
    Ent *cur;
    s32 n;
    s32 i;
    s32 j;
    u16 *dst;

    if (((Row *)((s->challenge << 4) + D_L07_002B0D40_00330370))->unk_0C != 0 || s->round == 0xFF) {
        s->unk_BE = 0;
        for (i = 0; i < 8; i++) {
            gui_element_set_colour(0x150008 + i, 0x8066CCFF);
        }
        n = 0;
        s->unk_B8 = 0;
        prev = 0;
        if (s->round != 0xFF) {
            prev = arena_objective_get(s->challenge, s->round);
        }
        s->round = s->round + 1;
        cur = arena_objective_get(s->challenge, s->round);
        s->unk_A4 = -1;
        if (cur->unk_04 != -1) {
            s->unk_A4 = cur->unk_04;
        }
        if (s->unk_A4 != -1) {
            n = 1;
            message_show(0x125E, -1, 0);
            gui_element_set_sprite(0x150008, 0xEC5A);
            s->unk_BE |= 1;
        }
        if (cur->unk_00 == 0) {
            {
                u8 *q = item_ammo_us;
                {
                    u8 *q = item_ammo_us;
                    if (((ArenaRoundSetupData *)q)->unk_58 != 0) {
                        u8 c = q[0x58];
                        ((ArenaRoundSetupData *)q)->unk_58 = 0;
                        arena_stashed_item_ammo_us[0] = c + 1;
                    }
                }
            }
            shield_charger_clear();
            gui_element_set_sprite(n + 0x150008, 0xEC56);
            if (prev == 0 || prev->unk_00 != 0) {
                s->unk_BE |= 1 << n;
            }
            n++;
        }
        if (cur->unk_08 != -1) {
            if (D_00142CB6[0] != 0) {
                {
                    u8 *q = item_ammo_us;
                    if (((ArenaRoundSetupData *)q)->unk_58 != 0) {
                        u8 c = q[0x58];
                        ((ArenaRoundSetupData *)q)->unk_58 = 0;
                        arena_stashed_item_ammo_us[0] = c + 1;
                    }
                }
                shield_charger_clear();
            }
            gui_element_set_sprite(n + 0x150008, 0xEC58);
            if (prev == 0 || prev->unk_08 != cur->unk_08) {
                s->unk_BE |= 1 << n;
            }
            n++;
        }
        if (cur->unk_02 != 0) {
            gui_element_set_sprite(n + 0x150008, 0xEC57);
            if (prev == 0 || prev->unk_02 == 0) {
                s->drained = 0;
                s->unk_AC = 0;
                message_show(0x125F, -1, 0);
                s->unk_BE |= 1 << n;
            }
            n++;
        }
        if (prev != 0 && prev->unk_02 != 0 && cur->unk_02 == 0) {
            s->unk_DD = 4;
            s->refund = s->refund + s->drained;
            hud_health_show_us(0x1E);
        }
        if (cur->unk_03 != 0) {
            if (prev == 0 || prev->unk_03 == 0) {
                if (hero_us.giant_clank > 2) {
                    hero_us.giant_clank = 2;
                }
                arena_roulette_ammo_save(a);
                message_show(0x1260, -1, 0);
            }
        } else {
            arena_roulette_ammo_restore(a);
        }
        if (s->unk_BE != 0) {
            s->unk_BC = 0xF0;
        }
        if (s->round != 0) {
            if (s->unk_BE != 0) {
                sound_stream_queue_add(0x3B, a, 0, 0x78);
            } else if (rand_below_us(0xF) == 0) {
                sound_stream_queue_add(0x2A, a, 0, 0x78);
            }
        }
        segment_gauge_set(n);
    } else {
        s->round = s->round + 1;
        if (rand_below_us(0xF) == 0) {
            sound_stream_queue_add(0x2A, a, 0, 0x78);
        }
    }
    arena_tracked_mobys_clear(a);
    s->unk_AA = arena_round_has_boss(s->challenge, s->round);
    if (s->unk_AA != 0) {
        if (hero_us.giant_clank > 2) {
            hero_us.giant_clank = 2;
        }
        arena_item_machines_set_status(a, 1);
        music_request_track(s->track2, -1);
    } else {
        music_request_track(s->track, -1);
    }
    dst = s->unk_90;
    for (j = 0; j < 7; j++) {
        dst[j] = D_001DCEB8_sda[j].v;
    }
    arena_hud_text_update(a);
}
/* localdecomp:end func_L07_00330370 */
