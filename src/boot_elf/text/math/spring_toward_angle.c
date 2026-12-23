#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00383038(f32 *, f32, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E0F0;
typedef int Q_37E0F0 __attribute__((mode(TI)));
extern u8 *D_001D9A20;
extern void func_0038D3E0_00382760(void *, void *, void *);
extern s32 func_0013D3E0(void);
extern s32 func_0013D3E0(void);
extern s32 func_13D3E0(void);
extern s32 func_0013D3E0(void);
extern f32 func_00382918(void);
extern f32 func_003828C0(f32, f32);
extern void func_00382B40(void *, f32, f32, f32);
extern f32 func_0038D478(f32);
extern f32 func_0038D490(f32);
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E568;
extern E_0037E568 D_00222480_00382BF0[];
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; s16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E630;
extern E_0037E630 D_00222480_00382CB8[];
extern f32 D_002259B0[];
extern s32 func_0038CEE0(void *);
extern f32 func_0038D478(f32);
extern f32 func_0038D490(f32);
extern f32 func_003C3FA0(f32, f32, f32);
extern void func_003877A0();
void func_0038D108(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } S_00222500_0037E7D8;
extern S_00222500_0037E7D8 D_00222480[];
extern u8 D_00224B10[];
extern u8 D_00225450[];
extern s32 D_001D9A80[2];
extern void (*D_001D9A40[2])(s32);

/* localdecomp:start func_00383038 */
#include "vu0.h"
extern void func_0038DE98(f32, f32);
extern f32 func_0038DEE0(f32, f32);
/* The angle version of the damped spring step: the difference and the sum wrap around, and the
   new angle is the result of the closing func_0038DE98 call. */
void func_00383038(f32 *velocity, f32 angle, f32 target, f32 accel, f32 damping, f32 max_speed) {
    f32 difference;
    f32 old_velocity;
    f32 new_velocity;
    f32 clamped_velocity;
    f32 distance_limit;
    f32 speed_limit;

    speed_limit = max_speed;
    difference = func_0038DEE0(target, angle);
    old_velocity = *velocity;
    new_velocity = old_velocity + ((accel * difference) - (damping * old_velocity));
    *velocity = new_velocity;
    if (speed_limit != 0.0f) {
        if (speed_limit < new_velocity) {
            *velocity = speed_limit;
        } else {
            f32 n = -speed_limit;
            if (new_velocity < n) {
                *velocity = n;
            }
        }
    }
    clamped_velocity = *velocity;
    distance_limit = fabs_asm(difference);
    if ((distance_limit < clamped_velocity) || (distance_limit = -distance_limit, (clamped_velocity < distance_limit))) {
        *velocity = distance_limit;
    }
    func_0038DE98(angle, *velocity);
}
/* localdecomp:end func_00383038 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00383120);

/* localdecomp:start func_00383128 */
s32 func_00381C88(void *, s32, s32, s32);           /* extern */
extern void func_003C2C38(s32 p);
extern u8 D_002224E0[];

/* Keeps a per-view handle in step with the camera's halfword at +0x86: when it is zero and no
   handle exists one is requested, otherwise an existing handle is released. */
void func_00383128(s32 view_index, void *camera) {
    s32 handle;
    s32 view_offset;
    void *view;

    view_offset = view_index * 0x460;
    view = view_offset + D_002224E0;
    if ((*(s16 *)((u8 *)(camera) + 0x86)) == 0) {
        if ((*(s32 *)((u8 *)(view) + 0xC4)) == 0) {
            (*(s32 *)((u8 *)(view) + 0xC4)) = func_00381C88(view_offset + (D_002224E0 - 0x60), view_index, view_offset, view_index);
        }
    } else {
        handle = (*(s32 *)((u8 *)(view) + 0xC4));
        if (handle != 0) {
            func_003C2C38(handle);
            (*(s32 *)((u8 *)(view) + 0xC4)) = 0;
        }
    }
}
/* localdecomp:end func_00383128 */
TEXT_PADDING(2);

/* localdecomp:start func_003831A8 */
typedef struct { s32 a, b, c, d, e; } S_37D000;
extern S_37D000 D_00380F80[];
/* Calls the entry handler of the camera's type, if it has one. */
void func_003831A8(u8 *camera) {
    void (*handler)(u8 *) = (void (*)(u8 *))D_00380F80[*(s16 *)(camera + 0x8C)].c;
    if (handler != 0) {
        handler(camera);
    }
}
/* localdecomp:end func_003831A8 */
