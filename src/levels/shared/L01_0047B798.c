#include "common.h"

typedef struct {
    s32 v[3];
} Ids3;
typedef struct { u8 b[16]; } V16_3DF9E0;

/* localdecomp:start func_L01_0047B798 */
extern Ids3 D_L01_001D80D8;
extern void func_L01_00517190(s32 a0, s32 a1);
extern void func_L01_00516AA0(s32 a0, s32 a1, s32 a2);
/* Sets the sprite of weapon HUD icon slot a1 (0-2) and hides the element when the sprite is 0. */
void func_L01_0047B798(s32 sprite, s32 slot) {
    Ids3 ids;
    ids = D_L01_001D80D8;
    func_L01_00517190(ids.v[slot], sprite);
    if (sprite == 0) {
        func_L01_00516AA0(ids.v[slot], 1, 0);
    } else {
        func_L01_00516AA0(ids.v[slot], 1, 1);
    }
}
/* localdecomp:end func_L01_0047B798 */

/* localdecomp:start func_L01_0047B820 */
__asm__(".extern D_L01_001D80E4, 4");
extern f32 D_L01_001D80E4;
extern char D_L01_001E0500[] __attribute__((section(".sdata")));
extern char D_L01_001D80E8[];
extern char D_L01_001D80F0[];
extern char D_L01_001D80F8[];
extern s32 func_0011B2E8(char *, char *, ...);

void func_L01_0047B820(s32 ammo, s32 max_ammo) {
    if (max_ammo == 0) {
        if (ammo == 0) {
            func_0011B2E8(D_L01_001E0500, D_L01_001D80E8);
        } else {
            func_0011B2E8(D_L01_001E0500, D_L01_001D80F0, ammo);
        }
        D_L01_001D80E4 = 0.0f;
        return;
    }
    if ((f32)ammo < (f32)max_ammo * 0.15f) {
        D_L01_001D80E4 = D_L01_001D80E4 + 0.060000002f;
        if (2.0f <= D_L01_001D80E4) {
            D_L01_001D80E4 = D_L01_001D80E4 - 2.0f;
        }
    } else {
        if (1.0f < D_L01_001D80E4) {
            D_L01_001D80E4 = 2.0f - D_L01_001D80E4;
        }
        D_L01_001D80E4 = D_L01_001D80E4 * 0.94f;
    }
    func_0011B2E8(D_L01_001E0500, D_L01_001D80F8, ammo, max_ammo);
}
/* localdecomp:end func_L01_0047B820 */

/* localdecomp:start func_L01_0047B948 */
__asm__(".extern D_L01_001D80CD, 1");
extern u8 D_L01_001D80CD;
extern void func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_0047C368(s32);
extern s32 func_L01_00516010(s32);
/* If the weapon HUD is built, hides its container and moves its screen from state 1 to 2.
   Returns whether it did. */
s32 func_L01_0047B948(void) {
    if (D_L01_001D80CD != 0) {
        func_L01_00516AA0(0x20000, 1, 0);
        return func_L01_00516010(func_L01_0047C368(0));
    }
    return 0;
}
/* localdecomp:end func_L01_0047B948 */

/* localdecomp:start func_L01_0047B990 */
s32 func_L01_0047C368(s32);
s32 func_L01_00516050(s32);

/* Moves the weapon HUD screen from state 2 back to 1. */
void func_L01_0047B990(void) {
    func_L01_00516050(func_L01_0047C368(0));
}
/* localdecomp:end func_L01_0047B990 */

/* localdecomp:start func_L01_0047B9B8 */
typedef struct {
    s32 v[10];
} Ids10_0047B9B8;
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x66];
    s32 f68;
    u8 pad6C[0xF0 - 0x6C];
} Ent_0047B9B8;
extern u8 D_001425C0[];
extern s32 D_00142DE0[];
extern Ent_0047B9B8 D_L01_002C5600[];
__asm__(".extern D_L01_001D80D0, 4");
extern f32 D_L01_001D80D0;
extern Ids10_0047B9B8 D_L01_001D8148;
extern s32 func_L01_00418DE0(s32, s32);
extern void func_L01_00478450(s32, s32, s32, f32, f32);
extern s32 func_L01_00516FD8(s32, s32);
extern void func_L01_00516D60(s32, s32);

/* Updates the weapon HUD's XP bar and level label for an item: the XP gathered within the
   current level, or full at the last one. Items whose row starts with 0 get an empty bar and no
   label. */
void func_L01_0047B9B8(s32 item) {
    Ids10_0047B9B8 labels;
    s32 previous_total;
    s32 level;
    u8 *item_row;
    Ent_0047B9B8 *row;
    Ent_0047B9B8 *current_row;

    item_row = D_001425C0 + item;
    row = D_L01_002C5600 + *item_row;
    if (row->b0 != 0) {
        level = row->b1;
        if (row->f68 > 0) {
            previous_total = 0;
            if (level != 0) {
                func_L01_00418DE0(item, level - 1);
                previous_total = D_L01_002C5600[*item_row].f68;
                func_L01_00418DE0(item, level);
            }
            current_row = D_L01_002C5600 + *item_row;
            func_L01_00478450(0x20007, (D_00142DE0[item] >> 5) - previous_total, current_row->f68 - previous_total, D_L01_001D80D0, 0.009f);
        } else {
            func_L01_00478450(0x20007, 1, 1, D_L01_001D80D0, 0.009f);
        }
        labels = D_L01_001D8148;
        func_L01_00516FD8(0x2000B, labels.v[level]);
        func_L01_00516D60(0x2000B, 1);
    } else {
        func_L01_00478450(0x20007, 0, 1, D_L01_001D80D0, 0.009f);
        func_L01_00516D60(0x2000B, 0);
    }
}
/* localdecomp:end func_L01_0047B9B8 */

/* localdecomp:start func_L01_0047BB98 */
extern void func_L01_005169C8(s32, f32);

/* Sets the frame of the weapon HUD's two background models to 0.07. */
void func_L01_0047BB98(void) {
    func_L01_005169C8(0x20001, 0.07f);
    func_L01_005169C8(0x20002, 0.07f);
}
/* localdecomp:end func_L01_0047BB98 */

/* localdecomp:start func_L01_0047BBE0 */
__asm__(".extern D_L01_001D80CD, 1");
__asm__(".extern D_L01_001D8170, 4");
__asm__(".extern D_L01_001D8174, 4");
__asm__(".extern D_L01_001DC1B0, 4");
extern u8 D_L01_001D80CD;
extern f32 D_L01_001D8170;
extern f32 D_L01_001D8174;
extern s32 D_L01_001DC1B0;
extern s32 D_L01_001E15E0[];
extern char D_L01_001E0500[] __attribute__((section(".sdata")));
typedef struct Obj_0047BBE0 Obj_0047BBE0;
typedef struct { u8 pad[16]; s32 (*test)(Obj_0047BBE0 *, s32); } Vt_0047BBE0;
struct Obj_0047BBE0 { u8 pad[8]; Vt_0047BBE0 *vt; u8 padC[0x3E]; s16 f4A; };
extern void func_L01_0047B798(s32, s32);
extern void func_L01_00516468_0047BBE0(s32);
extern void func_0038CB78(void *, s32, s32);
extern s32 func_003B5060(s32);
extern s32 func_003E5090(s32);
extern s32 func_003E51F8(s32);
extern s32 func_003E5360(s32);
extern void func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern void func_003E7AC8(s32, s32);
extern s32 func_00392A18(void);
extern void func_L01_00517448(s32, s32, s32);
extern void func_L01_00516470(s32, f32, f32);
extern void func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
extern void func_L01_005169C8(s32, f32);
extern s32 func_L01_00516FD8(s32, s32);
extern void func_L01_00516B90(s32, s32, s32);
extern void func_L01_00516AA0(s32, s32, s32);
extern s32 *func_003E6C08(void);
extern void *func_003E6DE8(s32 *);
extern Obj_0047BBE0 *func_003E6378(void *, s32);
extern void func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern void func_003E8630(s32, s32);
extern void func_003E8348(s32, s32);
extern s32 func_003E6FF0(s32, s32);

/* Start callback of the weapon HUD screen: creates its models, sprites and texts, places, sizes
   and colors them, clears the three weapon icons and adds everything to container 0x20000 in
   root slot 6. */
void func_L01_0047BBE0(s32 screen) {
    f32 x0 = 0.074f;
    f32 x1 = 0.412f;
    f32 y1;
    f32 x2, y2, one, x3, y3;
    s32 *manager;
    Obj_0047BBE0 *element;
    Obj_0047BBE0 *sprite;

    D_L01_001D80CD = 1;
    func_L01_00516468_0047BBE0(1);
    func_0038CB78(D_L01_001E0500, 0, 0x18);
    y1 = 0.422f;
    x2 = 0.8f;
    func_003B5060(0x20000);
    y2 = 0.78f;
    one = 1.0f;
    x3 = 0.040599998f;
    func_003E5090(0x20001);
    y3 = 0.04996923f;
    func_003E5090(0x20002);
    func_003E5090(0x20008);
    func_003E5090(0x20009);
    func_003E51F8(0x20004);
    func_003E51F8(0x20005);
    func_003E51F8(0x20006);
    func_003E5360(0x20003);
    func_003E5090(0x20007);
    func_003E8FE8(0x2000B, 0, 0x8066CCFF, 0.28f, 0.123f, 0.75f, 0.75f);
    func_003E7AC8(0x2000B, 1);
    func_L01_00517448(0x20002, func_00392A18(), 0x1F);
    func_L01_00517448(0x20001, func_00392A18(), 0x20);
    func_L01_00517448(0x20007, func_00392A18(), 0x6F);
    func_L01_00517448(0x20008, func_00392A18(), 0x4E);
    func_L01_00517448(0x20009, func_00392A18(), 0x4F);
    func_L01_00516470(0x20004, 0.0745f, 0.086666f);
    func_L01_00516470(0x20005, x0, 0.189f);
    func_L01_00516470(0x20006, x0, 0.258f);
    func_L01_00516470(0x20009, x1, y1);
    func_L01_00516470(0x20008, x1, y1);
    func_L01_00516470(0x20003, D_L01_001D8170, D_L01_001D8174);
    func_L01_00516470(0x20007, 0.4940f, 0.495f);
    func_L01_00517538(0x20009, x2, y2);
    func_L01_00517538(0x20008, x2, y2);
    func_L01_00517538(0x20001, one, one);
    func_L01_00517538(0x20002, one, one);
    func_L01_00517538(0x20004, 0.057749998f, 0.07107692f);
    func_L01_00517538(0x20005, x3, y3);
    func_L01_00517538(0x20006, x3, y3);
    func_L01_00517538(0x20003, one, one);
    func_L01_005170B8(0x20001, 0x331465B7);
    func_L01_005170B8(0x20002, 0x332299DE);
    func_L01_005170B8(0x20004, 0x706EC8FF);
    func_L01_005170B8(0x20003, 0x7075D5FF);
    func_L01_005170B8(0x20007, 0x706EC8FF);
    func_L01_005170B8(0x20009, 0x331465B7);
    func_L01_005170B8(0x20008, 0x332299DE);
    func_L01_005170B8(0x20005, 0x506EC8FF);
    func_L01_005170B8(0x20006, 0x306EC8FF);
    func_L01_005169C8(0x20007, 0.0f);
    func_L01_00516FD8(0x20003, (s32)D_L01_001E0500);
    func_L01_00516B90(0x20003, 3, 1);
    func_L01_00516AA0(0x20003, 0x40, 1);
    func_L01_0047B798(0, 0);
    func_L01_0047B798(0, 1);
    func_L01_0047B798(0, 2);
    manager = D_L01_001E15E0;
    if (manager[1] == 0) {
        manager = func_003E6C08();
    }
    element = func_003E6378(func_003E6DE8(manager), 0x20004);
    sprite = (element != 0 && element->vt->test(element, D_L01_001DC1B0)) ? element : 0;
    sprite->f4A = 0;
    func_003E9138(0x2000A, 0x332299DE, 0, 0.074f, 0.224f, 0.05f, 0.005f);
    func_003E8630(0x20000, 0x20001);
    func_003E8630(0x20000, 0x20002);
    func_003E8630(0x20000, 0x20009);
    func_003E8630(0x20000, 0x20008);
    func_003E8630(0x20000, 0x2000A);
    func_003E8630(0x20000, 0x20004);
    func_003E8630(0x20000, 0x20005);
    func_003E8630(0x20000, 0x20006);
    func_003E8630(0x20000, 0x20003);
    func_003E8630(0x20000, 0x20007);
    func_003E8630(0x20000, 0x2000B);
    func_003E8348(6, 0x20000);
    func_003E6FF0(screen, 1);
    func_L01_00516468_0047BBE0(0);
}
/* localdecomp:end func_L01_0047BBE0 */

/* localdecomp:start func_L01_0047C220 */
extern s32 func_L01_0047C368(s32);
extern s32 func_L01_00516000(s32);
extern void func_L01_00516AA0(s32, s32, s32);
__asm__(".extern D_L01_001D80C8, 4");
__asm__(".extern D_L01_001D80CC, 1");
extern s32 D_L01_001D80C8;
extern u8 D_L01_001D80CC;

/* If the weapon HUD screen is running, shows it for the given number of frames; 0 hides it. */
void func_L01_0047C220(s32 frames) {
    if (func_L01_00516000(func_L01_0047C368(0)) == 1) {
        D_L01_001D80C8 = frames;
        D_L01_001D80CC = 0;
        func_L01_00516AA0(0x20000, 1, frames != 0);
    }
}
/* localdecomp:end func_L01_0047C220 */

/* localdecomp:start func_L01_0047C278 */
__asm__(".extern D_L01_001D80C8, 4");
__asm__(".extern D_L01_001D80CC, 1");
__asm__(".extern D_L01_001D80E4, 4");
extern s32 D_L01_001D80C8;
extern u8 D_L01_001D80CC;
extern f32 D_L01_001D80E4;
extern f32 func_0038D098(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_005170B8(s32, s32);
extern void func_L01_00516AA0(s32, s32, s32);
extern void func_L01_0047BB98(void);


/* Per-frame update of the weapon HUD: while its timer runs, colors the ammo text by the low-ammo
   pulse and counts down; afterwards it hides the container. Then sets the backgrounds. */
void func_L01_0047C278(void) {
    f32 phase;
    f32 pulse;
    if (D_L01_001D80C8 != 0) {
        phase = D_L01_001D80E4;
        if (1.0f < phase) {
            pulse = 2.0f - phase;
        } else {
            pulse = phase;
        }
        pulse = func_0038D098(pulse * 3.1415927f);
        func_L01_005170B8(0x20003, func_0038DBD8(0x8066CCFF, 0x60202080, (1.0f - pulse) * 0.5f));
        D_L01_001D80C8--;
    } else {
        ((s32 (*)(s32, s32, s32))func_L01_00516AA0)(0x20000, 1, 0);
        D_L01_001D80CC = 1;
    }
    func_L01_0047BB98();
}
/* localdecomp:end func_L01_0047C278 */

/* localdecomp:start func_L01_0047C348 */
__asm__(".extern D_L01_001D80CD, 1");
extern u8 D_L01_001D80CD;
extern s32 func_L01_00517918();

/* Stop callback of the weapon HUD screen: marks it as not built and releases root slot 6. */
void func_L01_0047C348(void) {
    D_L01_001D80CD = 0;
    func_L01_00517918(6);
}
/* localdecomp:end func_L01_0047C348 */

/* localdecomp:start func_L01_0047C368 */
extern s32 func_L01_0047C368(s32);
extern void func_L01_0047C278();

extern void func_L01_0047BBE0(s32);
extern void func_L01_0047C348(void);
extern void func_L01_0047C278(void);
extern s32 func_003E6FA0(s32 *, s32, s32, s32, s32, s32);
__asm__(".extern D_L01_001E0498, 4");
__asm__(".extern D_L01_001E04B8, 4");
__asm__(".extern D_L01_001E04D8, 4");
__asm__(".extern D_L01_001E04F8, 4");
__asm__(".extern D_L01_001E0480, 8");
__asm__(".extern D_L01_001E04A0, 8");
__asm__(".extern D_L01_001E04C0, 8");
__asm__(".extern D_L01_001E04E0, 8");
extern s32 D_L01_001E0498;
extern s32 D_L01_001E04B8;
extern s32 D_L01_001E04D8;
extern s32 D_L01_001E04F8;
extern s32 D_L01_001E0480[2];
extern s32 D_L01_001E04A0[2];
extern s32 D_L01_001E04C0[2];
extern s32 D_L01_001E04E0[2];
extern V16_3DF9E0 D_L01_001D8178[];
/* Returns the weapon HUD screen record for index idx, constructing the four records with their
   start, stop and update callbacks on first use. */
s32 func_L01_0047C368(s32 index) {
    V16_3DF9E0 screens;
    if (D_L01_001E0498 == 0) {
        func_003E6FA0(D_L01_001E0480, (s32)func_L01_0047BBE0, (s32)func_L01_0047C348, (s32)func_L01_0047C278, 0, 0);
        D_L01_001E0498 = 1;
    }
    if (D_L01_001E04B8 == 0) {
        func_003E6FA0(D_L01_001E04A0, (s32)func_L01_0047BBE0, (s32)func_L01_0047C348, (s32)func_L01_0047C278, 0, 0);
        D_L01_001E04B8 = 1;
    }
    if (D_L01_001E04D8 == 0) {
        func_003E6FA0(D_L01_001E04C0, (s32)func_L01_0047BBE0, (s32)func_L01_0047C348, (s32)func_L01_0047C278, 0, 0);
        D_L01_001E04D8 = 1;
    }
    if (D_L01_001E04F8 == 0) {
        func_003E6FA0(D_L01_001E04E0, (s32)func_L01_0047BBE0, (s32)func_L01_0047C348, (s32)func_L01_0047C278, 0, 0);
        D_L01_001E04F8 = 1;
    }
    screens = D_L01_001D8178[0];
    return *(s32 *)(screens.b + (index << 2));
}
/* localdecomp:end func_L01_0047C368 */

/* localdecomp:start func_L01_0047C4A8 */
__asm__(".extern D_L01_001E0518, 8");
__asm__(".extern D_L01_001E0530, 4");
extern s32 func_003E6FA0(s32 *, s32, s32, s32, s32, s32);
extern void func_L01_0047C4F8_0047C4A8(void);
extern void func_L01_0047C518_0047C4A8(void);
extern void func_L01_0047C538_0047C4A8(void);
extern s32 D_L01_001E0518[2];
extern s32 D_L01_001E0530;
/* Returns the gauge HUD screen record, constructing it with its start, stop and update callbacks
   on first use. */
s32 *func_L01_0047C4A8(void) {
    if (D_L01_001E0530 == 0) {
        func_003E6FA0(D_L01_001E0518, (s32)func_L01_0047C4F8_0047C4A8, (s32)func_L01_0047C518_0047C4A8, (s32)func_L01_0047C538_0047C4A8, 0, 0);
        D_L01_001E0530 = 1;
    }
    return D_L01_001E0518;
}
/* localdecomp:end func_L01_0047C4A8 */

/* localdecomp:start func_L01_0047C4F8 */
extern void func_L01_0047C728_0047C4F8();

/* Start callback of the gauge screen: builds the gauges. */
void func_L01_0047C4F8(void) {
    func_L01_0047C728_0047C4F8();
}
/* localdecomp:end func_L01_0047C4F8 */

/* localdecomp:start func_L01_0047C518 */
extern void func_L01_0047C970_0047C518();

/* Stop callback of the gauge screen: releases its root slot. */
void func_L01_0047C518(void) {
    func_L01_0047C970_0047C518();
}
/* localdecomp:end func_L01_0047C518 */

/* localdecomp:start func_L01_0047C538 */
__asm__(".extern D_L01_001D8188_0047C538, 8");
__asm__(".extern D_L01_001D8198_0047C538, 8");
__asm__(".extern D_L01_001D81A8_0047C538, 8");
__asm__(".extern D_L01_001D81B8_0047C538, 4");
extern s32 D_L01_001D8188_0047C538[2];
extern s32 D_L01_001D8198_0047C538[2];
extern f32 D_L01_001D81A8_0047C538[2];
extern s32 D_L01_001D81B8_0047C538;
extern s32 func_0038CAD0(void *);
extern void func_L01_00516D60(s32, s32);
extern void func_L01_00517190(s32 a0, s32 a1);
extern s32 func_L01_005170B8(s32, s32);
extern void func_L01_005169C8(s32, f32);
extern void func_L01_00517F50(s32, s32, s32);

/* Per-frame update of the four gauges: each one whose timer has run out is hidden; the others
   fade in with the timer, set their model frame from the fraction and show their icon sprite
   unless its value is -1. */
void func_L01_0047C538(void) {
    s32 i;
    s32 element_id;
    s32 alpha;
    f32 fade;

    for (i = 0; i < 4; i++) {
        element_id = i * 5 + 0x550001;
        if (func_0038CAD0(&D_L01_001D8188_0047C538[i]) != 0) {
            func_L01_00516D60(element_id, 0);
            func_L01_00517190(element_id + 4, 0);
        } else {
            func_L01_00516D60(element_id, 1);
            fade = (f32)D_L01_001D8188_0047C538[i] / (f32)(D_L01_001D81B8_0047C538 - 1);
            alpha = (s32)(fade * 51.0f) << 24;
            func_L01_005170B8(element_id + 1, alpha | 0x1465B7);
            func_L01_005170B8(element_id + 2, alpha | 0x2299DE);
            func_L01_005170B8(element_id + 3, ((s32)(fade * 128.0f) << 24) | 0x66CCFF);
            func_L01_005169C8(element_id + 3, 1.0f - D_L01_001D81A8_0047C538[i]);
            if (D_L01_001D8198_0047C538[i] != -1) {
                func_L01_00516D60(element_id + 4, 1);
                func_L01_00517F50(element_id + 4, 0xED59, D_L01_001D8198_0047C538[i]);
                func_L01_005170B8(element_id + 4, ((s32)(fade * 112.0f) << 24) | 0x6EC8FF);
            } else {
                func_L01_00516D60(element_id + 4, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_0047C538 */

/* localdecomp:start func_L01_0047C728 */
__asm__(".extern D_L01_001D81BC, 4");
__asm__(".extern D_L01_001D81C0, 4");
__asm__(".extern D_L01_001D81C4, 4");
__asm__(".extern D_L01_001D81C8, 4");
extern f32 D_L01_001D81BC;
extern f32 D_L01_001D81C0;
extern f32 D_L01_001D81C4;
extern f32 D_L01_001D81C8;
extern void func_L01_00518D40_0047C728(s32);
extern void func_L01_0047C800(s32, f32, f32, f32);
extern void func_003E8630(s32, s32);
extern void func_003E8348(s32, s32);

/* Creates container 0x550000 with four gauges in two rows of mirrored pairs and puts it in root
   slot 12. */
void func_L01_0047C728(void) {
    s32 i;
    s32 element_id = 0x550001;
    func_L01_00518D40_0047C728(0x550000);
    for (i = 0; i < 4; i++) {
        f32 row = (f32)(i >> 1);
        f32 x = D_L01_001D81BC + row * D_L01_001D81C4;
        f32 y = D_L01_001D81C0 + row * D_L01_001D81C8;
        if (i & 1) {
            func_L01_0047C800(element_id, 1.0f - x, y, -1.0f);
        } else {
            func_L01_0047C800(element_id, x, y, 1.0f);
        }
        func_003E8630(0x550000, element_id);
        element_id += 5;
    }
    func_003E8348(12, 0x550000);
}
/* localdecomp:end func_L01_0047C728 */

/* localdecomp:start func_L01_0047C800 */
__asm__(".extern D_L01_001D81CC, 4");
__asm__(".extern D_L01_001D81D0, 4");
__asm__(".extern D_L01_001D81D4, 4");
extern f32 D_L01_001D81CC;
extern f32 D_L01_001D81D0;
extern f32 D_L01_001D81D4;
extern void func_L01_00518D40_0047C800(s32);
extern void func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_003E9138(s32, s32, s32, f32, f32, f32, f32);
extern void func_003E8A58(s32, s32, s32, s32, s32);

/* Creates one gauge: a container with three models and a sprite at (x, y), mirrored by side (1
   or -1). */
void func_L01_0047C800(s32 element_id, f32 x, f32 y, f32 side) {
    func_L01_00518D40_0047C800(element_id);
    func_003E8EF0(element_id + 1, 0x71, 0x331465B7, x, y, -side, -1.0f, 0.0f);
    func_003E8EF0(element_id + 2, 0x70, 0x332299DE, x, y, -side, -1.0f, 0.0f);
    func_003E8EF0(element_id + 3, 0x72, 0x8066CCFF, x, y, -side, -1.0f, 0.0f);
    func_003E9138(element_id + 4, 0x706EC8FF, 0, x + D_L01_001D81D0 * side, y + D_L01_001D81D4 * side, D_L01_001D81CC, D_L01_001D81CC * 1.2307693f);
    func_003E8A58(element_id, element_id + 1, element_id + 2, element_id + 3, element_id + 4);
}
/* localdecomp:end func_L01_0047C800 */

/* localdecomp:start func_L01_0047C970 */
extern s32 func_L01_00517918();
/* Releases root slot 12 of the GUI. */
void func_L01_0047C970(void) {
    ((void (*)(s32))func_L01_00517918)(12);
}
/* localdecomp:end func_L01_0047C970 */

/* localdecomp:start func_L01_0047C990 */
__asm__(".extern D_L01_001D8188, 8");
__asm__(".extern D_L01_001D8198, 8");
__asm__(".extern D_L01_001D81A8, 8");
__asm__(".extern D_L01_001D81B8, 4");
extern s32 D_L01_001D8188[2];
extern s32 D_L01_001D8198[2];
extern f32 D_L01_001D81A8[2];
extern s32 D_L01_001D81B8;

/* Keeps gauge idx visible: advances its timer by 2 up to the full time (half of it with flag
   set) and stores its fill fraction, clamped to 0..1, and its icon value (-1 for no icon). */
void func_L01_0047C990(s32 icon_value, s32 gauge, u8 flag, f32 fraction) {
    if (fraction > 1.0f) {
        fraction = 1.0f;
    }
    if (fraction < 0.0f) {
        fraction = 0.0f;
    }
    D_L01_001D8188[gauge] += 2;
    D_L01_001D81A8[gauge] = fraction;
    if (flag) {
        if (D_L01_001D81B8 >> 1 < D_L01_001D8188[gauge]) {
            D_L01_001D8188[gauge] = D_L01_001D81B8 >> 1;
        }
    } else {
        if (D_L01_001D81B8 < D_L01_001D8188[gauge]) {
            D_L01_001D8188[gauge] = D_L01_001D81B8;
        }
    }
    D_L01_001D8198[gauge] = icon_value;
}
/* localdecomp:end func_L01_0047C990 */

LINKER_REMNANT("asm/levels", func_L01_0047CA30);
