#include "common.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { s32 count; s32 pad[3]; V4 points[1]; } Path;
typedef struct {
    u8 pad0[0x30]; u8 a30[0x3C]; s32 w6C; f32 f70; s32 w74; s32 w78; u8 pad7C[4]; V4 pos80;
} V_3B7530;
typedef struct { u8 pad0[0x10]; s32 w10; u8 pad14[0x44 - 0x14]; u16 h44; } C_3B7530;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 b20; u8 pad21[3]; C_3B7530 *p24; u8 pad28[0xC]; u16 h34;
    u8 pad36[0x68 - 0x36]; V_3B7530 *vars; u8 pad6C[0x98 - 0x6C]; s32 w98; u8 pad9C[0xF0 - 0x9C]; u8 aF0[0x10];
} M_3B7530;
typedef struct {
    u8 pad0[0x30];
    u8 x30[0x3C];
    s32 x6C;
    f32 x70;
    s32 x74;
    s32 x78;
    u8 pad7C[4];
    V4 x80;
} Vars_3B7730;
typedef struct {
    s32 path; s32 rev; f32 x8; f32 xC; f32 x10; f32 x14; s32 x18; u8 pad1C[4];
    V4 vel; f32 x30; f32 x34; f32 x38;
} Vars_3B7930;
typedef struct {
    u8 pad0[0x10]; V4 pos; u8 b20; u8 pad21[0xB]; f32 scale; u8 b30; u8 pad31[0x37]; Vars_3B7930 *vars; u8 pad6C[0x84]; f32 rot[3];
} Moby_3B7930;
typedef struct {
    s32 id;
    s32 x4;
    f32 x8;
    f32 xC;
    f32 x10;
    f32 x14;
    s32 x18;
    u8 pad1C[4];
    V4 x20;
    f32 x30;
    f32 x34;
    f32 x38;
} Vars_3B8008;
typedef struct {
    u8 pad0[0x10];
    V4 pos;
    u8 x20;
    u8 pad21[0xB];
    f32 scale;
    u8 x30;
    u8 pad31[0x37];
    Vars_3B8008 *vars;
    u8 pad6C[0xF0 - 0x6C];
    f32 xF0;
    f32 xF4;
    f32 xF8;
} Moby_3B8008;

/* localdecomp:start func_L23_003B7530 */
#include "vu0.h"
extern s32 D_L23_001D6694;
__asm__(".extern D_L23_001D6694, 16");
extern s32 D_L23_001DEC40;
extern void func_L01_004AA7E8(void *, s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern void func_003C4DA8(void *, void *, void *, void *);

/* Updates a bobbing platform: it rides a sine wave around its starting height and carries
   whatever stands on it. On the first frame converts the period and phase at pvars+0x74 and
   +0x78 into frames (values under 10 are seconds). */
void func_L23_003B7530(M_3B7530 *moby)
{
    V_3B7530 *pvars = moby->vars;
    V4 old_pos;
    V4 new_pos;
    V4 movement;

    if (D_L23_001D6694 == 2) {
        moby->w98 = 0;
        moby->h34 = (moby->h34 | 0x41) & ~0x1000;
        func_L01_004AA7E8(moby, 1);
    } else {
        moby->h34 &= ~0x41;
        moby->h34 |= moby->p24->h44 & 0x1000;
        moby->w98 = moby->p24->w10;
    }
    if (moby->b20 == 0) {
        if (pvars->w74 < 10) {
            pvars->w74 = pvars->w74 * 50.0f;
        } else {
            pvars->w74 = (pvars->w74 * 5 + 2) / 6;
        }
        if (pvars->w78 < 10) {
            pvars->w78 = pvars->w78 * 50.0f;
        } else {
            pvars->w78 = (pvars->w78 * 5 + 2) / 6;
        }
        pvars->pos80 = moby->pos;
        pvars->w6C |= 1;
        moby->b20 = 1;
    }
    old_pos = moby->pos;
    new_pos = pvars->pos80;
    new_pos.z += func_0038D0B0(func_0038DB48((f32)((D_L23_001DEC40 + pvars->w78) % pvars->w74) / (f32)pvars->w74 * 6.2831855f)) * pvars->f70;
    moby->pos = new_pos;
    vec_sub_ab(&movement, &new_pos, &old_pos);
    func_003C4DA8(pvars->a30, &movement, moby->aF0, moby->aF0);
}
/* localdecomp:end func_L23_003B7530 */

/* localdecomp:start func_L23_003B7730 */
#include "vu0.h"
extern s32 D_L23_001D6694;
__asm__(".extern D_L23_001D6694, 16");
extern s32 D_L23_001DEC40;
__asm__(".extern D_L23_001DEC40, 16");
extern void func_L01_004AA7E8(void *, s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern void func_003C4DA8(void *, void *, void *, void *);

/* Updates a bobbing platform: it rides a sine wave around its starting height and carries
   whatever stands on it. On the first frame converts the period and phase at pvars+0x74 and
   +0x78 into frames (values under 10 are seconds). */
void func_L23_003B7730(u8 *moby)
{
    Vars_3B7730 *pvars = *(Vars_3B7730 **)(moby + 0x68);
    V4 old_pos;
    V4 new_pos;
    V4 movement;

    if (D_L23_001D6694 == 2) {
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & ~0x1000;
        func_L01_004AA7E8(moby, 1);
    } else {
        u8 *moby_class = *(u8 **)(moby + 36);
        *(u16 *)(moby + 52) &= ~0x41;
        *(u16 *)(moby + 52) |= *(u16 *)(moby_class + 68) & 0x1000;
        *(s32 *)(moby + 152) = *(s32 *)(moby_class + 16);
    }
    if (moby[0x20] == 0) {
        if (pvars->x74 < 10)
            pvars->x74 = pvars->x74 * 50.0f;
        else
            pvars->x74 = (pvars->x74 * 5 + 2) / 6;
        if (pvars->x78 < 10)
            pvars->x78 = pvars->x78 * 50.0f;
        else
            pvars->x78 = (pvars->x78 * 5 + 2) / 6;
        pvars->x80 = *(V4 *)(moby + 0x10);
        pvars->x6C |= 1;
        moby[0x20] = 1;
    }
    old_pos = *(V4 *)(moby + 0x10);
    new_pos = pvars->x80;
    new_pos.z += func_0038D0B0(func_0038DB48((f32)((D_L23_001DEC40 + pvars->x78) % pvars->x74) / (f32)pvars->x74 * 6.2831855f)) * pvars->x70;
    *(V4 *)(moby + 0x10) = new_pos;
    vec_sub_ab(&movement, &new_pos, &old_pos);
    func_003C4DA8(pvars->x30, &movement, moby + 0xF0, moby + 0xF0);
}
/* localdecomp:end func_L23_003B7730 */

/* localdecomp:start func_L23_003B7930 */
#include "vu0.h"
extern f32 D_L23_001DE500;
__asm__(".extern D_L23_001DE500, 4");
extern f32 D_L23_001DE504;
__asm__(".extern D_L23_001DE504, 4");
extern f32 D_L23_001DE508;
__asm__(".extern D_L23_001DE508, 4");
extern f32 D_L23_001DE50C;
__asm__(".extern D_L23_001DE50C, 4");
extern f32 D_L23_001E1350;
extern u8 *D_L23_001E8798[];
void func_L23_003B7E80(s32);
void func_L23_003B7F60(void *out, s32 idx, f32 dist);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_003FB640(void *a0, s32 a1, u8 *a2, f32 f12);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);

/* Updates an object that slides back and forth along a path, turning to follow it. It falls if
   neither end has a class 0x1C26 or 0x1C27 moby under it, then tumbles until it hits something;
   a hit while sliding destroys it outright. */
void func_L23_003B7930(Moby_3B7930 *moby)
{
    Vars_3B7930 *pvars = moby->vars;
    V4 rear;
    V4 front;
    V4 d1;
    V4 c1;
    V4 d2;
    V4 c2;
    f32 z;

    if (moby->b20 == 0) {
        func_L23_003B7E80(pvars->path);
        moby->scale *= D_L23_001DE508;
        pvars->x18 = 0;
        pvars->x10 = pvars->x8;
        pvars->x8 = pvars->x8 + (D_L23_001DE50C + 0.001f);
        pvars->xC = pvars->xC + (D_L23_001E1350 - 0.001f - D_L23_001DE50C);
        moby->b30 = 0xFE;
        func_L01_004450F0(moby, 1, -1);
    } else if (moby->b20 == 1) {
        if (pvars->x18 == 0)
            func_003C41A0(&pvars->x10, &pvars->x14, pvars->xC, D_L23_001DE504, D_L23_001DE504, D_L23_001DE500);
        else
            func_003C41A0(&pvars->x10, &pvars->x14, pvars->x8, D_L23_001DE504, D_L23_001DE504, D_L23_001DE500);
        func_L23_003B7F60(&rear, pvars->path, pvars->x10 - D_L23_001DE50C);
        func_L23_003B7F60(&front, pvars->path, pvars->x10 + D_L23_001DE50C);
        moby->rot[2] = func_0038DAB8(func_0038D160(front.x - rear.x, front.y - rear.y), pvars->rev != 0 ? 3.1415927f : 0.0f);
        vec_add_ab(&moby->pos, &rear, &front);
        func_0038CE20(&moby->pos, &moby->pos, 0.5f);
        if (pvars->x18 == 0 && fabs_asm(pvars->x10 - pvars->xC) < 0.01f)
            pvars->x18 = 1;
        else if (pvars->x18 == 1 && fabs_asm(pvars->x10 - pvars->x8) < 0.01f)
            pvars->x18 = 0;
        c1 = front;
        d1 = front;
        d1.z = 0.01f;
        c1.z += 1.0f;
        if (func_003D3CB0(&c1, &d1, 0, moby, 0) == 0 || D_L23_001E8798[0] == 0 ||
            (u16)(*(u16 *)(D_L23_001E8798[0] + 0xAA) - 0x1C26) >= 2) {
            c2 = rear;
            d2 = rear;
            d2.z = 0.01f;
            c2.z += 1.0f;
            if (func_003D3CB0(&c2, &d2, 0, moby, 0) == 0 || D_L23_001E8798[0] == 0 ||
                (u16)(*(u16 *)(D_L23_001E8798[0] + 0xAA) - 0x1C26) >= 2)
                func_L01_004450F0(moby, 2, -1);
        }
        if (func_L01_00447490(moby, -1, 0) != 0)
            func_L01_004450F0(moby, 3, -1);
    } else if (moby->b20 == 2) {
        if (func_L01_004561B8((u8 *)moby) != 0) {
            pvars->vel.x = func_0038D098(moby->rot[2]) * pvars->x14;
            pvars->vel.y = func_0038D0B0(moby->rot[2]) * pvars->x14;
            pvars->vel.z = 0.0f;
            z = pvars->vel.z;
            pvars->x30 = func_L01_00443A18(z, 0.010471976f);
            pvars->x34 = func_003824E0(0.010471976f, 0.020943953f);
            pvars->x38 = func_L01_00443A18(z, 0.010471976f);
            if (pvars->x18 == 1)
                pvars->x34 = -pvars->x34;
        }
        pvars->vel.z += -0.004f;
        vec_add_ba(&moby->pos, &moby->pos, &pvars->vel);
        moby->rot[0] = func_0038DAB8(moby->rot[0], pvars->x30);
        moby->rot[1] = func_0038DAB8(moby->rot[1], pvars->x34);
        moby->rot[2] = func_0038DAB8(moby->rot[2], pvars->x38);
        if (func_L01_003FB640(&moby->pos, 0, (u8 *)moby, D_L23_001DE50C) != 0)
            func_L01_004450F0(moby, 3, -1);
    } else if (moby->b20 == 3) {
        func_003A52A0(0, 0, moby);
        func_L01_003303B8((u8 *)&moby->pos, 1, 4, 10, 2, 10, 0x14, 4, D_L23_001DE508 * 1.5f, 0.0f, 0.0f, 0.0f,
                          0, 1, 1, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF, 0x70303280, 0x7F004020, 0x280000FF, 0x3064FF, 0);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L23_003B7930 */

extern Path *D_L23_0021D380[];
extern f32 D_L23_002A3B30[];
extern s32 D_L23_001DE510;
__asm__(".extern D_L23_001DE510, 4");
extern f32 func_0038CEA8(void *);

/* localdecomp:start func_L23_003B7E80 */
/* Measures a path: stores each segment's length and the total. Does nothing if that path was the
   last one measured. */
void func_L23_003B7E80(s32 path_index)
{
    Path *path;
    V4 prev;
    V4 next;
    V4 segment;
    s32 i;
    s32 *point_count;
    f32 length;

    if (path_index == D_L23_001DE510)
        return;
    D_L23_001DE510 = path_index;
    D_L23_001E1350 = 0.0f;
    path = D_L23_0021D380[path_index];
    i = 1;
    prev = path->points[0];
    point_count = &path->count;
    if (i < *point_count) {
        do {
            next = path->points[i];
            vec_sub_ab(&segment, &next, &prev);
            length = func_0038CEA8(&segment);
            D_L23_001E1350 += length;
            D_L23_002A3B30[i - 1] = length;
            prev = next;
            i++;
        } while (i < path->count);
    }
}
/* localdecomp:end func_L23_003B7E80 */

/* localdecomp:start func_L23_003B7F60 */
extern Path *D_L23_0021D380[];
extern f32 D_L23_002A3B30[];
extern void func_003C4098(void *, void *, void *, f32);

/* Writes to out the point distance units along the path, using the measured segment lengths.
   Leaves out unchanged if distance is past the end. */
void func_L23_003B7F60(void *out, s32 path_index, f32 distance)
{
    Path *path = D_L23_0021D380[path_index];
    V4 prev = path->points[0];
    V4 next;
    s32 i;

    for (i = 1; i < path->count; i++) {
        next = path->points[i];
        if (distance < D_L23_002A3B30[i - 1]) {
            func_003C4098(out, &prev, &next, distance / D_L23_002A3B30[i - 1]);
            return;
        }
        prev = next;
        distance -= D_L23_002A3B30[i - 1];
    }
}
/* localdecomp:end func_L23_003B7F60 */

/* localdecomp:start func_L23_003B8008 */
#include "vu0.h"
extern f32 D_L23_001DE51C;
__asm__(".extern D_L23_001DE51C, 4");
extern f32 D_L23_001DE520;
__asm__(".extern D_L23_001DE520, 4");
extern f32 D_L23_001DE518;
__asm__(".extern D_L23_001DE518, 4");
extern f32 D_L23_001DE514;
__asm__(".extern D_L23_001DE514, 4");
extern f32 D_L23_001E1350;
extern u8 *D_L23_001E8798[];
extern void func_L23_003B7E80(s32);
extern void func_L23_003B7F60(void *out, s32 idx, f32 dist);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_003FB640(void *a0, s32 a1, u8 *a2, f32 f12);
extern void func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);

/* Updates an object that slides back and forth along a path, turning to follow it. It falls if
   neither end has a class 0x1C26 or 0x1C27 moby under it, then tumbles until it hits something;
   a hit while sliding destroys it outright. */
void func_L23_003B8008(Moby_3B8008 *moby)
{
    Vars_3B8008 *pvars = moby->vars;
    V4 rear;
    V4 front;
    V4 d;
    V4 c;
    V4 f;
    V4 e;
    f32 z;

    if (moby->x20 == 0) {
        func_L23_003B7E80(pvars->id);
        moby->scale *= D_L23_001DE51C;
        pvars->x18 = 0;
        pvars->x10 = pvars->x8;
        pvars->x8 += D_L23_001DE520 + 0.001f;
        pvars->xC += D_L23_001E1350 - 0.001f - D_L23_001DE520;
        moby->x30 = 0xFE;
        func_L01_004450F0(moby, 1, -1);
        return;
    }
    if (moby->x20 == 1) {
        if (pvars->x18 == 0) {
            func_003C41A0(&pvars->x10, &pvars->x14, pvars->xC, D_L23_001DE518, D_L23_001DE518, D_L23_001DE514);
        } else {
            func_003C41A0(&pvars->x10, &pvars->x14, pvars->x8, D_L23_001DE518, D_L23_001DE518, D_L23_001DE514);
        }
        func_L23_003B7F60(&rear, pvars->id, pvars->x10 - D_L23_001DE520);
        func_L23_003B7F60(&front, pvars->id, pvars->x10 + D_L23_001DE520);
        moby->xF8 = func_0038DAB8(func_0038D160(front.x - rear.x, front.y - rear.y), pvars->x4 != 0 ? 0.0f : 3.1415927f);
        vec_add_ab(&moby->pos, &rear, &front);
        func_0038CE20(&moby->pos, &moby->pos, 0.5f);
        if (pvars->x18 == 0 && fabs_asm(pvars->x10 - pvars->xC) < 0.01f) {
            pvars->x18 = 1;
        } else if (pvars->x18 == 1 && fabs_asm(pvars->x10 - pvars->x8) < 0.01f) {
            pvars->x18 = 0;
        }
        c = front;
        d = front;
        c.z += 1.0f;
        d.z = 0.01f;
        if (!(func_003D3CB0(&c, &d, 0, moby, 0) != 0 && D_L23_001E8798[0] != 0 &&
              (*(u16 *)(D_L23_001E8798[0] + 0xAA) == 0x1C26 || *(u16 *)(D_L23_001E8798[0] + 0xAA) == 0x1C27))) {
            e = rear;
            f = rear;
            e.z += 1.0f;
            f.z = 0.01f;
            if (!(func_003D3CB0(&e, &f, 0, moby, 0) != 0 && D_L23_001E8798[0] != 0 &&
                  (*(u16 *)(D_L23_001E8798[0] + 0xAA) == 0x1C26 || *(u16 *)(D_L23_001E8798[0] + 0xAA) == 0x1C27))) {
                func_L01_004450F0(moby, 2, -1);
            }
        }
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_L01_004450F0(moby, 3, -1);
        }
    } else if (moby->x20 == 2) {
        if (func_L01_004561B8((u8 *)moby) != 0) {
            pvars->x20.x = func_0038D098(moby->xF8) * pvars->x14;
            pvars->x20.y = func_0038D0B0(moby->xF8) * pvars->x14;
            pvars->x20.z = 0.0f;
            z = pvars->x20.z;
            pvars->x30 = func_L01_00443A18(z, 0.010471976f);
            pvars->x34 = func_003824E0(0.010471976f, 0.020943953f);
            pvars->x38 = func_L01_00443A18(z, 0.010471976f);
            if (pvars->x18 == 1) {
                pvars->x34 = -pvars->x34;
            }
        }
        pvars->x20.z += -0.004f;
        vec_add_ba(&moby->pos, &moby->pos, &pvars->x20);
        moby->xF0 = func_0038DAB8(moby->xF0, pvars->x30);
        moby->xF4 = func_0038DAB8(moby->xF4, pvars->x34);
        moby->xF8 = func_0038DAB8(moby->xF8, pvars->x38);
        if (func_L01_003FB640(&moby->pos, 0, (u8 *)moby, D_L23_001DE520) != 0) {
            func_L01_004450F0(moby, 3, -1);
        }
    } else if (moby->x20 == 3) {
        func_003A52A0(0, 0, moby);
        func_L01_003303B8((u8 *)&moby->pos, 1, 4, 10, 2, 10, 20, 4, D_L23_001DE51C + D_L23_001DE51C, 0.0f, 0.0f, 0.0f,
                          0, 1, 1, 0, 1, 0, 0, 0, 0x388EF7, 0x63F7, 0x70000000, 0x700020FF, 0x8FAF, 0x70303280,
                          0x7F004020, 0x280000FF, 0x3064FF, 0);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L23_003B8008 */
