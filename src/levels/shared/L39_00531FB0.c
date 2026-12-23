#include "common.h"

/* localdecomp:start func_L39_00531FB0 */
#include "vu0.h"

typedef int u128_00531FB0 __attribute__((mode(TI)));

typedef struct {
    u8 *f0;
    u8 pad4[0x2C];
    f32 f30;
    s16 f34;
    u8 pad36[0x8];
    u8 f3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x1E];
    u8 f62;
    u8 pad63[0x17D];
    u8 f1E0[0x390];
    u8 f570[0x40];
    u128_00531FB0 f5B0;
    u8 pad5C0[0x30];
    u128_00531FB0 f5F0;
    u8 pad600[0xD0];
    u8 *f6D0;
    u8 pad6D4[0x8];
    f32 f6DC;
    u8 pad6E0[0x35];
    u8 f715;
    u8 pad716[0xA];
    u8 *f720;
    f32 f724;
    f32 f728;
    s32 f72C;
    s32 f730;
    f32 f734;
    f32 f738;
    f32 f73C;
    u8 pad740[0x8];
    s32 f748;
    u8 pad74C[0x10];
    s32 f75C;
    u8 pad760[0x18];
    s32 f778[4];
    s32 f788;
    s32 f78C;
    s32 f790[4];
    u8 pad7A0[0x14];
    s32 f7B4[7];
} P_00531FB0;

extern s32 *D_L39_00241120;
__asm__(".extern D_L39_0024BF5C, 4");
extern u8 *D_L39_0024BF5C;
extern s32 D_L39_002412DC;
extern f32 D_L39_0024AB30;
extern f32 D_L39_0024AB34;
extern u8 *D_L39_00241640;
extern u8 D_L39_00470260[];
extern u8 D_L39_004702EC[];
extern u8 D_L39_0024DE80[];

extern void func_003C2880(void *);
extern void func_L39_0061C1E0(void *, s32);
extern void func_L39_00668CD8(void *, void *, f32);
extern void func_L39_00530B00(void);
extern void func_L39_00530E18(void);
extern void func_L39_0052D348(void);
extern void func_L39_0052D9D0(void *);
extern void func_L39_0052EE60(void);
extern void func_L39_00530490(void);
extern void func_L39_0052D4E8(void);
extern void func_L39_00668C90(s32, void *, void *, void *, void *, void *, void *, void *);
extern s32 func_L39_00666FB8(s32, void *, u32, s32, s32, f32);
extern void func_L09_003CB6C0(void *);
extern void func_L01_0043A430(u8 *, s32, u8 *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038D750(void *, s32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L39_00531668(void *);

/* Update of a multiplayer vehicle (guber type 0): on first run registers the type's callbacks,
   creates the vehicle record and picks the handling table by map; afterwards, with no passenger,
   it eases the turret view back, and plays the vehicle sounds. */
void func_L39_00531FB0(u8 *moby) {
    P_00531FB0 *pvars = *(P_00531FB0 **)(moby + 0x68);
    u8 *vehicle;
    s32 i;
    s32 camera_player;
    s32 frames_left;
    s32 yaw_frames;
    f32 yaw_diff;
    f32 v;
    f32 w;

    if (pvars->f62 == 1) {
        func_003C2880(moby);
        return;
    }
    vehicle = pvars->f6D0;
    if (*D_L39_00241120 >= 2) {
        moby[0x62] = 0x10;
    }
    switch (moby[0x20]) {
    case 0: {
        u8 *pos = moby + 0x10;
        s32 *compression = pvars->f790;
        s32 *attached_ids = pvars->f7B4;
        s32 j;

        u8 *moby_base = D_L39_0024BF5C;
        s32 lvl;
        s32 record;
        s32 lvl2;

        for (i = 0; i < 7; i++) {
            if (attached_ids[i] != -1) {
                u8 *e = moby_base + (attached_ids[i] << 8);
                *(s32 *)(e + 0x98) = 0;
                *(u16 *)(e + 0x34) |= 0x41;
            }
        }
        lvl = D_L39_002412DC;
        pvars->f0 = *(u8 **)(moby + 0x68) + 0x30;
        *(u16 *)(moby + 0x34) |= 0x5020;
        if (lvl == 0x12) {
            f32 t = D_L39_0024AB34;
            pvars->f30 = t;
            pvars->f34 = t;
        } else if (lvl == 0x14) {
            f32 t = 200.0f;
            pvars->f30 = t;
            pvars->f34 = t;
        } else {
            f32 t = D_L39_0024AB30;
            pvars->f30 = t;
            pvars->f34 = t;
        }
        pvars->f3E = 3;
        pvars->f40 = 0.95f;
        *(s16 *)(moby + 0x32) = 0x1FF;
        moby[0x30] = 0xFF;
        moby[0xBE] &= 0xE7;
        func_L39_0061C1E0(moby, -1);
        func_L39_00668CD8(moby, pos, 1.5f);
        func_L39_00668C90(0, func_L39_0052D9D0, func_L39_0052EE60, func_L39_00530490, func_L39_0052D4E8,
                          func_L39_00530B00, func_L39_00530E18, func_L39_0052D348);
        record = func_L39_00666FB8(0, moby, 0xFFFFFFFF, 0xBB8, 0x8000000, 1.5f);
        pvars->f6D0 = (u8 *)record;
        *(s32 *)(moby + 0x90) = record;
        pvars->f778[0] = -1;
        pvars->f778[1] = -1;
        pvars->f778[2] = -1;
        pvars->f778[3] = -1;
        pvars->f788 = 2;
        for (i = 3; i >= 0; i--) {
            compression[i] = 0;
        }
        pvars->f75C = 0;
        lvl2 = D_L39_002412DC;
        pvars->f6DC = *(f32 *)(moby + 0x18);
        if (lvl2 == 0x15CC || lvl2 == 0xBC2 || lvl2 == 0x18) {
            pvars->f715 = 0;
            pvars->f720 = D_L39_00470260;
        } else {
            pvars->f715 = 1;
            pvars->f720 = D_L39_004702EC;
        }
        func_L39_0052D9D0(moby);
        func_L09_003CB6C0(moby);
        *(u128_00531FB0 *)(pvars->f6D0 + 0x290) = *(u128_00531FB0 *)(moby + 0x10);
        *(u128_00531FB0 *)(pvars->f6D0 + 0x2A0) = *(u128_00531FB0 *)(moby + 0xF0);
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.75f;
        for (j = 0; j < 17; j++) {
            if (((u8 *)pvars)[0x1E1 + j * 0x40] == 0) {
                func_L01_0043A430(moby, j, (u8 *)pvars + 0x1E0 + j * 0x40);
            }
        }
        func_L01_004450F0(moby, 1, -1);
        if (pvars->f748 != 0) {
            if (*(s8 *)(D_L39_00241640 + 0x188) == 0) {
                pvars->f748 = 0;
            }
            if (pvars->f748 != 0) {
                break;
            }
        }
        moby[0xBC] = 8;
        break;
    }
    case 1:
        if (*(s32 *)(vehicle + 0x2DC) == 0) {
            camera_player = pvars->f72C;
            if (camera_player >= 0) {
                if (camera_player != 0x63) {
                    func_L01_003EB5E0(camera_player, 0);
                }
                yaw_diff = func_0038DB00(pvars->f724, *(f32 *)(moby + 0xF8));
                yaw_frames = fabs_asm(yaw_diff);
                pvars->f738 = yaw_diff;
                pvars->f72C = -1;
                frames_left = (yaw_frames * 5 + 2) / 6;
                pvars->f730 = frames_left;
                pvars->f734 = pvars->f728 / (f32)frames_left;
                pvars->f73C = fabs_asm(yaw_diff / (f32)frames_left);
            }
        }
        frames_left = pvars->f730;
        if (frames_left >= 0) {
            pvars->f730 = frames_left - 1;
            v = pvars->f728;
            if (v > 0.0f) {
                pvars->f728 = v - pvars->f734;
                if (pvars->f728 < 0.0f) {
                    pvars->f728 = 0.0f;
                }
            } else if (v < 0.0f) {
                pvars->f728 = v - pvars->f734;
                if (pvars->f728 > 0.0f) {
                    pvars->f728 = 0.0f;
                }
            }
            func_0038D750(&pvars->f5B0, 1, pvars->f728);
            pvars->f5F0 = pvars->f5B0;
            pvars->f724 = func_0038DAB8(*(f32 *)(moby + 0xF8), pvars->f738);
            w = pvars->f738;
            if (w > 0.0f) {
                pvars->f738 = w - pvars->f73C;
                if (pvars->f738 < 0.0f) {
                    pvars->f738 = 0.0f;
                }
            } else if (w < 0.0f) {
                pvars->f738 = w + pvars->f73C;
                if (pvars->f738 > 0.0f) {
                    pvars->f738 = 0.0f;
                }
            }
            yaw_diff = func_0038DB00(pvars->f724, *(f32 *)(moby + 0xF8));
            func_0038D750(pvars->f570, 2, yaw_diff);
        }
        break;
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L39_0024DE80, moby + 0x10) < 484.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x14;
        }
    }
    func_L39_00531668(moby);
}
/* localdecomp:end func_L39_00531FB0 */
