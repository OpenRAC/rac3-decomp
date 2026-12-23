#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"

typedef int s128_00341C10 __attribute__((mode(TI)));
typedef struct {
    u8 a;
    u8 b;
    u8 pad[238];
} S_00341C10;
typedef struct {
    u8 pad0[16];
    u8 pos[20];
    s32 landing_found;
    s32 can_place;
    s32 surface;
} MiniturretGloveVars;
typedef struct {
    char pad0[0x20];
    unsigned char b32;
} Obj;
extern void func_003C2880(Obj *);
typedef struct { u8 pad[0x1A]; s16 x1A; } V_347888;
typedef struct { u8 pad[0x68]; V_347888 *x68; } O_347888;

typedef struct {
    u8 pad0[0x170];
    f32 f170;
    u8 pad1[0x109C];
    s32 f1210;
    u8 pad2[0x13B0];
    s32 f25C4;
    u8 pad3[0x25];
    u8 b25ED;
    u8 pad4[0x2CE];
    s32 f28BC;
} G_00346998;

LINKER_REMNANT("asm/levels", func_L01_00344C70);

/* localdecomp:start func_L01_00344C78 */
extern void func_L01_00344CA8(char *);

/* from rac2-decomp's func_L00_003CA650, renamed */
void func_L01_00344C78(char *moby)
{
    /* Draw the glow only while the missile is flying (state 1). */
    if (*(unsigned char *)(moby + 0x20) == 1)
        func_L01_00344CA8(moby);
}
/* localdecomp:end func_L01_00344C78 */

/* localdecomp:start func_L01_00344CA8 */
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00409B08(u8 *a0, s32 a1, s32 a2);
extern void func_L01_00409E70(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);

/* Draws a small missile's glow at a point 0.3 units behind it and an arc glow along its position
   history, in one of two colors picked by pvars+0x81. */
void func_L01_00344CA8(char *moby) {
    vu0_v4 tail;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 color;

    *(vu0_q *)&tail = 0;
    tail.x = -0.3f;
    tail.w = 1.0f;
    func_0038D000(&tail, &tail, moby + 0xC0);
    vec_add_ba(&tail, &tail, moby + 0x10);
    color = pvars[0x81] != 0 ? 0x803010 : 0x103080;
    func_L01_00409B08((u8 *)&tail, color, 0);
    func_L01_00409E70((u8 *)&tail, pvars + 0x10, color, 4, *(f32 *)(pvars + 0x64), 0.25f);
}
/* localdecomp:end func_L01_00344CA8 */

/* localdecomp:start func_L01_00344D68 */
extern u8 D_001425C0[];
extern u8 D_L01_001439F4[];
typedef struct {
    u8 p0[0x6F0];
    u8 f6F0;
    u8 p6F1[0x4E7];
    s32 fBD8;
    u8 pBDC[0x634];
    s32 f1210;
    u8 p1214[0x10];
    s32 f1224;
    u8 p1228[0x208];
    s32 f1430;
    u8 p1434[0x27C];
    s32 f16B0;
    u8 p16B4[0xF0C];
    void *f25C0;
    s32 f25C4;
    u8 p25C8[0x1D];
    u8 f25E5;
    u8 p25E6[0x3];
    u8 f25E9;
    u8 p25EA[0x3];
    u8 f25ED;
    u8 p25EE[0x286];
    s16 f2874;
    u8 p2876[0x46];
    s32 f28BC;
} GS_4BE0;
extern GS_4BE0 D_L01_001A4BE0_00344D68;
typedef struct { u8 p0[0x144]; u16 f144; u8 p146[0xF2E]; u16 f1074; } GS_7E18;
extern GS_7E18 D_L01_001A7E18_00344D68;
extern void *D_L01_001D52FC;
extern u8 D_L01_001A30B0[];
extern u8 D_L01_001F1B50[];
extern u8 D_L01_002B28F0[];
extern void func_L01_00346620(s32);
__asm__(".extern D_L01_001DD2A8, 4");
__asm__(".extern D_L01_001DD2AC, 4");
__asm__(".extern D_L01_001DD2B0, 4");
__asm__(".extern D_L01_001DD2B4, 4");
__asm__(".extern D_L01_001DD2B8, 4");
__asm__(".extern D_L01_001DD2BC, 1");
extern s32 D_L01_001D6694;
extern s32 D_L01_001D7B88;
extern f32 D_L01_001DD2A8;
extern f32 D_L01_001DD2AC;
extern f32 D_L01_001DD2B0;
extern f32 D_L01_001DD2B4;
extern f32 D_L01_001DD2B8;
extern u8 D_L01_001DD2BC;
extern f32 D_L01_001DF6E0;
extern u8 D_L01_001DF6E8;
extern f32 D_L01_001DF6F0;
extern u8 D_L01_001DF6F8;
extern u8 D_L01_001DFB40;
typedef struct { u8 p[8]; f32 f8; } TS8_344D68;
typedef struct { f32 f0; } TF_344D68;
typedef struct { u8 p[0x10]; s32 f10; } TI10_344D68;
extern f32 D_L01_001E1A00;
extern f32 D_L01_001E19FC[2];
extern u8 D_L01_001E2A40[];
extern u8 D_L01_001E7630[];
extern struct WeaponRow D_L01_002C5600_00344D68[];
extern void *D_L01_001EAA18[];

extern f32 *func_00382348(void *);
extern void func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_0038CAD0(void *);
extern int func_0038CB00(char *);
extern s32 func_0038CBA0(void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0_00344D68(s32, s32, void *);
extern void func_003C2F58(s32 a, s32 b, void *c);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_003C4B50(void *);
extern s32 func_003D3CB0(void *, void *, s32, s32, void *);
extern void func_L01_00345C08(void *);
extern void func_L01_00348160_00344D68(s32);
extern s32 func_L01_003F2058(void *, void *);
extern void func_L01_003F2278(s32, s32);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00404AD8(void (*)(s32), void *);
extern s32 func_L01_0040E050(void *);
extern s32 func_L01_0041A938();
extern s32 func_L01_0041A990();
extern s32 func_L01_0041BE28(s32, s32);
extern s32 func_L01_00424B88(f32, f32, void *, s32);
extern s32 func_L01_00424D88(s32);
extern s32 func_L01_00444F38(void *, s32, s32, s32, s32);
extern s32 func_L01_004572B0(void *, s32, s32 *);
extern u8 *func_L01_00457410(void *);
extern char *func_L01_00457480(s32, s32);
extern void *func_L01_004574B0(s16, s32);
extern s32 func_L01_004B14C8(s32);
extern s32 func_L01_004BA800();
extern void func_L01_004EA7D8(s32 i);
extern s32 func_L01_005003D0(s32, s32);
extern s32 func_L01_005118D0(s32, s32);
extern s32 func_L01_005119E0(s32);
/* Updates the held Flux Rifle: runs the scope (zooming with the stick, looking for a target
   under the crosshair and showing its overlay), fires a shot when the button is pressed, times
   the reload and drives the muzzle light. */
void func_L01_00344D68(void *moby) {
    s32 ix;
    u8 *pp;
    vu0_v4 sp0;
    vu0_v4 light_position;
    vu0_v4 light_offset;
    s32 slot_existed;
    u8 *slot_data;
    u8 *cursor;
    f32 *target_health;
    f32 default_fov;
    f32 light_fade;
    f32 fov;
    f32 full_fov;
    f32 min_fov;
    f32 zoom_blend;
    f32 zoom_input_other;
    f32 zoom_input;
    s32 lock_frames;
    s16 target_class_id;
    s32 expired_light;
    s32 dropped_light;
    s32 fired_light;
    s32 slot_index;
    s32 zoom_in_sound_slot;
    s32 zoom_out_sound_slot;
    s32 rumble;
    s32 idle_sound_slot;
    s32 exit_sound_slot;
    s32 slot;
    s32 temp_v0_7;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 can_fire;
    s32 i;
    u8 level;
    u8 state;
    void *zoom_in_sound;
    void *zoom_out_sound;
    void *idle_sound;
    void *exit_sound;
    void *target;
    void *pvars;
    void *slot_offsets;
    void *target_class;
    void *pad;

    pvars = (*(void **)((u8 *)(moby) + (0x68)));
    if ((u8) D_L01_002C5600_00344D68[D_001425C0[0x6F]].level >= 2U) {
        D_L01_001E19FC[1] = 0.17453292f;
    } else {
        D_L01_001E19FC[1] = 0.34906584f;
    }
    if (D_L01_001A7E18_00344D68.f144 == 0) {
        if ((D_L01_002C5600_00344D68[D_001425C0[0x6F]].level == 0) && (D_L01_001A4BE0_00344D68.f16B0 == 0)) {
            func_L01_0041BE28(0xB78, 0x1B);
        }
    }
    if (D_L01_001A7E18_00344D68.f1074 == 0) {
        if (D_L01_002C5600_00344D68[D_001425C0[0x6F]].level == 0) {
            if (D_L01_001A4BE0_00344D68.f16B0 > 0) {
                func_L01_0041BE28(0x186F, 0x15F);
            }
        }
    }
    level = D_L01_002C5600_00344D68[D_001425C0[0x6F]].level;
    if (level == 1) {
        (*(s16 *)((u8 *)(moby) + (0x7C))) = (s16) level;
    } else if (level == 2) {
        (*(s16 *)((u8 *)(moby) + (0x7C))) = 3;
    } else if (level >= 3) {
        (*(s16 *)((u8 *)(moby) + (0x7C))) = 7;
    }
    if (((*(u8 *)((u8 *)(moby) + (0x42))) == (*(u8 *)((u8 *)(moby) + (0x43)))) && ((*(u8 *)((u8 *)(moby) + (0x60))) & 2)) {
        func_L01_00444F38(moby, 1, 0, 2, 0);
    }
    if (D_L01_001A4BE0_00344D68.f1224 == 3) {
        if ((*(u8 *)((u8 *)(moby) + (0x20))) != 0) {
            ((TF_344D68 *)&D_L01_001DF6E8)->f0 = (f32) (*(f32 *)&D_L01_001DD2A8);
            ((TF_344D68 *)&D_L01_001DF6F0)->f0 = (f32) (*(f32 *)&D_L01_001DD2AC);
            ((TF_344D68 *)&D_L01_001DF6F8)->f0 = (f32) (*(f32 *)&D_L01_001DD2B0);
            (((TF_344D68 *)&D_L01_001DF6E0)->f0) = (f32) (*(f32 *)&D_L01_001DD2B4);
            func_00382810(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
            fired_light = (*(s32 *)((u8 *)(pvars) + (0x10)));
            if (fired_light >= 0) {
                func_L01_00424D88(fired_light);
            }
            (*(s32 *)((u8 *)(pvars) + (0x10))) = -1;
            (*(s32 *)&D_L01_001D7B88) = 0xE0;
            func_L01_004B14C8(1);
        }
    } else if ((D_L01_001A4BE0_00344D68.f25C4 == 0x74) || ((*(s32 *)&D_L01_001D6694) != 0) || (func_L01_004BA800() != 0)) {
            if ((*(u8 *)((u8 *)(moby) + (0x20))) != 4) {
                (*(u8 *)((u8 *)(moby) + (0x20))) = 4U;
                dropped_light = (*(s32 *)((u8 *)(pvars) + (0x10)));
                if (dropped_light >= 0) {
                    func_L01_00424D88(dropped_light);
                }
                ((TI10_344D68 *)pvars)->f10 = -1;
                ((TF_344D68 *)&D_L01_001DF6E8)->f0 = (*(f32 *)&D_L01_001DD2A8);
                ((TF_344D68 *)&D_L01_001DF6F0)->f0 = (f32) (*(f32 *)&D_L01_001DD2AC);
                ((TF_344D68 *)&D_L01_001DF6F8)->f0 = (f32) (*(f32 *)&D_L01_001DD2B0);
                (((TF_344D68 *)&D_L01_001DF6E0)->f0) = (f32) (*(f32 *)&D_L01_001DD2B4);
                func_00382810(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
                func_L01_004B14C8(1);
            }
    } else {
                if ((*(u8 *)((u8 *)(moby) + (0x20))) == 4) {
                    (*(u8 *)((u8 *)(moby) + (0x20))) = 0U;
                }
                sp0 = *(vu0_v4 *)((u8 *)moby + 0x10);
                temp_v1 = D_L01_001A4BE0_00344D68.f25C4;
                if (((temp_v1 == 1) || (temp_v1 == 0x1D)) && (D_L01_001A4BE0_00344D68.f25E5 != 0)) {
                    func_L01_0041A938();
                    (*(u8 *)&D_L01_001DD2BC) = 1U;
                } else if ((*(u8 *)&D_L01_001DD2BC) != 0) {
                    func_L01_0041A990();
                    (*(u8 *)&D_L01_001DD2BC) = 0U;
                }
                temp_v1_2 = D_L01_001A4BE0_00344D68.f25C4;
                if (((temp_v1_2 == 1) || (temp_v1_2 == 0x1D)) && (D_L01_001A4BE0_00344D68.f25E5 != 0) && ((*(u8 *)((u8 *)(moby) + (0x20))) != 0)) {
                    (*(s8 *)((u8 *)(moby) + (0x31))) = 0;
                    (*(u16 *)((u8 *)(moby) + (0x34))) = (u16) ((*(u16 *)((u8 *)(moby) + (0x34))) | 1);
                    func_L01_00404AD8(func_L01_00346620, moby);
                    *(s32 *)((u8 *)&D_L01_001DFB40 + 0x1F8) = 1;
                    if ((*(s32 *)&D_L01_001DFB40 & 4) && ((*(void **)((u8 *)(pvars) + (0x2C))) = 0, (*(s16 *)((u8 *)(pvars) + (0x28))) = 0, func_0038CF68(&light_position, pp = (u8 *)D_L01_001E2A40 + 0x380, 128.0f), vec_add_ab(&light_position, &light_position, D_L01_001E2A40), (func_003D3CB0(D_L01_001E2A40, &light_position, 0x10, (s32)D_L01_001A4BE0_00344D68.f25C0, 0) != 0))) {
                        target = D_L01_001EAA18[0];
                        if ((target != 0) && ((*(u8 *)((u8 *)(target) + (0x31))) != 0)) {
                            target_health = func_00382348(target);
                            if (func_003C4B50(target) == 0) {
                                if ((target_health != 0) && (*target_health > 0.0f)) {
                                    target_class = (*(void **)((u8 *)(target) + (0x24)));
                                    if (target_class != 0) {
                                        if ((*(u8 *)((u8 *)(target_class) + (0x46))) == 5) {
                                            target_class_id = (*(s16 *)((u8 *)(target) + (0xAA)));
                                            if (target_class_id != 0x19C0) {
                                                if (target_class_id != 0x1AE6) {
                                                    goto block_62;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
block_62:
                                (*(s16 *)((u8 *)(pvars) + (0x28))) = 1;
                                (*(void **)((u8 *)(pvars) + (0x2C))) = target;
                            }
                        }
                    }
                    if ((D_L01_001A4BE0_00344D68.f28BC == 0) && ((*(s16 *)((u8 *)(pvars) + (0x28))) != 0)) {
                        lock_frames = (*(u16 *)((u8 *)(pvars) + (0x2A))) + 1;
                        (*(u16 *)((u8 *)(pvars) + (0x2A))) = (u16) lock_frames;
                        if ((s16) lock_frames >= 0x1A) {
                            (*(u16 *)((u8 *)(pvars) + (0x2A))) = 0U;
                        }
                        if (((*(f32 *)((u8 *)(pvars) + (4))) <= 0.0f) && (func_L01_005119E0(-1) != 0) && ((s16) (*(u16 *)((u8 *)(pvars) + (0x2A))) >= 0xD)) {
                            func_L01_003F6F20(0, moby, 0x200000FF, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                        }
                    }
                } else {
                    *(s32 *)((u8 *)&D_L01_001DFB40 + 0x1F8) = 0;
                }
                state = (*(u8 *)((u8 *)(moby) + (0x20)));
                /* States: 0 set up, 1 ready (and scoped), 2 firing, 3 reloading; 4, set above,
                   means the rifle is put away for now. In pvars: +0x00 zoomed, +0x08 widest
                   field of view, +0x10 muzzle light, +0x14 its frames left, +0x18 data slot,
                   +0x1C rumble, +0x28/+0x2C target under the crosshair, +0x30 zoom sound. */
                switch (state) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    (*(s16 *)((u8 *)(pvars) + (0))) = 0;
                    (*(f32 *)((u8 *)(pvars) + (4))) = 0.36666667f;
                    (*(u8 *)((u8 *)(moby) + (0x20))) = 3U;
                    default_fov = 2.0f * func_0038D160(1.0f, *(f32 *)D_L01_001E7630);
                    ((TS8_344D68 *)pvars)->f8 = default_fov;
                    (*(f32 *)&D_L01_001DD2A8) = (f32) ((TF_344D68 *)&D_L01_001DF6E8)->f0;
                    (*(f32 *)&D_L01_001DD2AC) = (f32) ((TF_344D68 *)&D_L01_001DF6F0)->f0;
                    (*(f32 *)&D_L01_001DD2B0) = (f32) ((TF_344D68 *)&D_L01_001DF6F8)->f0;
                    (*(f32 *)&D_L01_001DD2B8) = (f32) (default_fov + ((D_L01_001E1A00 - default_fov) * 0.25f));
                    (*(f32 *)&D_L01_001DD2B4) = (f32) ((TF_344D68 *)&D_L01_001DF6E0)->f0;
                    (*(s32 *)((u8 *)(pvars) + (0x14))) = 0;
                    (*(s16 *)((u8 *)(pvars) + (0x28))) = 0;
                    (*(u16 *)((u8 *)(pvars) + (0x2A))) = 0U;
                    (*(void **)((u8 *)(pvars) + (0x2C))) = 0;
                    (*(s32 *)((u8 *)(pvars) + (0x10))) = -1;
                    slot = func_L01_004572B0(moby, 0, &slot_existed);
                    (*(s32 *)((u8 *)(pvars) + (0x18))) = slot;
                    if (slot_existed == 0) {
                        cursor = (u8 *)func_L01_00457480((*(s16 *)((u8 *)(moby) + (0xAA))), slot);
                        (*(u8 **)((u8 *)(pvars) + (0x20))) = cursor;
                        slot_data = cursor;
                        slot_offsets = func_L01_004574B0((*(s16 *)((u8 *)(moby) + (0xAA))), (*(s32 *)((u8 *)(pvars) + (0x18))));
                        cursor = func_L01_00457410(slot_data + 0xC);
                        for (i = 0; i < 3; i++) {
                            ((u8 **)slot_data)[i] = cursor;
                            cursor += 0xF00;
                        }
                        cursor = func_L01_00457410(cursor);
                        (*(s32 *)((u8 *)(slot_offsets) + (0))) = (s32) (cursor - slot_data);
                        func_0038CBA0(cursor, 0x120);
                        cursor = func_L01_00457410(cursor + 0x120);
                        (*(s32 *)((u8 *)(slot_offsets) + (4))) = (s32) (cursor - slot_data);
                        func_0038CBA0(cursor, 0x1E00);
                    }
                    slot_index = (*(s32 *)((u8 *)(pvars) + (0x18)));
                    if (slot_index >= 0) {
                        func_L01_00348160_00344D68(slot_index);
                    }
                    break;
                case 1:                             /* switch 2 */
                    if (D_L01_001A4BE0_00344D68.f25C4 != 1) {
                        goto block_90;
                    }
                    func_L01_005003D0(0x1D, 1);
                    if (D_L01_001A4BE0_00344D68.f25C4 != 1) {
block_90:
                        if (D_L01_001A4BE0_00344D68.f25C4 == 0x1D) {
                            goto block_92;
                        }
                    } else {
block_92:
                        if (D_L01_001A4BE0_00344D68.f25E5 != 0) {
                            if ((*(s16 *)((u8 *)(pvars) + (0))) == 0) {
                                (*(s32 *)&D_L01_001D7B88) = 0;
                            }
                            (*(s16 *)((u8 *)(pvars) + (0))) = 1;
                        }
                    }
                    temp_v0_7 = D_L01_001A4BE0_00344D68.f1430;
                    if (temp_v0_7 != 0) {
                        D_L01_001A4BE0_00344D68.fBD8 = temp_v0_7;
                    }
                    temp_v1_5 = D_L01_001A4BE0_00344D68.f25C4;
                    if (((temp_v1_5 == 1) || (temp_v1_5 == 0x1D)) && (D_L01_001A4BE0_00344D68.f25E5 != 0)) {
                        if (D_L01_001439F4[0] != 0) {
                            pad = D_L01_001D52FC;
                            zoom_input_other = (*(f32 *)((u8 *)(pad) + (0x10C)));
                            goto block_104;
                        }
                        pad = D_L01_001D52FC;
                        zoom_input = (*(f32 *)((u8 *)(pad) + (0x134)));
                        zoom_input_other = (*(f32 *)((u8 *)(pad) + (0x13C)));
                        if (zoom_input < zoom_input_other) {
block_104:
                            zoom_input = -zoom_input_other;
                        }
                        if (zoom_input > 0.0f) {
                            if ((*(f32 *)&D_L01_001DD2B8) > D_L01_001E19FC[1]) {
                                zoom_in_sound_slot = (*(s32 *)((u8 *)(pvars) + (0x30)));
                                if ((zoom_in_sound_slot == -1) || (zoom_in_sound = (zoom_in_sound_slot << 7) + D_L01_001A30B0, (*(void **)((u8 *)zoom_in_sound + 0xDC) != moby)) || ((*(u8 *)((u8 *)(zoom_in_sound) + (0xD0))) == 0)) {
                                    (*(s32 *)((u8 *)(pvars) + (0x30))) = func_003A52A0_00344D68(2, 4, moby);
                                }
                                (*(f32 *)&D_L01_001DD2B8) = (f32) ((*(f32 *)&D_L01_001DD2B8) - 0.01f);
                            } else {
                                goto block_113;
                            }
                        } else {
block_113:
                            if ((zoom_input < 0.0f) && ((*(f32 *)&D_L01_001DD2B8) < (*(f32 *)((u8 *)(pvars) + (8))))) {
                                zoom_out_sound_slot = (*(s32 *)((u8 *)(pvars) + (0x30)));
                                if ((zoom_out_sound_slot == -1) || (zoom_out_sound = (zoom_out_sound_slot << 7) + D_L01_001A30B0, (*(void **)((u8 *)zoom_out_sound + 0xDC) != moby)) || ((*(u8 *)((u8 *)(zoom_out_sound) + (0xD0))) == 0)) {
                                    (*(s32 *)((u8 *)(pvars) + (0x30))) = func_003A52A0_00344D68(3, 4, moby);
                                }
                                (*(f32 *)&D_L01_001DD2B8) = (f32) ((*(f32 *)&D_L01_001DD2B8) + 0.01f);
                            } else {
                                idle_sound_slot = (*(s32 *)((u8 *)(pvars) + (0x30)));
                                if (idle_sound_slot != -1) {
                                    idle_sound = (idle_sound_slot << 7) + D_L01_001A30B0;
                                    if (((*(void **)((u8 *)idle_sound + 0xDC)) == moby) && ((*(u8 *)((u8 *)(idle_sound) + (0xD0))) != 0)) {
                                        func_003A4F28(idle_sound_slot);
                                    }
                                }
                                (*(s32 *)((u8 *)(pvars) + (0x30))) = -1;
                            }
                        }
                        fov = (*(f32 *)&D_L01_001DD2B8);
                        if ((*(f32 *)((u8 *)(pvars) + (8))) < fov) {
                            (*(f32 *)&D_L01_001DD2B8) = (*(f32 *)((u8 *)(pvars) + (8)));
                        } else if (fov < D_L01_001E19FC[1]) {
                            (*(f32 *)&D_L01_001DD2B8) = D_L01_001E19FC[1];
                        }
                        func_00382810(0, 0, 3, (*(f32 *)&D_L01_001DD2B8), 0.02f, 0.2f, 0.0f);
                        func_L01_004B14C8(0);
                    } else {
                        if ((*(s16 *)((u8 *)(pvars) + (0))) != 0) {
                            full_fov = (*(f32 *)((u8 *)(pvars) + (8)));
                            (*(f32 *)&D_L01_001DD2B8) = (f32) (full_fov + ((D_L01_001E19FC[1] - full_fov) * 0.25f));
                            func_00382810(0, 0, 3, full_fov, 0.005f, 0.2f, 0.0f);
                            (*(s16 *)((u8 *)(pvars) + (0))) = 0;
                            *(s32 *)&D_L01_001D7B88 = 0xE0;
                            func_L01_004B14C8(1);
                        }
                        exit_sound_slot = (*(s32 *)((u8 *)(pvars) + (0x30)));
                        if (exit_sound_slot != -1) {
                            exit_sound = (exit_sound_slot << 7) + D_L01_001A30B0;
                            if (((*(void **)((u8 *)exit_sound + 0xDC)) == moby) && ((*(u8 *)((u8 *)(exit_sound) + (0xD0))) != 0)) {
                                func_003A4F28(exit_sound_slot);
                            }
                        }
                        (*(s32 *)((u8 *)(pvars) + (0x30))) = -1;
                    }
                    min_fov = D_L01_001E19FC[1];
                    can_fire = 1;
                    zoom_blend = ((*(f32 *)&D_L01_001DD2B8) - min_fov) / ((*(f32 *)((u8 *)(pvars) + (8))) - min_fov);
                    temp_v1_6 = D_L01_001A4BE0_00344D68.f25C4;
                    ((TF_344D68 *)&D_L01_001DF6E8)->f0 = (f32) ((((*(f32 *)&D_L01_001DD2A8) - 0.03f) * zoom_blend) + 0.03f);
                    (((TF_344D68 *)&D_L01_001DF6F0)->f0) = (f32) ((((*(f32 *)&D_L01_001DD2AC) - 0.4f) * zoom_blend) + 0.4f);
                    ((TF_344D68 *)&D_L01_001DF6E0)->f0 = (f32) ((((*(f32 *)&D_L01_001DD2B4) - 0.010471975f) * zoom_blend) + 0.010471975f);
                    if (((temp_v1_6 == 1) || (temp_v1_6 == 0x1D)) && (D_L01_001A4BE0_00344D68.f25E5 != 0)) {
                        if (func_0038CAD0((void *)&D_L01_001A4BE0_00344D68.f28BC) == 0) {
                            can_fire = 0;
                        }
                    } else {
                        D_L01_001A4BE0_00344D68.f28BC = 0x21;
                    }
                    if ((D_L01_001A4BE0_00344D68.f25ED == 0) && ((*(s32 *)((u8 *)(D_L01_001D52FC) + (0x1A4))) & D_L01_001A4BE0_00344D68.f1210) && (can_fire != 0)) {
                        if (func_L01_005118D0(-1, 1) != 0) {
                            func_L01_004EA7D8(-1);
                            (*(s32 *)((u8 *)(pvars) + (0x1C))) = func_L01_003F2058(D_L01_002B28F0, 0);
                            (*(s16 *)((u8 *)(pvars) + (2))) = 2;
                            (*(u8 *)((u8 *)(moby) + (0x20))) = 2U;
                            func_003C3A10(moby, 2, 0, 0);
                        } else {
                            func_003A52A0_00344D68(1, 0, moby);
                        }
                        if (!((*(s32 *)((u8 *)(D_L01_001D52FC) + (0x1A0))) & D_L01_001A4BE0_00344D68.f1210) || (func_L01_005119E0(-1) == 0) || (D_L01_001A4BE0_00344D68.f25E9 == 0)) {
                            rumble = (*(s32 *)((u8 *)(pvars) + (0x1C)));
                            if (rumble >= 0) {
                                func_L01_003F2278(rumble, 0);
                                (*(s32 *)((u8 *)(pvars) + (0x1C))) = -1;
                            }
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    temp_v0_9 = D_L01_001A4BE0_00344D68.f1430;
                    if (temp_v0_9 != 0) {
                        D_L01_001A4BE0_00344D68.fBD8 = temp_v0_9;
                    }
                    if ((func_0038CB00(pvars + 2) != 0) || ((*(s16 *)((u8 *)(pvars) + (0))) != 0)) {
                        func_003A52A0_00344D68(0, 0, moby);
                        func_L01_00345C08(moby);
                        *(f32 *)((u8 *)pvars + 4) = 1.0f / ((struct WeaponRow *)((u8 *)D_L01_002C5600_00344D68 + D_001425C0[0x6F] * 0xF0))->shots_per_second;
                        (*(u8 *)((u8 *)(moby) + (0x20))) = 3U;
                    }
                    break;
                case 3:                             /* switch 2 */
                    if (func_L01_0040E050(pvars + 4) != 0) {
                        (*(u8 *)((u8 *)(moby) + (0x20))) = 1U;
                    }
                    break;
                }
                if ((*(s32 *)((u8 *)(pvars) + (0x14))) != 0) {
                    if (func_0038CAD0(pvars + 0x14) != 0) {
                        expired_light = (*(s32 *)((u8 *)(pvars) + (0x10)));
                        if (expired_light >= 0) {
                            func_L01_00424D88(expired_light);
                        }
                        (*(s32 *)((u8 *)(pvars) + (0x10))) = -1;
                    } else {
                        if ((*(s32 *)((u8 *)(pvars) + (0x10))) == -1) {
                            (*(s32 *)((u8 *)(pvars) + (0x10))) = func_L01_00424B88(10.0f, 0.0f, moby + 0x10, 0xFF0000FF);
                        }
                        if ((*(s32 *)((u8 *)(pvars) + (0x10))) >= 0) {
                            if (D_L01_001A4BE0_00344D68.f2874 == 1) {
                                func_003C2F58((s32)moby, 1, &light_position);
                                func_0038CF68(&light_offset, moby + 0xD0, -1.5f);
                            } else {
                                func_003C2F58((s32)moby, 1, &light_position);
                                func_0038CF68(&light_offset, (void *)&D_L01_001A4BE0_00344D68.f6F0, 1.5f);
                            }
                            vec_add_ab(D_L01_001F1B50 + ((*(s32 *)((u8 *)(pvars) + (0x10))) << 5), &light_position, &light_offset);
                            {
                                u8 *eb = D_L01_001F1B50 - 0x10;
                                *(f32 *)(eb + ((*(s32 *)((u8 *)(pvars) + (0x10))) << 5) + 0x1C) = 10.0f;
                                light_fade = (f32) (*(s32 *)((u8 *)(pvars) + (0x14))) / 25.0f;
                                *(f32 *)(eb + ((*(s32 *)((u8 *)(pvars) + (0x10))) << 5)) = light_fade;
                                *(f32 *)(eb + ((*(s32 *)((u8 *)(pvars) + (0x10))) << 5) + 4) = light_fade * 0.7f;
                                ix = (*(s32 *)((u8 *)(pvars) + (0x10)));
                                *(s32 *)(eb + (ix << 5) + 8) = 0;
                            }
                        }
                    }
                }
    }
}
/* localdecomp:end func_L01_00344D68 */

/* localdecomp:start func_L01_00345C08 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00345C08;
extern u8 D_001425C0[];
extern u8 D_001A4BE0[];
#define G_345C08 (*(GS_4BE0 *)&D_001A4BE0)
#define ROW_345C08 (*(struct WeaponRow *)((u8 *)D_L01_002C5600_00344D68 + D_001425C0[0x6F] * 0xF0))
extern u8 D_L01_001E2DC0[];
extern u8 D_L01_001E2A40[];
extern u8 D_001A57B8[];
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));

extern s32 D_L01_001DAFEC;
/* Fires one Flux Rifle shot from the muzzle: aims it (scoped, locked on or along the gun),
   spawns the light, the damage ball, the shot moby and the level's muzzle flash; from the scope
   it spawns the hitscan beam instead of the flash. */
void func_L01_00345C08(void *moby_ptr) {
    u8 *self = moby_ptr;
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern s32 func_L01_00424B88(f32, f32, void *, s32);
    extern void func_L01_004CAC78(void *, void *, f32, f32, f32);
    extern void func_L01_00457588(u8 *, void *, void *, f32);
    extern void func_L01_00446780(u8 *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern u8 *func_L01_00346CC8(u8 *, u8 *, s32, s32);
    extern void func_L01_0037D920(u8 *, void *, void *, void *, s32, s32, s32, f32);
    extern void func_00382580(void *, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
    extern u8 *func_L01_0046B458(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
    extern u8 *func_L01_00470C78(u8 *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
    Vec_00345C08 muzzle, shot_velocity, aim_point, to_target, scratch;
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 *velocity_ptr, *target, *shot;
    f32 speed, along_distance;
    s32 mode, hero_state, level;
    s32 flash_color, flash_color_2;

    speed = ROW_345C08.shot_speed * 0.020000001415610313f;
    if (G_345C08.f2874 == 1) {
        func_003C2F58((s32)self, 1, &muzzle);
        func_0038CF68(&shot_velocity, self + 0xD0, -speed);
    } else if (G_345C08.f16B0 != 0) {
        func_003C2F58((s32)self, 1, &muzzle);
        func_0038CF68(&shot_velocity, D_L01_001E2DC0, speed);
    } else {
        func_003C2F58((s32)self, 1, &muzzle);
        func_0038CF68(&shot_velocity, &G_345C08.f6F0, speed);
    }
    velocity_ptr = (u8 *)&shot_velocity;
    mode = 0;
    *(s32 *)(pvars + 0x10) = func_L01_00424B88(10.0f, 0.0f, &muzzle, 0xFF0000FF);
    *(s32 *)(pvars + 0x14) = 0x19;
    hero_state = G_345C08.f25C4;
    if (hero_state == 1 || hero_state == 0x1D) {
        if (G_345C08.f25E5 != 0) {
            mode = 2;
            func_L01_004CAC78(velocity_ptr, &muzzle, speed, 128.0f, 0.3490658402442932f);
            goto have_flag;
        }
    }
    if (G_345C08.fBD8 != 0) func_L01_00457588((u8 *)G_345C08.fBD8, &muzzle, velocity_ptr, speed);
have_flag:
    if (D_L01_001DAFEC != 0) {
        target = *(u8 **)(pvars + 0x2C);
        if ((target != 0 && G_345C08.f16B0 != 0) ||
            (G_345C08.fBD8 != 0 && G_345C08.f16B0 == 0)) {
            if (target != 0) aim_point = *(Vec_00345C08 *)(target + 0x10);
            else aim_point = *(Vec_00345C08 *)D_001A57B8;
            vec_sub_ab(&to_target, &aim_point, &muzzle);
            func_0038CF68(&scratch, velocity_ptr, 1.0f);
            along_distance = func_0038CE68(&scratch, &to_target);
            func_0038CE20(velocity_ptr, &scratch, along_distance + 3.0f);
            mode = 2;
        }
    }
    func_0038CE20(&aim_point, self + 0xD0, -1.5f);
    vec_add_ab(&aim_point, &aim_point, self + 0x10);
    func_0038CE20(&to_target, self + 0xC0, 0.2750000059604645f);
    vec_add_ab(&aim_point, &aim_point, &to_target);
    func_L01_00446780(self, &muzzle, 0x10000, 0, 1, 0, 1.5f, ROW_345C08.damage, 1.0f);
    shot = func_L01_00346CC8((u8 *)&muzzle, velocity_ptr, *(s32 *)(pvars + 0x18), mode);
    if (shot != 0) *(u8 **)(shot + 0xB8) = self;

    hero_state = G_345C08.f25C4;
    if ((hero_state != 1 && hero_state != 0x1D) || G_345C08.f25E5 == 0) {
        flash_color = 0xBF204080;
        flash_color_2 = 0xBF2040A0;
        level = ROW_345C08.level;
        if (level == 0) {
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    func_00382580(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    func_L01_00474078(&muzzle, &scratch, (func_00382498(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0x80408020, 0xFF00, 0, 0);
            }
            }
            flash_color = 0xBF408020;
            flash_color_2 = 0xBF406020;
        }
        if (ROW_345C08.level == 1) {
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    func_00382580(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    func_L01_00474078(&muzzle, &scratch, (func_00382498(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0x80804020, 0xFF0000, 0, 0);
            }
            }
            flash_color = 0xBF804020;
            flash_color_2 = 0xBF604020;
        }
        if (ROW_345C08.level == 2) {
            flash_color = 0xBF804020;
            flash_color_2 = 0xBF204080;
            {
            s32 cnt;
            for (cnt = 0; cnt < 10; cnt++) {
                    func_00382580(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    func_L01_00474078(&muzzle, &scratch, (func_00382498(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1432A0, 0xFF, 0, 0);
            }
            }
        }
        if (ROW_345C08.level == 3) {
            flash_color = 0xBF204080;
            flash_color_2 = 0xBF2040A0;
            {
            s32 cnt;
            for (cnt = 0; cnt < 12; cnt++) {
                    func_00382580(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    func_L01_00474078(&muzzle, &scratch, (func_00382498(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1414A0, 0xFF, 0, 0);
            }
            }
        }
        if (ROW_345C08.level >= 4) {
            flash_color = 0xBF804020;
            flash_color_2 = 0xBF604020;
            {
            s32 cnt;
            for (cnt = 0; cnt < 14; cnt++) {
                    func_00382580(&scratch, 0.10000000894069672f, 0.20000001788139343f);
                    func_L01_00474078(&muzzle, &scratch, (func_00382498(10, 25) * 5 + 2) / 6, 0.07500000298023224f, 0.25f, 0.5f, 0.5f, 0xBF1414A0, 0xFF, 0, 0);
            }
            }
        }
        func_L01_0046B458(&muzzle, 0xE, 5.25f, 0.10000000149011612f, flash_color, 2, 1, D_L01_001D66B0, 0.0f, 1);
        func_L01_0046B458(&muzzle, 0xE, 3.75f, 0.10000000149011612f, flash_color_2, 2, -1, D_L01_001D66B0, 0.0f, 1);
        func_L01_0046B458(&muzzle, 0xE, 2.625f, 0.10000000149011612f, 0xC0FFFFFF, 2, 1, D_L01_001D66B0, 0.0f, 1);
        func_L01_0046B458(&muzzle, 0xE, 1.875f, 0.10000000149011612f, 0xB0FFFFFF, 2, -1, D_L01_001D66B0, 0.0f, 1);
        func_L01_00470C78((u8 *)&muzzle, 0x11, 1.0800000429153442f, 0.8400000333786011f, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
        func_L01_00470C78((u8 *)&muzzle, 0x11, 2.0400002002716064f, 0.8400000333786011f, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
        func_L01_00470C78((u8 *)&muzzle, 0x11, 2.4000000953674316f, 1.8000000715255737f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
    } else {
            if (G_345C08.f16B0 != 0 || hero_state == 0x1D) {
                struct WeaponRow *row = &ROW_345C08;
                func_L01_0037D920(self, D_L01_001E2A40, velocity_ptr, D_L01_001E2A40 + 0x380,
                                  (row->level >= 3) ? 0x110000 : 0x10000, 0, 1, row->damage);
            }
    }
}
/* localdecomp:end func_L01_00345C08 */

/* localdecomp:start func_L01_00346620 */
extern void func_003C2F58(s32 a, s32 b, void *c);
extern void func_L01_00346668(f32 *, f32, f32, f32, f32);

/* Draw callback for the Flux Rifle's scope: takes the position of the moby's joint 1 and draws
   the scope overlay. */
void func_L01_00346620(s32 moby) {
    f32 position[4];
    ((void (*)(s32, s32, f32 *))func_003C2F58)(moby, 1, position);
    func_L01_00346668(position, 1.0f, 0.0f, 0.0f, 0.9f);
}
/* localdecomp:end func_L01_00346620 */

/* localdecomp:start func_L01_00346668 */
__asm__(".extern D_L01_001DD2C0, 4");
__asm__(".extern D_L01_001DD2C4, 4");
__asm__(".extern D_L01_001DD2C8, 4");
__asm__(".extern D_L01_001DD2CC, 4");
__asm__(".extern D_L01_001DD2D0, 4");
__asm__(".extern D_L01_001DD2D4, 4");
__asm__(".extern D_L01_001DD2D8, 4");
__asm__(".extern D_L01_001DD2DC, 4");
__asm__(".extern D_L01_001DD2E0, 4");
__asm__(".extern D_L01_001DD2E4, 4");
__asm__(".extern D_L01_001DD2E8, 4");
__asm__(".extern D_L01_001DD2EC, 4");
__asm__(".extern D_L01_001DD2F0, 4");
__asm__(".extern D_L01_001DD2F4, 4");
__asm__(".extern D_L01_001DD2F8, 4");
__asm__(".extern D_L01_001DD2FC, 4");
__asm__(".extern D_L01_001DD300, 4");
__asm__(".extern D_L01_001DD304, 4");
extern s32 D_L01_001DD2C0;
extern s32 D_L01_001DD2C4;
extern s32 D_L01_001DD2C8;
extern s32 D_L01_001DD2CC;
extern s32 D_L01_001DD2D0;
extern s32 D_L01_001DD2D4;
extern s32 D_L01_001DD2D8;
extern s32 D_L01_001DD2DC;
extern s32 D_L01_001DD2E0;
extern s32 D_L01_001DD2E4;
extern s32 D_L01_001DD2E8;
extern s32 D_L01_001DD2EC;
extern s32 D_L01_001DD2F0;
extern s32 D_L01_001DD2F4;
extern s32 D_L01_001DD2F8;
extern s32 D_L01_001DD2FC;
extern s32 D_L01_001DD300;
extern s32 D_L01_001DD304;
extern s32 D_L39_00240300;
extern s32 D_L39_00240304;
extern s32 D_L39_002413A0;
extern void func_L01_004C5E28(void);
extern void func_003A9440(s32, unsigned long);
extern long func_00389598(s32);
extern void func_0038B4D0(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, long c, long d);

/* flux_scope_draw: the Flux Rifle's scope over the screen: texture 0x46 as four mirrored
   quarter-screen quads into the frame's alpha, the shading quarter in its texture, then the
   frame drawn over the whole screen where that alpha allows (the lens). */
void func_L01_00346668(f32 *v, f32 x, f32 y, f32 z, f32 w)
{
    s32 width;
    s32 height;
    long tex;

    func_L01_004C5E28();
    height = D_L39_00240304;
    width = D_L39_00240300;
    /* drawn into a frame of its own: its size */
    if (D_L39_002413A0 != 0) {
        D_L01_001DD304 = -1;
        D_L01_001DD2F4 = 0xEC;
        D_L01_001DD2F8 = 0xF0;
        width = D_L01_001DD2FC;
        height = D_L01_001DD300;
    }
    func_003A9440(0x47, 0x513F1);
    /* the scope's top-left quarter, mirrored into each quarter */
    func_0038B4D0(0, 0, (s32)(width * 0.5f), (s32)(height * 0.5f), 0, 0, 0x7F, 0x7F, 0x50101010,
                  func_00389598(0x46));
    func_0038B4D0(width, 0, -(s32)(width * 0.5f), (s32)(height * 0.5f), 0, 0, 0x7F, 0x7F, 0x50101010,
                  func_00389598(0x46));
    func_0038B4D0(0, height, (s32)(width * 0.5f), -(s32)(height * 0.5f), 0, 0, 0x7F, 0x7F, 0x50101010,
                  func_00389598(0x46));
    func_0038B4D0(width, height, -(s32)(width * 0.5f), -(s32)(height * 0.5f), 0, 0, 0x7F, 0x7F,
                  0x50101010, func_00389598(0x46));
    /* the shading quarter, the same way */
    func_003A9440(0x42, (long)D_L01_001DD2CC | ((long)D_L01_001DD2D0 << 2) | ((long)D_L01_001DD2D4 << 4)
                  | ((long)D_L01_001DD2D8 << 6) | (0x80L << 32));
    tex = func_00389598(D_L01_001DD2C0);
    func_0038B4D0(0, 0, (s32)(width * 0.5f), (s32)(height * 0.5f), 0, 0, 0xFF, 0xFF, D_L01_001DD2C4,
                  tex);
    func_0038B4D0(width, 0, -(s32)(width * 0.5f), (s32)(height * 0.5f), 0, 0, 0xFF, 0xFF,
                  D_L01_001DD2C4, tex);
    func_0038B4D0(0, height, (s32)(width * 0.5f), -(s32)(height * 0.5f), 0, 0, 0xFF, 0xFF,
                  D_L01_001DD2C4, tex);
    func_0038B4D0(width, height, -(s32)(width * 0.5f), -(s32)(height * 0.5f), 0, 0, 0xFF, 0xFF,
                  D_L01_001DD2C4, tex);
    /* the frame over the whole screen where the alpha allows: the lens */
    func_003A9440(0x42, (long)D_L01_001DD2DC | ((long)D_L01_001DD2E0 << 2) | ((long)D_L01_001DD2E4 << 4)
                  | ((long)D_L01_001DD2E8 << 6) | (0x80L << 32));
    func_0038B4D0(0, 0, width, height, D_L01_001DD2EC, D_L01_001DD2F0, D_L01_001DD2F4, D_L01_001DD2F8,
                  D_L01_001DD2C8, func_00389598(D_L01_001DD304));
}
/* localdecomp:end func_L01_00346668 */

/* localdecomp:start func_L01_00346998 */
extern void func_003C2F58(s32 a, s32 b, void *c);
extern s32 func_L01_004C7A18(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern u8 D_001A4BE0[];
extern u8 *D_001D52FC;
extern void func_L01_004C7438(void *a, void *b, s32 i, s32 j, f32 f0, f32 f1, f32 f2, f32 f3);
extern s32 func_0038CAD0(void *p);
extern s32 func_L01_005118D0(s32 i, s32 n);
extern s32 func_L01_005119E0(s32 i);
extern void func_L01_004EA7D8(s32 i);
extern void func_L01_004EAA80(void);
extern void func_003A52A0(s32, s32, void *);
extern u8 *func_L01_0032C7A0(void *a, void *b);
extern void func_L01_00346C18(u8 *self);
extern void func_L01_00404A10_00346998(void *, u8 *);

/* Updates the Miniturret Glove: each step predicts the throw, throws a turret when fire is
   pressed (or plays the empty sound), and registers the landing marker's draw. */
void func_L01_00346998(u8 *self) {
    u8 origin[16];
    u8 velocity[16];
    u8 *pvars = *(u8 **)(self + 0x68);
    s32 ready;
    u8 *turret;

    func_003C2F58((s32)self, 0, origin);
    func_L01_004C7438(velocity, origin, 0, 0, 1.5f, 11.0f, 0.3f, 0.0044f);
    *(s32 *)(pvars + 0x24) = func_L01_004C7A18(0.0044f, origin, velocity, pvars, pvars + 0x10, self, 0, (s32)(pvars + 0x2C));
    ready = 1;
    if ((*(G_00346998 *)&D_001A4BE0).f25C4 == 29) {
        if (!func_0038CAD0(&(*(G_00346998 *)&D_001A4BE0).f28BC)) ready = 0;
    } else {
        (*(G_00346998 *)&D_001A4BE0).f28BC = 33;
    }
    /* States: 0 set up, 1 waiting for fire, 2 throw animation, 3 short pause before the next
       throw. */
    switch (self[0x20]) {
    case 0:
        self[0x20] = 1;
        *(s32 *)(pvars + 0x28) = 1;
        *(s32 *)(pvars + 0x24) = 0;
    case 1:
        if ((*(s32 *)(D_001D52FC + 0x1A4) & (*(G_00346998 *)&D_001A4BE0).f1210) &&
            !(*(G_00346998 *)&D_001A4BE0).b25ED && ready && *(s32 *)(pvars + 0x28) != 0) {
            if (func_L01_005118D0(-1, 1)) {
                func_L01_004EA7D8(-1);
                self[0x20] = 2;
                *(s32 *)(pvars + 0x20) = 17;
            } else {
                func_003A52A0(2, 0, self);
            }
        } else if (!func_L01_005119E0(-1) &&
                   (*(s32 *)(D_001D52FC + 0x1A4) & (*(G_00346998 *)&D_001A4BE0).f1210)) {
            func_003A52A0(2, 0, self);
        }
        break;
    case 2:
        if (func_0038CAD0(pvars + 0x20) || (*(G_00346998 *)&D_001A4BE0).f170 > 0.0f) {
            func_003A52A0(0, 0, self);
            turret = func_L01_0032C7A0(origin, velocity);
            *(u8 **)(turret + 0xB8) = self;
            func_L01_004EAA80();
            self[0x20] = 3;
            *(s32 *)(pvars + 0x20) = 8;
        }
        break;
    case 3:
        if (func_0038CAD0(pvars + 0x20)) self[0x20] = 1;
        break;
    }
    func_L01_00404A10_00346998(func_L01_00346C18, self);
}
/* localdecomp:end func_L01_00346998 */

/* localdecomp:start func_L01_00346C18 */
extern void func_L01_004C70A8(u8 *, u8 *, s32, s32, float);

extern s32 func_L01_004CB018(s32);
extern s32 func_L01_004CB2D8(void);
extern s32 D_L01_00277080[];

/* Draw callback for the Miniturret Glove: decides whether a turret can be placed at the
   predicted landing point (not on two of the surface materials, and not when too many are out)
   and draws the landing marker if so. */
void func_L01_00346C18(u8 *moby) {
    MiniturretGloveVars *pvars = *(MiniturretGloveVars **)(moby + 104);

    if (pvars->surface != 0) {
        if ((u32)(func_L01_004CB018(pvars->surface) - 1) < 2) {
            pvars->can_place = 0;
        } else if (pvars->landing_found == 0 || (D_L01_00277080[0] >= 9 && func_L01_004CB2D8() == 0)) {
            pvars->can_place = 0;
        } else {
            pvars->can_place = 1;
        }
    }
    if (pvars->landing_found != 0 && pvars->can_place != 0) {
        ((void (*)(void *, void *, s32, s32, f32))func_L01_004C70A8)(pvars, pvars->pos, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L01_00346C18 */

/* localdecomp:start func_L01_00346CC8 */
__asm__(".extern D_L01_001DD310, 4");
__asm__(".extern D_L01_001DD314, 4");
__asm__(".extern D_L01_001DD318, 4");
__asm__(".extern D_L01_001DD320, 4");
__asm__(".extern D_L01_001DD3A8, 4");
__asm__(".extern D_L01_001DD3AC, 4");
__asm__(".extern D_L01_001DD3B0, 4");
__asm__(".extern D_L01_001DD3B4, 4");
__asm__(".extern D_L01_001DD308, 4");
__asm__(".extern D_L01_001DD30C, 4");
__asm__(".extern D_L01_001DD32C, 4");
__asm__(".extern D_L01_001DD330, 4");
__asm__(".extern D_L01_001DD334, 4");
__asm__(".extern D_L01_001DD338, 4");
__asm__(".extern D_L01_001DD360, 4");
__asm__(".extern D_L01_001DD364, 4");
__asm__(".extern D_L01_001DD368, 4");
__asm__(".extern D_L01_001DD378, 4");
__asm__(".extern D_L01_001DD37C, 4");
__asm__(".extern D_L01_001DD388, 4");
__asm__(".extern D_L01_001DD38C, 4");
__asm__(".extern D_L01_001DD3BC, 4");
__asm__(".extern D_L01_001DD3C0, 4");
extern f32 D_L01_001DD310;
extern f32 D_L01_001DD314;
extern f32 D_L01_001DD318;
extern f32 D_L01_001DD320;
extern f32 D_L01_001DD3A8;
extern f32 D_L01_001DD3AC;
extern f32 D_L01_001DD3B0;
extern f32 D_L01_001DD3B4;
extern s32 D_L01_001DD308;
extern s32 D_L01_001DD30C;
extern s32 D_L01_001DD32C;
extern s32 D_L01_001DD330;
extern s32 D_L01_001DD334;
extern s32 D_L01_001DD338;
extern s32 D_L01_001DD360;
extern s32 D_L01_001DD364;
extern s32 D_L01_001DD368;
extern s32 D_L01_001DD378;
extern s32 D_L01_001DD37C;
extern s32 D_L01_001DD388;
extern s32 D_L01_001DD38C;
extern s32 D_L01_001DD3BC;
extern s32 D_L01_001DD3C0;
extern u8 D_001425C0[];
extern s32 D_L01_001E1A04;
extern u8 D_L01_001E29C0[];
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00346CC8;

/* Spawns a shot of the current weapon level (tier tables set per level) at a0 heading a1. */
u8 *func_L01_00346CC8(u8 *a0, u8 *a1, s32 a2, s32 a3) {
    extern s32 func_L01_00457458(s32, s32);
    extern u8 *func_003C24B0(s32, s32);
    extern void func_L01_004CABD8(void *, void *, void *);
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_L01_00347640(u8 *, void *);
    extern void func_L01_00348A98(u8 *);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_L01_003476D8(u8 *, void *);
    Vec_00346CC8 tmp, tmp2;
    Vec_00346CC8 *pos;
    u8 *o, *v;
    struct WeaponRow *row;
    s32 c, life, n;
    f32 f;

    if (a2 == -1) return 0;
    if (func_L01_00457458(0xC04, a2) == 0) return 0;
    o = func_003C24B0(0xCF7, 0x80);
    if (o != 0) {
        v = *(u8 **)(o + 0x68);
        c = D_L01_002C5600_00344D68[D_001425C0[0x6F]].level;
        if (c == 0) {
            D_L01_001DD310 = 0.10000000149011612f;
            D_L01_001DD314 = 1.0f;
            D_L01_001DD318 = 1.0f;
            D_L01_001DD320 = 0.30000001192092896f;
            D_L01_001DD32C = 0x408000;
            D_L01_001DD330 = 0x10FF10;
            D_L01_001DD334 = 0xFF00FF00;
            D_L01_001DD338 = 0x80408000;
            D_L01_001DD360 = 0x404010;
            D_L01_001DD364 = 0x7FFF00;
            D_L01_001DD368 = 0x40;
            D_L01_001DD378 = 0x7FFF00;
            D_L01_001DD37C = 0xFF7F00;
            D_L01_001DD388 = 0x20FFFF;
            D_L01_001DD38C = 0xFF00;
        } else if (c == 1) {
            D_L01_001DD310 = 0.15000000596046448f;
            D_L01_001DD314 = 3.0f;
            D_L01_001DD318 = 3.0f;
            D_L01_001DD320 = 0.44999998807907104f;
            D_L01_001DD32C = 0x804000;
            D_L01_001DD330 = 0xFF1010;
            D_L01_001DD334 = -0x100;
            D_L01_001DD338 = 0x80404000;
            D_L01_001DD360 = 0x804020;
            D_L01_001DD364 = 0x804020;
            D_L01_001DD368 = 0x40;
            D_L01_001DD378 = 0x804020;
            D_L01_001DD37C = 0x804020;
            D_L01_001DD388 = 0x7F7F7F;
            D_L01_001DD38C = 0x804020;
        } else if (c == 2) {
            D_L01_001DD310 = 0.20000000298023224f;
            D_L01_001DD314 = 4.0f;
            D_L01_001DD318 = 4.0f;
            D_L01_001DD320 = 0.44999998807907104f;
            D_L01_001DD32C = 0xFF8040;
            D_L01_001DD330 = 0xFF8040;
            D_L01_001DD334 = -0x100;
            D_L01_001DD338 = 0x80404000;
            D_L01_001DD360 = 0xFF2080;
            D_L01_001DD364 = 0xFF2080;
            D_L01_001DD368 = 0x40;
            D_L01_001DD378 = 0xFF2040;
            D_L01_001DD37C = 0xFF2040;
            D_L01_001DD388 = 0xFF2040;
            D_L01_001DD38C = 0xFF7F00;
            D_L01_001DD3BC = 0xFF8040;
            D_L01_001DD3C0 = 0xFF4020;
            D_L01_001E1A04 = 0x36;
            D_L01_001DD3A8 = 0.30000001192092896f;
            D_L01_001DD3AC = 0.5f;
            D_L01_001DD3B0 = 0.75f;
            D_L01_001DD3B4 = 1.25f;
        } else if (c == 3) {
            D_L01_001DD310 = 0.20000000298023224f;
            D_L01_001DD314 = 5.0f;
            D_L01_001DD318 = 5.0f;
            D_L01_001DD320 = 0.44999998807907104f;
            D_L01_001DD32C = 0x4080;
            D_L01_001DD330 = 0x1010FF;
            D_L01_001DD334 = 0xFF00FFFF;
            D_L01_001DD338 = 0x80004040;
            D_L01_001DD360 = 0x104040;
            D_L01_001DD364 = 0xFF;
            D_L01_001DD368 = 0x40;
            D_L01_001DD378 = 0x4040;
            D_L01_001DD37C = 0xFF;
            D_L01_001DD388 = 0xFFFF;
            D_L01_001DD38C = 0xFF;
            D_L01_001DD3BC = 0x307F7F;
            D_L01_001DD3C0 = 0x30307F;
            D_L01_001E1A04 = 0x36;
            D_L01_001DD3A8 = 0.30000001192092896f;
            D_L01_001DD3AC = 0.5f;
            D_L01_001DD3B0 = 0.75f;
            D_L01_001DD3B4 = 1.25f;
        } else if (c >= 4) {
            D_L01_001DD310 = 0.20000000298023224f;
            D_L01_001DD314 = 5.0f;
            D_L01_001DD318 = 5.0f;
            D_L01_001DD320 = 0.44999998807907104f;
            D_L01_001DD32C = 0x4080;
            D_L01_001DD330 = 0x1010FF;
            D_L01_001DD334 = 0xFF00FFFF;
            D_L01_001DD338 = 0x80004040;
            D_L01_001DD360 = 0x104040;
            D_L01_001DD364 = 0xFF;
            D_L01_001DD368 = 0x40;
            D_L01_001DD378 = 0x4040;
            D_L01_001DD37C = 0xFF;
            D_L01_001DD388 = 0xFFFF;
            D_L01_001DD38C = 0xFF;
            D_L01_001DD3BC = 0x307F7F;
            D_L01_001DD3C0 = 0x30307F;
            D_L01_001E1A04 = 9;
            D_L01_001DD3A8 = 0.30000001192092896f;
            D_L01_001DD3AC = 0.5f;
            D_L01_001DD3B0 = 0.75f;
            D_L01_001DD3B4 = 1.25f;
        }
        *(s16 *)(o + 0x32) = o[0x30] = 0xFF;
        o[0x31] = 1;
        pos = (Vec_00346CC8 *)(o + 0x10);
        *pos = *(Vec_00346CC8 *)a0;
        o[0x20] = 0;
        func_L01_004CABD8(v, a1, a0);
        row = &D_L01_002C5600_00344D68[D_001425C0[0x6F]];
        f = row->shot_speed * 0.020000001415610313f;
        *(s16 *)(v + 0x1A) = a2;
        n = (s32)(128.0f / f);
        life = (n * 5 + 2) / 6;
        *(s32 *)(v + 0x10) = life;
        *(f32 *)(v + 0x14) = 1.0f / (f32)life;
        {
            char *p = func_L01_00457480(0xC04, a2);
            *(s16 *)(v + 0x22) = (D_L01_001DD30C * 5 + 2) / 6;
            *(char **)(v + 0x1C) = p;
        }
        *(s16 *)(v + 0x20) = 0;
        *(s32 *)(v + 0x28) = a3;
        *(f32 *)(v + 0x24) = 1.0f / (f32)*(s16 *)(v + 0x22);
        func_003C5180(pos, &tmp, 1);
        func_0038CE20(&tmp, &tmp, -1.0f);
        func_L01_00347640(o, &tmp);
        if ((u32)D_L01_001DD308 >= 4) D_L01_001DD308 = 0;
        {
            s32 next = (D_L01_001DD308 + 1) % 3;
            *(s16 *)(v + 0x18) = D_L01_001DD308;
            D_L01_001DD308 = next;
        }
        func_L01_00348A98(o);
        if (a3 == 1) {
            *(Vec_00346CC8 *)(v + 0x40) = *(Vec_00346CC8 *)D_L01_001E29C0;
            func_0038CF68(v + 0x30, D_L01_001E29C0 + 0x20, func_0038CEA8(a1));
        }
        if (a3 == 2) {
            *(Vec_00346CC8 *)&tmp2 = *(Vec_00346CC8 *)a0;
            vec_add_ab(pos, a0, a1);
            if (func_L01_003476D8(o, &tmp2)) o[0x20] = a3;
        }
    }
    return o;
}
/* localdecomp:end func_L01_00346CC8 */

/* localdecomp:start func_L01_00347348 */
extern S_00341C10 D_L01_002C5600[];
#include "vu0.h"
extern u8 D_0014262F[];
/* Updates a Flux Rifle shot: moves it, lays its trail, and ends it when it hits something, its
   lifetime runs out or it leaves the map. A spent shot (state 2) stays until its trail has
   faded. */
void func_L01_00347348(u8 *moby) {
    extern s32 func_L01_00457458(s32, s32);
    extern void func_L01_00348168(Obj *obj);
    extern void func_L01_00348258(u8 *shot, s128_00341C10 *pos);
    extern void func_L01_003493C8(u8 *, void *);
    extern s32 func_L01_003476D8(u8 *, void *);
    extern void func_0038CDF8(void *, void *, void *, f32);
    vu0_v4 previous;
    vu0_v4 point;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 level = (D_0014262F[0] + D_L01_002C5600)->b;
    s32 i;
    f32 map_limit;
    if (!func_L01_00457458(0xC04, *(s16 *)(pvars + 0x1A))) {
        func_003C2880((Obj *)moby);
        return;
    }
    if (moby[0x20] == 2) {
        func_L01_004CAB30(moby + 0x10, moby + 0x10);
        func_L01_00348168((Obj *)moby);
        return;
    }
    if (*(s32 *)(pvars + 0x28) == 1) {
        *(vu0_q *)&previous = *(vu0_q *)(pvars + 0x40);
    } else {
        *(vu0_q *)&previous = *(vu0_q *)(moby + 0x10);
    }
    vec_add_ab(moby + 0x10, moby + 0x10, pvars);
    if (*(s32 *)(pvars + 0x28) == 1) vec_add_ab(pvars + 0x40, pvars + 0x40, pvars + 0x30);
    if (moby[0x20] == 0) moby[0x20] = 1;
    for (i = 0; i < 4; i++) {
        func_0038CDF8(&point, &previous, moby + 0x10, i * 0.25f);
        func_L01_00348258(moby, (s128_00341C10 *)&point);
    }
    if (level >= 2) {
        func_L01_003493C8(moby, moby + 0x10);
        func_0038CDF8(&point, &previous, moby + 0x10, 0.5f);
        func_L01_003493C8(moby, &point);
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
        *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
        *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        if (*(f32 *)(moby + 0x10) < 5.0f) *(f32 *)(moby + 0x10) = 5.0f;
        if (*(f32 *)(moby + 0x14) < 5.0f) *(f32 *)(moby + 0x14) = 5.0f;
        if (*(f32 *)(moby + 0x18) < 5.0f) *(f32 *)(moby + 0x18) = 5.0f;
        map_limit = 1016.0f;
        if (map_limit < *(f32 *)(moby + 0x10)) *(f32 *)(moby + 0x10) = map_limit;
        if (map_limit < *(f32 *)(moby + 0x14)) *(f32 *)(moby + 0x14) = map_limit;
        if (map_limit < *(f32 *)(moby + 0x18)) *(f32 *)(moby + 0x18) = map_limit;
        moby[0x20] = 2;
    } else if (func_L01_003476D8(moby, &previous) || func_0038CAD0(pvars + 0x10)) {
        moby[0x20] = 2;
    } else {
        func_L01_00348168((Obj *)moby);
    }
}
/* localdecomp:end func_L01_00347348 */

/* localdecomp:start func_L01_00347640 */
extern void func_0038CF68(void *out, void *in, f32 s);
extern void func_0038CE90(void *dst, void *a, void *b);
/* Builds the moby's rotation rows from its velocity (the pvars' first vector) and an up vector:
   forward, side, then up again at right angles. */
void func_L01_00347640(u8 *moby, void *up) {
    f32 one = 1.0f;
    ((void (*)(f32 s, void *dst, void *src))func_0038CF68)(one, moby + 192, *(void **)(moby + 104));
    func_0038CE90(moby + 208, moby + 192, up);
    ((void (*)(f32 s, void *dst, void *src))func_0038CF68)(one, moby + 208, moby + 208);
    func_0038CE90(moby + 224, moby + 208, moby + 192);
}
/* localdecomp:end func_L01_00347640 */

/* localdecomp:start func_L01_003476D8 */
extern S_00341C10 D_L01_002C5600[];
typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 b18, b19;
    u16 classid;
    f32 damage;
    s32 mode;
} Ray_003476D8;
typedef struct { u8 pad[0x6C]; f32 damage; u8 rest[0x80]; } Row_003476D8;
extern u8 D_0014262F[];
extern vu0_v4 D_L01_001EAA20[];
extern s32 D_001A71A0[];
/* Line-tests a Flux Rifle shot between its previous and current positions with the weapon row's
   damage; on a hit it runs the landing effects. Returns 1 if the shot should end (world hit or a
   damageable moby), 0 otherwise. */
s32 func_L01_003476D8(u8 *moby, vu0_v4 *previous) {
    extern void func_0038CF68(void *out, void *in, f32 s);
    extern s32 func_003D3CB0(void *, void *, s32, s32, void *);
    extern void func_L01_00347838(u8 *, void *);
    extern s32 func_L01_00446720(void *);
    Ray_003476D8 damage_info;
    vu0_v4 current, landing;
    vu0_v4 *impact;
    u8 *pvars = *(u8 **)(moby + 0x68);
    damage_info.owner = moby;
    damage_info.flags = 0x10000;
    damage_info.damage = ((Row_003476D8 *)D_L01_002C5600)[D_0014262F[0]].damage;
    damage_info.mode = 1;
    *(vu0_q *)&damage_info.dir = *(vu0_q *)pvars;
    func_0038CF68(&damage_info, &damage_info, 1.0f);
    damage_info.dir.w = 5627.925f;
    damage_info.classid = *(u16 *)(moby + 0xAA);
    damage_info.b18 = 1;
    damage_info.b19 = 1;
    if (*(s32 *)(pvars + 0x28) == 1) *(vu0_q *)&current = *(vu0_q *)(pvars + 0x40);
    else *(vu0_q *)&current = *(vu0_q *)(moby + 0x10);
    if (!func_003D3CB0(previous, &current, 0, D_001A71A0[0], &damage_info)) return 0;
    vec_sub_ba(&landing, previous, &current);
    func_0038CF68(&landing, &landing, 0.25f);
    impact = D_L01_001EAA20;
    vec_add_ab(&landing, &landing, impact);
    func_L01_00347838(moby, &landing);
    if (*(void **)((u8 *)impact - 8) == 0 || func_L01_00446720(*(void **)((u8 *)impact - 8))) return 1;
    return 0;
}
/* localdecomp:end func_L01_003476D8 */

/* localdecomp:start func_L01_00347838 */
extern S_00341C10 D_L01_002C5600_00347838[];
typedef struct { u8 pad[0x70]; f32 f70; u8 rest[0x7C]; } Row_00347838;
extern vu0_v4 D_L01_001E29C0_00347838;
extern f32 D_L01_001D66B0_00347838;
extern u8 D_001425C0[];
extern void func_003C5180(void *, void *, s32);
extern void func_L01_0044AF78_00347838(void *, void *, void *, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_L01_003303B8_00347838(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00470668_00347838(void *, void *, s32, f32);
extern void func_003D4D00(void *, s32, s32, void *, f32);
extern void func_L01_0046B458_00347838(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_00470C78_00347838(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);

/* A Flux Rifle shot's landing: at V1 glows and sparks; from V2 an explosion sized by level and
   area damage, with a larger ring effect from V4. */
void func_L01_00347838(u8 *moby, void *impact) {
    vu0_v4 point;
    vu0_v4 spark_velocity;
    Ray_003476D8 damage_info;
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 *pp;

    point = *(vu0_v4 *)impact;
    pp = &point;
    if ((D_001425C0[0x6F] + D_L01_002C5600_00347838)->b != 0) {
        s32 i;
        u8 *hero;
        if ((D_001425C0[0x6F] + D_L01_002C5600_00347838)->b > 2) {
            func_003C5180(pp, &spark_velocity, 1);
            func_L01_0044AF78_00347838(moby, &spark_velocity, pp, 0.0f, 0.0f, 10, 3, 16, -1, 1, 1, -1, 0, 0x1010001,
                              4.0f, 2.0f, 9.0f, 1.0f, 15.0f);
        }
        if ((D_001425C0[0x6F] + D_L01_002C5600_00347838)->b == 1) {
            func_L01_003303B8_00347838(pp, 0, 40, 20, 30, 40, 0, 0, 0.2f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000,
                              0xFF8F00, 0xFF6430, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        }
        if ((D_001425C0[0x6F] + D_L01_002C5600_00347838)->b == 2) {
            func_L01_003303B8_00347838(pp, 0, 40, 20, 30, 40, 0, 2, 0.3f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 0x10000, 0, 0x388EFF, 0xF7637F, 0xFF7F00, 0xFF2000,
                              0xFF8F00, 0x3064FF, 0x7FFFA060, 0x28FF007F, 0xFF647F, 0);
        }
        if ((D_001425C0[0x6F] + D_L01_002C5600_00347838)->b == 3) {
            func_L01_003303B8_00347838(pp, 0, 40, 20, 30, 40, 50, 2, 0.4f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x110000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        if ((D_001425C0[0x6F] + D_L01_002C5600_00347838)->b > 3) {
            func_L01_003303B8_00347838(pp, 0, 40, 20, 30, 40, 50, 2, 0.5f, 0.0f, 0.0f, 0.0f,
                              0, 0, 0, 0, 0, 0, 0x110000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                              0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        vec_sub_ba(&spark_velocity, &D_L01_001E29C0_00347838, moby + 0x10);
        func_0038CF68(&spark_velocity, &spark_velocity, func_003824E0(0.1f, 0.2f));
        for (i = 0; i < 2; i++) {
            spark_velocity.x += func_003824E0(-0.05f, 0.05f);
            spark_velocity.y += func_003824E0(-0.05f, 0.05f);
            spark_velocity.z += func_003824E0(-0.05f, 0.05f);
            func_L01_00470668_00347838(&point, &spark_velocity, (func_00382498(25, 40) * 5 + 2) / 6, 0.00584f);
        }
        damage_info.flags = 0x1010000;
        damage_info.mode = 1;
        damage_info.owner = moby;
        damage_info.damage = ((Row_00347838 *)D_L01_002C5600_00347838)[D_001425C0[0x6F]].f70;
        *(vu0_q *)&damage_info.dir = *(vu0_q *)pvars;
        func_0038CF68(&damage_info, &damage_info, 1.0f);
        damage_info.dir.w = 5627.925f;
        damage_info.b18 = 3;
        damage_info.b19 = 2;
        damage_info.classid = *(u16 *)(moby + 0xAA);
        hero = D_001A4BE0;
        func_003D4D00(&point, 1, *(s32 *)(hero + 0x25C0), &damage_info, 2.0f);
    } else {
        s32 i;
        vec_sub_ba(&spark_velocity, &D_L01_001E29C0_00347838, &point);
        func_0038CF68(&spark_velocity, &spark_velocity, func_003824E0(0.075f, 0.15f));
        for (i = 0; i < 10; i++) {
            spark_velocity.x += func_003824E0(-0.05f, 0.05f);
            spark_velocity.y += func_003824E0(-0.05f, 0.05f);
            spark_velocity.z += func_003824E0(-0.05f, 0.05f);
            func_L01_00470668_00347838(&point, &spark_velocity, (func_00382498(25, 40) * 5 + 2) / 6, 0.00584f);
        }
        func_L01_0046B458_00347838(&point, 0x11, 5.25f, 0.1f, 0xBF408020, 2, 1, &D_L01_001D66B0_00347838, 0.0f, 1);
        func_L01_0046B458_00347838(&point, 0x11, 3.75f, 0.1f, 0xBF40A020, 2, -1, &D_L01_001D66B0_00347838, 0.0f, 1);
        func_L01_0046B458_00347838(&point, 0x11, 2.625f, 0.1f, 0xC0FFFFFF, 2, 1, &D_L01_001D66B0_00347838, 0.0f, 1);
        func_L01_0046B458_00347838(&point, 0x11, 1.875f, 0.1f, 0xB0FFFFFF, 2, -1, &D_L01_001D66B0_00347838, 0.0f, 1);
        func_L01_00470C78_00347838(&point, 0x19, 1.08f, 0.84000003f, 0x46787878, 2, 2, &D_L01_001D66B0_00347838, 0, 2, 6, 1);
        func_L01_00470C78_00347838(&point, 0x19, 2.0400002f, 0.84000003f, 0x46787878, 2, -1, &D_L01_001D66B0_00347838, 1, 2, 6, 1);
        func_L01_00470C78_00347838(&point, 0x19, 2.4f, 1.8000001f, 0x2D787878, 2, 1, &D_L01_001D66B0_00347838, 1, 2, 6, 1);
    }
}
/* localdecomp:end func_L01_00347838 */

/* localdecomp:start func_L01_00348160 */
/* Does nothing. */
void func_L01_00348160(void) {

}
/* localdecomp:end func_L01_00348160 */

/* localdecomp:start func_L01_00348168 */
extern void func_L01_003481F8(O_347888 *o);

extern int func_L01_00348500(Obj *);
extern int func_L01_00348C88(Obj *);
extern int func_L01_00349538(Obj *);
extern void func_L01_00404A10_00348168(void (*)(void), Obj *);

/* Steps the shot's three trail effects. While any is still alive it registers their draw
   callback; once all are gone and the shot is spent (state 2), it removes the moby. */
void func_L01_00348168(Obj *moby) {
    int trail_alive = func_L01_00348500(moby);
    int sprites_alive = func_L01_00348C88(moby);
    int extra_alive = func_L01_00349538(moby);

    if (trail_alive == 0 && sprites_alive == 0 && extra_alive == 0) {
        if (moby->b32 == 2) {
            func_003C2880(moby);
        }
    } else {
        func_L01_00404A10_00348168(((void (*)(void))func_L01_003481F8), moby);
    }
}
/* localdecomp:end func_L01_00348168 */

/* localdecomp:start func_L01_003481F8 */
extern s32 func_L01_00457458(s32, s32);
extern void func_L01_00348620(O_347888 *);
extern void func_L01_00348E30(O_347888 *);
extern void func_L01_003495F0(O_347888 *);
/* Draw callback for a Flux Rifle shot's trail effects; removes the shot if its data slot is
   gone. */
void func_L01_003481F8(O_347888 *moby) {
    if (func_L01_00457458(3076, moby->x68->x1A) == 0) {
        ((void (*)(O_347888 *))func_003C2880)(moby);
    } else {
        func_L01_00348620(moby);
        func_L01_00348E30(moby);
        func_L01_003495F0(moby);
    }
}
/* localdecomp:end func_L01_003481F8 */

/* localdecomp:start func_L01_00348258 */
typedef int s128_00348258 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    f32 angle;  /* 0x20 */
    f32 width;  /* 0x24 */
    f32 spin;   /* 0x28 */
    f32 drift;  /* 0x2C */
} TrailPoint_00348258;
typedef struct {
    u8 pad0[0x18];
    s16 trail;  /* 0x18: its slot in the trail list */
    s16 id;     /* 0x1A */
    u8 pad1C[4];
    s16 points; /* 0x20: points laid so far */
} FluxVars_00348258;

__asm__(".extern D_L01_001DD314, 4");
__asm__(".extern D_L01_001DD318, 4");
__asm__(".extern D_L01_001DD31C, 4");
__asm__(".extern D_L01_001DD320, 4");
__asm__(".extern D_L01_001DD324, 4");
__asm__(".extern D_L01_001DD328, 4");
extern f32 D_L01_001DD314;
extern f32 D_L01_001DD318;
extern f32 D_L01_001DD31C;
extern f32 D_L01_001DD320;
extern f32 D_L01_001DD324;
extern f32 D_L01_001DD328;
extern char *func_L01_00457480(s32, s32);
extern f32 func_L01_0044AE78(f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00348380(TrailPoint_00348258 *points, s32 count);

/* flux_shot_trail: a per-step call of the Flux Rifle shot that lays its trail: the next
   point of its list at pos, its angle from n x 40 degrees (D_L01_001DD31C), a spin of 1 to
   1 degree (D_L01_001DD314, D_L01_001DD318), width 0.3 (D_L01_001DD320) and a drift of
   0.01-0.5 either way (D_L01_001DD324, D_L01_001DD328) x 0.02. */
void func_L01_00348258(u8 *shot, s128_00348258 *pos)
{
    FluxVars_00348258 *vars = *(FluxVars_00348258 **)(shot + 0x68);
    u32 lists;
    TrailPoint_00348258 **list;
    s32 n;

    if (vars == 0) {
        return;
    }
    lists = (u32)func_L01_00457480(0xC04, vars->id);
    if (lists == 0) {
        return;
    }
    n = vars->points;
    /* the shot's own list among them */
    list = (TrailPoint_00348258 **)(vars->trail * 4 + lists);
    *(s128_00348258 *)(*list)[n].pos = *pos;
    (*list)[n].angle = func_L01_0044AE78(n * (D_L01_001DD31C * 0.017453292f));
    (*list)[n].spin = func_003824E0(D_L01_001DD314, D_L01_001DD318) * 0.017453292f;
    (*list)[n].width = D_L01_001DD320;
    (*list)[n].drift = func_L01_00443A18(D_L01_001DD324, D_L01_001DD328) * 0.020000001f;
    func_L01_00348380(*list, n);
    vars->points++;
}
/* localdecomp:end func_L01_00348258 */

/* localdecomp:start func_L01_00348380 */
#include "vu0.h"
extern s32 D_L01_001D673C;
extern f32 D_L01_001DD310;
__asm__(".extern D_L01_001DD310, 4");
/* Places the drawn point of trail point count: its width away from the centerline, turned about
   the last segment by the point's angle (straight up for the first point or a zero angle). */
void func_L01_00348380(TrailPoint_00348258 *points, s32 index) {
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_003C4840(void *, void *, f32);
    extern void func_0038D850(void *, void *, void *);
    vu0_v4 up;
    vu0_v4 offset;
    vu0_v4 segment;
    vu0_v4 rotation;
    f32 one = 1.0f;
    *(vu0_q *)&up = 0;
    up.z = one;
    if (D_L01_001D673C) func_003C5180(&up, points[index].pos, 1);
    if ((f32)index == 0.0f || fabs_asm(points[index].angle) < 0.00001f) {
        func_0038CE20(&offset, &up, points[index].width);
    } else {
        vec_sub_ba(&segment, points[index].pos, points[index - 1].pos);
        func_0038CF68(&rotation, &segment, one);
        func_003C4840(&rotation, &rotation, points[index].angle);
        func_0038D850(&offset, &up, &rotation);
        func_0038CE20(&offset, &offset, points[index].width);
    }
    vec_add_ba(points[index].pad0, points[index].pos, &offset);
    *(f32 *)(points[index].pad0 + 12) = D_L01_001DD310;
}
/* localdecomp:end func_L01_00348380 */

/* localdecomp:start func_L01_00348500 */
__asm__(".extern D_L01_001DD340, 4");
extern float D_L01_001DD340;
__asm__(".extern D_L01_001DD344, 4");
extern float D_L01_001DD344;

/* Spins every point of the shot's corkscrew trail and scrolls its texture. Returns 1 while the
   trail's timer (pvars+0x22) is still running. */
int func_L01_00348500(Obj *shot)
{
    extern char *func_L01_00457480(int, int);
    extern float func_0038DAB8(float, float);
    extern void func_L01_00348380(TrailPoint_00348258 *, s32);
    extern int func_0038CB00(char *);
    char *moby = (char *)shot;
    char *pvars;
    char *lists;
    char *points;
    char *point;
    int trail;
    int count;
    int i = 0;
    float scroll;

    pvars = *(char **)(moby + 0x68);
    lists = func_L01_00457480(0xC04, *(short *)(pvars + 0x1A));
    trail = *(short *)(pvars + 0x18);
    points = *(char **)(lists + trail * 4);
    count = *(short *)(pvars + 0x20);
    if (count > 0) {
        point = points;
        do {
            *(float *)(point + 0x20) = func_0038DAB8(*(float *)(point + 0x20), *(float *)(point + 0x28));
            func_L01_00348380((TrailPoint_00348258 *)points, i);
            point += 0x30;
            i++;
        } while (i < count);
    }
    scroll = D_L01_001DD340;
    if (scroll > 7.0f) {
        D_L01_001DD340 = 0.0f;
    } else if (scroll < -7.0f) {
        D_L01_001DD340 = 0.0f;
    }
    D_L01_001DD340 = D_L01_001DD340 - D_L01_001DD344;
    if (D_L01_001DD340 <= -4.0f) {
        D_L01_001DD340 = D_L01_001DD340 + 4.0f;
    }
    return func_0038CB00(pvars + 0x22) == 0;
}
/* localdecomp:end func_L01_00348500 */
