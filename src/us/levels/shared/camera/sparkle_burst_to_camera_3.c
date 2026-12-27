#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/camera_types.h"

/*
 * NTSC-U version of `phoenix_story_scene_show` in
 * src/levels/shared/camera/sparkle_burst_to_camera.c: 120 (60 Hz) for 100 in the
 * `camera_scripted_set` call.
 */
/* localdecomp:start func_L03_0034A080 */


extern u8 story_flags_us[];
extern s32 moby_state_entered(u8 *);
extern void hero_change_state_us(s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern void camera_scripted_set_position(s32, void *);
extern s32 autosave_request_us(s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void request_level_change_us(s32, s32);
extern s32 listed_mobys_count_unfinished(u8 *, s32);
extern void listed_moby_reset_to_start(void *, struct Moby *);
extern u8 game_camera_position_us[];
extern u8 *cuboids_starship_phoenix_us;
extern s32 active_pad_indices_us[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad0[0x558];
    u8 unk_558;
    u8 pad559[0x5C0 - 0x559];
} PadActiveFlagView;
extern PadActiveFlagView pad_records_us[];
extern struct Pad *hero_pad_us;
extern u8 *moby_list_head_starship_phoenix_us;
extern struct Moby *D_L03_001DFA1C_0034A080;
__asm__(".extern D_L03_001DD67C, 4");
extern s32 D_L03_001DD67C;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} SparkleBurstToCamera3Data;


/* Afterwards Start requests a change to level 3, and the four mobys listed at pvars +0x10 are
   reset when fewer than two of them are left. */
void phoenix_story_scene_show_us(struct Moby *a0) {
    u8 *v = a0->pvar;
    s32 n = 0;
    s32 i;
    s32 j;
    struct Moby *m;

    if (moby_state_entered(a0) != 0) {
        hero_change_state_us(0x74, 1);
        camera_scripted_set(0, game_camera_position_us, game_camera_position_us + 0x10, 1, 120, 0);
        camera_scripted_set_angles(0, cuboids_starship_phoenix_us + (((SparkleBurstToCamera3Data *)v)->unk_0C << 7) + 0x70);
        camera_scripted_set_position(0, cuboids_starship_phoenix_us + (((SparkleBurstToCamera3Data *)v)->unk_0C << 7) + 0x30);
        story_flags_us[0xDB] = 0;
        autosave_request_us(0, 3);
        D_L03_001DD67C = 0;
        for (j = 3; j >= 0; j--) {
            active_pad_indices_us[j] = -1;
        }
        for (j = 0; j < 8 && n < 5; j++) {
            if (pad_records_us[j].unk_558 != 0) {
                active_pad_indices_us[n] = j;
                n++;
            }
        }
        message_slot_show(0, 5, 0xE79, 1, 0, 0, 0);
    }
    if (hero_pad_us->pressed & 0x800) {
        request_level_change_us(3, 1);
    }
    if (listed_mobys_count_unfinished(a0, 1) < 2) {
        D_L03_001DD67C = 1;
        for (m = moby_list_head_starship_phoenix_us; m != 0; m = m->next) {
            if (m->oclass == 0x1B9B) {
                m->class_byte = 1;
            }
        }
    }
    if (listed_mobys_count_unfinished(a0, 0) < 2) {
        for (i = 0; i < 4; i++) {
            listed_moby_reset_to_start(a0, &D_L03_001DFA1C_0034A080[((s32 *)(v + 0x10))[i]]);
        }
        D_L03_001DD67C = 0;
    }
}
/* localdecomp:end func_L03_0034A080 */
