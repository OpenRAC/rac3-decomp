#include "common.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} S_func_00496AB0;
typedef struct O_49A988 O_49A988;
typedef struct { u8 p0[0xC]; void (*fn)(O_49A988 *); } VT_49A988;
struct O_49A988 { s32 w0; VT_49A988 *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} E_496DC0;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } Ent_00497C30;

/* declared by functions of L01_00499C80.c, which this file was cut from */
extern void *func_L01_0047EBE0(void);
extern s32 func_L01_00517748(int);
extern void *func_003BB3A8(s32);
extern void *func_003B42F8(s32);
extern s32 func_003B4528(void *, s32, s32, s32, s32);
extern s32 func_00381FF0(s32);
extern s32 func_L01_00516FD8(s32, s32);
extern s32 func_L01_00516D60(s32, s32);
extern s32 func_L01_00517190(s32, s32);

/* localdecomp:start func_L01_0049A748 */
extern s32 func_0038E548(u8 *str, s32 len, f32 scale);
extern f32 func_003C4088(f32, f32, f32);
extern f32 D_L01_001DC0E8;

/* Fits a title string: writes its text scale (1.2, reduced if the title would be wider than 0.49
   of the screen) and a value from 6 to 11 that grows with the width, probably the frame angle. */
void func_L01_0049A748(s32 text_id, f32 *scale_out, f32 *angle_out) {
    f32 font_scale = 1.2f;
    f32 min_width = 0.0f;
    f32 max_width = 0.49f;
    f32 fitted_scale;
    f32 width;
    f32 lo;
    f32 hi;

    width = (f32)func_0038E548((u8 *)func_00381FF0(text_id), -1, font_scale) / D_L01_001DC0E8;
    fitted_scale = font_scale;
    lo = 6.0f;
    hi = 11.0f;
    if (max_width < width) {
        fitted_scale = max_width * font_scale / width;
        width = max_width;
    }
    *angle_out = func_003C4088(lo, hi, (width - min_width) / (max_width - min_width));
    if (*angle_out > hi) {
        *angle_out = hi;
    } else if (*angle_out < lo) {
        *angle_out = lo;
    }
    *scale_out = fitted_scale;
}
/* localdecomp:end func_L01_0049A748 */

/* localdecomp:start func_L01_0049A868 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_0049A868;
typedef struct { u8 pad[8]; VT_0049A868 *vt; u8 padC[0x44]; void *f50; } O_0049A868;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } Q_0049A868;
typedef struct { u8 pad[0x694]; s32 f694; u8 pad698[0x1278 - 0x698]; u8 f1278[1]; } S_160C40_0049A868;
extern S_160C40_0049A868 D_00160C40_0049A868;
extern Q_0049A868 D_L01_001E15E0_0049A868;
extern f32 D_L01_001D93E0;
__asm__(".extern D_L01_001D93E0, 4");
extern f32 D_L01_001D93E4;
extern f32 D_L01_001D93E8;
extern f32 D_L01_001D93EC;
extern f32 D_L01_001D93F0;
__asm__(".extern D_L01_001D93F0, 4");
extern f32 D_L01_001D93F4;
extern f32 D_L01_001D93F8;
extern f32 D_L01_001D93FC;
extern s32 D_L01_001D9340[] __attribute__((section(".sdata")));
extern s32 D_L01_001D937C;
__asm__(".extern D_L01_001D937C, 4");
extern s32 D_L01_001D9380;
__asm__(".extern D_L01_001D9380, 4");
extern s32 D_L01_001D9384;
__asm__(".extern D_L01_001D9384, 4");
extern s32 D_L01_001DC1B0;
__asm__(".extern D_L01_001DC1B0, 4");
extern s32 func_00381FF0(s32);
extern void func_003B9298(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_L01_00518D40_0049A868(s32);
extern s32 func_003E8FE8(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E7F20(s32, s32);
extern s32 func_003E8A08(s32, s32, s32);
extern s32 func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9138(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E8A58(s32, s32, s32, s32, s32);
extern s32 func_003E8348(s32, s32);
extern void *func_003E6C08();
extern s32 func_003E6DE8(void *);
extern s32 func_003E6378();
extern s32 func_L01_0049B490(s32);

/* Start callback of the model viewer screen: builds the frame, shoulder-button hints, name panel
   and picture element, gives the picture a pooled buffer, forgets the spawned models and selects
   the first owned entry. */
void func_L01_0049A868(void)
{
    s32 i;
    Q_0049A868 *manager;
    void *ready_manager;
    O_0049A868 *picture;

    func_003B9298(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
                  0xD0008, func_00381FF0(0x1652), 0xD0006, 0xE62, 0xD0007, 0xE63, 5.0f);
    func_L01_00518D40_0049A868(0x4D0000);
    func_003E8FE8(0x4D0001, func_00381FF0(0xCD5), 0x8066CCFF, 0.5f, 0.93f, 1.0f, 1.0f);
    func_L01_00516AA0(0x4D0001, 0x40, 1);
    func_003E8630(0x4D0000, 0x4D0001);
    func_003E8FE8(0xD0009, func_00381FF0(0x1B99), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    func_003E7F20(0xD0009, 1);
    func_003E8FE8(0xD000A, func_00381FF0(0x1B9A), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    func_003E7F20(0xD000A, 1);
    func_003E8A08(0x4D0000, 0xD0009, 0xD000A);
    func_003E9270(0x4D0002, 0x332299DE, D_L01_001D93E0, D_L01_001D93E4, D_L01_001D93E8, D_L01_001D93EC, 0.0035f, 0.006f);
    func_003E8FE8(0x4D0003, func_00381FF0(0xCD5), 0x8066CCFF, D_L01_001D93E0, D_L01_001D93E4, 1.0f, 1.0f);
    func_L01_00516AA0(0x4D0003, 0x40, 1);
    func_003E9138(0x4D0005, 0x80808080, D_L01_001D93F0, D_L01_001D93F4, D_L01_001D93F8 - 0.0035f, D_L01_001D93FC - 0.006f, 0);
    func_003E9270(0x4D0004, 0x332299DE, D_L01_001D93F0, D_L01_001D93F4, D_L01_001D93F8, D_L01_001D93FC, 0.0035f, 0.006f);
    func_003E8A58(0x4D0000, 0x4D0003, 0x4D0002, 0x4D0005, 0x4D0004);
    func_003E8348(0x11, 0x4D0000);
    D_L01_001D937C = ((s32)func_003BB3A8(1) + 0xF) & 0xFFFFFFF0;
    func_003B4528(func_003B42F8(0), D_L01_001D937C, 0, D_00160C40_0049A868.f694, (s32)D_00160C40_0049A868.f1278);
    manager = &D_L01_001E15E0_0049A868;
    if (manager->f4 != 0) {
        ready_manager = manager;
    } else {
        ready_manager = func_003E6C08(manager);
    }
    picture = (O_0049A868 *)func_003E6378(func_003E6DE8(ready_manager), 0x4D0005);
    if (picture == 0 || picture->vt->isA(picture, D_L01_001DC1B0) == 0) {
        picture = 0;
    }
    picture->f50 = func_003B42F8(0);
    func_L01_00517190(0x4D0005, 1);
    for (i = 14; i >= 0; i--) {
        D_L01_001D9340[i] = 0;
    }
    D_L01_001D9380 = -1;
    if (D_L01_001D9384 == -1) {
        D_L01_001D9384 = func_L01_0049B490(-1);
    }
}
/* localdecomp:end func_L01_0049A868 */

/* localdecomp:start func_L01_0049AC88 */
typedef struct {
    char pad[0x144];
    f32 zoom_axis;
    f32 yaw_axis;
    f32 pitch_axis;
    char p[0x74];
    s32 buttons;
} In_0049AC88;
typedef struct {
    char pad[0x24];
    char *model;
    char p28[4];
    f32 scale;
    char p30[0xC0];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} Ob_0049AC88;
typedef struct {
    s32 moby_class;
    s32 item;
    s32 mode;
    s32 text_id;
} Row_0049AC88;
extern In_0049AC88 *D_001D52FC_0049AC88;
__asm__(".extern D_001D52FC_0049AC88, 16");
extern s32 D_L01_001D9340_0049AC88[1];
__asm__(".extern D_L01_001D9340_0049AC88, 4");
extern s32 D_L01_001D9380;
extern s32 D_L01_001D9384;
extern f32 D_L01_001D93D4;
__asm__(".extern D_L01_001D93D4, 4");
extern f32 D_L01_001D93D8;
__asm__(".extern D_L01_001D93D8, 4");
extern f32 D_L01_001D93DC;
__asm__(".extern D_L01_001D93DC, 4");
extern f32 D_L01_001D93D0;
__asm__(".extern D_L01_001D93D0, 4");
extern f32 D_L01_001D93C0;
__asm__(".extern D_L01_001D93C0, 4");
extern f32 D_L01_001D93C4;
__asm__(".extern D_L01_001D93C4, 4");
extern f32 D_L01_001D93CC;
__asm__(".extern D_L01_001D93CC, 4");
extern Row_0049AC88 D_L01_002EBDE8[];
extern void func_L01_00516090_0049AC88(void *);
extern s32 func_L01_0049B428(s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);

/* Per-frame update of the model viewer: L1/R1 step through the owned entries, the stick axes
   turn and scale the shown model within limits, and the name text follows the selection;
   triangle, select or start leaves. */
void func_L01_0049AC88(void *screen) {
    Ob_0049AC88 *model;
    f32 pitch;
    f32 max_pitch;
    f32 class_scale;
    f32 zoom;
    f32 base_scale;
    f32 zoom2;

    if (D_001D52FC_0049AC88->buttons & 0x910) {
        func_L01_00517748(func_L01_0047EBE0());
        func_L01_00516090_0049AC88(screen);
    }
    if (D_001D52FC_0049AC88->buttons & 4) {
        D_L01_001D9380 = D_L01_001D9384;
        D_L01_001D9384 = func_L01_0049B428(D_L01_001D9384);
    } else if (D_001D52FC_0049AC88->buttons & 8) {
        D_L01_001D9380 = D_L01_001D9384;
        D_L01_001D9384 = func_L01_0049B490(D_L01_001D9384);
    }
    if (D_L01_001D9384 != -1) {
        model = (Ob_0049AC88 *)D_L01_001D9340_0049AC88[D_L01_001D9384];
        if (model) {
            if (D_L01_002EBDE8[D_L01_001D9384].mode == 0) {
                model->rot_x = func_0038DAB8(model->rot_x, D_001D52FC_0049AC88->yaw_axis * (-(D_L01_001D93D4 * 0.017453292f * 0.020000001f)));
                pitch = func_0038DB00(model->rot_y, 1.57079637f);
                pitch = func_0038DAB8(pitch, D_001D52FC_0049AC88->pitch_axis * (-D_L01_001D93D8 * 0.017453292f * 0.020000001f));
                if (pitch > D_L01_001D93DC * 0.017453292f) pitch = D_L01_001D93DC * 0.017453292f; else if (pitch < -(D_L01_001D93DC * 0.017453292f)) pitch = -(D_L01_001D93DC * 0.017453292f);
                model->rot_y = func_0038DAB8(1.57079637f, pitch);
                class_scale = *(f32 *)(model->model + 36);
                zoom = model->scale / class_scale;
                zoom += D_001D52FC_0049AC88->zoom_axis * (-D_L01_001D93D0 * 1.2f);
                if (zoom > D_L01_001D93C4) zoom = D_L01_001D93C4;
                if (zoom < D_L01_001D93C0) zoom = D_L01_001D93C0;
                model->scale = class_scale * zoom;
            } else {
                model->rot_z = func_0038DAB8(model->rot_z, D_001D52FC_0049AC88->yaw_axis * (D_L01_001D93D4 * 0.017453292f * 0.020000001f));
                model->rot_y = func_0038DAB8(model->rot_y, D_001D52FC_0049AC88->pitch_axis * (-D_L01_001D93D8 * 0.017453292f * 0.020000001f));
                max_pitch = D_L01_001D93DC * 0.017453292f;
                if (model->rot_y > max_pitch) model->rot_y = max_pitch; else if (model->rot_y < -max_pitch) model->rot_y = -max_pitch;
                base_scale = *(f32 *)(model->model + 36) * D_L01_001D93CC;
                zoom2 = model->scale / base_scale;
                zoom2 += D_001D52FC_0049AC88->zoom_axis * (-D_L01_001D93D0 * 1.2f);
                if (zoom2 > D_L01_001D93C4) zoom2 = D_L01_001D93C4;
                if (zoom2 < D_L01_001D93C0) zoom2 = D_L01_001D93C0;
                model->scale = base_scale * zoom2;
            }
        }
        func_L01_00516FD8(0x4D0003, func_00381FF0(D_L01_002EBDE8[D_L01_001D9384].text_id));
        func_L01_00516D60(0x4D0003, 1);
    } else {
        func_L01_00516D60(0x4D0003, 0);
    }
}
/* localdecomp:end func_L01_0049AC88 */
