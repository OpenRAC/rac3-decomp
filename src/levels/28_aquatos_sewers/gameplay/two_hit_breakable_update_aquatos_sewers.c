#include "common.h"

typedef struct { u8 pad[0x464]; u8 spent[1]; } S_00395B70;

/* localdecomp:start func_L28_00395B70 */
extern S_00395B70 D_L28_00234A80;
extern u8 D_1BBE90[];
extern s32 D_001D545C;
extern u8 D_L28_001D66B0[8];
extern s32 func_L01_00447490(u8 *, s32, s32);
extern void func_L01_00456230(u8 *, s32);
extern void func_003A52A0(s32, s32, void *);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_L01_00451FE0(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32,
                              s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_003C2880(u8 *);

/* Update of a breakable that takes two hits. On the second it plays a sound, spawns an effect
   moby and debris, adds one to its saved destroy count (the moby_kill_counts nibble for its id,
   capped at 7) and removes itself; a new one removes itself at once if that count is already
   non-zero. */
void func_L28_00395B70(u8 *moby) {
    s32 *hits_left = *(s32 **)(moby + 0x68);
    u8 *effect;
    s32 uid;
    s32 saved_uid;
    s32 destroy_count;

    if (moby[0x20] == 0) {
        uid = *(u16 *)(moby + 0xB2);
        if (D_L28_00234A80.spent[(s16)uid] == 0) {
            destroy_count = D_1BBE90[((s16)uid >> 1) + (D_001D545C << 10)];
            if (uid & 1)
                destroy_count = (destroy_count >> 4) & 7;
            else
                destroy_count = destroy_count & 7;
            if (destroy_count == 0) {
                hits_left[0] = 2;
                moby[0x20] = 1;
                goto next;
            }
        }
        func_003C2880(moby);
        return;
    }
next:
    if (func_L01_00447490(moby, 0x10000, 0) != 0) {
        hits_left[0] -= 1;
        func_L01_00456230(moby, 1);
        if (hits_left[0] == 0) {
            func_003A52A0(0, 0, moby);
            effect = func_003C24B0(0x8C4, 0x80);
            func_L01_00456160(effect, moby);
            *(f32 *)(effect + 0x18) += 1.5f;
            func_L01_00451FE0(moby, 15, D_L28_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255,
                              -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
            saved_uid = *(u16 *)(moby + 0xB2);
            if (saved_uid & 1) {
                if (((D_1BBE90[((s16)saved_uid >> 1) + (D_001D545C << 10)] >> 4) & 7) != 7)
                    D_1BBE90[((s16)saved_uid >> 1) + (D_001D545C << 10)] += 0x10;
            } else {
                if ((D_1BBE90[((s16)saved_uid >> 1) + (D_001D545C << 10)] & 7) != 7)
                    D_1BBE90[((s16)saved_uid >> 1) + (D_001D545C << 10)] += 1;
            }
            func_003C2880(moby);
        } else {
            moby[0xA8] = 0xFF;
        }
    }
}
/* localdecomp:end func_L28_00395B70 */
