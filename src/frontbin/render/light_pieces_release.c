#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003D0E00();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D0E00 */
extern void func_003D0A08(s32, s32, s32);
extern s32 func_003DE9F8(s32, s32, s32);
extern s32 func_003E1238(s32, s32, s32);
extern u8 D_002FF700[];
/* Calls the removal routine of each kind on a point light's three piece lists, then empties the
   lists. Does nothing without a buffer. */
void func_003D0E00(s32 light_index) {
    s32 buffer;
    s32 first_list;
    s32 second_list;
    s32 third_list;
    void *lists;

    lists = (light_index * 0x30) + D_002FF700;
    buffer = (*(s32 *)((u8 *)lists + 0xC));
    if (buffer != 0) {
        first_list = buffer + ((*(s16 *)((u8 *)lists + 0)) * 2);
        func_003DE9F8(first_list, first_list + ((*(s16 *)((u8 *)lists + 2)) * 2), light_index);
        second_list = (*(s32 *)((u8 *)lists + 0xC)) + ((*(s16 *)((u8 *)lists + 4)) * 2);
        (*(s16 *)((u8 *)lists + 0)) = 0;
        (*(s16 *)((u8 *)lists + 2)) = 0;
        func_003E1238(second_list, second_list + ((*(s16 *)((u8 *)lists + 6)) * 2), light_index);
        third_list = (*(s32 *)((u8 *)lists + 0xC)) + ((*(s16 *)((u8 *)lists + 8)) * 2);
        (*(s16 *)((u8 *)lists + 4)) = 0;
        (*(s16 *)((u8 *)lists + 6)) = 0;
        func_003D0A08(third_list, third_list + ((*(s16 *)((u8 *)lists + 0xA)) * 2), light_index);
        (*(s16 *)((u8 *)lists + 8)) = 0;
        (*(s16 *)((u8 *)lists + 0xA)) = 0;
    }
}
/* localdecomp:end func_003D0E00 */

typedef int u128_3CB958 __attribute__((mode(TI)));
extern u8 D_001DA6B0[8];
extern f32 D_001DA6C0;
extern f32 D_001DA6C4;
extern volatile f32 D_001DA6C8;
extern u8 D_001DA6D0[];
extern void func_0038CDE8(void *, void *);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(s32, s32, f32);
/* localdecomp:start func_003D0EC8 */
/* from boot_elf's twin func_003D1280 (names through config/frontend_pairs.tsv) */
__asm__(".extern D_001DA6B0, 16");
__asm__(".extern D_001DA6C0, 16");
__asm__(".extern D_001DA6C4, 16");
__asm__(".extern D_001DA6C8, 16");
extern f32 D_001DA6C0_003D0EC8;
__asm__(".extern D_001DA6C0_003D0EC8, 4");
extern u8 D_001DA6D0_003D0EC8[] __attribute__((section(".sdata")));
/* Stores direction and direction times length, and builds a unit vector at right angles to it in
   D_001DA6C0 by reordering components so the smallest comes first and taking a cross product. */
void func_003D0EC8(void *direction, f32 length) {
    f32 v[4];
    *(u128_3CB958 *)D_001DA6B0 = *(u128_3CB958 *)direction;
    func_0038CDE8(v, direction);
    func_0038CE20((f32 *)D_001DA6D0_003D0EC8, D_001DA6B0, length);
    if (v[0] < v[1]) {
        if (v[0] < v[2]) {
            D_001DA6C0 = v[0];
            D_001DA6C4 = v[2];
            D_001DA6C8 = v[1];
        } else {
            D_001DA6C0_003D0EC8 = v[1];
            D_001DA6C4 = v[0];
            D_001DA6C8 = v[2];
        }
    } else if (v[1] < v[2]) {
        D_001DA6C0 = v[2];
        D_001DA6C4 = v[1];
        D_001DA6C8 = v[0];
    } else {
        D_001DA6C0_003D0EC8 = v[1];
        D_001DA6C4 = v[0];
        D_001DA6C8 = v[2];
    }
    func_0038CE90(&D_001DA6C0, &D_001DA6C0, D_001DA6B0);
    func_0038CF68((s32)&D_001DA6C0, (s32)&D_001DA6C0, 1.0f);
}
/* localdecomp:end func_003D0EC8 */

/* localdecomp:start func_003D0FD8 */
void func_003D1A20(s16 *);
void func_003D1B68(s16 *);
/* Processes one shadow shape record of type 0 or 1 with the matching routine and returns the
   address after it (0x20 or 0x30 bytes on). */
char *func_003D0FD8(s16 *shape) {
    char *next = (char *)shape;
    if (*shape == 0) { func_003D1A20(shape); next += 0x20; }
    else if (*shape == 1) { func_003D1B68(shape); next += 0x30; }
    return next;
}
/* localdecomp:end func_003D0FD8 */
