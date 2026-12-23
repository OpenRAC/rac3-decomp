#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_00323C48 */
typedef struct {
    u8 pad0[0x35C];
    u8 *p35C;
    u8 pad360[0xE];
    s16 h36E;
} Hero_00323C48;

typedef struct {
    s32 destination;
    s32 alt_destination;
    s32 unlock_flag;
    s32 alt_flag;
    u8 pad10[0x10];
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 pad30[4];
    f32 ring_radius;
    s32 w38;
    s32 w3C;
    s32 w40;
    s32 w44;
    s32 walk_timer;
} St_00323C48;

extern Hero_00323C48 D_001A4BE0;
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 *D_001D52FC;
extern s32 D_L03_002D09B0 __attribute__((section(".data")));
extern u8 *D_L03_001DF99C;
extern u8 D_001A71C5 __attribute__((section(".data")));
extern u8 D_001427BB __attribute__((section(".data")));
extern f32 D_L03_001DCA68;
__asm__(".extern D_L03_001DCA68, 4");
extern f32 D_L03_001DCA6C;
__asm__(".extern D_L03_001DCA6C, 4");
extern f32 D_L03_001DCA70;
__asm__(".extern D_L03_001DCA70, 4");
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L03_003240B8(u8 *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00511A40(void *, s32, f32);
extern void func_L01_00446780(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern s32 func_L01_00511A98(void);
extern s32 func_0038CAD0(void *);
extern void func_L01_00511AE8(void);
extern void func_00392DF0(s32, s32);
extern void func_L01_00404808(void *, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L03_00324190();

/* Updates a teleporter pad. When the hero stands on it and presses Triangle he is walked to its
   center, a ring rises around him, and he is moved to the destination moby's position or sent to
   another level. */
void func_L03_00323C48(u8 *moby) {
    St_00323C48 *pvars = *(St_00323C48 **)(moby + 0x68);
    u8 *destination;
    u8 *destination_pvars;
    vu0_v4 position;
    s32 move_status;

    if (pvars->w38 == 0) {
        if (D_001A4BE0.p35C != moby) {
            return;
        }
        if (D_001A4BE0.h36E != 0) {
            return;
        }
        func_L01_00452560(0, 0xC, 0x14D6, 1, 0, 0, 0);
        return;
    }
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        break;
    case 1:
        if (pvars->unlock_flag < 0 || (D_001BBC40[pvars->unlock_flag + (D_001D545C << 4)] & 0x80)) {
            if (pvars->destination == -1 && pvars->w40 == 0 && pvars->w3C == 0 && pvars->w44 == 0) {
                return;
            }
            if (D_001A4BE0.p35C != moby) {
                return;
            }
            if (D_001A4BE0.h36E != 0) {
                return;
            }
            func_L03_003240B8(moby);
            if ((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) == 0) {
                return;
            }
            if (D_L03_002D09B0 != 0xC) {
                return;
            }
            func_003A52A0(0, 0, moby);
            moby[0x20] = 2;
            pvars->f28 = 0.0f;
            pvars->f2C = 0.0f;
            func_L01_00511A40(moby + 0x10, 0, *(f32 *)(moby + 0xF8));
            pvars->walk_timer = 150;
            func_L01_00446780((s32)moby, 1.5f, (s32)(moby + 0x10), 0x10000, 20.0f, 1.0f, 0, 1, 0);
        }
        break;
    case 2:
        move_status = func_L01_00511A98();
        if (move_status == 2) {
            pvars->ring_radius = 1.95f;
            moby[0x20] = 3;
        } else if (move_status == 0) {
            moby[0x20] = 4;
        } else if (func_0038CAD0(&pvars->walk_timer) != 0) {
            func_L01_00511AE8();
            moby[0x20] = 1;
        }
        break;
    case 3:
        if (pvars->ring_radius == 0.0f) {
            /* With neither level option set the hero stays in this level; w40 sends him to level
               16, w3C to level 24. */
            if (pvars->w3C == 0 && pvars->w40 == 0) {
                s32 destination_index = pvars->destination;
                destination = D_L03_001DF99C + (destination_index << 8);
                if (pvars->alt_destination != -1 && (D_001BBC40[pvars->alt_flag + (D_001D545C << 4)] & 0x80)) {
                    destination = D_L03_001DF99C + (pvars->alt_destination << 8);
                }
                destination_pvars = *(u8 **)(destination + 0x68);
                position = *(vu0_v4 *)(destination + 0x10);
                position.z = position.z + 0.2f;
                func_L01_004F50C8(&position, destination + 0xF0, 0, 1);
                D_001A71C5 = 1;
                destination[0x20] = 4;
                *(s32 *)(destination_pvars + 0x34) = 0;
                *(s32 *)(destination_pvars + 0x28) = 0;
                *(s32 *)(destination_pvars + 0x2C) = 0;
                *(f32 *)(destination_pvars + 0x20) = 1.0f;
                *(f32 *)(destination_pvars + 0x24) = 1.0f;
                func_003A52A0(1, 0, destination);
                moby[0x20] = 1;
                pvars->f20 = 0.0f;
                pvars->f24 = 0.0f;
                pvars->f28 = 0.0f;
                pvars->f2C = 0.0f;
                pvars->ring_radius = 1.95f;
            } else {
                if (pvars->w40 != 0) {
                    D_001427BB = 0;
                    func_00392DF0(0x10, 1);
                } else {
                    D_001427BB = 0;
                    func_00392DF0(0x18, 1);
                }
            }
        } else {
            func_L01_00404808(func_L03_00324190, moby);
            func_003C4138(&pvars->ring_radius, 0.0f, 0.080000006f);
        }
        break;
    case 4:
        if (pvars->ring_radius < 1.95f) {
            func_L01_00404808(func_L03_00324190, moby);
            func_003C4138(&pvars->ring_radius, 1.95f, 0.080000006f);
        } else if (pvars->f24 > 0.0f) {
            func_003C41A0(&pvars->f24, &pvars->f28, 0.0f, D_L03_001DCA68 * 0.00040000002f, D_L03_001DCA6C * 0.00040000002f, D_L03_001DCA70 * 0.020000001f);
        } else if (pvars->f20 > 0.0f) {
            func_003C41A0(&pvars->f20, &pvars->f2C, 0.0f, D_L03_001DCA68 * 0.00040000002f, D_L03_001DCA6C * 0.00040000002f, D_L03_001DCA70 * 0.020000001f);
        } else {
            moby[0x20] = 1;
        }
        break;
    }
}
/* localdecomp:end func_L03_00323C48 */

/* localdecomp:start func_L03_003240B8 */
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);

/* Shows the teleporter's prompt message, chosen by the number at pvars +0x10. */
void func_L03_003240B8(u8 *moby) {
    switch (*(s32 *)(*(u8 **)(moby + 0x68) + 0x10)) {
    case 0: func_L01_00452560(0, 12, 0x8BD, 1, 0, 0, 0); break;
    case 1: func_L01_00452560(0, 12, 0x14D6, 1, 0, 0, 0); break;
    case 2: func_L01_00452560(0, 12, 0x16B6, 1, 0, 0, 0); break;
    case 3: func_L01_00452560(0, 12, 0x16B7, 1, 0, 0, 0); break;
    case 4: func_L01_00452560(0, 12, 0x16B8, 1, 0, 0, 0); break;
    case 5: func_L01_00452560(0, 12, 0x16C2, 1, 0, 0, 0); break;
    default: func_L01_00452560(0, 12, 0x850, 1, 0, 0, 0); break;
    }
}
/* localdecomp:end func_L03_003240B8 */

/* localdecomp:start func_L03_00324190 */
typedef struct {
    vu0_v4 v[4];
    s32 color[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} Q_00324190;
typedef struct { u8 pad0[0x34]; f32 radius; } V_00324190;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; V_00324190 *p68; u8 pad6C[0xC0 - 0x6C]; vu0_v4 rot; } M_00324190;

extern s32 D_L03_001DCA78;
__asm__(".extern D_L03_001DCA78, 4");
extern s32 D_L03_001DCA7C;
__asm__(".extern D_L03_001DCA7C, 4");
extern s32 D_L03_001DCA80;
__asm__(".extern D_L03_001DCA80, 4");
extern s32 D_L03_001DCA84;
__asm__(".extern D_L03_001DCA84, 4");
extern s32 D_L03_001DCA88;
__asm__(".extern D_L03_001DCA88, 4");
extern s32 D_L03_001DCA8C;
__asm__(".extern D_L03_001DCA8C, 4");
extern f32 D_L03_001DCA90[][2] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DCA90, 8");
extern f32 D_L03_001DCAB0;
__asm__(".extern D_L03_001DCAB0, 4");
extern u8 D_001A71C5 __attribute__((section(".data")));
extern void func_0038D570(void *, void *);
extern long func_00389598(s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback: draws a band of 32 quads in a circle around the moby, its radius taken from
   pvars +0x34. The band grows taller as the radius drops below 1.15. */
void func_L03_00324190(M_00324190 *moby) {
    V_00324190 *pvars = moby->p68;
    Q_00324190 quad;
    vu0_v4 matrix[4];
    f32 t;
    f32 half_height;
    f32 angle;
    s32 i;
    s32 j;
    s32 k;

    func_0038D570(matrix, &moby->rot);
    matrix[3] = moby->pos;
    quad.x78 = func_00389598(D_L03_001DCA88);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = (long)D_L03_001DCA78 | ((long)D_L03_001DCA7C << 2) | ((long)D_L03_001DCA80 << 4) | ((long)D_L03_001DCA84 << 6) | 0x8000000000L;
    quad.x70 = 0;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = D_L03_001DCA90[i][0];
        quad.uv[i][1] = D_L03_001DCA90[i][1];
        quad.color[i] = D_L03_001DCA8C;
    }
    half_height = 0.1f;
    if (pvars->radius < 1.15f) {
        t = (1.15f - pvars->radius) * 2.0f;
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < 0.0f) {
            t = 0.0f;
        }
        half_height = t + 0.1f;
        if (pvars->radius < 0.65f) {
            D_001A71C5 = 1;
        } else {
            D_001A71C5 = 0;
        }
    }
    for (j = 0; j < 32; j++) {
        for (k = 0; k < 4; k++) {
            angle = (f32)(j + k / 2) * 6.2839208f * 0.03125f - 3.14159f;
            quad.v[k].x = func_0038D098(angle) * pvars->radius;
            quad.v[k].y = func_0038D0B0(angle) * pvars->radius;
            quad.v[k].z = 0.0f;
            if (k & 1) {
                quad.v[k].z = D_L03_001DCAB0 + half_height + 0.0f;
            } else {
                quad.v[k].z = D_L03_001DCAB0 - half_height + 0.0f;
            }
            quad.v[k].w = 1.0f;
        }
        func_003D2DA0(&quad, matrix, 0);
    }
}
/* localdecomp:end func_L03_00324190 */
