#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0045C2A0 */
extern u8 *func_L01_0045B958(u8 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_004395E0(void *);
extern void func_L01_0045BD10(void *, f32);
extern void func_L01_0045AA30(u8 *, void *);
extern s32 func_L01_004461B8(f32 *, f32 *, f32, f32, f32);
extern void func_L01_0045AA10(void *, f32);

extern s32 D_L01_001DFB40;

/* Runs a walker's jump against its animation: between the two outer frames it moves and falls,
   and sets the animation speed so the middle frame meets the apex and the last one the landing.
   Returns 1 and stops it once the animation's end bit is set. */
s32 func_L01_0045C2A0(u8 *moby, f32 takeoff_frame, f32 apex_frame, f32 land_frame) {
    u8 *walker;
    f32 heading;
    f32 frame;
    f32 fall_frames;
    f32 root;
    f32 roots[2];
    s32 root_count;

    walker = func_L01_0045B958(moby);
    if (walker == 0) {
        return 0;
    }
    heading = func_0038D160(*(f32 *)(walker + 0xA0), *(f32 *)(walker + 0xA4));
    frame = func_L01_004395E0(moby);
    if (moby[0x42] == moby[0x43] && takeoff_frame <= frame && frame <= land_frame) {
        if (!(*(s32 *)(walker + 0x38) & 0x10)) {
            func_L01_0045BD10(moby, heading);
        }
        *(f32 *)(walker + 0xA8) = *(f32 *)(walker + 0xA8) - *(f32 *)(walker + 0x2C);
        func_L01_0045AA30(moby, walker + 0xA0);
        if (0.0f < *(f32 *)(walker + 0xA8)) {
            *(f32 *)(moby + 0x48) = (apex_frame - frame) * 2.0f / (*(f32 *)(walker + 0xA8) / *(f32 *)(walker + 0x2C));
        } else if (*(f32 *)(moby + 0x18) > *(f32 *)(walker + 0x90)) {
            root_count = func_L01_004461B8(&roots[0], &roots[1], *(f32 *)(walker + 0x2C) * -0.5f,
                                  *(f32 *)(walker + 0xA8) - *(f32 *)(walker + 0x2C) * -0.5f,
                                  *(f32 *)(moby + 0x18) - *(f32 *)(walker + 0x90));
            fall_frames = 500.0f;
            if (root_count > 0) {
                root = roots[0];
                if (0.0f < root && root < 60.0f) {
                    fall_frames = root;
                }
            }
            *(f32 *)(moby + 0x48) = (land_frame - frame) * 2.0f / fall_frames;
        } else {
            *(f32 *)(moby + 0x18) = *(f32 *)(walker + 0x90);
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        if (*(f32 *)(moby + 0x48) > 5.0f) {
            *(f32 *)(moby + 0x48) = 5.0f;
        } else if (*(f32 *)(moby + 0x48) < 0.0f) {
            *(f32 *)(moby + 0x48) = 0.0f;
        }
    } else if (takeoff_frame <= 0.0f || takeoff_frame < frame) {
        func_L01_0045AA10(moby, heading);
        *(f32 *)(moby + 0x48) = 1.0f;
    }
    *(s32 *)(walker + 0xBC) = D_L01_001DFB40;
    if (moby[0x60] & 2) {
        qzero(walker + 0xA0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0045C2A0 */
