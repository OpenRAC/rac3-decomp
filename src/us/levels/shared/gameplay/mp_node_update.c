#include "common.h"
#include "structs/enemy.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/gameplay_types.h"
#include "structs/mp_match.h"

/*
 * NTSC-U version of `mp_node_update` in src/levels/shared/gameplay/mp_node_handle_event.c.
 * Constants changed from PAL to NTSC-U: 500 -> 600; 2250 -> 2700.
 */
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern struct Moby *mp_moby_instances_us;
extern s32 moby_group_count(s32, s32, s32);

/* localdecomp:start func_L39_0053D4D8 */
typedef struct {
    u8 pad0[4];
    f32 angle;
    f32 unk_08;
    u8 padC[0xC];
    s32 unk_18;
    s32 node_index;
    u8 pad20[4];
    s32 unk_24;
    u8 pad28[0x18];
    s32 unk_40;
    s32 unk_44[4][2];
    u8 pad64[4];
    s32 unk_68;
    u8 pad6C[8];
    s32 unk_74;
    s32 unk_78;
    u8 pad7C[0x14];
    s32 unk_90[6];
    u8 padA8[4];
    s32 group;
    s32 moby_group_table_index;
    s32 core_index;
    s32 rebuild_count;
    s32 turrets_down_frames;
    s32 warning_timer;
    s32 critical_warning_armed;
    u8 padC8[0x54];
    s32 unk_11C;
    u8 pad120[0x30];
    s32 unk_150[4][2];
    s32 unk_170[6];
    s32 unk_188;
    s32 unk_18C;
    s32 unk_190;
} MpNodeVars;


typedef struct {
    u8 pad0[0x40];
    s32 unk_40[8];
    u8 pad60[0x28];
    s32 unk_88[8];
    u8 padA8[0x60];
    f32 unk_108[8];
    f32 unk_128[8];
    f32 unk_148[8];
} MpNodeTable;

typedef struct {
    u8 pad[0x20C];
    MpNodeTable *unk_20C;
} MpScoreTable;


__asm__(".extern D_L39_002417C0, 16");
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_L39_0024C05C, 16");
extern s32 *mp_local_player_count_us;
extern MpScoreTable D_L39_00352A40;
extern s16 *moby_group_table_l39_us[];
extern s32 moby_group_last_index_l39_us;
extern u8 *D_L39_0024C05C_0053D4D8;

extern void draw_callback2_add(void *, void *);
extern void moby_remove_us(void *);
extern s32 moby_make_guber(void *, s32, s32);
extern f32 func_L39_005B25C8_0053D4D8(void);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void message_show(s32, s32, s32);
extern s32 timer_tick_us(void *);
extern struct MpHero *hero_local_get_us(s32);
extern void mp_node_beam_draw(void);

/* Steps a boss-fight or scripted-group moby: registers its draw callback, removes itself when the
 * global flag is clear, and on first call initialises its record with random values and timers. */
void mp_node_update_us(struct Moby *a0) {
    MpNodeVars *s = a0->pvar;
    s32 i;
    s32 j;
    s32 idx;

    if (a0->state != 0) {
        draw_callback2_add(mp_node_beam_draw, a0);
    }
    if (a0->state == 0) {
        if (((struct MpMatchSettings *)mp_match_settings_ptr_us)->options.base_structures == 0) {
            moby_remove_us(a0);
            return;
        }
        moby_make_guber(a0, -1, 1);
        a0->state = 1;
        a0->update_dist = 0xFF;
        a0->draw_dist = 0x1FF;
        s->unk_18 = 0;
        s->angle = func_L39_005B25C8_0053D4D8();
        s->unk_08 = func_L39_005B25C8_0053D4D8();
        s->warning_timer = 600;
        s->critical_warning_armed = 1;
        s->rebuild_count = 0;
        idx = 0;
        for (i = 0; i < 8; i++) {
            if ((u8 *)mp_moby_instances_us + (D_L39_00352A40.unk_20C->unk_40[i] << 8) == (u8 *)a0) {
                idx = i;
                break;
            }
        }
        D_L39_00352A40.unk_20C->unk_108[idx] = 100.0f;
        D_L39_00352A40.unk_20C->unk_148[idx] = 100.0f;
        D_L39_00352A40.unk_20C->unk_128[idx] = 100.0f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                s->unk_44[i][j] = 0;
                s->unk_150[i][j] = 0;
            }
        }
        for (i = 0; i < 6; i++) {
            s->unk_90[i] = 0;
            s->unk_170[i] = 0;
        }
        s->node_index = idx;
        s->unk_68 = -1;
        s->unk_188 = 0;
        s->unk_11C = 0;
        s->unk_18C = 0;
        s->unk_74 = 0;
        s->unk_190 = 0;
        s->unk_78 = 0;
        s->unk_24 = 0;
    } else if (a0->state == 1) {
        s16 *p;
        struct DamageRecord *q;
        D_L39_00352A40.unk_20C->unk_108[s->node_index] = 0;
        if (((struct MpMatchSettings *)mp_match_settings_ptr_us)->options.base_defenses != 0) {
            for (p = moby_group_table_l39_us[s->moby_group_table_index];
                 (s->moby_group_table_index & 0xFF) != 0xFF && s->moby_group_table_index <= moby_group_last_index_l39_us && p != 0 && (p[-1] >= 0 || p == moby_group_table_l39_us[s->moby_group_table_index]);
                 p++) {
                u8 *o = (u8 *)mp_moby_instances_us + (p[0] & 0x7FFF) * 256;
                if (o == 0) break;
                q = moby_damage_record_us(o);
                if (q != 0) {
                    D_L39_00352A40.unk_20C->unk_108[s->node_index] += q->max_health;
                }
            }
        }
        if (s->core_index >= 0) {
            q = moby_damage_record_us(D_L39_0024C05C_0053D4D8 + (s->core_index << 8));
            if (q != 0) {
                D_L39_00352A40.unk_20C->unk_108[s->node_index] += q->max_health;
            }
        }
        D_L39_00352A40.unk_20C->unk_148[s->node_index] = D_L39_00352A40.unk_20C->unk_108[s->node_index];
        D_L39_00352A40.unk_20C->unk_128[s->node_index] = D_L39_00352A40.unk_20C->unk_108[s->node_index];
        a0->state = 2;
    } else if (a0->state == 2) {
        s16 *p;
        struct DamageRecord *q;
        struct DamageRecord *fp;
        u8 *vec;
        s32 flag;
        D_L39_00352A40.unk_20C->unk_148[s->node_index] = 0;
        vec = (u8 *)&s->warning_timer;
        if (((struct MpMatchSettings *)mp_match_settings_ptr_us)->options.base_defenses != 0) {
            for (p = moby_group_table_l39_us[s->moby_group_table_index];
                 (s->moby_group_table_index & 0xFF) != 0xFF && s->moby_group_table_index <= moby_group_last_index_l39_us && p != 0 && (p[-1] >= 0 || p == moby_group_table_l39_us[s->moby_group_table_index]);
                 p++) {
                u8 *o = (u8 *)mp_moby_instances_us + (p[0] & 0x7FFF) * 256;
                if (o == 0) break;
                fp = moby_damage_record_us(o);
                if (fp != 0) {
                    D_L39_00352A40.unk_20C->unk_148[s->node_index] += fp->health;
                }
            }
        }
        if (s->core_index >= 0) {
            fp = moby_damage_record_us(D_L39_0024C05C_0053D4D8 + (s->core_index << 8));
            if (fp != 0) {
                D_L39_00352A40.unk_20C->unk_148[s->node_index] += fp->health;
            }
        }
        timer_tick_us(vec);
        if (((struct MpMatchSettings *)mp_match_settings_ptr_us)->mode == 0) {
            if (D_L39_00352A40.unk_20C->unk_148[s->node_index] != D_L39_00352A40.unk_20C->unk_128[s->node_index]) {
                flag = 0;
                if (s->critical_warning_armed == 1) {
                    if (D_L39_00352A40.unk_20C->unk_148[s->node_index] < D_L39_00352A40.unk_20C->unk_108[s->node_index] * 0.2f) {
                        s->critical_warning_armed = 0;
                        flag = 1;
                    }
                }
                if ((s->critical_warning_armed != 0 && s->warning_timer == 0) || flag != 0) {
                    s32 id = D_L39_00352A40.unk_20C->unk_88[s->node_index];
                    s32 k;
                    s->warning_timer = 0xA8C;
                    for (k = 0; k < *mp_local_player_count_us; k++) {
                        struct MpHero *pl = hero_local_get_us(k);
                        if (pl != 0 && pl->team == id) {
                            if (flag != 0) {
                                message_show(0x1160, -1, pl->local_player);
                            } else {
                                message_show(0x115F, -1, pl->local_player);
                            }
                        }
                    }
                }
            }
        }
        if (s->unk_40 != 0) {
            if (moby_group_count(s->group, 7, 0) == 0) {
                s->turrets_down_frames = s->turrets_down_frames + 1;
            } else {
                s->turrets_down_frames = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_0053D4D8 */
