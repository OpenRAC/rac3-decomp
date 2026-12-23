#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/vr_course_start_for_item.h"

typedef struct VrCourseFinishVars {
    u8 pad0[0xF2];
    u16 f2;
    u8 f4;
    u8 pad1[0x108 - 0xF5];
    s32 f108;
} VrCourseFinishVars;

typedef struct EnemyGroupTokenVars {
    u8 pad[0xB4];
    s32 cnt[16];
} EnemyGroupTokenVars;

typedef struct { u8 pad0[0x30]; u8 b30[0x40]; u8 b70[0x10]; } VrCourseCuboid;
typedef struct { u8 pad0[0x68]; struct { u8 pad[0xD0]; s32 idx; } *p68; } Obj_32CF78;


/* localdecomp:start func_L03_0032C870 */
extern s32 D_001DD118_sda;
__asm__(".extern D_001DD118_sda, 4");
/* When the second argument is 0, stores 16 through the third and returns the address of
   D_001DD118; otherwise returns 0. */
s32 *func_L03_0032C870(void *unused, s32 index, s32 *count) {
    if (index == 0) {
        *count = 16;
        return &D_001DD118_sda;
    }
    return 0;
}
/* localdecomp:end func_L03_0032C870 */

/* localdecomp:start func_L03_0032C890 */
extern u8 vr_course_reopen_menu_sda;
__asm__(".extern D_001DD10A_sda, 1");
extern void *challenge_menu_moby;
__asm__(".extern D_001DD104_sda, 4");
extern u32 D_001A7F70[];
__asm__(".extern D_001A7F70, 16");
extern u32 level_current;
__asm__(".extern D_001D545C, 16");
s32 help_show(s32 a, s32 b);
void vr_course_enter_for_item(void *a, s32 b);

/* Starts the course for the given item: records whether to reopen the menu afterwards, shows a
   help message once per level for item 0x7F, then moves the hero in and begins. */
void vr_course_start_for_item(s32 item, u8 reopen_menu) {
    vr_course_reopen_menu_sda = reopen_menu;
    if (item == 0x7F) {
        if ((D_001A7F70[0] & (1 << level_current)) == 0) {
            help_show(0xB79, 0x1C);
        }
    }
    vr_course_enter_for_item(challenge_menu_moby, item);
}
/* localdecomp:end func_L03_0032C890 */

/* localdecomp:start func_L03_0032C8F8 */
extern u8 vr_course_reopen_menu;

/* Returns 1 and clears the flag `vr_course_reopen_menu` if it was set, else returns 0. */
s32 vr_course_consume_reopen_menu(void) {
    if (vr_course_reopen_menu != 0) {
        vr_course_reopen_menu = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L03_0032C8F8 */


