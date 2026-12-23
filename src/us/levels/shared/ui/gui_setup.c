#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00478608 (src/levels/shared/L01_004783E0.c). */
#include "common.h"

/* localdecomp:start func_L01_00474DB0 */
extern u8 gui_manager_l01_us[];
extern u8 gui_pool_0_buffer_us[], gui_pool_1_buffer_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
s32 gui_setup_us(void)
{
    extern void func_L01_004C78D8(s32);
    extern void func_003E3F08(void);
    extern void func_003E1D68(s32);
    extern void *func_003E16B8();
    extern void *func_003AD820(s32);
    extern void func_003E0550(void *, s32);
    extern void func_003E1788(void *, s32, void *);
    extern void *func_003AED08(void);
    extern void *func_003AED40(s32);
    extern void *func_003AEDC8(void);
    extern void *func_003AEDF8(s32);
    extern void func_003E1460(void *, s32, void *);
    extern s32 func_003E17C0(void *, s32, s32, void *, s32);
    extern void func_003E18C0(void *, s32);
    extern s32 is_vidcomic_level(s32);
    extern void *hud_bolts_screen(s32);
    extern void *hud_health_screen(s32);
    extern void *hud_weapon_screen(s32);
    extern void *hud_gauges_screen(void);
    extern void func_003E1A90(void *);
    extern void func_003E2ED8(void *);
    s32 ok = 1;
    s32 i, r;
    u8 *p;
    void *group;
    func_L01_004C78D8(1);
    func_003E3F08();
    func_003E1D68(0);
    func_003E16B8();
    p = gui_manager_l01_us;
    if (*(s32 *)(p + 4) != 0) {
        group = p;
    } else {
        group = func_003E16B8();
    }
    for (i = 0; i < 1; i++) {
        func_003E0550(func_003AD820(i), i);
        func_003E1788(group, i, func_003AD820(i));
    }
    func_003E1460(group, 0, func_003AED08());
    func_003E1460(group, 1, func_003AED40(0));
    func_003E1460(group, 2, func_003AED40(1));
    func_003E1460(group, 3, func_003AED40(2));
    func_003E1460(group, 4, func_003AED40(3));
    func_003E1460(group, 5, func_003AEDC8());
    func_003E1460(group, 6, func_003AEDF8(0));
    func_003E1460(group, 7, func_003AEDF8(1));
    func_003E1460(group, 8, func_003AEDF8(1));
    func_003E1460(group, 9, func_003AEDF8(1));
    r = func_003E17C0(group, 0, 0x400, gui_pool_0_buffer_us, 16);
    ok = (ok != 0) & (r != 0);
    r = func_003E17C0(group, 1, 0x12000, gui_pool_1_buffer_us, 100);
    ok = (ok != 0) & (r != 0);
    func_003E18C0(group, 0);
    if (!is_vidcomic_level(level_current_us)) {
        func_003E1A90(hud_bolts_screen(0));
        func_003E1A90(hud_health_screen(0));
        func_003E1A90(hud_weapon_screen(0));
        func_003E1A90(hud_gauges_screen());
        func_003E2ED8(hud_bolts_screen(0));
        func_003E2ED8(hud_health_screen(0));
        func_003E2ED8(hud_weapon_screen(0));
        func_003E2ED8(hud_gauges_screen());
    }
    return ok;
}
/* localdecomp:end func_L01_00474DB0 */
