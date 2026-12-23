#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0034AC40 (src/levels/shared/L03_0034A2C0.c): 120 (60 Hz) for 100 in the `camera_scripted_set` call */
/* localdecomp:start func_L03_0034A080 */
typedef int q128 __attribute__((mode(TI)));

typedef struct {
    char pad0[0x150];
    q128 unk150;
    char pad160[0x190 - 0x160];
    q128 unk190;
    char pad1A0[0x300 - 0x1A0];
    q128 unk300;
    char pad310[0x940 - 0x310];
    q128 unk940;
} Vars;

typedef struct {
    char pad0[0x10];
    q128 pos;
    char pad20[0x34 - 0x20];
    u16 flags;
    char pad36[0x68 - 0x36];
    Vars *vars;
    char pad6C[0xA8 - 0x6C];
    u8 unkA8;
    char padA9[0xAA - 0xA9];
    s16 oClass;
} Moby;
extern u8 story_flags_us[];
extern s32 moby_state_entered(u8 *);
extern void hero_change_state_us(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern s32 func_00399C90(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_0038E5B8(s32, s32);
extern s32 listed_mobys_count_unfinished(u8 *, s32);
extern void listed_moby_reset_to_start(void *, Moby *);
extern u8 game_camera_position_us[];
extern u8 *cuboids_starship_phoenix_us;
extern s32 active_pad_indices_us[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad0[0x558];
    u8 f558;
    u8 pad559[0x5C0 - 0x559];
} PadActiveFlagView;
extern PadActiveFlagView pad_records_us[];
extern u8 *hero_pad_us;
extern u8 *moby_list_head_starship_phoenix_us;
typedef struct {
    u8 pad[0x100];
} MobyArrayEntry;
extern MobyArrayEntry *D_L03_001DFA1C_0034A080;
__asm__(".extern D_L03_001DD67C, 4");
extern s32 D_L03_001DD67C;

void func_L03_0034A080(u8 *a0) {
    u8 *v = *(u8 **)(a0 + 0x68);
    s32 n = 0;
    s32 i;
    s32 j;
    u8 *m;

    if (moby_state_entered(a0) != 0) {
        hero_change_state_us(0x74, 1);
        camera_scripted_set(0, game_camera_position_us, game_camera_position_us + 0x10, 1, 120, 0);
        camera_scripted_set_angles(0, cuboids_starship_phoenix_us + (*(s32 *)(v + 0xC) << 7) + 0x70);
        camera_scripted_set_position(0, cuboids_starship_phoenix_us + (*(s32 *)(v + 0xC) << 7) + 0x30);
        story_flags_us[0xDB] = 0;
        func_00399C90(0, 3);
        D_L03_001DD67C = 0;
        for (j = 3; j >= 0; j--) {
            active_pad_indices_us[j] = -1;
        }
        for (j = 0; j < 8 && n < 5; j++) {
            if (pad_records_us[j].f558 != 0) {
                active_pad_indices_us[n] = j;
                n++;
            }
        }
        message_slot_show(0, 5, 0xE79, 1, 0, 0, 0);
    }
    if (*(s32 *)(hero_pad_us + 0x1A4) & 0x800) {
        func_0038E5B8(3, 1);
    }
    if (listed_mobys_count_unfinished(a0, 1) < 2) {
        D_L03_001DD67C = 1;
        for (m = moby_list_head_starship_phoenix_us; m != 0; m = *(u8 **)(m + 0x28)) {
            if (*(s16 *)(m + 0xAA) == 0x1B9B) {
                m[0xBC] = 1;
            }
        }
    }
    if (listed_mobys_count_unfinished(a0, 0) < 2) {
        for (i = 0; i < 4; i++) {
            listed_moby_reset_to_start(a0, (Moby *)&D_L03_001DFA1C_0034A080[((s32 *)(v + 0x10))[i]]);
        }
        D_L03_001DD67C = 0;
    }
}
/* localdecomp:end func_L03_0034A080 */
