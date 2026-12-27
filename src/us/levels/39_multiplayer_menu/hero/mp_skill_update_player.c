#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

extern f32 net_rating_settings_us[];
extern void mp_skill_paired_ratio_us(struct MpSkillStats *arg0, s32 arg1, s32 arg2, s32 arg3);

/* localdecomp:start func_L39_006DCC00 */
typedef struct {
    s16 b;
    s16 a;
} UpdatePlayerWeaponStats;
typedef struct {
    char _p0[0x120];
    s32 team[8];
    s16 hit[8][2];
    u8 unk_160[16];
    u8 unk_170[8];
    u8 unk_178[8];
    f32 unk_180[8];
    f32 unk_1A0[2];
    s32 winner;
    char _p1AC[0x1B8 - 0x1AC];
    s16 unk_1B8[8];
    UpdatePlayerWeaponStats tbl[8][9];
    char _p2E8[0x808 - 0x2E8];
    s32 unk_808;
    s32 mode;
    char _p810[0x81C - 0x810];
    s32 unk_81C;
    s32 unk_820;
    s32 unk_824;
} UpdatePlayerMatch;
/* D_001FD7E8 is declared later in this file as S_006E0150; this alias needs
   `D_L39_001FD968_006DCC00 = 0x1FD7E8;` in symbol_addrs_resolved.txt. */
extern UpdatePlayerMatch D_L39_001FD968_006DCC00;
s32 mp_source_to_stat_slot(s32);
void mp_skill_update_clan_result(s32);
void mp_skill_ratio_us(struct MpSkillStats *, s32, s32, s32);
void mp_skill_paired_ratio_us(struct MpSkillStats *, s32, s32, s32);
f32 lerp_us(f32, f32, f32);

/* Fold this match into lifetime, weapon and mode totals. Recompute ratios and phase in the rating
   as the number of games increases. */
void mp_skill_update_player_us(struct MpSkillStats *s, s32 p, f32 f) {
    s32 win;
    s32 lose;
    s32 cur;
    s32 w;
    s32 r;
    s32 k, i1, i3, i4, j1, j2, j3;
    s32 a, b, c, n, i2;
    f32 d;
    f32 x;
    s32 i;

    win = 0;
    lose = 0;
    cur = D_L39_001FD968_006DCC00.team[p];
    w = D_L39_001FD968_006DCC00.winner;
    if (w != -1) {
        if (w == cur) {
            win = 1;
        } else {
            lose = 1;
        }
    }
    s->unk_08 += win;
    s->unk_0C += lose;
    mp_skill_paired_ratio_us(s, 4, 2, 3);
    s->unk_14 += D_L39_001FD968_006DCC00.hit[p][0];
    s->unk_18 += D_L39_001FD968_006DCC00.hit[p][1];
    mp_skill_paired_ratio_us(s, 8, 5, 6);
    if (D_L39_001FD968_006DCC00.mode != 2) {
        d = D_L39_001FD968_006DCC00.unk_1A0[cur];
        if (0.0f < d) {
            s->unk_24 += (s32)(D_L39_001FD968_006DCC00.unk_180[p] * 100.0f / d);
        }
        s->unk_28 += D_L39_001FD968_006DCC00.unk_160[p];
    }
    s->unk_1C += D_L39_001FD968_006DCC00.unk_1B8[p];
    s->divisor += 1;
    s->unk_164 += D_L39_001FD968_006DCC00.unk_81C;
    s->unk_170 += D_L39_001FD968_006DCC00.unk_820;
    s->unk_17C += D_L39_001FD968_006DCC00.unk_824;
    mp_skill_ratio_us(s, 0x5A, 0x59, 0xB);
    mp_skill_ratio_us(s, 0x5D, 0x5C, 0xB);
    mp_skill_ratio_us(s, 0x60, 0x5F, 0xB);
    mp_skill_paired_ratio_us(s, 0x5B, 0x59, 5);
    mp_skill_paired_ratio_us(s, 0x5E, 0x5C, 6);
    mp_skill_ratio_us(s, 0x45, 5, 0xB);
    mp_skill_ratio_us(s, 0x46, 6, 0xB);
    mp_skill_ratio_us(s, 0x47, 7, 0xB);
    mp_skill_ratio_us(s, 0x48, 0xA, 0xB);
    mp_skill_ratio_us(s, 0x49, 9, 0xB);
    if (D_L39_001FD968_006DCC00.unk_808 == 2) {
        mp_skill_update_clan_result(p);
        s->unk_34 += win;
        s->unk_38 += lose;
    }
    r = mp_source_to_stat_slot(1);
    s->unk_50 += D_L39_001FD968_006DCC00.tbl[p][r].a;
    s->unk_54 += D_L39_001FD968_006DCC00.tbl[p][r].b;
    r = mp_source_to_stat_slot(2);
    s->unk_80 += D_L39_001FD968_006DCC00.tbl[p][r].a;
    s->unk_84 += D_L39_001FD968_006DCC00.tbl[p][r].b;
    r = mp_source_to_stat_slot(7);
    s->unk_58 += D_L39_001FD968_006DCC00.tbl[p][r].a;
    s->unk_5C += D_L39_001FD968_006DCC00.tbl[p][r].b;
    r = mp_source_to_stat_slot(5);
    s->unk_60 += D_L39_001FD968_006DCC00.tbl[p][r].a;
    s->unk_64 += D_L39_001FD968_006DCC00.tbl[p][r].b;
    r = mp_source_to_stat_slot(3);
    s->unk_68 += D_L39_001FD968_006DCC00.tbl[p][r].a;
    s->unk_6C += D_L39_001FD968_006DCC00.tbl[p][r].b;
    r = mp_source_to_stat_slot(6);
    s->unk_70 += D_L39_001FD968_006DCC00.tbl[p][r].a;
    s->unk_74 += D_L39_001FD968_006DCC00.tbl[p][r].b;
    r = mp_source_to_stat_slot(9);
    s->unk_78 += D_L39_001FD968_006DCC00.tbl[p][r].a;
    s->unk_7C += D_L39_001FD968_006DCC00.tbl[p][r].b;
    r = mp_source_to_stat_slot(4);
    s->unk_88 += D_L39_001FD968_006DCC00.tbl[p][r].a;
    s->unk_8C += D_L39_001FD968_006DCC00.tbl[p][r].b;
    r = mp_source_to_stat_slot(10);
    s->unk_90 += D_L39_001FD968_006DCC00.tbl[p][r].a;
    s->unk_94 += D_L39_001FD968_006DCC00.tbl[p][r].b;

    k = 0;
    i1 = 0;
    i3 = 0;
    n = 0;
    i2 = 0;
    i4 = 0;
    j1 = 0;
    j2 = 0;
    j3 = 0;
    a = 0;
    b = 0;
    c = 0;
    switch (D_L39_001FD968_006DCC00.mode) {
    case 0:
        d = D_L39_001FD968_006DCC00.unk_1A0[cur];
        if (0.0f < d) {
            s->unk_B0 += (s32)(D_L39_001FD968_006DCC00.unk_180[p] * 100.0f / d);
        }
        s->unk_B4 += D_L39_001FD968_006DCC00.unk_160[p];
        n = 0x2E;
        mp_skill_ratio_us(s, 0x4D, 0x2C, n);
        i1 = 0x29;
        i2 = 0x2A;
        mp_skill_ratio_us(s, 0x4C, 0x2D, n);
        a = 0x26;
        b = 0x27;
        c = 0x28;
        i3 = 0x2B;
        i4 = 0x42;
        j1 = 0x4A;
        j2 = 0x4B;
        j3 = 0x4E;
        k = 0x11;
        break;
    case 2:
        n = 0x35;
        a = 0x2F;
        b = 0x30;
        c = 0x31;
        i2 = 0x33;
        i1 = 0x32;
        i3 = 0x34;
        i4 = 0x44;
        j1 = 0x56;
        j2 = 0x57;
        j3 = 0x58;
        k = 0x12;
        break;
    case 1:
        d = D_L39_001FD968_006DCC00.unk_1A0[cur];
        if (0.0f < d) {
            s->unk_F0 += (s32)(D_L39_001FD968_006DCC00.unk_180[p] * 100.0f / d);
        }
        s->unk_F4 += D_L39_001FD968_006DCC00.unk_160[p];
        s->unk_F8 += D_L39_001FD968_006DCC00.unk_170[p];
        s->unk_FC += D_L39_001FD968_006DCC00.unk_178[p];
        i1 = 0x39;
        n = 0x40;
        i2 = 0x3A;
        i3 = 0x3B;
        i4 = 0x43;
        j1 = 0x4F;
        j2 = 0x50;
        j3 = 0x55;
        k = 0x13;
        mp_skill_ratio_us(s, 0x52, 0x3C, 0x40);
        mp_skill_ratio_us(s, 0x51, 0x3D, 0x40);
        mp_skill_ratio_us(s, 0x53, 0x3E, 0x40);
        mp_skill_ratio_us(s, 0x54, 0x3F, 0x40);
        a = 0x36;
        b = 0x37;
        c = 0x38;
        break;
    }
    ((s32 *)s)[a] += win;
    ((s32 *)s)[b] += lose;
    mp_skill_paired_ratio_us(s, c, a, b);
    ((s32 *)s)[i1] += D_L39_001FD968_006DCC00.hit[p][0];
    ((s32 *)s)[i2] += D_L39_001FD968_006DCC00.hit[p][1];
    mp_skill_paired_ratio_us(s, i3, i1, i2);
    ((s32 *)s)[i4] += D_L39_001FD968_006DCC00.unk_1B8[p];
    mp_skill_ratio_us(s, j1, i1, n);
    mp_skill_ratio_us(s, j2, i2, n);
    mp_skill_ratio_us(s, j3, i4, n);
    ((s32 *)s)[n]++;
    x = (f32)((s32 *)s)[n];
    if (x < net_rating_settings_us[0xEC / 4]) {
        if (net_rating_settings_us[0xF0 / 4] < x) {
            ((s32 *)s)[k] = (s32)lerp_us(0.0f, f * 100.0f,
                                      (x - net_rating_settings_us[0xF0 / 4]) / (net_rating_settings_us[0xEC / 4] - net_rating_settings_us[0xF0 / 4]));
        } else {
            ((s32 *)s)[k] = 0;
        }
    } else {
        ((s32 *)s)[k] = (s32)(f * 100.0f);
    }
    s->unk_04 = (s32)((f32)(s->unk_44 + s->unk_4C + s->unk_48) / 3.0f);
    for (i = 0; i < 100; i++) {
        if (i != 0 && i != 12 && i != 65 && ((s32 *)s)[i] < 0) {
            ((s32 *)s)[i] = 0;
        }
    }
}
/* localdecomp:end func_L39_006DCC00 */
