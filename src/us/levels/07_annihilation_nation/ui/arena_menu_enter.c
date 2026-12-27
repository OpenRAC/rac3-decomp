#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003C0478 */
extern void func_L07_00474888(s32);
extern void func_L07_00476A68(void);
extern void func_L07_00476FD8(void);
extern void func_L07_003EAAD0(s32, void *, void *, s32, s32, s32);
extern void func_L07_003EA9E8(s32, void *);
extern void func_L07_003EAA58(s32, void *);
extern void func_L07_00442528(s32, s32, s32);
extern u8 annihilation_camera_us[];
extern s32 arena_enter_camera_position_us;
extern s32 arena_enter_camera_angles_us;

/* Sets up a moby with three level helper calls (func_L07_00474888, 00476A68, 00476FD8), configures
 * three effect slots with func_L07_003EAAD0, 003EA9E8 and 003EAA58, then calls func_L07_00442528
 * with 3. */
void arena_menu_enter_us(s32 object) {
    func_L07_00474888(object);
    func_L07_00476A68();
    func_L07_00476FD8();
    func_L07_003EAAD0(0, annihilation_camera_us, annihilation_camera_us + 0x10, 2, 0xC8, 0);
    func_L07_003EA9E8(0, &arena_enter_camera_position_us);
    func_L07_003EAA58(0, &arena_enter_camera_angles_us);
    func_L07_00442528(object, 3, -1);
}
/* localdecomp:end func_L07_003C0478 */
