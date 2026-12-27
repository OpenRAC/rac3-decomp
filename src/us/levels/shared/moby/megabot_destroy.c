#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

/* localdecomp:start func_L06_00351418 */
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad24[4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} MegabotCameraShake;
extern MegabotCameraShake D_L06_001E1700_00351418;
extern u8 zero_vector_megabot[8];
extern void moby_killed_us(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 explosion_spawn_us(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_remove_us(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} MegabotRecordUnk260;


/* Destroys a moby and its partner (a1 + 0x260): calls moby_killed, plays two sounds, spawns a
 * particle burst and crate debris at both, then removes both with moby_remove. */
void megabot_destroy_us(u8 *a0, struct MegabotRecord *a1) {
    vu0_v4 v;

    moby_killed_us(a0, 0, 3);
    if (a1->unk_5E == 0) {
        moby_play_sound_us(0xC, 0, a0);
        moby_play_sound_us(0xF, 0, a0);
        *(vu0_q *)&v = ((MegabotRecordUnk260 *)a1->unk_260)->unk_10;
        v.z = v.z + 0.5f;
        explosion_spawn_us((f32 *)&v, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.5f, 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        D_L06_001E1700_00351418.unk_20 = 0.1f;
        D_L06_001E1700_00351418.unk_28 = 0x1E;
        D_L06_001E1700_00351418.unk_2C = 0;
        crate_debris_spawn_us(a1->unk_260, 0xFF, zero_vector_megabot, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        crate_debris_spawn_us(a0, 0x3F, zero_vector_megabot, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    }
    moby_remove_us(a1->unk_260);
    moby_remove_us(a0);
}
/* localdecomp:end func_L06_00351418 */
