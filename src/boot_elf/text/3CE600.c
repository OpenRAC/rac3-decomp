#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/3ce600.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28;
extern S_3C8B28 *sky_data_003CE450;
extern s32 sky_shell_rotation_matrix[2];
extern void mat4_from_euler_ee(void *, void *);
extern s32 sky_shell_rotate(s32, s32);
s32 sky_draw_shell(s32);
extern s32 level_frame_counter;
extern void *sky_data_003CE568;
extern s32 sky_last_draw_frame;

LINKER_REMNANT("asm/boot_elf/remnants", func_003CE600);
