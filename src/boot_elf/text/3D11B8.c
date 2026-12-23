#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D11B8();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D11B8 */
extern void func_003D0DC0(s32, s32, s32);
extern s32 func_003DEDB0(s32, s32, s32);
extern s32 func_003E15F0(s32, s32, s32);
extern u8 D_002FF700[];
/* Releases the pieces listed for one point light: passes each of the three runs in its buffer to
   the matching removal routine and empties the run. */
void func_003D11B8(s32 light_index) {
    s32 buffer;
    s32 first_run;
    s32 second_run;
    s32 third_run;
    void *cache;

    cache = (light_index * 0x30) + D_002FF700;
    buffer = (*(s32 *)((u8 *)cache + 0xC));
    if (buffer != 0) {
        first_run = buffer + ((*(s16 *)((u8 *)cache + 0)) * 2);
        func_003DEDB0(first_run, first_run + ((*(s16 *)((u8 *)cache + 2)) * 2), light_index);
        second_run = (*(s32 *)((u8 *)cache + 0xC)) + ((*(s16 *)((u8 *)cache + 4)) * 2);
        (*(s16 *)((u8 *)cache + 0)) = 0;
        (*(s16 *)((u8 *)cache + 2)) = 0;
        func_003E15F0(second_run, second_run + ((*(s16 *)((u8 *)cache + 6)) * 2), light_index);
        third_run = (*(s32 *)((u8 *)cache + 0xC)) + ((*(s16 *)((u8 *)cache + 8)) * 2);
        (*(s16 *)((u8 *)cache + 4)) = 0;
        (*(s16 *)((u8 *)cache + 6)) = 0;
        func_003D0DC0(third_run, third_run + ((*(s16 *)((u8 *)cache + 0xA)) * 2), light_index);
        (*(s16 *)((u8 *)cache + 8)) = 0;
        (*(s16 *)((u8 *)cache + 0xA)) = 0;
    }
}
/* localdecomp:end func_003D11B8 */

typedef int u128_3CB958 __attribute__((mode(TI)));
extern u8 D_001DA6B0[8];
extern f32 D_001DA6C0;
extern f32 D_001DA6C4;
extern volatile f32 D_001DA6C8;
extern u8 D_001DA6D0[];
extern void func_0038D1C8(void *, void *);
extern void func_0038D200(f32 *, void *, f32);
extern void func_0038D270(void *, void *, void *);
extern void func_0038D348(s32, s32, f32);
/* localdecomp:start func_003D1280 */
__asm__(".extern D_001DA6B0, 16");
__asm__(".extern D_001DA6C0, 16");
__asm__(".extern D_001DA6C4, 16");
__asm__(".extern D_001DA6C8, 16");
extern f32 D_001DA6C0_003D1280;
__asm__(".extern D_001DA6C0_003D1280, 4");
extern u8 D_001DA6D0_003D1280[] __attribute__((section(".sdata")));
/* Sets up the projection axes for a shadow along a direction: keeps the direction in D_001DA6B0
   and a copy scaled by scale in D_001DA6D0, and builds in D_001DA6C0 a unit vector perpendicular
   to it. */
void func_003D1280(void *direction, f32 scale) {
    f32 abs_direction[4];
    *(u128_3CB958 *)D_001DA6B0 = *(u128_3CB958 *)direction;
    func_0038D1C8(abs_direction, direction);
    func_0038D200((f32 *)D_001DA6D0_003D1280, D_001DA6B0, scale);
    /* Reorder the absolute components to get a vector that cannot be parallel to the direction. */
    if (abs_direction[0] < abs_direction[1]) {
        if (abs_direction[0] < abs_direction[2]) {
            D_001DA6C0 = abs_direction[0];
            D_001DA6C4 = abs_direction[2];
            D_001DA6C8 = abs_direction[1];
        } else {
            D_001DA6C0_003D1280 = abs_direction[1];
            D_001DA6C4 = abs_direction[0];
            D_001DA6C8 = abs_direction[2];
        }
    } else if (abs_direction[1] < abs_direction[2]) {
        D_001DA6C0 = abs_direction[2];
        D_001DA6C4 = abs_direction[1];
        D_001DA6C8 = abs_direction[0];
    } else {
        D_001DA6C0_003D1280 = abs_direction[1];
        D_001DA6C4 = abs_direction[0];
        D_001DA6C8 = abs_direction[2];
    }
    func_0038D270(&D_001DA6C0, &D_001DA6C0, D_001DA6B0);
    func_0038D348((s32)&D_001DA6C0, (s32)&D_001DA6C0, 1.0f);
}
/* localdecomp:end func_003D1280 */

/* localdecomp:start func_003D1390 */
void func_003D1DD8(s16 *);
void func_003D1F20(s16 *);
/* Builds the outline of one shadow caster shape (type 0 or type 1) and returns the address of
   the next record: 0x20 bytes on for type 0, 0x30 for type 1. */
char *func_003D1390(s16 *shape) {
    char *next = (char *)shape;
    if (*shape == 0) { func_003D1DD8(shape); next += 0x20; }
    else if (*shape == 1) { func_003D1F20(shape); next += 0x30; }
    return next;
}
/* localdecomp:end func_003D1390 */
