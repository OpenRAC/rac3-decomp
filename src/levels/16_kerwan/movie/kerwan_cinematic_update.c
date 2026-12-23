#include "common.h"

/* localdecomp:start func_L16_00434C98 */
#include "vu0.h"

typedef struct Mob_434C98 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x14];
    u16 mode_flags;
    u8 pad36[0x2D];
    u8 b63;
    u8 pad64[4];
    u8 *pvars;
    u8 pad6C[0x3E];
    s16 oclass;
} Mob_434C98;

typedef struct Ctl_434C98 {
    u8 pad0[0x30];
    s32 scene_num;
    s32 scene_frame;
    u8 pad38[0xC];
    s16 moby_count;
    u8 pad46[0x15A];
    Mob_434C98 *mobys[8];
} Ctl_434C98;

typedef struct V4_434C98 { f32 x, y, z, w; } __attribute__((aligned(16))) V4_434C98;

extern Ctl_434C98 D_001E6EC0;
extern Mob_434C98 *D_L16_0023A2B0[];
extern s32 D_001D545C;
extern u8 D_001E2B20[];
extern f32 D_L16_001D6AE0;
__asm__(".extern D_L16_001D6AE0, 4");
extern f32 D_L16_001D6AE4;
extern f32 D_L16_001D6AE8;
extern f32 D_L16_001D6AEC;
extern s32 D_L16_001D6C48;
__asm__(".extern D_L16_001D6C48, 4");
extern s32 D_L16_001D6C88;
__asm__(".extern D_L16_001D6C88, 4");
extern u8 D_L16_001EFAB0[];
extern u8 D_L16_001EF3D0[];

extern s32 func_L01_00423AB8(void);
extern void func_L01_00423DF0(void);
extern void func_L01_00423C48(void *, f32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003A58C0(void *, s32);
extern void func_003A7AF8(void);
extern void func_L01_00424168(void);
extern void func_L01_00404808(void *, void *);
extern void func_L01_004048D0(void *, void *);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern Mob_434C98 *func_L08_00406A30(s32);
extern void func_L08_00406AB0(void *, s32, s32, s32, f32, f32, f32);
extern void func_L08_004070C0(s32, void *, s32, s32, s32, s32, s32, s32, f32, f32, s32);
extern u8 *func_L10_00406780(s32);
extern void func_L03_00411778(s32, s32);
extern void func_L03_00411C40(void *, s32, s32, s32);
extern void func_L16_00434290(void);
extern void func_L16_004345B8(void *, V4_434C98 *, V4_434C98 *, V4_434C98 *, s32);
extern void func_L16_00434938(void *);
extern void func_L16_00434A00(void);
extern void func_L16_00434A50(void *, void *);
extern void func_L16_00434A78(u8 *, vu0_v4 *, vu0_v4 *, u8 *, s32);
extern void func_L16_00434AE8(void);
extern void func_L16_00434B70(void *);
extern void func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void func_L01_004D7DC8(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Per-frame update of the Kerwan cutscenes: applies class-specific fix-ups to the playing
   scene's mobys (hidden parts, color pulses, draw callbacks) and then, on level 16, runs the
   frame-timed effects of scenes 0 to 3: projectiles, lightning arcs, the ring effect, debris and
   explosions. */
void func_L16_00434C98(void) {
    func_L01_00423AB8();
    {
        Mob_434C98 *moby;
        s32 j;
        for (j = 0; j < D_001E6EC0.moby_count; j++) {
            moby = D_001E6EC0.mobys[j];
            if (moby != 0 && moby->oclass == 0xE29) {
                moby->mode_flags |= 0x800;
            }
            if (moby->oclass == 0xD54) {
                moby->b63 = 0;
                {
                s32 idx;
                for (idx = 0; D_L16_0023A2B0[idx] != 0; idx++) {
                    if (D_L16_0023A2B0[idx]->b63 != 0) {
                        D_L16_0023A2B0[idx]->b63 = 1;
                    }
                }
                }
                func_003A58C0(moby, 0);
                func_L01_004048D0(func_003A7AF8, moby);
            }
            if (moby == 0) {
                continue;
            }
            if (moby->oclass == 0xFA0) {
                if (moby->pvars != 0) {
                    func_L01_00451DB8(moby, moby->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
                }
            } else if (moby->oclass == 0x1DEE || moby->oclass == 0x19BC) {
                func_L01_00451DB8(moby, &D_L16_001D6AE0, 0x80505080, 0x80404038, 0.038397245f);
            } else if (moby->oclass == 0x1977) {
                func_L01_00451DB8(moby, &D_L16_001D6AE4, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (moby->oclass == 0x1766) {
                func_L01_00451DB8(moby, &D_L16_001D6AE8, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (moby->oclass == 0x195B || moby->oclass == 0x1B58 || moby->oclass == 0x195C || moby->oclass == 0x175A) {
                func_L01_00404808(func_L01_00424168, moby);
            }
        }
    }
    {
        Mob_434C98 *o = func_L08_00406A30(0x1EFD);
        if (o != 0) {
            func_L01_00451DB8(o, &D_L16_001D6AEC, -0x191A, -0x7374, 0.040142577f);
        }
    }
    if (D_001D545C != 0x10) {
        return;
    }
    {
    Ctl_434C98 *scene = &D_001E6EC0;
    V4_434C98 point, from_point, aim_point, velocity, burst_point, offset;
    if (scene->scene_num == 0) {
        func_L01_00423DF0();
        if (scene->scene_num == 0 && scene->scene_frame < 0x1A2) {
            f32 height = 5.0f;
            u8 *camera = D_001E2B20;
            func_0038CF68(&point, camera, height);
            point.z += height;
            if (func_00382468(2) == 0) {
                func_0038CF68(&from_point, camera + 0x10, -15.0f);
                func_0038CF68(&aim_point, camera + 0x10, -25.0f);
            } else {
                func_0038CF68(&from_point, camera + 0x10, 15.0f);
                func_0038CF68(&aim_point, camera + 0x10, 25.0f);
            }
            if (func_00382468(5) == 0) {
                func_L16_004345B8(D_001E6EC0.mobys[0], &point, &from_point, &aim_point, func_00382468(2) + 2);
            }
            if (D_001E6EC0.scene_frame % 20 == 0) {
                if (func_00382468(4) == 0) {
                    *(vu0_q *)&velocity = 0;
                    velocity.x = 18.0f;
                    velocity.z = -2.0f;
                    func_L01_00423C48(&velocity, 8.0f, 0.5f, 2.0f);
                }
            }
        }
        func_L03_00411778(0x66, 0x190);
        func_L16_00434290();
    } else if (scene->scene_num == 1) {
        *(vu0_q *)&point = 0;
        *(vu0_q *)&from_point = 0;
        point.z = 15.0f;
        from_point.z = 2.0f;
        func_L16_00434290();
        if (scene->scene_frame == 1) {
            D_L16_001D6C88 = 0x5FD;
        }
        if (scene->scene_frame == 0xCF9) {
            func_L16_00434938(scene->mobys[6]);
        }
        func_L03_00411C40(scene->mobys[4], 0xC8, 0x40400000, 0x40404040);
        if (scene->scene_frame == 0xD09 || scene->scene_frame == 0xD16) {
            qzero(&burst_point);
            burst_point.z += 1.0f;
            vec_add_ab(&burst_point, (u8 *)scene->mobys[7] + 0x10, &burst_point);
        }
        {
        Ctl_434C98 *scene2 = &D_001E6EC0;
        s32 frame2 = scene2->scene_frame;
        if ((u32)(frame2 - 0xCF9) < 0x1E) {
            s32 i;
            func_L16_00434A50(scene2->mobys[7], &from_point);
            for (i = 0; i < 10; i++) {
                *(vu0_q *)&offset = *(vu0_q *)(D_L16_001EFAB0 + i * 0x10);
                func_L16_00434A78((u8 *)D_001E6EC0.mobys[6], (vu0_v4 *)&point, (vu0_v4 *)&offset, D_L16_001EF3D0 + i * 0xB0, (s32)&D_L16_001D6C48);
                func_L01_00404808(func_L16_00434A00, 0);
            }
        }
        }
        {
        Ctl_434C98 *scene3 = &D_001E6EC0;
        s32 t = scene3->scene_frame;
        if ((u32)(t - 0x5FD) < 0xE || (u32)(t - 0xBB8) < 0xD) {
            if (t == 0xBB8) {
                D_L16_001D6C88 = t;
            }
            func_L16_00434B70(scene3->mobys[5]);
            func_L01_00404808(func_L16_00434AE8, 0);
        }
        }
        {
        Ctl_434C98 *scene4 = &D_001E6EC0;
        s32 t = scene4->scene_frame;
        if (t == 0xD09) {
            s32 k;
            for (k = 0; k < 100; k++) {
                f32 a, b, r, s;
                aim_point = burst_point;
                a = (f32)func_00382468(0x168) * 0.017453292f;
                b = (f32)func_00382468(0x168) * 0.017453292f;
                r = func_0038D0B0(b);
                offset.x = r * 3.0f * func_0038D098(a);
                offset.y = r * 3.0f * func_0038D0B0(a);
                offset.z = func_0038D098(b) * 3.0f;
                func_0038CF68(&velocity, &offset, -0.1f);
                vec_add_ab(&aim_point, &offset, &aim_point);
                s = func_003824E0(0.5f, 0.7f);
                func_L01_0046C470(&aim_point, &velocity, 0x80802010, s, 0x1E, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
            }
        } else if (t == 0xD16) {
            burst_point.x += 0.0f;
            burst_point.y += -2.0f;
            func_L08_00406AB0(scene4->mobys[7], 0x80802010, 0x80802010, 0xA, 4.0f, 8.0f, 3.0f);
        }
        }
    } else if (scene->scene_num == 2) {
        if (scene->scene_frame == 0xC77) {
            V4_434C98 *point_ptr = &point;
            f32 one = 1.0f;
            qzero(&point);
            point.z += 2.0f;
            func_L08_004070C0(3, point_ptr, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, one, one, 0x80204080);
            qzero(&point);
            point.z += one;
            func_L08_004070C0(4, point_ptr, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, one, one, 0x80204080);
        }
        func_L03_00411778(0x4A6, 0xF36);
        {
            u8 *o = func_L10_00406780(0x1F85);
            if (o != 0) {
                func_L01_004D7DC8(o, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
            }
        }
    } else if (scene->scene_num == 3) {
        if (scene->scene_frame == 0x34) {
            u8 *o = (u8 *)scene->mobys[2];
            if (o != 0) {
                    point = *(V4_434C98 *)(o + 0x10);
                func_L01_003303B8(&point, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.5f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
        }
    }
    }
}
/* localdecomp:end func_L16_00434C98 */
