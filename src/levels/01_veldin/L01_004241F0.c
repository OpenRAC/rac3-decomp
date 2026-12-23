#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_004241F0 */
typedef int u128_t_4241F0 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x30];
    s32 mode;
    s32 timer;
    u8 pad38[0xC];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u8 *mobys[3];
} G_4241F0;
typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} E_4241F0;
extern G_4241F0 D_L01_001E6D80;
extern E_4241F0 D_L01_001E2A40;
extern u8 *D_L01_0023AC70[];
extern s32 D_001D545C;
__asm__(".extern D_001D6AE0_sda, 4");
extern f32 D_001D6AE0_sda;
extern f32 D_L01_001D6AE4;
extern f32 D_L01_001D6AE8;
extern u8 D_L01_001D66B0[8];
extern void func_L01_00423AB8(void);
extern void func_003A58C0(u8 *, s32);
extern void func_003A7AF8(void);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_00451DB8(u8 *, f32 *, s32, s32, f32);
extern void func_L01_00424168(void);
extern void func_L01_00404808(void *, void *);
extern void func_L01_00423E20(void);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038D328(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_003B1750(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00350040(void *);
extern void func_L01_00424010(void *, void *);
extern void func_L01_00423DF0(void);
extern void func_L01_00423C48(void *, f32, f32, f32);

/* Per-frame update of the playing scene: fixes up its mobys by class (flags, color pulses, draw
   callbacks), then on level 1 runs timed effects for scene modes 0, 1 and 5: shots, explosions
   with camera shake, smoke and incoming objects. */
void func_L01_004241F0(void) {
    s32 i;
    u8 *moby;
    s32 class_id;
    s32 j;

    func_L01_00423AB8();
    for (i = 0; i < D_L01_001E6D80.count; i++) {
        moby = D_L01_001E6D80.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L01_0023AC70[j] != 0; j++) {
                if (D_L01_0023AC70[j][0x63] != 0) {
                    D_L01_0023AC70[j][0x63] = 1;
                }
            }
            func_003A58C0(moby, 0);
            func_L01_00404A10(func_003A7AF8, moby);
        }
        if (moby == 0) {
            continue;
        }
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                func_L01_00451DB8(moby, (f32 *)(*(u8 **)(moby + 0x68) + 0xC), 0x80AAAAD2, 0x80396464, 0.07330383f);
            }
        } else if (class_id == 0x1DEE || class_id == 0x19BC) {
            func_L01_00451DB8(moby, &D_001D6AE0_sda, 0x80505080, 0x80404038, 0.038397245f);
        } else if (class_id == 0x1977) {
            func_L01_00451DB8(moby, &D_L01_001D6AE4, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (class_id == 0x1766) {
            func_L01_00451DB8(moby, &D_L01_001D6AE8, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
            func_L01_00404808(func_L01_00424168, moby);
        }
    }
    /* Frame numbers in the tables are scaled by 5/6 before comparing with the scene timer,
       probably converting 60 Hz counts to PAL's 50 Hz. */
    if (D_001D545C == 1) {
        switch (D_L01_001E6D80.mode) {
        case 0: {
            vu0_v4 shot_origin = {402.0f, 177.0f, 90.0f};
            vu0_v4 shot_angles = {0.0f, 0.0f, 2.4434609f};
            s32 blast_frames[3] = {580, 610, 630};
            vu0_v4 blast_position = {388.0f, 189.0f, 90.0f};
            vu0_v4 basis[4];
            vu0_v4 shot_from;
            vu0_v4 shot_axis;

            /* the inner block keeps the loop below out of the declaring block: a loop in the same block as
             * the address-taken locals pins their stack slots, and retail shares them with case 5's arrays */
            {
                s32 k;
                u8 *effect;

                if (func_00382498(0, 20) == 0) {
                    shot_from = shot_origin;
                    shot_angles.y += func_003824E0(-0.1f, 0.1f);
                    shot_angles.z += func_003824E0(-0.1f, 0.1f);
                    func_0038D328(basis, &shot_angles);
                    shot_from.z -= func_003824E0(0.0f, 5.0f);
                    shot_axis = basis[0];
                    effect = func_L01_003B1750(0, &shot_from, &shot_axis, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.65f);
                    if (effect != 0) {
                        func_L01_004AAC98(0, 0, effect, 0x1F7C);
                    }
                }
                for (k = 0; k < 3; k++) {
                    if (D_L01_001E6D80.timer == (blast_frames[k] * 5 + 2) / 6) {
                        D_L01_001E2A40.f40 = func_003824E0(0.1f, 0.2f);
                        D_L01_001E2A40.f48 = 17;
                        D_L01_001E2A40.f2C = 0;
                        effect = (u8 *)func_L01_003303B8(&blast_position, 1, 25, 20, 20, 20, 45, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                                                      1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF,
                                                      0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                        if (effect != 0) {
                            func_L01_004AAC98(0, 0, effect, 0x1F7B);
                        }
                    }
                }
            }
            break;
        }
        case 1:
            func_L01_00423E20();
            break;
        case 5: {
            s32 moby2_shot_frames[12] = {1100, 1110, 1120, 1145, 1170, 1220, 1230, 1240, 1260, 1270, 1280, 1435};
            s32 moby1_shot_frames[10] = {1100, 1110, 1170, 1200, 1210, 1220, 1290, 1315, 1325, 1335};
            vu0_v4 point;
            s32 k;

            for (k = 0; k < 12; k++) {
                if ((moby2_shot_frames[k] * 5 + 2) / 6 == D_L01_001E6D80.timer) {
                    func_L01_00350040(D_L01_001E6D80.mobys[2]);
                }
            }
            for (k = 0; k < 10; k++) {
                if ((moby1_shot_frames[k] * 5 + 2) / 6 == D_L01_001E6D80.timer) {
                    func_L01_00350040(D_L01_001E6D80.mobys[1]);
                }
            }
            if (D_L01_001E6D80.timer == 0x4B8) {
                u8 *h = D_L01_001E6D80.mobys[1];

                vec_add_ab(&point, h + 0x10, h + 0x10);
                func_0038CE20(&point, &point, 0.5f);
                point.z += 0.1f;
                D_L01_001E2A40.f40 = func_003824E0(0.1f, 0.2f);
                D_L01_001E2A40.f48 = 17;
                D_L01_001E2A40.f2C = 0;
                func_L01_003303B8(&point, 1, 25, 20, 20, 20, 45, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if ((moby2_shot_frames[0] * 5 + 2) / 6 < D_L01_001E6D80.timer && D_L01_001E6D80.timer < (moby2_shot_frames[11] * 5 + 2) / 6) {
                if (func_00382468(3) == 0) {
                    if (func_00382468(2) == 0) {
                        func_L01_00424010(D_L01_001E6D80.mobys[2], D_L01_001D66B0);
                    } else {
                        func_L01_00424010(D_L01_001E6D80.mobys[1], D_L01_001D66B0);
                    }
                }
            }
            func_L01_00423DF0();
            if (func_00382468(5) == 0) {
                *(u128_t_4241F0 *)&point = 0;
                point.y = -10.0f;
                func_L01_00424010(D_L01_001E6D80.mobys[0], &point);
            }
            if (D_L01_001E6D80.timer % 100 == 0) {
                if (func_00382468(2) == 0) {
                    *(u128_t_4241F0 *)&point = 0;
                    point.x = 14.0f;
                    point.z = -0.8f;
                    func_L01_00423C48(&point, 5.0f, 0.1f, 1.0f);
                }
            }
            break;
        }
        }
    }
}
/* localdecomp:end func_L01_004241F0 */
