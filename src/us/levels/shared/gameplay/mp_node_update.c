#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0053DC78 (src/levels/shared/L39_0053DA40.c): 500 -> 600; 2250 -> 2700 */
typedef struct {
    u8 pad0[0x180];
    s32 f180;
} MpMatchSettingsModeView;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x89];
    s16 fAA;
    u8 padAC[0x54];
} MpNodeCoreMoby;
extern MpMatchSettingsModeView *mp_match_settings_ptr_us;
extern MpNodeCoreMoby *mp_moby_instances_us;
extern s32 moby_group_count(s32, s32, s32);

/* localdecomp:start func_L39_0053D4D8 */
typedef struct {
    u8 pad0[4];
    f32 f4;
    f32 f8;
    u8 padC[0xC];
    s32 f18;
    s32 f1C;
    u8 pad20[4];
    s32 f24;
    u8 pad28[0x18];
    s32 f40;
    s32 f44[4][2];
    u8 pad64[4];
    s32 f68;
    u8 pad6C[8];
    s32 f74;
    s32 f78;
    u8 pad7C[0x14];
    s32 f90[6];
    u8 padA8[4];
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    u8 padC8[0x54];
    s32 f11C;
    u8 pad120[0x30];
    s32 f150[4][2];
    s32 f170[6];
    s32 f188;
    s32 f18C;
    s32 f190;
} MpNodeVars;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[0x34];
    MpNodeVars *f68;
} MpNodeMoby;

typedef struct {
    u8 pad0[0x40];
    s32 f40[8];
    u8 pad60[0x28];
    s32 f88[8];
    u8 padA8[0x60];
    f32 f108[8];
    f32 f128[8];
    f32 f148[8];
} MpNodeTable;

typedef struct {
    u8 pad[0x20C];
    MpNodeTable *f20C;
} MpScoreTable;

typedef struct {
    u8 pad0[0x180];
    s32 f180;
    u8 pad184[0xC];
    s8 f190;
    s8 f191;
    s8 pad192[2];
    s8 f194;
} MpNodeMatchSettings;

typedef struct {
    u8 pad0[4];
    s16 f4;
} NodeDamageRecord;

__asm__(".extern D_L39_002417C0, 16");
__asm__(".extern D_L39_002412A0, 16");
__asm__(".extern D_L39_0024C05C, 16");
extern s32 *mp_local_player_count_us;
extern MpScoreTable D_L39_00352A40;
extern s16 *moby_group_table_l39_us[];
extern s32 moby_group_last_index_l39_us;
extern u8 *D_L39_0024C05C_0053D4D8;

extern void draw_callback2_add(void *, void *);
extern void func_003BD360(void *);
extern s32 moby_make_guber(void *, s32, s32);
extern f32 func_L39_005B25C8_0053D4D8(void);
extern NodeDamageRecord *func_0037E0B8(void *);
extern void message_show(s32, s32, s32);
extern s32 func_00388398(void *);
extern u8 *hero_local_get(s32);
extern void mp_node_beam_draw(void);
extern s32 moby_group_count(s32, s32, s32);

/* Steps a boss-fight or scripted-group moby: registers its draw callback, removes itself when the
 * global flag is clear, and on first call initialises its record with random values and timers. */
void mp_node_update(MpNodeMoby *a0) {
    MpNodeVars *s = a0->f68;
    s32 i;
    s32 j;
    s32 idx;

    if (a0->f20 != 0) {
        draw_callback2_add(mp_node_beam_draw, a0);
    }
    if (a0->f20 == 0) {
        if (((MpNodeMatchSettings *)mp_match_settings_ptr_us)->f190 == 0) {
            func_003BD360(a0);
            return;
        }
        moby_make_guber(a0, -1, 1);
        a0->f20 = 1;
        a0->f30 = 0xFF;
        a0->f32 = 0x1FF;
        s->f18 = 0;
        s->f4 = func_L39_005B25C8_0053D4D8();
        s->f8 = func_L39_005B25C8_0053D4D8();
        s->fC0 = 600;
        s->fC4 = 1;
        s->fB8 = 0;
        idx = 0;
        for (i = 0; i < 8; i++) {
            if ((u8 *)mp_moby_instances_us + (D_L39_00352A40.f20C->f40[i] << 8) == (u8 *)a0) {
                idx = i;
                break;
            }
        }
        D_L39_00352A40.f20C->f108[idx] = 100.0f;
        D_L39_00352A40.f20C->f148[idx] = 100.0f;
        D_L39_00352A40.f20C->f128[idx] = 100.0f;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                s->f44[i][j] = 0;
                s->f150[i][j] = 0;
            }
        }
        for (i = 0; i < 6; i++) {
            s->f90[i] = 0;
            s->f170[i] = 0;
        }
        s->f1C = idx;
        s->f68 = -1;
        s->f188 = 0;
        s->f11C = 0;
        s->f18C = 0;
        s->f74 = 0;
        s->f190 = 0;
        s->f78 = 0;
        s->f24 = 0;
    } else if (a0->f20 == 1) {
        s16 *p;
        NodeDamageRecord *q;
        D_L39_00352A40.f20C->f108[s->f1C] = 0;
        if (((MpNodeMatchSettings *)mp_match_settings_ptr_us)->f194 != 0) {
            for (p = moby_group_table_l39_us[s->fB0];
                 (s->fB0 & 0xFF) != 0xFF && s->fB0 <= moby_group_last_index_l39_us && p != 0 && (p[-1] >= 0 || p == moby_group_table_l39_us[s->fB0]);
                 p++) {
                u8 *o = (u8 *)mp_moby_instances_us + ((u16)p[0] & 0x7FFF) * 256;
                if (o == 0) break;
                q = func_0037E0B8(o);
                if (q != 0) {
                    D_L39_00352A40.f20C->f108[s->f1C] += q->f4;
                }
            }
        }
        if (s->fB4 >= 0) {
            q = func_0037E0B8(D_L39_0024C05C_0053D4D8 + (s->fB4 << 8));
            if (q != 0) {
                D_L39_00352A40.f20C->f108[s->f1C] += q->f4;
            }
        }
        D_L39_00352A40.f20C->f148[s->f1C] = D_L39_00352A40.f20C->f108[s->f1C];
        D_L39_00352A40.f20C->f128[s->f1C] = D_L39_00352A40.f20C->f108[s->f1C];
        a0->f20 = 2;
    } else if (a0->f20 == 2) {
        s16 *p;
        NodeDamageRecord *q;
        f32 *fp;
        u8 *vec;
        s32 flag;
        D_L39_00352A40.f20C->f148[s->f1C] = 0;
        vec = (u8 *)&s->fC0;
        if (((MpNodeMatchSettings *)mp_match_settings_ptr_us)->f194 != 0) {
            for (p = moby_group_table_l39_us[s->fB0];
                 (s->fB0 & 0xFF) != 0xFF && s->fB0 <= moby_group_last_index_l39_us && p != 0 && (p[-1] >= 0 || p == moby_group_table_l39_us[s->fB0]);
                 p++) {
                u8 *o = (u8 *)mp_moby_instances_us + ((u16)p[0] & 0x7FFF) * 256;
                if (o == 0) break;
                fp = (f32 *)func_0037E0B8(o);
                if (fp != 0) {
                    D_L39_00352A40.f20C->f148[s->f1C] += *fp;
                }
            }
        }
        if (s->fB4 >= 0) {
            fp = (f32 *)func_0037E0B8(D_L39_0024C05C_0053D4D8 + (s->fB4 << 8));
            if (fp != 0) {
                D_L39_00352A40.f20C->f148[s->f1C] += *fp;
            }
        }
        func_00388398(vec);
        if (((MpNodeMatchSettings *)mp_match_settings_ptr_us)->f180 == 0) {
            if (D_L39_00352A40.f20C->f148[s->f1C] != D_L39_00352A40.f20C->f128[s->f1C]) {
                flag = 0;
                if (s->fC4 == 1) {
                    if (D_L39_00352A40.f20C->f148[s->f1C] < D_L39_00352A40.f20C->f108[s->f1C] * 0.2f) {
                        s->fC4 = 0;
                        flag = 1;
                    }
                }
                if ((s->fC4 != 0 && s->fC0 == 0) || flag != 0) {
                    s32 id = D_L39_00352A40.f20C->f88[s->f1C];
                    s32 k;
                    s->fC0 = 0xA8C;
                    for (k = 0; k < *mp_local_player_count_us; k++) {
                        u8 *pl = hero_local_get(k);
                        if (pl != 0 && *(s32 *)(pl + 0x2548) == id) {
                            if (flag != 0) {
                                message_show(0x1160, -1, pl[0x24C9]);
                            } else {
                                message_show(0x115F, -1, pl[0x24C9]);
                            }
                        }
                    }
                }
            }
        }
        if (s->f40 != 0) {
            if (moby_group_count(s->fAC, 7, 0) == 0) {
                s->fBC = s->fBC + 1;
            } else {
                s->fBC = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_0053D4D8 */
