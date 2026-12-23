#include "common.h"

typedef struct S_L30_00346278_inner {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    s32 f20;
} S_L30_00346278_inner;
typedef struct S_L30_00346278 {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x4C];
    S_L30_00346278_inner *f68;
} S_L30_00346278;

/* declared by functions of L30_00346230.c, which this file was cut from */
void func_L30_00346320(void *);
void func_L30_00346600(void *);

/* localdecomp:start func_L30_00346320 */
typedef struct S_00346320 {
    f32 progress;
    u8 pad4[0x14];
    f32 travel;
    f32 top_z;
    s32 sound_slot;
} S_00346320;

typedef struct H_00346320 {
    u8 pad0[0x25C0];
    void *p25C0;
} H_00346320;

extern H_00346320 D_1A4BE0_00346320;
extern u8 D_1A30B0[];
extern void *D_001ED080[];
extern f32 D_L30_001DCF38;
__asm__(".extern D_L30_001DCF38, 4");

extern s32 func_L01_004561B8(void *);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038D0B0(f32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern void func_L30_003467C0(void *);

/* Runs the crusher's current state: 1 rests at the top, 2 comes down (damaging what is below), 3
   lies at the bottom with a looping sound, 4 eases back up and turns its collision back on once
   the hero is not inside it. */
void func_L30_00346320(void *moby_ptr) {
    u8 *moby = moby_ptr;
    S_00346320 *pvars = *(S_00346320 **)(moby + 0x68);
    u8 *slot;
    f32 wave;
    s32 hit_count;
    s32 i;

    switch (moby[0x20]) {
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->sound_slot != -1) {
                slot = D_1A30B0 + (pvars->sound_slot << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    func_003A4F28(pvars->sound_slot);
                }
            }
            pvars->sound_slot = -1;
            pvars->sound_slot = func_003A52A0(1, 0, moby);
        }
        *(f32 *)(moby + 0x18) = pvars->top_z - pvars->travel;
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->sound_slot != -1) {
                slot = D_1A30B0 + (pvars->sound_slot << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    func_003A4F28(pvars->sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        *(f32 *)(moby + 0x18) = pvars->top_z;
        break;
    case 2:
        if (pvars->sound_slot != -1) {
            slot = D_1A30B0 + (pvars->sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                goto play2;
            }
        }
        pvars->sound_slot = func_003A52A0(0, 4, moby);
    play2:
        *(f32 *)(moby + 0x18) = pvars->top_z - pvars->progress * pvars->travel;
        func_L30_003467C0(moby);
        break;
    case 4:
        if (pvars->sound_slot != -1) {
            slot = D_1A30B0 + (pvars->sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                goto play4;
            }
        }
        pvars->sound_slot = func_003A52A0(0, 4, moby);
    play4:
        wave = func_0038D0B0(pvars->progress * 3.1415927f + -1.5707964f);
        *(f32 *)(moby + 0x18) = pvars->top_z - (1.0f - (wave * 0.5f + 0.5f)) * pvars->travel;
        if (*(s32 *)(moby + 0x98) == 0) {
            hit_count = func_003D4D00(moby + 0x10, 0x10, moby, 0, D_L30_001DCF38);
            i = 0;
            if (hit_count != 0) {
                for (; i < hit_count; i++) {
                    if (D_001ED080[i] == D_1A4BE0_00346320.p25C0) {
                        break;
                    }
                }
                if (i != hit_count) {
                    break;
                }
            }
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        break;
    }
}
/* localdecomp:end func_L30_00346320 */

/* localdecomp:start func_L30_00346600 */
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L30_00427F30(void *, s32, f32, f32, f32, f32, s32);
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 D_L30_001DF2C0;

typedef struct {
    f32 progress;
    s32 lower_frames;
    s32 raise_frames;
    s32 down_frames;
    s32 up_frames;
    s32 phase_offset;
} S_00346600;

/* Works out where the crusher is in its cycle from the frame counter and its phase offset,
   stores the progress through that part (0 to 1) and switches state when a new part begins.
   Landing at the bottom throws up a ring of smoke. */
void func_L30_00346600(void *moby_ptr) {
    u8 *moby = moby_ptr;
    S_00346600 *pvars = *(S_00346600 **)(moby + 0x68);
    s32 cycle_frame;

    cycle_frame = (D_L30_001DF2C0 + pvars->phase_offset) % (pvars->up_frames + pvars->lower_frames + pvars->down_frames + pvars->raise_frames);
    if (cycle_frame < pvars->up_frames) {
        pvars->progress = (f32)cycle_frame / (f32)pvars->up_frames;
        if (moby[0x20] != 1) {
            func_L01_004450F0(moby, 1, -1);
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        return;
    }
    cycle_frame -= pvars->up_frames;
    if (cycle_frame < pvars->lower_frames) {
        pvars->progress = (f32)cycle_frame / (f32)pvars->lower_frames;
        if (moby[0x20] != 2) {
            func_L01_004450F0(moby, 2, -1);
        }
        return;
    }
    cycle_frame -= pvars->lower_frames;
    if (cycle_frame < pvars->down_frames) {
        pvars->progress = (f32)cycle_frame / (f32)pvars->down_frames;
        if (moby[0x20] != 3) {
            func_L01_004450F0(moby, 3, -1);
            func_L30_00427F30(moby + 0x10, 0x10, 4.0f, 0.5f, 0.5f, 2.0f, 0x20);
        }
        return;
    }
    cycle_frame -= pvars->down_frames;
    pvars->progress = (f32)cycle_frame / (f32)pvars->raise_frames;
    if (moby[0x20] != 4) {
        func_L01_004450F0(moby, 4, -1);
    }
}
/* localdecomp:end func_L30_00346600 */

/* localdecomp:start func_L30_003467C0 */
#include "vu0.h"

typedef struct E_003467C0 {
    u8 pad0[0x20];
    s32 flags;
    u8 pad24[0xC];
} E_003467C0;

typedef struct H_003467C0 {
    u8 pad0[0x25C0];
    void *p25C0;
} H_003467C0;

extern H_003467C0 D_1A4BE0;
extern void *D_001ED080[];
extern f32 D_L30_001DCF38;
__asm__(".extern D_L30_001DCF38, 4");

extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);

/* Damages whatever is under the descending crusher, pushing it down. If the hero is among the
   things touched, switches the crusher's collision off so he is not trapped inside it. */
void func_L30_003467C0(void *moby_ptr) {
    u8 *moby = moby_ptr;
    f32 push[4] __attribute__((aligned(16)));
    E_003467C0 damage;
    s32 hit_count;
    s32 i;

    qzero(push);
    push[2] = -1.0f;
    push[3] = 1.0f;
    func_L01_00446760(&damage, moby, 1, 20.0f, push);
    damage.flags |= 1;
    hit_count = func_003D4D00(moby + 0x10, 0x10, moby, &damage, D_L30_001DCF38);
    if (hit_count != 0) {
        for (i = 0; i < hit_count; i++) {
            if (D_001ED080[i] == D_1A4BE0.p25C0) {
                *(s32 *)(moby + 0x98) = 0;
                break;
            }
        }
        push[2] += 1.0f;
    }
}
/* localdecomp:end func_L30_003467C0 */
