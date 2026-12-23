#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003F1E48 */
extern s32 frame_counter;
extern u8 *moby_get_walker(u8 *);
extern f32 vec_distance_xy(void *, void *);
extern void walker_probe_ground(u8 *, u8 *, f32);
extern void walker_move_and_collide(u8 *, u8 *, Vec4 *, Vec4 *);
extern void walker_check_ground(u8 *, u8 *, void *);
extern void walker_lean_into_turn(u8 *, u8 *, f32);
extern void walker_timer_stop(void);

/* walker_follow_goal: one walk step towards a goal: returns 0 when within the walker's arrival distance (+0x34), 8 for a moby without a walker; else, once a frame, runs the walker (`walker_move_and_collide`, steering, speed, collision) and returns its state (+0x94).
 * @param moby the walking moby
 * @param goal point to walk to
 * @param speed speed factor */
s32 walker_follow_goal(u8 *moby, void *goal, f32 speed) {
    u8 *walker;
    Vec4 pos;
    Vec4 out;
    s32 flags;
    s32 t;
    s32 g;

    walker = moby_get_walker(moby);
    if (vec_distance_xy(moby + 0x10, goal) < *(f32 *)(walker + 0x34)) {
        return 0;
    }
    if (walker == 0) {
        return 8;
    }
    g = frame_counter;
    if (g != *(s32 *)(walker + 0xBC)) {
        flags = *(s32 *)(walker + 0x38);
        *(s32 *)(walker + 0x38) = flags | 4;
        *(s32 *)(walker + 0xA8) = 0;
        *(s32 *)(walker + 0x98) = *(s32 *)(walker + 0x94);
        *(s32 *)(walker + 0x94) = 0;
        pos = *(Vec4 *)(moby + 0x10);
        t = *(s32 *)(walker + 0xBC);
        if (g - t >= 2 || t == 0) {
            walker_probe_ground(moby, walker, 0.0f);
            *(f32 *)(walker + 0xB4) = 0.0f;
            *(u8 *)(walker + 0xEA) = 0xFF;
            *(s32 *)(walker + 0x9C) &= ~2;
            *(s32 *)(walker + 0x80) = 0;
        }
        *(s32 *)(walker + 0xBC) = frame_counter;
        walker_move_and_collide(moby, walker, &pos, &out);
        walker_check_ground(moby, walker, goal);
        walker_lean_into_turn(moby, walker, speed);
        walker_timer_stop();
        *(s32 *)(walker + 0x38) = flags;
    }
    return *(s32 *)(walker + 0x94);
}
/* localdecomp:end func_L40_003F1E48 */
