#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00331958 */
typedef struct ArenaObstacleGroupVars {
    u8 unk_00;
    u8 pad1[0xB];
} ArenaObstacleGroupVars;
typedef struct Tab_332098 {
    u8 pad0[4];
    ArenaObstacleGroupVars *ents;
    u8 pad8[8];
} Tab_332098;
typedef struct ArenaItemDispenseVars {
    u8 pad0[0x50];
    s32 slot[8];
    u8 pad70[0x9E - 0x70];
    u8 unk_9E;
    u8 unk_9F;
} ArenaItemDispenseVars;
extern Tab_332098 D_L07_002B0D40_00331958[];
__asm__(".extern D_L07_002B0D40_00331958, 16");
extern u8 *D_L07_001DF41C_00331958;
__asm__(".extern D_L07_001DF41C_00331958, 16");
extern s32 arena_item_count(void);
extern s32 arena_special_item_out(void *);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern s32 item_machine_request_item(void *, s32);
extern s32 sound_stream_queue_idle_frames(void);
extern void sound_stream_queue_add(s32, void *, s32, s32);

/* Updates a ring of eight slots for the object from a table entry: spreads the active count over
 * them with random rotation, calling `item_machine_request_item` to switch each on or off and playing a sound
 * when one first lights. */
void arena_items_dispense_us(struct Moby *obj) {
    ArenaItemDispenseVars *vars = obj->pvar;
    ArenaObstacleGroupVars *ent = D_L07_002B0D40_00331958[vars->unk_9E].ents + vars->unk_9F;
    s32 flag;
    s32 diff;
    s32 rnd;
    s32 acc;
    s32 i;
    s32 k;
    s32 carry;
    u8 *p;

    if (ent->unk_00 == 0) {
        return;
    }
    diff = 8 - arena_item_count();
    flag = ent->unk_00 == 2;
    if (flag) {
        if (arena_special_item_out(obj) != 0) {
            flag = 0;
        }
    }
    if (diff != 0) {
        rnd = rand_below_us(8);
        acc = 4;
        for (i = 0; i < 8; i++) {
            if ((vars->unk_9F & 1) != (i & 1)) {
                continue;
            }
            k = rnd + i;
            acc += diff;
            if (k >= 8) {
                k -= 8;
            }
            carry = 0;
            if (acc >= 8) {
                acc -= 8;
                carry = 1;
            }
            p = D_L07_001DF41C_00331958 + (vars->slot[k] << 8);
            if (flag) {
                if (item_machine_request_item(p, 1) == 0) {
                    continue;
                }
                if (sound_stream_queue_idle_frames() != 0) {
                    sound_stream_queue_add((u8)rand_int_us(0x25, 0x26), obj, 0, 0x78);
                }
                flag = 0;
            } else if (carry) {
                item_machine_request_item(p, 0);
            }
        }
    }
}
/* localdecomp:end func_L07_00331958 */
