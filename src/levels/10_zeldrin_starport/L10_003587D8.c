#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003587D8 */
typedef struct { u8 p0[0x30]; u8 motion_record[0x3C]; s32 flags; vu0_v4 home; vu0_v4 homerot; s32 end_cuboid; f32 travel_frames; f32 t; s16 new_class; u8 start_at_end; u8 one_way; s8 start_anim; s8 leave_start_anim; s8 end_anim; s8 leave_end_anim; u8 fired; u8 ride_frames; u8 sound; u8 sound_loops; s32 sound_slot; } S_003587D8;
typedef struct { u8 p0[0x35C]; u8 *f35C; s32 f360; u8 p364[0xA]; s16 h36E; } H_003587D8;
extern H_003587D8 D_001A4BE0;
extern u8 D_001A30B0[];
extern s32 func_L01_0044C108(void *);
extern void func_003C3938(void *, s32, s32);
extern void func_L01_004450F0(s32, s32, s32);
extern void func_L05_00451150(void *,s32);
typedef struct { u8 pad0[0x30]; vu0_v4 pos; u8 pad40[0x30]; vu0_v4 rot; } Path53;
extern Path53 *D_L10_001DF380;
extern Path53 *D_L10_001DF380_003587D8;
__asm__(".extern D_L10_001DF380, 4");
extern f32 func_0038D098(f32);
extern void func_L05_004512F8(void *,void *,void *,s32,f32);
extern s32 func_L05_00360A10(u8 *);

extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_003C4DA8(void *, void *, void *, void *);

/* Update for an animated platform that travels between its starting pose and a cuboid's pose. It
   plays a separate animation at each end and when leaving it, starts when triggered, when the
   hero is nearer the other end or after he has stood on it for 8 frames, and records its motion
   each frame so that riders are carried. */
void func_L10_003587D8(u8 *moby) {
    S_003587D8 *pvars = *(S_003587D8 **)(moby + 0x68);
    vu0_v4 prev_position, prev_angles, movement;
    s32 anim_ready, hero_at_other_end;

    prev_position = *(vu0_v4 *)(moby + 0x10);
    prev_angles = *(vu0_v4 *)(moby + 0xF0);
    if (func_L01_0044C108(moby + 0x10) == 0) return;
    if (D_001A4BE0.f35C == moby && D_001A4BE0.f360 >= 2 && D_001A4BE0.h36E <= 0) {
        pvars->ride_frames++;
    } else if (D_001A4BE0.f35C != moby && pvars->ride_frames != 0) {
        pvars->ride_frames--;
    }
    if (pvars->ride_frames >= 9) pvars->ride_frames = 8;
    /* States: 0 set up, 1 waiting at the start, 2 traveling out, 3 waiting at the far end, 4
       traveling back, 5 finished. */
    switch (moby[0x20]) {
    case 0:
        if (pvars->end_cuboid==-1 && pvars->start_anim==-1) {
            *(u16 *)(moby+0x34)|=2;
            func_L01_004450F0((s32)moby,6,-1);
            return;
        }
        pvars->flags |= 1;
        pvars->home = *(vu0_v4 *)(moby + 0x10);
        pvars->homerot = *(vu0_v4 *)(moby + 0xF0);
        func_L05_00451150(moby,pvars->new_class);
        pvars->fired = 0;
        if (pvars->start_at_end) {
            if (pvars->end_cuboid!=-1) {
                *(vu0_q *)(moby+0x10)=*(vu0_q *)&D_L10_001DF380[pvars->end_cuboid].pos;
                *(vu0_q *)(moby+0xF0)=*(vu0_q *)&D_L10_001DF380_003587D8[pvars->end_cuboid].rot;
            }
            pvars->t=1.0f;
            if (pvars->end_anim!=-1) func_003C3938(moby,pvars->end_anim,0);
            func_L01_004450F0((s32)moby,3,-1);
        } else {
        if (pvars->start_anim != -1) func_003C3938(moby, pvars->start_anim, 0);
        pvars->t = 0.0f;
        func_L01_004450F0((s32)moby, 1, -1);
        }
        break;
    case 1:
        anim_ready = 1;
        if (moby[0x60] & 2) {
            if (pvars->start_anim != -1) {
                if (moby[0x43] != pvars->start_anim) func_003C3A10(moby, pvars->start_anim, 0, 5);
                else *(s32 *)(moby + 0x48) = 0;
            } else {
                *(s32 *)(moby + 0x48) = 0;
            }
        }
        if (pvars->start_anim != -1 && moby[0x42] != pvars->start_anim) anim_ready = 0;
        hero_at_other_end = func_L05_00360A10(moby) == 0;
        if (anim_ready && pvars->fired == 0) {
            if (func_L01_00456250(moby) != 0 || hero_at_other_end || pvars->ride_frames >= 8) {
                pvars->fired = 1;
                if (pvars->leave_start_anim != -1 && moby[0x43] != pvars->leave_start_anim) func_003C3A10(moby, pvars->leave_start_anim, 0, 5);
                func_L01_004450F0((s32)moby, 2, -1);
                break;
            }
        }
        if (func_L01_00456250(moby) == 0 && pvars->ride_frames == 0) pvars->fired = 0;
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->sound_loops) pvars->sound_slot = func_003A52A0(pvars->sound, 4, moby);
            else func_003A52A0(pvars->sound, 0, moby);
        }
        pvars->t += 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
        if (pvars->t>1.0f) pvars->t=1.0f;
        func_L05_004512F8(moby,&pvars->home,&pvars->homerot,pvars->end_cuboid,(1.0f-func_0038D098(pvars->t*3.1415927f))*0.5f);
        if (moby[0x60] & 2) {
            if (pvars->end_anim != -1) {
                if (moby[0x43] != pvars->end_anim) func_003C3A10(moby, pvars->end_anim, 0, 5);
                else *(s32 *)(moby + 0x48) = 0;
            } else {
                *(s32 *)(moby + 0x48) = 0;
            }
        }
        if (1.0f <= pvars->t) {
            if (pvars->sound_loops) {
                if (pvars->sound_slot != -1) {
                    u8 *slot = &D_001A30B0[pvars->sound_slot << 7];
                    if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) func_003A4F28(pvars->sound_slot);
                }
                pvars->sound_slot = -1;
            }
            pvars->t = 1.0f;
            if (pvars->one_way) func_L01_004450F0((s32)moby,5,-1);
            else func_L01_004450F0((s32)moby, 3, -1);
        }
        break;
    case 3:
        anim_ready = 1;
        if (moby[0x60] & 2) {
            if (pvars->end_anim != -1) {
                if (moby[0x43] != pvars->end_anim) func_003C3A10(moby, pvars->end_anim, 0, 5);
                else *(s32 *)(moby + 0x48) = 0;
            } else {
                *(s32 *)(moby + 0x48) = 0;
            }
        }
        if (pvars->end_anim != -1 && moby[0x42] != pvars->end_anim) anim_ready = 0;
        hero_at_other_end = func_L05_00360A10(moby) == 1;
        if (anim_ready && pvars->fired == 0) {
            if (func_L01_00456250(moby) != 0 || hero_at_other_end || pvars->ride_frames >= 8) {
                pvars->fired = 1;
                if (pvars->leave_end_anim != -1 && moby[0x43] != pvars->leave_end_anim) func_003C3A10(moby, pvars->leave_end_anim, 0, 5);
                func_L01_004450F0((s32)moby, 4, -1);
                break;
            }
        }
        if (func_L01_00456250(moby) == 0 && pvars->ride_frames == 0) pvars->fired = 0;
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            if (pvars->sound_loops) pvars->sound_slot = func_003A52A0(pvars->sound, 4, moby);
            else func_003A52A0(pvars->sound, 0, moby);
        }
        pvars->t -= 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
        if (pvars->t<0.0f) pvars->t=0.0f;
        func_L05_004512F8(moby,&pvars->home,&pvars->homerot,pvars->end_cuboid,(1.0f-func_0038D098(pvars->t*3.1415927f))*0.5f);
        if (moby[0x60] & 2) {
            if (pvars->start_anim != -1) {
                if (moby[0x43] != pvars->start_anim) func_003C3A10(moby, pvars->start_anim, 0, 5);
                else *(s32 *)(moby + 0x48) = 0;
            } else {
                *(s32 *)(moby + 0x48) = 0;
            }
        }
        if (pvars->t <= 0.0f) {
            if (pvars->sound_loops) {
                if (pvars->sound_slot != -1) {
                    u8 *slot = &D_001A30B0[pvars->sound_slot << 7];
                    if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) func_003A4F28(pvars->sound_slot);
                }
                pvars->sound_slot = -1;
            }
            pvars->t = 0.0f;
            if (pvars->one_way) func_L01_004450F0((s32)moby,5,-1);
            else func_L01_004450F0((s32)moby, 1, -1);
        }
        break;
    case 5:
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
    if (moby[0x20] < 5) {
        vec_sub_ba(&movement, moby + 0x10, &prev_position);
        func_003C4DA8(pvars->motion_record, &movement, &prev_angles, moby + 0xF0);
    }
}
/* localdecomp:end func_L10_003587D8 */

/* localdecomp:start func_L10_00358F48 */
typedef struct {
    s32 mode;
    f32 top_height;
    s32 raise_cuboid;
    s32 lower_cuboid;
    s32 group;
    s32 sound_slot;
} S_358F48;
extern u8 D_001A4C60[];
extern u8 D_001A30B0[];
extern void func_L10_003591B0(void *);
extern int func_L10_003591F8(char *);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);

/* Update for a lift with a rise of 5 units. It rises when the hero enters one cuboid and sinks
   when he enters another; a lift of mode 1 whose moby group is not yet empty stays usable after
   reaching the top, otherwise it stays up for good. */
void func_L10_00358F48(u8 *moby) {
    S_358F48 *pvars = *(S_358F48 **)(moby + 0x68);
    u8 *slot;
    s32 sound_slot_index;
    f32 bottom_height;

    func_L10_003591B0(moby);
    /* States: 1 waiting at the bottom, 2 rising, 3 waiting at the top, 4 sinking, 5 called back
       down, 6 finished. */
    switch (moby[0x20]) {
    case 1:
        if (pvars->raise_cuboid != -1 && func_00382380(D_001A4C60, pvars->raise_cuboid, 0) != 0) {
            moby[0x20] = 2;
            pvars->sound_slot = func_003A52A0(0, 4, moby);
        }
        break;
    case 2:
        *(f32 *)(moby + 0x18) += 0.036000002f;
        if (pvars->top_height <= *(f32 *)(moby + 0x18)) {
            sound_slot_index = pvars->sound_slot;
            if (sound_slot_index != -1) {
                slot = D_001A30B0 + (sound_slot_index << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    func_003A4F28(sound_slot_index);
                }
            }
            pvars->sound_slot = -1;
            *(f32 *)(moby + 0x18) = pvars->top_height;
            if (pvars->mode == 1 && func_L10_003591F8((char *)moby) == 0) {
                moby[0x20] = 3;
            } else {
                moby[0x20] = 6;
            }
        }
        break;
    case 3:
        if (pvars->lower_cuboid != -1 && func_00382380(D_001A4C60, pvars->lower_cuboid, 0) != 0) {
            moby[0x20] = 4;
            pvars->sound_slot = func_003A52A0(0, 4, moby);
        }
        break;
    case 4:
        if (func_00382380(D_001A4C60, pvars->raise_cuboid, 0) != 0) {
            moby[0x20] = 2;
            break;
        }
        *(f32 *)(moby + 0x18) -= 0.036000002f;
        if (*(f32 *)(moby + 0x18) <= pvars->top_height - 5.0f) {
            sound_slot_index = pvars->sound_slot;
            if (sound_slot_index != -1) {
                slot = D_001A30B0 + (sound_slot_index << 7);
                if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                    func_003A4F28(sound_slot_index);
                }
            }
            bottom_height = pvars->top_height - 5.0f;
            pvars->sound_slot = -1;
            moby[0x20] = 5;
            *(f32 *)(moby + 0x18) = bottom_height;
        }
        break;
    case 5:
        if (func_L10_003591F8((char *)moby) != 0 || func_00382380(D_001A4C60, pvars->raise_cuboid, 0) != 0) {
            moby[0x20] = 2;
            pvars->sound_slot = func_003A52A0(0, 4, moby);
        }
        break;
    case 6:
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
/* localdecomp:end func_L10_00358F48 */

/* localdecomp:start func_L10_003591B0 */
/* Sets up the lift on its first update: the top height is 5 units above where it stands. A lift
   of mode 2 goes to state 5, the others to state 1. */
void func_L10_003591B0(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(f32 *)((u8 *)pvars + 4) = (f32) ((*(f32 *)((u8 *)moby + 0x18)) + 5.0f);
        if ((*(s32 *)pvars) == 2) {
            *(u8 *)((u8 *)moby + 0x20) = 5U;
            return;
        }
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
}
/* localdecomp:end func_L10_003591B0 */

/* localdecomp:start func_L10_003591F8 */
extern int func_L01_00445AD0(int, int, int);
/* Returns 1 if the lift has a moby group (pvars+0x10) and that group has no members left. */
int func_L10_003591F8(char *moby) {
    int *pvars = *(int **)(moby + 0x68);
    int group = pvars[4];
    if (group != -1) return func_L01_00445AD0(group, -1, 0) == 0;
    return 0;
}
/* localdecomp:end func_L10_003591F8 */

/* localdecomp:start func_L10_00359238 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_359238;
extern u8 *D_L10_001DF29C;
extern void func_L10_00359368(void *);
extern void func_L01_004450F0(s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);

/* Update for an object tied to another moby (index at pvars+0). Once that moby is gone, this one
   breaks: it plays a sound, throws debris, drops bolts and deletes itself. */
void func_L10_00359238(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    V4_359238 debris_velocity;
    s32 linked_index;

    func_L10_00359368(moby);
    switch (moby[0x20]) {
    case 1:
        linked_index = pvars[0];
        if (linked_index != -1 && *(D_L10_001DF29C + (linked_index << 8) + 0x20) >= 0xFD) {
            func_L01_004450F0((s32)moby, 2, -1);
        }
        break;
    case 2:
        func_0038CF68(&debris_velocity, moby + 0xC0, 0.10000001f);
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x3F, &debris_velocity, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L10_00359238 */

/* localdecomp:start func_L10_00359368 */
void func_L01_004450F0(s32, s32, s32);
/* Moves a newly spawned moby from state 0 to state 1. */
void func_L10_00359368(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        func_L01_004450F0((s32) moby, 1, -1);
    }
}
/* localdecomp:end func_L10_00359368 */
