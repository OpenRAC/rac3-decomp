#include "common.h"

/* declared by functions of L20_003E5058.c, which this file was cut from */
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

/* localdecomp:start func_L20_003E5140 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    u8 x18;
    u8 x19;
    u16 x1A;
    u8 pad1C[0x14];
} __attribute__((aligned(16))) S_003E5140;

typedef struct {
    u8 pad0[0x18];
    u8 *hit_moby;
    u8 pad1C[4];
    vu0_v4 hit_point;
} G_003E5140;

typedef struct {
    u8 pad0[0xD4];
    u8 *xD4;
} H_003E5140;

extern u8 D_001A30B0_003E5140[];
extern u8 *D_L20_001E9BD8_003E5140[];
extern G_003E5140 D_L20_001E9BC0_003E5140;
extern vu0_v4 D_L20_001E9BE0_003E5140;
extern H_003E5140 D_L20_00220258_003E5140;
extern f32 D_L20_001D66B0_003E5140[2];
__asm__(".extern D_L20_001D66B0_003E5140, 16");

extern f32 func_0038CEA8(void *);
extern s32 func_L01_0040E020(void *);
extern void func_003C2880(void *);
extern void func_003A4F28(s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_L20_003E5058(u8 *);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00404808(void *, void *);
extern void func_L13_003B3DA8(void *);

/* Update of the boss beam (spawned by func_L20_003E56D8). The beam runs from a fixed start along
   a direction and grows 1.2 units a frame until its frame counter runs out, then stops its sound
   and is removed. It damages what the line touches, is cut short where it hits nothing but the
   world or a class 0x1868 moby, and sheds particles around its far end. */
void func_L20_003E5140(u8 *moby) {
    vu0_v4 end_pos;
    S_003E5140 damage_info;
    vu0_v4 push_dir;
    vu0_v4 point;
    vu0_v4 e;
    u8 *pvars;
    u8 *hit_moby;
    void *ignored_moby;
    s32 hit;
    s32 life_min;
    s32 life_max;
    s32 i;
    f32 width;

    pvars = *(u8 **)(moby + 0x68);
    func_0038CF68(&end_pos, pvars, *(f32 *)(pvars + 0x30));
    vec_add_ab(&end_pos, pvars + 0x10, &end_pos);
    if (func_L01_0040E020(pvars + 0x25) == 0) {
        *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) + 1.2f;
        if (pvars[0x25] < 0xD) {
            width = *(f32 *)(pvars + 0x2C) - 0.15f;
            *(f32 *)(pvars + 0x2C) = width;
            if (width < 0.0f) {
                *(f32 *)(pvars + 0x2C) = 0.0f;
            }
        }
    } else {
        s32 sound_slot = *(s32 *)(pvars + 0x38);

        if (sound_slot != -1) {
            u8 *e = D_001A30B0_003E5140 + (sound_slot << 7);

            if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                func_003A4F28(sound_slot);
            }
        }
        *(s32 *)(pvars + 0x38) = -1;
        func_003C2880(moby);
        return;
    }
    func_0038CF68(&push_dir, pvars, 1.0f);
    func_L01_00446760(&damage_info, moby, *(s32 *)(pvars + 0x20), (f32)pvars[0x24], &push_dir);
    damage_info.x18 = 1;
    damage_info.x19 = 1;
    damage_info.x1A = *(u16 *)(moby + 0xAA);
    ignored_moby = *(void **)(moby + 0xB8);
    func_L01_004CB320();
    /* pvars: +0x0 direction, +0x10 start, +0x2C width, +0x30 length, +0x34 has hit, +0x38 sound
       slot. A class 0x186D moby touched by the beam is put into state 4. */
    hit = func_003D3CB0(pvars + 0x10, &end_pos, 0, ignored_moby, &damage_info);
    if (hit != 0) {
        hit_moby = D_L20_001E9BD8_003E5140[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (hit != 0) {
        u8 *struck_moby = D_L20_001E9BC0_003E5140.hit_moby;

        if (struck_moby == 0 || *(s16 *)(struck_moby + 0xAA) == 0x1868) {
            *(s32 *)(pvars + 0x34) = 1;
            *(vu0_q *)&end_pos = *(vu0_q *)&D_L20_001E9BC0_003E5140.hit_point;
            vec_sub_ab(&point, &end_pos, pvars + 0x10);
            *(f32 *)(pvars + 0x30) = func_0038CEA8(&point);
            func_L20_003E5058(moby);
        }
    }
    ignored_moby = *(void **)(moby + 0xB8);
    func_L01_004CB320();
    hit = func_003D3CB0(pvars + 0x10, &end_pos, 2, ignored_moby, 0);
    if (hit != 0) {
        hit_moby = D_L20_001E9BD8_003E5140[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (hit != 0) {
        *(s32 *)(pvars + 0x34) = 1;
        *(vu0_q *)&end_pos = *(vu0_q *)&D_L20_001E9BE0_003E5140;
        vec_sub_ab(&point, &end_pos, pvars + 0x10);
        *(f32 *)(pvars + 0x30) = func_0038CEA8(&point);
        func_L20_003E5058(moby);
    }
    life_max = 0x1E;
    life_min = 0x14;
    if (*(s32 *)(pvars + 0x34) != 0) {
        life_max = 5;
        life_min = 3;
    }
    if (pvars[0x25] >= 3) {
        u8 *particle;

        particle = func_L01_0046B458(pvars + 0x10, 4, 2.0f, 0.0f, 0xAF000000, 0, 2, D_L20_001D66B0_003E5140, 0.0f, 0);
        if (particle != 0) {
            particle[3] = 0x44;
        }
    }
    for (i = 0; i < 2; i++) {
        u8 *particle;
        s32 life;

        func_0038CF68(&e, pvars, -(func_003824E0(0.0f, 50.0f) * 0.020000001f));
        vec_add_ab(&point, &end_pos, &e);
        life = (func_00382498(life_min, life_max) * 5 + 2) / 6;
        particle = func_L01_004713C8(&point, D_L20_001D66B0_003E5140, life, 0x7F000000, func_00382498(-5, 5), 0x4F, 0, 210000.0f, 21000.0f,
                              -0.00040000002f, 0);
        if (particle != 0) {
            particle[3] = 0x44;
            particle[2] = D_L20_00220258_003E5140.xD4[0];
        }
    }
    point = end_pos;
    for (i = 0; i < 1; i++) {
        u8 *particle;
        s32 life;

        point.x += func_003824E0(-0.2f, 0.2f);
        point.y += func_003824E0(-0.2f, 0.2f);
        point.z += func_003824E0(-0.2f, 0.2f);
        life = (func_00382498(life_min, life_max) * 5 + 2) / 6;
        particle = func_L01_004713C8(&point, D_L20_001D66B0_003E5140, life, 0xA0A96, func_00382498(-5, 5), 0x4F, 0, 157500.0f, 0.0f, -0.00040000002f,
                              0);
        if (particle != 0) {
            particle[2] = D_L20_00220258_003E5140.xD4[0];
        }
    }
    func_L01_00404808(func_L13_003B3DA8, moby);
}
/* localdecomp:end func_L20_003E5140 */
