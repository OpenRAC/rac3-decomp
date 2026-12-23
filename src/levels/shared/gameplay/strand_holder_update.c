#include "common.h"

/* localdecomp:start func_L19_003BA380 */
#include "vu0.h"

extern u8 D_001A4C60[];
extern s32 D_L19_001DF240;
extern s32 D_L19_001DF758;
extern u8 *D_L19_001DF71C;
__asm__(".extern D_L19_001DF71C, 16");
extern u8 *D_L19_0021C260[];
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L19_003FF028(void *, void *, void *, void *, void *, s32, s32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L19_003AEBD8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_003C2880(void *);

/* Update of a breakable switch. It pulses its color and throws sparks until hit, then bursts,
   extends the sliding segments and sets a flag on the other mobys in its group, hides, and is
   removed after 101 frames. */
void func_L19_003BA380(u8 *moby) {
    vu0_v4 pos_min;
    vu0_v4 pos_max;
    vu0_v4 vel_min;
    vu0_v4 vel_max;
    u16 *member;
    u8 *other;
    s32 frame;
    s32 colour;
    u16 flags;
    u8 state;

    state = moby[0x20];
    if (state == 0) {
        *(u16 *)(moby + 0x34) |= 0x10;
        func_L01_004450F0(moby, 1, -1);
    } else if (state == 1) {
        if (moby[0x31] != 0 && func_00382468(0x3C) == 0) {
            func_003A52A0(0, 0, moby);
            *(vu0_q *)&vel_min = 0;
            *(vu0_q *)&pos_min = 0;
            *(vu0_q *)&pos_max = 0;
            *(vu0_q *)&vel_max = 0;
            pos_min.y = -0.4f;
            pos_min.z = 11.44f;
            pos_max.z = 15.67f;
            vel_min.x = -2.0f;
            vel_min.y = -3.5f;
            pos_min.w = 1.0f;
            pos_max.y = -0.5f;
            pos_max.w = 1.0f;
            vel_min.z = 2.0f;
            vel_min.w = 1.0f;
            vel_max.x = 2.0f;
            vel_max.y = -0.5f;
            vel_max.w = 1.0f;
            func_L19_003FF028(moby, &pos_min, &pos_max, &vel_min, &vel_max, 5, 0);
        }
        frame = D_L19_001DF240;
        colour = func_0038DBD8(0xA0000080, 0x40000040, func_0038D0B0((f32)(frame % 50) / 50.0f * 6.2831855f - 3.1415927f) * 0.5f + 0.5f);
        *(s32 *)(moby + 0x78) = colour;
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
    } else if (state == 2) {
        if (func_L01_004561B8(moby) != 0) {
            func_003A52A0(1, 0, moby);
            flags = *(u16 *)(moby + 0x34) & 0xFFEF;
            *(vu0_q *)&vel_min = 0;
            *(vu0_q *)&vel_max = 0;
            *(vu0_q *)&pos_min = 0;
            *(vu0_q *)&pos_max = 0;
            *(u16 *)(moby + 0x34) = flags;
            pos_min.y = -0.4f;
            pos_min.z = 11.44f;
            pos_max.z = 15.67f;
            vel_min.x = -4.0f;
            vel_min.y = -7.0f;
            pos_min.w = 1.0f;
            pos_max.y = -0.5f;
            pos_max.w = 1.0f;
            vel_min.z = 4.0f;
            vel_min.w = 1.0f;
            vel_max.x = 4.0f;
            vel_max.y = -0.5f;
            vel_max.z = -1.0f;
            vel_max.w = 1.0f;
            func_L19_003FF028(moby, &pos_min, &pos_max, &vel_min, &vel_max, 0x28, 0);
            /* Walk the moby's group; an entry's high bit marks the end of the list. */
            if (moby[0x21] != 0xFF) {
                member = (u16 *)D_L19_0021C260[moby[0x21]];
                while (moby[0x21] != 0xFF && D_L19_001DF758 >= moby[0x21] && member != 0 && (((s16 *)member)[-1] >= 0 || member == (u16 *)D_L19_0021C260[moby[0x21]])) {
                    other = D_L19_001DF71C + ((*member & 0x7FFF) << 8);
                    if (other == 0) {
                        break;
                    }
                    if (*(s16 *)(other + 0xAA) == 0x1A8E) {
                        func_L19_003AEBD8(other);
                        member++;
                    } else {
                        member++;
                        if (*(s16 *)(other + 0xAA) == 0x1A77) {
                            *(s32 *)(*(u8 **)(other + 0x68) + 0xC) = 1;
                        }
                    }
                }
            }
            vec_sub_ba(&pos_min, moby + 0x10, D_001A4C60);
            func_0038CF68(&pos_min, &pos_min, 0.080000006f);
            func_L01_00451FE0(moby, 0xFF, &pos_min, 1.0f, 2.0f, 0.5f, 1.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            *(u16 *)(moby + 0x34) |= 0x41;
            *(s32 *)(moby + 0x98) = 0;
        }
        if (*(u16 *)(moby + 0x96) >= 0x65) {
            func_003C2880(moby);
            return;
        }
    }
    *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
}
/* localdecomp:end func_L19_003BA380 */

/* localdecomp:start func_L19_003BA7F8 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Info_003BA7F8;

typedef struct Moby_003BA7F8 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    Info_003BA7F8 *info;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    u16 f34;
    u8 pad36[0xC];
    u8 f42;
    u8 f43;
    u8 pad44[0x1C];
    u8 f60;
    u8 pad61[7];
    struct Vars_003BA7F8 *vars;
    u8 pad6C[0x2C];
    s32 f98;
} Moby_003BA7F8;

typedef struct Vars_003BA7F8 {
    Moby_003BA7F8 *child;
} Vars_003BA7F8;

typedef struct {
    vu0_v4 pos;
    vu0_v4 mid;
    u32 col[4];
    u8 pad30[0x80];
} Seg_003BA7F8;

extern s32 D_L19_001D66D4;
extern u8 D_001A4C60[];
extern Seg_003BA7F8 D_L19_002A4E30[];
extern f32 D_L19_001DE780;
extern f32 D_L19_001DE784;
extern f32 D_L19_001DE788;
extern Moby_003BA7F8 *D_L19_001DE78C;
extern s32 D_L19_001DE740;
__asm__(".extern D_L19_001DE740, 4");
__asm__(".extern D_L19_001DE780, 4");
__asm__(".extern D_L19_001DE784, 4");
__asm__(".extern D_L19_001DE788, 4");
__asm__(".extern D_L19_001DE78C, 4");

extern void func_L01_004AA7E8(void *, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L01_0040C7A0(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00456230(void *, s32);
extern void func_L01_0040C8A0(void *, void *);
extern void func_L01_00404808(void *, void *);
extern void func_L19_003BACA0(void);

/* Update of a holder that carries a child moby. When the hero comes near it plays its opening
   animations, releases the child from three curved effect strands and returns to the open pose. */
void func_L19_003BA7F8(Moby_003BA7F8 *moby) {
    Vars_003BA7F8 *pvars = moby->vars;
    Seg_003BA7F8 *strand;
    Moby_003BA7F8 *child;
    vu0_v4 center;
    vu0_v4 *point;
    s32 i;
    f32 f;

    if (D_L19_001D66D4 == 2) {
        moby->f98 = 0;
        moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    } else {
        moby->f34 &= 0xFFBE;
        moby->f34 |= moby->info->f44 & 0x1000;
        moby->f98 = moby->info->f10;
    }

    switch (moby->state) {
    case 0:
        f = func_003C3D30(&moby->pos, 0, 0, 0.5f);
        moby->f2C = moby->f2C * D_L19_001DE788;
        moby->pos.z = f + D_L19_001DE784 * D_L19_001DE788;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->f43 != 0) {
                func_003C3A10(moby, 0, 0, 0);
            }
            child = pvars->child;
            if (child != 0) {
                child->f34 |= 0x41;
                pvars->child->f34 &= 0xEFFF;
                pvars->child->f98 = 0;
                func_L01_004AA7E8(pvars->child, 1);
                pvars->child->f34 |= 2;
            }
        } else if (func_L01_0040E570(D_001A4C60, &moby->pos) < D_L19_001DE780) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->f43 != 1) {
                func_003C3A10(moby, 1, 0, 0);
            }
        } else if (moby->f42 == moby->f43 && (moby->f60 & 2)) {
            if (moby->f43 != 2) {
                func_003C3A10(moby, 2, 0, 0);
            }
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->f43 != 2) {
                func_003C3A10(moby, 2, 0, 0);
            }
        } else {
            child = pvars->child;
            if (child != 0) {
                child->f34 |= 0x41;
                pvars->child->f34 &= 0xEFFF;
                pvars->child->f98 = 0;
                func_L01_004AA7E8(pvars->child, 1);
                func_L01_004450F0(moby, 4, -1);
            }
        }
        break;
    /* The three strands run from joints of this moby to their common midpoint; when the
       animation ends the child is released. */
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->f43 != 3) {
                func_003C3A10(moby, 3, 0, 0);
            }
            qzero(&center);
            for (i = 0; i < 3; i++) {
                strand = &D_L19_002A4E30[i];
                func_L01_0040C7A0(strand, &D_L19_001DE740);
                strand->col[0] = 0x40606060;
                strand->col[1] = 0x40706020;
                strand->col[2] = 0x40606000;
                strand->col[3] = 0x40403040;
                func_003C2F58(moby, i, strand);
                point = &strand->pos;
                vec_add_ab(&center, &center, point);
            }
            func_0038CE20(&center, &center, 0.33333334f);
            for (i = 0; i < 3; i++) {
                point = &D_L19_002A4E30[i].mid;
                *point = center;
            }
            D_L19_001DE78C = moby;
        } else if (moby->f42 == moby->f43 && (moby->f60 & 2)) {
            func_003C2F58(moby, 3, &pvars->child->pos);
            pvars->child->f34 &= 0xFFBE;
            pvars->child->f34 |= pvars->child->info->f44 & 0x1000;
            pvars->child->f98 = pvars->child->info->f10;
            pvars->child->f34 &= 0xFFFD;
            pvars->child = 0;
            func_L01_00456230(moby, 1);
            if (moby->f43 != 2) {
                func_003C3A10(moby, 2, 0, 0);
            }
            func_L01_004450F0(moby, 3, -1);
        } else if (D_L19_001DE78C == moby) {
            strand = D_L19_002A4E30;
            for (i = 0; i < 3; i++) {
                func_003C2F58(moby, i, strand);
                func_L01_0040C8A0(strand, &D_L19_001DE740);
                strand++;
            }
            func_L01_00404808(func_L19_003BACA0, moby);
        }
        break;
    }
}
/* localdecomp:end func_L19_003BA7F8 */

/* localdecomp:start func_L19_003BACA0 */
/* log: one e pointer: 66 diff (both i*0xB0 mults CSEd into one); pts[j] indexed off the table: 2 diff (a0/s2 swap);
   vperm: the table element written out again in each use, (&D_L19_002A4E30_003BACA0[i])->: MATCH */
typedef struct {
    f32 v[4];
} V_003BACA0;
typedef union {
    V_003BACA0 pts[11];
    struct {
        u8 pad0[0x20];
        s32 x20;
        u8 pad24[4];
        s32 x28;
    } s;
} S_003BACA0;
extern S_003BACA0 D_L19_002A4E30_003BACA0[];
extern s32 D_L19_001DE740;
extern s32 D_L19_001DE790;
extern f32 D_L19_001DE794;
extern f32 D_L19_001DE798;
__asm__(".extern D_L19_001DE740, 4");
__asm__(".extern D_L19_001DE790, 4");
__asm__(".extern D_L19_001DE794, 4");
__asm__(".extern D_L19_001DE798, 4");
extern void func_L01_0040C948(void *, void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback for the three strands: draws each jagged curve and two randomly sized glow
   billboards on it. */
void func_L19_003BACA0(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        func_L01_0040C948(&D_L19_002A4E30_003BACA0[i], &D_L19_001DE740);
        for (j = 0; j < 2; j++) {
            u32 colour = func_0038DBD8((&D_L19_002A4E30_003BACA0[i])->s.x20, (&D_L19_002A4E30_003BACA0[i])->s.x28, func_003824E0(0.0f, 1.0f)) | 0x60000000;
            f32 size = D_L19_001DE798 * func_003824E0(0.75f, 1.25f);

            func_003D9508(&D_L19_002A4E30_003BACA0[i].pts[j], D_L19_001DE790, colour, 1, size, D_L19_001DE794, func_00382538());
        }
    }
}
/* localdecomp:end func_L19_003BACA0 */
