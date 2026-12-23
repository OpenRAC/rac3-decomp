#include "common.h"

/* declarations of src/levels/shared/L01_00363E68.c this function used (cut from it) */
typedef struct { u8 pad0; u8 kind; u8 pad2[0xEE]; } Row_00369700;
extern Row_00369700 D_L01_002C5600[];
extern u8 D_001425C0[];

/* localdecomp:start func_L01_00369E28 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x25C0];
    u8 *x25C0;
} H_00369E28;
extern H_00369E28 D_001A4BE0_00369E28;
extern u8 *D_L01_00221098_00369E28[];
extern vu0_v4 D_L01_001EAA20_00369E28;

/* The spray as the Infector throws: globs, smoke and drops fanning along `vel`, which is
   jittered again for each particle. From upgrade level 2 there are more of them, and points
   along the aim are probed downward to leave gas clouds where the lines hit. */
void func_L01_00369E28(u8 *moby, vu0_v4 *pos, vu0_v4 *vel) {
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern void func_0038CDF8(void *, void *, void *, f32);
    extern void func_L01_004C7D98(void *, void *);
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_00369C48_00369E28(vu0_v4 *pos);
    extern void func_0038D890(void *, void *, void *, f32);
    extern s32 func_00382468(s32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_L01_00466F50(void *, void *, s32, f32, f32);
    vu0_v4 aim;
    vu0_v4 aim_end;
    vu0_v4 below;
    vu0_v4 point;
    s32 i;
    s32 j;
    s32 count;
    s32 half_count;
    u8 *particle;
    vu0_v4 *point_ptr;
    vu0_v4 *below_ptr;
    vu0_v4 *aim_end_ptr;

    if ((&D_L01_002C5600[D_001425C0[0x37]])->kind >= 2) {
        aim = *(vu0_v4 *)(D_001A4BE0_00369E28.x25C0 + 0xC0);
        count = 16;
        half_count = 8;
        func_0038CF68(&aim, &aim, 12.0f);
        vec_add_ab(&aim_end, &aim, pos);
        aim_end_ptr = &aim_end;
        point_ptr = &point;
        below_ptr = &below;
        for (j = 0; j < half_count; j++) {
            func_0038CDF8(&point, pos, aim_end_ptr, func_003824E0(0.0f, 1.0f));
            func_L01_004C7D98(&point, &below);
            func_0038CF68(&below, &below, -5.0f);
            vec_add_ab(&below, &point, &below);
            if (func_L01_004CB2D8() == 0 && func_003D3CB0(point_ptr, below_ptr, 0, D_001A4BE0_00369E28.x25C0, 0) != 0) {
                func_L01_00369C48_00369E28(&D_L01_001EAA20_00369E28);
            }
        }
        for (i = 0; i < count + 4; i++) {
            s32 life;
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_003824E0(-2.0f, 1.0f) * 0.017453292f);
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_003824E0(-3.0f, 3.0f) * 0.017453292f);
            func_0038CF68(vel, vel, func_003824E0(0.2f, 0.6f));
            life = (func_00382498(30, 50) * 5 + 2) / 6;
            particle = func_L01_004713C8(pos, vel, life, 0x5A182, func_00382498(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.002f, 0);
            if (particle != 0) {
                particle[3] = func_00382468(2) ? 0x48 : 0x44;
                particle[2] = *D_L01_00221098_00369E28[105];
            }
        }
        for (i = 0; i < count; i++) {
            s32 life;
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_003824E0(-0.5f, 1.0f) * 0.017453292f);
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_003824E0(-1.0f, 1.0f) * 0.017453292f);
            func_0038CF68(vel, vel, func_003824E0(0.2f, 0.5f));
            life = (func_00382498(30, 50) * 5 + 2) / 6;
            particle = func_L01_004713C8(pos, vel, life, 0x5A182, func_00382498(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.002f, 0);
            if (particle != 0) {
                particle[3] = func_00382468(2) ? 0x48 : 0x44;
                particle[2] = *D_L01_00221098_00369E28[23];
            }
        }
        for (i = 0; i < half_count + 4; i++) {
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_003824E0(-2.0f, 1.0f) * 0.017453292f);
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_003824E0(-3.0f, 3.0f) * 0.017453292f);
            func_0038CF68(vel, vel, func_003824E0(0.2f, 0.6f));
            particle = func_L01_004713C8(pos, vel, (func_00382498(30, 50) * 5 + 2) / 6, 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.0016000000759959221f, 0);
            if (particle != 0) {
                particle[3] = func_00382468(2) ? 0x48 : 0x44;
                particle[2] = *D_L01_00221098_00369E28[34];
            }
            func_0038CF68(vel, vel, func_003824E0(0.25f, 0.5f));
        }
        for (i = 0; i < half_count + 4; i++) {
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_003824E0(-2.0f, 1.0f) * 0.017453292f);
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_003824E0(-3.0f, 3.0f) * 0.017453292f);
            func_0038CF68(vel, vel, func_003824E0(0.2f, 0.5f));
            func_L01_00466F50(pos, vel, 0x4005A182, -1.0f, -0.008f);
        }
    } else {
        count = 16;
        half_count = 8;
        for (i = 0; i < count; i++) {
            s32 life;
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_003824E0(-2.5f, 1.0f) * 0.017453292f);
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_003824E0(-4.0f, 4.0f) * 0.017453292f);
            func_0038CF68(vel, vel, func_003824E0(0.1f, 0.5f));
            life = (func_00382498(30, 50) * 5 + 2) / 6;
            particle = func_L01_004713C8(pos, vel, life, 0x5A182, func_00382498(1, 4), 0x30, 0, 63000.004f, 42000.0f, 0.00040000001899898052f, 0);
            if (particle != 0) {
                particle[3] = func_00382468(2) ? 0x48 : 0x44;
                particle[2] = *D_L01_00221098_00369E28[105];
            }
        }
        for (i = 0; i < half_count + 4; i++) {
            s32 life;
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_003824E0(-0.5f, 1.0f) * 0.017453292f);
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_003824E0(-1.0f, 1.0f) * 0.017453292f);
            func_0038CF68(vel, vel, func_003824E0(0.1f, 0.4f));
            life = (func_00382498(20, 40) * 5 + 2) / 6;
            particle = func_L01_004713C8(pos, vel, life, 0x5A182, func_00382498(-1, -3), 0x20, 0, 84000.0f, 168000.0f, 0.0f, 0);
            if (particle != 0) {
                particle[3] = func_00382468(2) ? 0x48 : 0x44;
                particle[2] = *D_L01_00221098_00369E28[23];
            }
        }
        for (i = 0; i < half_count; i++) {
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_003824E0(-2.5f, 1.0f) * 0.017453292f);
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_003824E0(-4.0f, 4.0f) * 0.017453292f);
            func_0038CF68(vel, vel, func_003824E0(0.1f, 0.5f));
            particle = func_L01_004713C8(pos, vel, (func_00382498(20, 40) * 5 + 2) / 6, 0x5A182, -1, 0x30, 0, 63000.004f, 21000.0f, 0.0f, 0);
            if (particle != 0) {
                particle[3] = func_00382468(2) ? 0x48 : 0x44;
                particle[2] = *D_L01_00221098_00369E28[34];
            }
            func_0038CF68(vel, vel, func_003824E0(0.25f, 0.5f));
        }
        for (i = 0; i < half_count; i++) {
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xD0, func_003824E0(-2.5f, 1.0f) * 0.017453292f);
            func_0038D890(vel, vel, D_001A4BE0_00369E28.x25C0 + 0xE0, func_003824E0(-4.0f, 4.0f) * 0.017453292f);
            func_0038CF68(vel, vel, func_003824E0(0.1f, 0.4f));
            func_L01_00466F50(pos, vel, 0x4005A182, -1.0f, -0.008f);
        }
    }
}
/* localdecomp:end func_L01_00369E28 */
