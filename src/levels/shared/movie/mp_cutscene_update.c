#include "common.h"

/* localdecomp:start func_L39_005FC688 */
#include "vu0.h"

typedef struct { u8 p0[0xC]; f32 fC; u8 p10[0x24]; u16 h34; u8 p36[0xA]; u8 b40; u8 b41; u8 p42[2]; f32 f44; u8 p48[0x19]; u8 b61; u8 p62; u8 b63; u8 p64[4]; u8 *w68; u8 p6C[3]; u8 b6F; u8 p70[0x44]; s16 hB4; } O_005FC688;
typedef struct { u8 p0[0x34]; s32 elapsed_frames; s32 chunk_frame; s32 chunk; s16 total_frames; u8 p42[2]; s16 moby_count; u8 p46[2]; s16 h48; u8 p4A[0x16]; s8 finished; u8 p61[0x13F]; O_005FC688 *mobys[1]; } G_005FC688;
typedef struct { u8 p0[0x1A4]; s32 w1A4; } P_005FC688;

extern G_005FC688 D_L39_0025CEC0;
extern u8 D_L39_0025F500[];
extern f32 D_L39_0024B9D0;
extern s32 D_L39_00240468;
extern P_005FC688 *D_L39_00241164;
extern s32 D_001A5810[];
extern s16 D_L39_00225664[];

extern void func_00392C48(void *);
extern s32 func_L39_005BF840(s32, s32);
extern void func_L39_005FBDD8(void);
extern void func_L04_00433E40(void);
extern void func_003CD058(void);
extern void func_L39_005F3828(void);
extern void func_003CD350(void);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L39_005C18C8(void);
extern s32 func_L39_0059A4A8(void *);
extern void func_L39_005C2B10(s32);
extern void func_L39_005A4C78(void);
extern s32 func_L39_005A4BE8(s32);
extern s32 func_L39_005FC4C0(void);
extern void func_003C29B0(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C7C38(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_L01_004472C0(void *);
extern void func_L39_0059E8D0(void);
extern void func_L39_005F1718(void);
extern void func_003D0B20(void);
extern void func_L39_005ABA28(void);
extern void func_L39_005FBE08(void);

/* One frame of an in-engine cutscene: handles fading and button skipping, streams the next
   chunk, moves the camera and poses every scene moby between two animation frames, and leaves
   the mode when the scene ends or is skipped. */
void func_L39_005FC688(void) {
    s32 k;
    s32 chunk_frames;
    s32 skip;
    s32 ended;
    s32 camera_cut;
    s32 i;
    vu0_v4 a, b;

    if (D_L39_0025CEC0.finished != 0) {
        return;
    }
    if (D_L39_0025CEC0.total_frames == 0) {
        func_00392C48(D_L39_0025F500);
        D_L39_0025CEC0.finished = 1;
        func_L39_005BF840(0, 0);
        return;
    }
    if (D_L39_0025CEC0.total_frames < D_L39_0025CEC0.elapsed_frames + 15) {
        k = D_L39_0025CEC0.total_frames - 15;
        D_L39_0024B9D0 = (f32)(D_L39_0025CEC0.elapsed_frames - k) * 0.06666667f;
    }
    func_L39_005FBDD8();
    func_L04_00433E40();
    func_003CD058();
    func_L39_005F3828();
    func_003CD350();
    D_L39_0025CEC0.chunk_frame++;
    D_L39_0025CEC0.elapsed_frames++;
    if (D_L39_0025CEC0.elapsed_frames < 25) {
        func_003C4138(&D_L39_0024B9D0, 0.0f, 0.048000004f);
        if (D_L39_0024B9D0 > 1.0f) {
            D_L39_0024B9D0 = 1.0f;
        }
    }
    if (D_L39_0025CEC0.elapsed_frames >= D_L39_0025CEC0.h48) {
        func_L39_005C18C8();
    }
    skip = 0;
    ended = D_L39_0025CEC0.elapsed_frames >= D_L39_0025CEC0.total_frames;
    if (D_L39_0025CEC0.elapsed_frames >= 15 && D_L39_0024B9D0 == 0.0f) {
        if (!(D_L39_00240468 & 0x80)) {
            s32 f = D_L39_00240468 & ~0xC0;
            if (f != 2) {
                if (f == 0 && (D_L39_00241164->w1A4 & 0x9FF)) {
                    skip = 1;
                } else {
                    s32 m = D_L39_00241164->w1A4 & 0x800;
                    skip = m != 0;
                }
            }
        }
    }
    if (skip) {
        D_L39_00240468 &= ~0x80;
        D_L39_0025F500[0x64] = 1;
        func_00392C48(D_L39_0025F500);
        D_L39_0025CEC0.finished = 1;
        func_L39_005BF840(0, 0);
    } else if (ended) {
        D_L39_00240468 &= ~0x80;
        D_L39_0025CEC0.finished = 1;
        if (func_L39_0059A4A8(D_L39_0025F500) == 0) {
            func_L39_005BF840(0, 0);
        }
    } else {
        chunk_frames = 0x60;
        if (D_001A5810[0]) {
            chunk_frames = 0x50;
        }
        if (D_L39_0025CEC0.chunk_frame >= chunk_frames) {
            D_L39_0025CEC0.chunk++;
            if (D_L39_00225664[0] != 0) {
                func_L39_005C2B10(1);
            }
            func_L39_005A4C78();
            func_L39_005A4BE8(D_L39_0025CEC0.chunk + 1);
        }
        camera_cut = func_L39_005FC4C0();
        for (i = 0; i < D_L39_0025CEC0.moby_count; i++) {
            O_005FC688 *moby = D_L39_0025CEC0.mobys[i];
            u8 *positions;
            s32 h = D_L39_0025CEC0.chunk_frame >> 1;
            moby->b41 = h + 1;
            moby->b40 = h;
            func_003C29B0(moby);
            moby->f44 = (f32)(D_L39_0025CEC0.chunk_frame & 1) * 0.5f;
            if (camera_cut != 0 && (D_L39_0025CEC0.chunk_frame & 1) && moby->hB4 == 0) {
                moby->f44 = 1.0f;
            }
            positions = moby->w68;
            func_0038CE20(&a, positions + moby->b40 * 16, 1.0f - moby->f44);
            func_0038CE20(&b, positions + moby->b41 * 16, moby->f44);
            vec_add_ab((u8 *)moby + 0x10, &a, &b);
            moby->b61 = 0xFF;
            func_003C7C38(moby);
            if (moby->b63) {
                if (D_L39_0025CEC0.chunk != 0 && D_L39_0025CEC0.chunk_frame < 16) {
                    f32 d = func_0038CF00(moby, (u8 *)moby + 0xF0);
                    if (d < 20.0f) {
                        f32 s = (f32)D_L39_0025CEC0.chunk_frame * 0.0625f;
                        func_0038CDF8(moby, (u8 *)moby + 0xF0, moby, s);
                        moby->fC += d * (1.0f - s);
                    }
                } else {
                    *(vu0_q *)((u8 *)moby + 0xF0) = *(vu0_q *)moby;
                    moby->h34 |= 0x100;
                }
            }
            if (moby->b6F) {
                func_L01_004472C0(moby);
            }
        }
    }
    func_L39_0059E8D0();
    func_L39_005F1718();
    func_003D0B20();
    func_L39_005ABA28();
    func_L39_005FBE08();
}
/* localdecomp:end func_L39_005FC688 */
