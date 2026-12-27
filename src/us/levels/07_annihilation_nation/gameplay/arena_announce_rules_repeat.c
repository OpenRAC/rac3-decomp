#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00334870 */
typedef struct {
    u8 pad0[0xC];
    u8 unk_0C;
    u8 pad0D[3];
} E_00334870;
typedef struct {
    u8 pad0[2];
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    s32 unk_08;
} R_00334870;

extern E_00334870 D_L07_002B0D40_00334870[];
extern R_00334870 *arena_objective_get(s32, s32);
extern void sound_stream_queue_add(s32, void *, s32, s32);
extern s32 rand_int_us(s32, s32);

/* Picks a line id for `sound_stream_queue_add` from the entry's record (fields at +4, +2, +8, +3), falls
 * back to 0x3A when its flag is set, else a random 0x27-0x29, and starts it for the moby. */
void arena_announce_rules_repeat_us(struct Moby *obj)
{
    u8 *p = obj->pvar;
    s32 done = 0;
    R_00334870 *r;

    if (((E_00334870 *)((p[0x9E] << 4) + (s32)D_L07_002B0D40_00334870))->unk_0C == 0) {
        r = arena_objective_get(p[0x9E], p[0x9F]);
        if (r->unk_04 != -1) {
            sound_stream_queue_add(0x2B, obj, 0, 0x78);
            done = 1;
        }
        if (done == 0 && r->unk_02 != 0) {
            sound_stream_queue_add(0x37, obj, 0, 0x78);
            done = 1;
        }
        if (done == 0 && r->unk_08 != -1) {
            sound_stream_queue_add(0x2E, obj, 0, 0x78);
            done = 1;
        }
        if (done == 0 && r->unk_03 != 0) {
            sound_stream_queue_add(0x30, obj, 0, 0x78);
            done = 1;
        }
    } else {
        sound_stream_queue_add(0x3A, obj, 0, 0x78);
        done = 1;
    }
    if (done == 0) {
        sound_stream_queue_add((u8)rand_int_us(0x27, 0x29), obj, 0, 0x78);
    }
}
/* localdecomp:end func_L07_00334870 */
