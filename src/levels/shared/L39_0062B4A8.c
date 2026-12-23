#include "common.h"

/* declared by functions of L39_00629DE0.c, which this file was cut from */
typedef int q128 __attribute__((mode(TI)));

/* localdecomp:start func_L39_0062B4A8 */
typedef struct { u8 pad[17]; u8 b11; } Info_0062B4A8;
typedef struct { u8 pad[72]; Info_0062B4A8 *info[1]; } Tbl_0062B4A8;
typedef struct {
    u8 pad0[36];
    Tbl_0062B4A8 *tbl;
    u8 pad28[0x40 - 0x28];
    u8 b40; u8 b41; u8 b42; u8 b43;
    f32 f44;
    u8 pad48[0x6C - 0x48];
    u8 b6C;
    u8 pad6D[0x7E - 0x6D];
    u8 b7E;
    u8 pad7F[0xA9 - 0x7F];
    u8 bA9;
} Sub_0062B4A8;
typedef struct {
    u8 pad0[0x610];
    f32 f610;
    f32 f614;
    s32 w618;
    s32 w61C;
    s32 w620;
    s32 w624;
    u8 pad628[0x1A05 - 0x628];
    u8 b1A05;
    u8 pad1A06[0x2448 - 0x1A06];
    s32 w2448;
    u8 pad244C[0x2524 - 0x244C];
    Sub_0062B4A8 *sub;
} Obj_0062B4A8;
extern q128 D_L39_00271500[];
extern s32 func_003C2D30(void *);
extern void func_003C8B18(void *, s32);
extern void func_001264E0(s32);
extern void func_003C29B0(void *);
extern void func_003C6EA0(void *, s32, u16);
extern void func_L39_0062B718(void *);
extern void func_L39_00622288(void *);

/* Starts an animation sequence on the hero's moby from a given keyframe, blending over blend
   ticks from the pose it was in (a negative blend picks a blend curve), and resets the hero's
   animation speed. */
void func_L39_0062B4A8(Obj_0062B4A8 *hero, s32 sequence, s32 keyframe, s32 flags, f32 blend) {
    Sub_0062B4A8 *moby = hero->sub;
    s32 pose_slot;
    if (hero->w618 & 2) {
        moby->f44 = 0;
    }
    pose_slot = func_003C2D30(moby);
    if (pose_slot >= 0) {
        func_003C8B18(moby, pose_slot | 0x300);
        func_001264E0(0);
        D_L39_00271500[pose_slot] = *(q128 *)moby;
        if (moby->b42 != 0xFF) {
            moby->bA9 = moby->b42;
        }
        D_L39_00271500[pose_slot] = *(q128 *)((u8 *)moby + 0x80);
        moby->b42 = 0xFF;
        moby->b40 = pose_slot;
    }
    moby->b41 = keyframe;
    moby->b43 = sequence;
    func_003C29B0(moby);
    if ((u32)(keyframe - 1) < 11 && !(flags & 8)) {
        func_003C6EA0(moby, sequence, keyframe);
    }
    hero->f610 = 1.0f;
    if (blend > 0.0f) {
        hero->f614 = 1.0f / blend;
        moby->f44 = 0;
        hero->w620 = -1;
    } else {
        hero->f614 = 1.0f;
        hero->w624 = 0;
        hero->w620 = (s32)-blend - 1;
        moby->f44 = 0;
    }
    func_L39_0062B718(hero);
    moby->b6C = moby->tbl->info[sequence]->b11;
    if (flags & 0x10) {
        moby->b7E |= 4;
    } else {
        moby->b7E &= ~4;
    }
    hero->w61C = 1;
    if (hero->b1A05 == 0 && sequence != hero->w2448) {
        func_L39_00622288(hero);
    }
}
/* localdecomp:end func_L39_0062B4A8 */
