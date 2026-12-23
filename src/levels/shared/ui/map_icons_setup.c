#include "common.h"

typedef struct {
    s16 id;
    s16 h2;
    u16 flags;
    u8 pad6[4];
    s16 hA;
    u8 padC[0x18 - 0xC];
    f32 x;
    f32 y;
    f32 z;
    s32 w24;
} E_00438028;

typedef struct {
    u8 pad0[0x20];
    E_00438028 *ents;
    u8 pad24[0x1A8 - 0x24];
    s32 a1A8[61];
    s32 a29C[1];
} M_00438028;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 flag;
    u8 pad[3];
} T_00438028;

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    u8 pad18[0xF8 - 0x18];
    f32 z;
} U_00438028;

typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    f32 z;
} G_00438028;

extern M_00438028 D_L01_001F3FA0_00438028;
extern s32 D_001D545C;
extern u8 D_001D5570[];
extern s32 D_L01_002E9AE0[];
extern G_00438028 D_001A4BE0;
extern T_00438028 D_00143230[];
extern u8 D_0014323C[];
extern U_00438028 *D_L01_001EFE20_00438028[];
typedef struct {
    u8 *p;
} P_001DFF38;
extern P_001DFF38 D_L01_001DFF38;
extern u8 D_L01_001D7B6C;
__asm__(".extern D_L01_001D7B6C, 1");
extern u8 D_L01_001D7B78;
__asm__(".extern D_L01_001D7B78, 1");
extern f32 D_L01_001D76E0;
__asm__(".extern D_L01_001D76E0, 4");
extern f32 D_L01_001D76E4;
__asm__(".extern D_L01_001D76E4, 4");
extern f32 D_L01_001D76E8;
__asm__(".extern D_L01_001D76E8, 4");
extern f32 D_L01_001D76EC;
__asm__(".extern D_L01_001D76EC, 4");
extern f32 D_L01_001D76F0;
__asm__(".extern D_L01_001D76F0, 4");
extern f32 D_L01_001D76F4;
__asm__(".extern D_L01_001D76F4, 4");
extern f32 D_L01_001D76F8;
__asm__(".extern D_L01_001D76F8, 4");
extern f32 D_L01_001D76FC;
__asm__(".extern D_L01_001D76FC, 4");
extern f32 D_L01_001D7700;
__asm__(".extern D_L01_001D7700, 4");
extern f32 D_L01_001D7704;
__asm__(".extern D_L01_001D7704, 4");
extern f32 D_L01_001D7708;
__asm__(".extern D_L01_001D7708, 4");
extern f32 D_L01_001D770C;
__asm__(".extern D_L01_001D770C, 4");
extern f32 D_L01_001D7710;
__asm__(".extern D_L01_001D7710, 4");
extern f32 D_L01_001D7714;
__asm__(".extern D_L01_001D7714, 4");
extern f32 D_L01_001D7718;
__asm__(".extern D_L01_001D7718, 4");
extern f32 D_L01_001D771C;
__asm__(".extern D_L01_001D771C, 4");
extern f32 D_L01_001D7720;
__asm__(".extern D_L01_001D7720, 4");
extern f32 D_L01_001D7724;
__asm__(".extern D_L01_001D7724, 4");
extern f32 D_L01_001D7728;
__asm__(".extern D_L01_001D7728, 4");
extern f32 D_L01_001D772C;
__asm__(".extern D_L01_001D772C, 4");
extern f32 D_L01_001D7730;
__asm__(".extern D_L01_001D7730, 4");
extern f32 D_L01_001D7734;
__asm__(".extern D_L01_001D7734, 4");
extern f32 D_L01_001D7738;
__asm__(".extern D_L01_001D7738, 4");
extern f32 D_L01_001D773C;
__asm__(".extern D_L01_001D773C, 4");
extern f32 D_L01_001D7740;
__asm__(".extern D_L01_001D7740, 4");
extern f32 D_L01_001D7744;
__asm__(".extern D_L01_001D7744, 4");
extern f32 D_L01_001D7748;
__asm__(".extern D_L01_001D7748, 4");
extern f32 D_L01_001D774C;
__asm__(".extern D_L01_001D774C, 4");
extern f32 D_L01_001D7750;
__asm__(".extern D_L01_001D7750, 4");
extern f32 D_L01_001D7754;
__asm__(".extern D_L01_001D7754, 4");
extern f32 D_L01_001D7758;
__asm__(".extern D_L01_001D7758, 4");
extern f32 D_L01_001D775C;
__asm__(".extern D_L01_001D775C, 4");
extern f32 D_L01_001D7760;
__asm__(".extern D_L01_001D7760, 4");
extern f32 D_L01_001D7764;
__asm__(".extern D_L01_001D7764, 4");
extern f32 D_L01_001D7768;
__asm__(".extern D_L01_001D7768, 4");
extern f32 D_L01_001D776C;
__asm__(".extern D_L01_001D776C, 4");
extern f32 D_L01_001D7770;
__asm__(".extern D_L01_001D7770, 4");
extern f32 D_L01_001D7774;
__asm__(".extern D_L01_001D7774, 4");
extern f32 D_L01_001D7780;
__asm__(".extern D_L01_001D7780, 4");
extern f32 D_L01_001D7784;
__asm__(".extern D_L01_001D7784, 4");
extern f32 D_L01_001D7788;
__asm__(".extern D_L01_001D7788, 4");
extern f32 D_L01_001D778C;
__asm__(".extern D_L01_001D778C, 4");
extern f32 D_L01_001D7798;
__asm__(".extern D_L01_001D7798, 4");
extern f32 D_L01_001D779C;
__asm__(".extern D_L01_001D779C, 4");
extern f32 D_L01_001D77A0;
__asm__(".extern D_L01_001D77A0, 4");
extern f32 D_L01_001D77A4;
__asm__(".extern D_L01_001D77A4, 4");
extern f32 D_L01_001D77A8;
__asm__(".extern D_L01_001D77A8, 4");
extern f32 D_L01_001D77AC;
__asm__(".extern D_L01_001D77AC, 4");
extern f32 D_L01_001D77B0;
__asm__(".extern D_L01_001D77B0, 4");
extern f32 D_L01_001D77B4;
__asm__(".extern D_L01_001D77B4, 4");
extern f32 D_L01_001D77B8;
__asm__(".extern D_L01_001D77B8, 4");
extern f32 D_L01_001D77BC;
__asm__(".extern D_L01_001D77BC, 4");
extern f32 D_L01_001D77C0;
__asm__(".extern D_L01_001D77C0, 4");
extern f32 D_L01_001D77C4;
__asm__(".extern D_L01_001D77C4, 4");
extern f32 D_L01_001D77C8;
__asm__(".extern D_L01_001D77C8, 4");
extern f32 D_L01_001D77CC;
__asm__(".extern D_L01_001D77CC, 4");
extern f32 D_L01_001D77D0;
__asm__(".extern D_L01_001D77D0, 4");
extern f32 D_L01_001D77D4;
__asm__(".extern D_L01_001D77D4, 4");
extern f32 D_L01_001D77D8;
__asm__(".extern D_L01_001D77D8, 4");
extern f32 D_L01_001D77DC;
__asm__(".extern D_L01_001D77DC, 4");
extern f32 D_L01_001D77E0;
__asm__(".extern D_L01_001D77E0, 4");
extern f32 D_L01_001D77E4;
__asm__(".extern D_L01_001D77E4, 4");
extern f32 D_L01_001D77E8;
__asm__(".extern D_L01_001D77E8, 4");
extern f32 D_L01_001D77EC;
__asm__(".extern D_L01_001D77EC, 4");
extern f32 D_L01_001D77F0;
__asm__(".extern D_L01_001D77F0, 4");
extern f32 D_L01_001D77F4;
__asm__(".extern D_L01_001D77F4, 4");
extern f32 D_L01_001D77F8;
__asm__(".extern D_L01_001D77F8, 4");
extern f32 D_L01_001D77FC;
__asm__(".extern D_L01_001D77FC, 4");
extern f32 D_L01_001D7800;
__asm__(".extern D_L01_001D7800, 4");
extern f32 D_L01_001D7804;
__asm__(".extern D_L01_001D7804, 4");
extern f32 D_L01_001D7808;
__asm__(".extern D_L01_001D7808, 4");
extern f32 D_L01_001D780C;
__asm__(".extern D_L01_001D780C, 4");
extern f32 D_L01_001D7810;
__asm__(".extern D_L01_001D7810, 4");
extern f32 D_L01_001D7814;
extern f32 D_L01_001D7818;
__asm__(".extern D_L01_001D7818, 4");
extern f32 D_L01_001D781C;
__asm__(".extern D_L01_001D781C, 4");
extern f32 D_L01_001D7B70;
__asm__(".extern D_L01_001D7B70, 4");
extern f32 D_L01_001D7B74;
__asm__(".extern D_L01_001D7B74, 4");
extern f32 D_L01_001D8170;
__asm__(".extern D_L01_001D8170, 4");
extern f32 D_L01_001D8174;
__asm__(".extern D_L01_001D8174, 4");

extern void func_L01_004316B0(f32 *a, f32 *b, s32 idx, s32 m, f32 x, f32 y);

/* localdecomp:start func_L01_00438028 */
/* Sets up level `level`'s map icons: picks its icon list, centers the view on the hero when
   `center` is set and this is the current level, then places every icon (fixed spots for the
   negative ids, otherwise the matching moby's position) and marks which are shown. */
void func_L01_00438028(s32 level, s32 center) {
    E_00438028 *icon;
    E_00438028 *shown_icon;
    s32 i;
    s32 j;
    f32 hero_pos[2];
    s32 flags;

    if (level < 61 && D_001D5570[level] != 0) {
        D_L01_001F3FA0_00438028.ents = (E_00438028 *)D_L01_002E9AE0[level];
    } else {
        D_L01_001F3FA0_00438028.ents = 0;
    }
    if (D_001A4BE0.z != 0.0f && level == D_001D545C && center != 0) {
        func_L01_004316B0(&hero_pos[0], &hero_pos[1], level, -1, D_001A4BE0.x, D_001A4BE0.y);
        if (D_L01_001D7B6C != 0) {
            hero_pos[0] = D_L01_001D7B70;
            hero_pos[1] = D_L01_001D7B74;
        }
        D_L01_001F3FA0_00438028.a1A8[level] = (s32)(hero_pos[0] * 4096.0f) << 16;
        D_L01_001F3FA0_00438028.a29C[level] = (s32)(hero_pos[1] * 4096.0f) << 16;
    } else if (D_L01_001F3FA0_00438028.a1A8[level] == 0) {
        D_L01_001F3FA0_00438028.a1A8[level] = 0x8000000;
        D_L01_001F3FA0_00438028.a29C[level] = 0x8000000;
    }
    if (D_L01_001F3FA0_00438028.ents != 0) {
        if (!(D_L01_001F3FA0_00438028.ents[0].flags & 4)) {
            i = 0;
            do {
                icon = &D_L01_001F3FA0_00438028.ents[i];
                if (D_L01_001D7B78 != 0) {
                    icon->x = D_L01_001D7818;
                    icon->y = D_L01_001D781C;
                }
                else if (icon->id == -1000) { icon->x = D_L01_001D76E0; icon->y = D_L01_001D76E4; }
                else if (icon->id == -999) { icon->x = D_L01_001D76E8; icon->y = D_L01_001D76EC; }
                else if (icon->id == -998) { icon->x = D_L01_001D76F0; icon->y = D_L01_001D76F4; }
                else if (icon->id == -997) { icon->x = D_L01_001D76F8; icon->y = D_L01_001D76FC; }
                else if (icon->id == -996) { icon->x = D_L01_001D7700; icon->y = D_L01_001D7704; }
                else if (icon->id == -995) { icon->x = D_L01_001D7708; icon->y = D_L01_001D770C; }
                else if (icon->id == -994) { icon->x = D_L01_001D7710; icon->y = D_L01_001D7714; }
                else if (icon->id == -993) { icon->x = D_L01_001D7718; icon->y = D_L01_001D771C; }
                else if (icon->id == -992) { icon->x = D_L01_001D7720; icon->y = D_L01_001D7724; }
                else if (icon->id == -991) { icon->x = D_L01_001D7728; icon->y = D_L01_001D772C; }
                else if (icon->id == -990) { icon->x = D_L01_001D7730; icon->y = D_L01_001D7734; }
                else if (icon->id == -989) { icon->x = D_L01_001D7738; icon->y = D_L01_001D773C; }
                else if (icon->id == -988) { icon->x = D_L01_001D7740; icon->y = D_L01_001D7744; }
                else if (icon->id == -987) { icon->x = D_L01_001D7748; icon->y = D_L01_001D774C; }
                else if (icon->id == -986) { icon->x = D_L01_001D7750; icon->y = D_L01_001D7754; }
                else if (icon->id == -985) { icon->x = D_L01_001D7758; icon->y = D_L01_001D775C; }
                else if (icon->id == -984) { icon->x = D_L01_001D7760; icon->y = D_L01_001D7764; }
                else if (icon->id == -983) { icon->x = D_L01_001D7768; icon->y = D_L01_001D776C; }
                else if (icon->id == -982) { icon->x = D_L01_001D7770; icon->y = D_L01_001D7774; }
                else if (icon->id == -980) { icon->x = D_L01_001D7780; icon->y = D_L01_001D7784; }
                else if (icon->id == -979) { icon->x = D_L01_001D7788; icon->y = D_L01_001D778C; }
                else if (icon->id == -977) { icon->x = D_L01_001D7798; icon->y = D_L01_001D779C; }
                else if (icon->id == -976) { icon->x = D_L01_001D77A0; icon->y = D_L01_001D77A4; }
                else if (icon->id == -975) { icon->x = 0.31f; icon->y = 0.185f; }
                else if (icon->id == -974) { icon->x = 0.19f; icon->y = 0.21f; }
                else if (icon->id == -972) { icon->x = 0.765f; icon->y = 0.89f; }
                else if (icon->id == -973) { icon->x = 0.46f; icon->y = 0.145f; }
                else if (icon->id == -971) { icon->x = 0.54f; icon->y = 0.76f; }
                else if (icon->id == -970) { icon->x = 0.747f; icon->y = 0.04f; }
                else if (icon->id == -969) { icon->x = 0.747f; icon->y = 0.95f; }
                else if (icon->id == -968) { icon->x = 0.465f; icon->y = 0.71f; }
                else if (icon->id == -967) { icon->x = 0.61f; icon->y = 0.65f; }
                else if (icon->id == -966) { icon->x = 0.118f; icon->y = 0.62f; }
                else if (icon->id == -965) { icon->x = D_L01_001D77A8; icon->y = D_L01_001D77AC; }
                else if (icon->id == -964) { icon->x = D_L01_001D77B0; icon->y = D_L01_001D77B4; }
                else if (icon->id == -963) { icon->x = D_L01_001D77B8; icon->y = D_L01_001D77BC; }
                else if (icon->id == -962) { icon->x = 0.485f; icon->y = 0.582f; }
                else if (icon->id == -961) { icon->x = 0.785f; icon->y = 0.145f; }
                else if (icon->id == -960) { icon->x = 0.46f; icon->y = 0.145f; }
                else if (icon->id == -959) { icon->x = 0.0925f; icon->y = 0.575f; }
                else if (icon->id == -958) { icon->x = 0.7f; icon->y = 0.053f; }
                else if (icon->id == -957) { icon->x = 0.68f; icon->y = 0.135f; }
                else if (icon->id == -936) { icon->x = 0.865f; icon->y = 0.603f; }
                else if (icon->id == -935) { icon->x = 0.05f; icon->y = 0.56f; }
                else if (icon->id == -956) { icon->x = 0.55f; icon->y = 0.77f; }
                else if (icon->id == -955) { icon->x = 0.61f; icon->y = 0.74f; }
                else if (icon->id == -954) { icon->x = D_L01_001D77C0; icon->y = D_L01_001D77C4; }
                else if (icon->id == -953) { icon->x = D_L01_001D77C8; icon->y = D_L01_001D77CC; }
                else if (icon->id == -952) { icon->x = 0.44f; icon->y = 0.266f; }
                else if (icon->id == -951) { icon->x = 0.63f; icon->y = 0.266f; }
                else if (icon->id == -950) { icon->x = D_L01_001D77D0; icon->y = D_L01_001D77D4; }
                else if (icon->id == -940) { icon->x = D_L01_001D77F8; icon->y = D_L01_001D77FC; }
                else if (icon->id == -937) { icon->x = D_L01_001D7808; icon->y = D_L01_001D780C; }
                else if (icon->id == -938) { icon->x = D_L01_001D7810; icon->y = D_L01_001D7814; }
                else if (icon->id == -949) { icon->x = 0.62f; icon->y = 0.34f; }
                else if (icon->id == -948) { icon->x = 0.92f; icon->y = 0.08f; }
                else if (icon->id == -947) { icon->x = 0.89f; icon->y = 0.96f; }
                else if (icon->id == -946) { icon->x = D_L01_001D77D8; icon->y = D_L01_001D77DC; }
                else if (icon->id == -944) { icon->x = 0.5f; icon->y = 0.0655f; }
                else if (icon->id == -943) { icon->x = D_L01_001D77F0; icon->y = D_L01_001D77F4; }
                else if (icon->id == -942) { icon->x = D_L01_001D77E0; icon->y = D_L01_001D77E4; }
                else if (icon->id == -941) { icon->x = D_L01_001D77E8; icon->y = D_L01_001D77EC; }
                else if (icon->id == -939) { icon->x = D_L01_001D7800; icon->y = D_L01_001D7804; }
                else if (icon->id == -945) { icon->x = 0.712f; icon->y = 0.13f; }
                else {
                        if (level == D_001D545C) {
                            U_00438028 *u = D_L01_001EFE20_00438028[icon->id];
                            if (u != 0) {
                                func_L01_004316B0(&D_L01_001F3FA0_00438028.ents[i].x, &D_L01_001F3FA0_00438028.ents[i].y, level, -1, u->x, u->y);
                                D_L01_001F3FA0_00438028.ents[i].z = D_L01_001EFE20_00438028[icon->id]->z;
                            }
                        } else {
                            func_L01_004316B0(&D_L01_001F3FA0_00438028.ents[i].x, &D_L01_001F3FA0_00438028.ents[i].y, level, -1, D_00143230[icon->id].x, D_00143230[icon->id].y);
                            D_L01_001F3FA0_00438028.ents[i].z = D_00143230[icon->id].z;
                        }
                    }
                i++;
            } while (!(D_L01_001F3FA0_00438028.ents[i].flags & 4));
        }
        {
            for (j = 0; !(D_L01_001F3FA0_00438028.ents[j].flags & 4); j++) {
                shown_icon = &D_L01_001F3FA0_00438028.ents[j];
                shown_icon->w24 = 0;
                flags = shown_icon->flags;
                shown_icon->flags = flags & ~0x10;
                if (shown_icon->h2 == -1) {
                    shown_icon->w24 = 1;
                } else {
                    shown_icon->w24 = *(s16 *)(D_L01_001DFF38.p + shown_icon->h2 * 0x30 + 0x2C) == 1;
                }
                if (shown_icon->flags & 0x1000) {
                    if ((D_0014323C[shown_icon->id * 16] ^ 1) & 1) {
                        shown_icon->w24 = 0;
                    }
                }
                if (D_L01_001F3FA0_00438028.ents[j].hA != 0) {
                    D_L01_001F3FA0_00438028.ents[j].flags |= 0x10;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00438028 */
