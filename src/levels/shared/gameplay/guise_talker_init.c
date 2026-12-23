#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L22_003B6698 */
/* from the NTSC-U draft (func_L22_003B4E48) with PAL names and constants; the 0x40 store is a struct field so it does not depend on the `level_current` load (sched order) */
typedef int Q_003B6698 __attribute__((mode(TI)));
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
typedef struct { u8 pad[0x464]; u8 spent[1]; } GuiseTalkerSpentRecord;
extern GuiseTalkerSpentRecord guise_talker_spent_record;
typedef struct { u8 pad[0x40]; f32 f40; } GuiseTalkerPvarsScale;
extern u8 moby_kill_counts[];
extern s32 level_current;
__asm__(".extern D_001D545C, 16");

/* Initializes the talking creature: sets its draw and collision values, fills its pvars
   (turning, movement, damage and conversation settings), marks it already beaten if the level's
   kill table says so, creates the moby it holds when one is asked for, and picks the starting
   state. Always returns 0. */
s32 guise_talker_init(u8 *moby) {
    u8 *pvars;
    s32 uid, b, c;

    moby[0x30] = 64;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
    pvars = *(u8 **)(moby + 0x68);
    if (rand_below(2)) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    *(Q_003B6698 *)(pvars + 0x4E0) = *(Q_003B6698 *)(moby + 0x10);
    *(Q_003B6698 *)(pvars + 0x4F0) = *(Q_003B6698 *)(moby + 0x10);
    *(f32 *)(pvars + 0x448) = rand_range_signed(0.0f, 20.0f) * 0.017453292f;
    pvars[0x170] = 17;
    *(s32 *)(pvars + 0x390) = 100;
    *(s32 *)(pvars + 0x394) = 167;
    *(f32 *)(pvars + 0x35C) = 2.7925267f;
    *(f32 *)(pvars + 0x358) = -2.7925267f;
    *(f32 *)(pvars + 0x354) = 1.5707964f;
    pvars[0x1A8] = 4;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    if (rand_below(2)) {
        pvars[0x176] = 9;
        pvars[0x1D3] = 17;
        pvars[0x1D2] = 11;
    } else {
        pvars[0x1D3] = 19;
        pvars[0x176] = 10;
        pvars[0x1D2] = 10;
    }
    *(f32 *)(pvars + 0x17C) = 0.3f;
    *(f32 *)(pvars + 0x180) = 0.020000001f;
    *(f32 *)(pvars + 0x184) = 0.010000001f;
    *(f32 *)(pvars + 0x188) = 0.014f;
    *(f32 *)(pvars + 0x18C) = 0.00080000004f;
    pvars[0x1DA] = 4;
    pvars[0x1DB] = 255;
    pvars[0x1A9] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    *(f32 *)(pvars + 0x1A0) = *(f32 *)(moby + 0x18) - 10.0f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x70) = 0.5f;
    *(f32 *)(pvars + 0x74) = 0.25f;
    *(f32 *)(pvars + 0x78) = 0.65f;
    *(f32 *)(pvars + 0x80) = 1.553343f;
    *(f32 *)(pvars + 0xA0) = 0.17453292f;
    *(f32 *)(pvars + 0x9C) = 0.002f;
    *(f32 *)(pvars + 0xA4) = 0.3f;
    walker_set_params(moby, 0.0032000002f, 0.050000004f, 0.0050265486f, 0.12566371f);
    pvars[0x58] = 20;
    pvars[0x5A] = 14;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(u16 *)(pvars + 0x34) = 1;
    }
    uid = *(u16 *)(moby + 0xB2);
    if (guise_talker_spent_record.spent[(s16)uid] || (b = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)], b = (uid & 1) ? (b >> 4) & 7 : b & 7)) {
        pvars[0x3E] = 1;
    } else {
        pvars[0x3E] = 3;
    }
    pvars[0x39] = 1;
    ((GuiseTalkerPvarsScale *)pvars)->f40 = 0.5f;
    if (level_current == 22) {
        pvars[0x64] = 0;
        pvars[0x3F] = 0;
    }
    *(s32 *)(pvars + 0x450) = 0;
    *(s32 *)(pvars + 0x4AC) = -1;
    *(s32 *)(pvars + 0x454) = 0;
    *(s32 *)(pvars + 0x458) = 0;
    *(s32 *)(pvars + 0x45C) = 0;
    *(s32 *)(pvars + 0x490) = 0;
    *(s32 *)(pvars + 0x494) = 0;
    *(s32 *)(pvars + 0x498) = 0;
    *(s32 *)(pvars + 0x49C) = 0;
    *(s32 *)(pvars + 0x4A0) = 0;
    *(s32 *)(pvars + 0x4A4) = 0;
    *(s32 *)(pvars + 0x460) = 0;
    *(s32 *)(pvars + 0x480) = 0;
    *(s32 *)(pvars + 0x484) = 0;
    *(s32 *)(pvars + 0x48C) = 0;
    *(s32 *)(pvars + 0x47C) = 0;
    uid = *(u16 *)(moby + 0xB2);
    if (guise_talker_spent_record.spent[(s16)uid] || (c = moby_kill_counts[((s16)uid >> 1) + (level_current << 10)], (uid & 1) ? (c >> 4) & 7 : c & 7)) {
        (*(s32 *)(pvars + 0x4A0))++;
    }
    if (*(s32 *)(pvars + 0x488)) {
        *(u8 **)(pvars + 0x48C) = moby_spawn(0x1A3C, 128);
        if (*(u8 **)(pvars + 0x48C)) {
            moby_follow_parent(*(u8 **)(pvars + 0x48C), moby);
            (*(u8 **)(pvars + 0x48C))[0x30] = 0;
            *(u16 *)(*(u8 **)(pvars + 0x48C) + 0x32) = *(u16 *)(moby + 0x32);
            *(s32 *)(*(u8 **)(pvars + 0x48C) + 0x98) = 0;
            *(u16 *)(*(u8 **)(pvars + 0x48C) + 0x34) |= 2;
        }
    }
    rand_below(10);
    if (*(s32 *)(pvars + 0x470) != -1) {
        moby_anim_blend(moby, 0, rand_below((*(u8 **)(*(u8 **)(moby + 0x24) + 0x48))[0x10]), 0);
        moby_set_state(moby, 1, 0);
    } else {
        moby_anim_blend(moby, 0, rand_below((*(u8 **)(*(u8 **)(moby + 0x24) + 0x48))[0x10]), 0);
        moby_set_state(moby, 4, 1);
    }
    return 0;
}
/* localdecomp:end func_L22_003B6698 */
