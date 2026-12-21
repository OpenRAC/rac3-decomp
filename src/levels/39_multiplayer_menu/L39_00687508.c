#include "common.h"

typedef struct { u8 pad0[0xF4]; u8 *p; } O_A;

/* localdecomp:start func_L39_00687508 */
/*
 * mp_menu_run_game_options: Opens screen 13, the extra game options page (object at +0x98),
 * with the values a2 to a4 and the twelve option values pointed to by p5 to p15, runs it, and
 * then writes the values it left back through the same pointers (func_L39_0069D260). Returns 0.
 */
void func_L39_0069D1F8(void *, s32, s32, s32, u32, u8, u32, u32, u32, u32, u32, u32, u32, u32, u32);
void func_L39_0069D260(void *s, u32 *p1, u8 *p2, u32 *p3, u32 *p4, u32 *p5,
                       u32 *p6, u32 *p7, u32 *p8, u32 *p9, u32 *p10, u32 *p11);
extern void func_L39_00687268(void *, s32);

s32 func_L39_00687508(void *manager, s32 a1, s32 a2, s32 a3, s32 a4, u32 *p5, u8 *p6, u32 *p7,
                      u32 *p8, u32 *p9, u32 *p10, u32 *p11, u32 *p12, u32 *p13, u32 *p14, u32 *p15)
{
    void *screen = *(void **)((u8 *)manager + 0x98);

    if (screen != 0) {
        func_L39_0069D1F8(screen, a2, a3, a4, *p5, *p6, *p7, *p8, *p9, *p10, *p11, *p12, *p13, *p14, *p15);
        func_L39_00687268(manager, 0xD);
        func_L39_0069D260(screen, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15);
    }
    return 0;
}
/* localdecomp:end func_L39_00687508 */

/* localdecomp:start func_L39_00687640 */
/*
 * mp_menu_run_ctf_options: Opens screen 39, the Capture the Flag options page (object at
 * +0x100), with the given settings (func_L39_006A04F8) and runs it.
 */
extern void func_L39_006A04F8(void *, s32, s32, s32, s32, s32, s32, s32, u8, u8, u8, u8, u8);
extern void func_L39_00687268(void *, s32);

void func_L39_00687640(u8 *manager, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, u8 s0, u8 s1, u8 s2, u8 s3, u8 s4) {
    void *screen = *(void **)(manager + 0x100);
    if (screen != 0) {
        func_L39_006A04F8(screen, a1, a2, a3, a4, a5, a6, a7, s0, s1, s2, s3, s4);
        func_L39_00687268(manager, 0x27);
    }
}
/* localdecomp:end func_L39_00687640 */
