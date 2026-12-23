#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0034B008 (src/levels/shared/L03_0034AF98.c) */
extern s32 moby_state_entered(void *);
extern void hero_change_state_us(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern void func_00399C90(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_0038E5B8(s32, s32);

/* localdecomp:start func_L03_0034A448 */
typedef struct { u8 b[0x80]; } E80_0034A448;
extern E80_0034A448 *cuboids_starship_phoenix_us;
extern u8 game_camera_position_us[];
extern u8 code_entry_accepted_us[];
extern u8 *hero_pad_us;

/* Moby update: when `moby_state_entered` reports a hit it puts the hero in state 0x74, sets up a
 * scripted camera and clears a flag, then calls func_00399C90; counts a timer up to 100 and starts
 * a level change on a button press. */
void func_L03_0034A448(u8 *a0) {
    s32 *s1 = *(s32 **)(a0 + 0x68);

    if (moby_state_entered(a0) != 0) {
        *(u16 *)(a0 + 0x96) = 0;
        hero_change_state_us(0x74, 1);
        camera_scripted_set(0, game_camera_position_us, game_camera_position_us + 0x10, 1, 0x78, 0);
        camera_scripted_set_angles(0, cuboids_starship_phoenix_us[*s1].b + 0x70);
        camera_scripted_set_position(0, cuboids_starship_phoenix_us[*s1].b + 0x30);
        code_entry_accepted_us[0] = 0;
        func_00399C90(0, 3);
    }
    if (*(u16 *)(a0 + 0x96) < 0x64) {
        *(u16 *)(a0 + 0x96) += 1;
    }
    message_slot_show(0, 5, 0x1A5C, 1, 0, 0, 0);
    if (0x800 & *(s32 *)(hero_pad_us + 0x1A4)) {
        code_entry_accepted_us[0] = 0;
        func_0038E5B8(3, 1);
    }
}
/* localdecomp:end func_L03_0034A448 */
