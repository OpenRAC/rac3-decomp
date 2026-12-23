#include "common.h"

/* localdecomp:start func_L39_005515E8 */
void func_L39_00551660(void *);
extern s32 func_L39_00551918(u8 *);
extern s32 func_L39_00552070(u8 *);
extern void func_003C2880(u8 *);
extern void func_L01_00404A10(void *, u8 *);

/* Advances the shot's trail and beam and queues their drawing; once both have faded and the shot
   has ended (state 2), removes the moby. */
void func_L39_005515E8(u8 *moby) {
    s32 trail_alive = func_L39_00551918(moby);
    s32 beam_alive = func_L39_00552070(moby);
    if (trail_alive == 0 && beam_alive == 0) {
        if (moby[32] == 2) {
            func_003C2880(moby);
        }
    } else {
        func_L01_00404A10(func_L39_00551660, moby);
    }
}
/* localdecomp:end func_L39_005515E8 */

/* localdecomp:start func_L39_00551660 */
void func_L39_00551A38(void);
void func_L39_005521F8(void *);

/* Draw callback of a live shot: draws its ribbon trail and its beam. Skips mobys in state 0xFE
   or 0xFD. */
void func_L39_00551660(void *moby) {
    if (moby != 0) {
        u8 state = *(u8 *)((char *)moby + 0x20);
        if (state != 0xFE) {
            if (state == 0xFD) {
                return;
            }
            func_L39_00551A38();
            func_L39_005521F8(moby);
        }
    }
}
/* localdecomp:end func_L39_00551660 */

/* localdecomp:start func_L39_005516B0 */
typedef int u128_005516B0 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128_005516B0 pos;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
} R_005516B0;

extern u8 D_L39_003C13E0[];
extern void func_L39_005517C8(u8 *rec, s32 index);
extern f32 func_L01_0044AE78(f32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B4468(f32, f32);

/* Appends a point to the shot's trail at the given position, with a starting angle that follows
   its index, a random spin and drift, and radius 0.25. */
void func_L39_005516B0(u8 *moby, u128_005516B0 *point) {
    u8 *shot = *(u8 **)(moby + 0x68);
    s32 index = *(s16 *)(shot + 0x30);
    s32 slot = shot[0x3A];
    s32 offset;
    R_005516B0 *rec;
    f32 angle;

    offset = slot * 0x12C0 + index * 0x30;
    *(u128_005516B0 *)(D_L39_003C13E0 + offset + 0x10) = *point;
    angle = func_L01_0044AE78((f32)index * 0.69813168f);
    offset = slot * 0x12C0;
    rec = (R_005516B0 *)(D_L39_003C13E0 + (index * 0x30 + offset));
    rec->f20 = angle;
    rec->f28 = func_L39_005B4410(3.0f, 3.0f) * 0.017453292f;
    rec->f24 = 0.25f;
    rec->f2C = func_L39_005B4468(0.01f, 0.2f) * 0.020000001f;
    func_L39_005517C8(D_L39_003C13E0 + offset, index);
    *(s16 *)(shot + 0x30) += 1;
}
/* localdecomp:end func_L39_005516B0 */
