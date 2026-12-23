#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00449088 (src/levels/shared/L01_00449088.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00445F50 */
typedef struct { vu0_v4 a; vu0_v4 b; } FlameVolume;
typedef struct { u8 pad[0x10]; f32 f10; } FlameDamageRecord;
extern u8 zero_vector_us_l01;
__asm__(".extern D_L01_001D66B0, 16");
extern u8 *particle_type_textures_us[];
extern s32 func_003BD668(void *, s32);
extern FlameDamageRecord *func_0037E0B8(void *);
extern s32 func_L01_00444800_00445F50(void *, s32, void *, void *, f32);
extern void func_0037E2F0(void *, f32, f32);
extern s32 func_L01_00440878_00445F50(s32, s32);
extern s32 func_L01_00440848_00445F50(s32);
extern f32 func_L01_004408C0_00445F50(f32, f32);
extern void func_003886C0(void *, void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388770(void *);
extern f32 func_00388730(void *, void *);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

void moby_volume_flames_us(u8 *obj, s32 unused, void *a2) {
    vu0_v4 va;
    vu0_v4 vb;
    vu0_v4 vc;
    vu0_v4 pts[8];
    s32 n;
    s32 m;

    n = func_003BD668(obj, 0);
    if (n != 0) {
        volatile FlameVolume *vr = (volatile FlameVolume *)0x70000000;
        FlameVolume *r = (FlameVolume *)vr;
        s32 i;
        for (i = 0; i < n; i++, r++) {
            u8 *b;
            if (r->b.w == 0.0f) {
                va = r->a;
                va.w = 1.0f;
                func_0037E2F0(&vb, 0.0f, r->a.w);
                vec_add_ab(&va, &va, &vb);
                {
                s32 life = (func_L01_00440878_00445F50(10, 20));
                s32 ang = func_L01_00440878_00445F50(-10, 10);
                b = particle_spawn_flame(&va, &zero_vector_us_l01, life, 0x808080, ang, 0x40, 0, 0,
                                      r->a.w * 189000.0f, r->a.w * 420000.0f,
                                      func_L01_004408C0_00445F50(-4.0f, -10.0f) * 0.000277777785f);
                }
                if (b != 0) {
                    if (func_L01_00440848_00445F50(3) != 0) {
                        b[2] = particle_type_textures_us[0x16C / 4][4];
                        b[3] = func_L01_00440848_00445F50(4) != 0 ? 0x44 : 0x48;
                    } else {
                        b[2] = *particle_type_textures_us[0x16C / 4];
                        b[3] = 0x48;
                    }
                }
            } else {
                va = r->a;
                vb = r->b;
                va.w = 1.0f;
                vb.w = 1.0f;
                func_003886C0(&vc, &va, &vb, func_L01_004408C0_00445F50(0.0f, 1.0f));
                vc.x += func_L01_004408C0_00445F50(-r->a.w * 0.4f, r->a.w * 0.4f);
                vc.y += func_L01_004408C0_00445F50(-r->a.w * 0.4f, r->a.w * 0.4f);
                vc.z += func_L01_004408C0_00445F50(-r->a.w * 0.4f, r->a.w * 0.4f);
                {
                s32 life = (func_L01_00440878_00445F50(10, 20));
                s32 ang = func_L01_00440878_00445F50(-10, 10);
                b = particle_spawn_flame(&vc, &zero_vector_us_l01, life, 0x808080, ang, 0x40, 0, 0,
                                      r->a.w * 189000.0f, r->a.w * 420000.0f,
                                      func_L01_004408C0_00445F50(-4.0f, -10.0f) * 0.000277777785f);
                }
                if (b != 0) {
                    if (func_L01_00440848_00445F50(3) != 0) {
                        b[2] = particle_type_textures_us[0x16C / 4][4];
                        b[3] = func_L01_00440848_00445F50(4) != 0 ? 0x44 : 0x48;
                    } else {
                        b[2] = *particle_type_textures_us[0x16C / 4];
                        b[3] = 0x48;
                    }
                }
            }
        }
    } else {
        FlameDamageRecord *h = func_0037E0B8(obj);
        if (h != 0 && h->f10 > 5.0f) {
            return;
        }
        m = func_L01_00444800_00445F50(obj, 8, pts, a2, 6.0f);
        if (m != 0) {
            s32 i;
            for (i = 0; i < m; i++) {
                s32 add;
                s32 j;
                vec_sub_ba(&va, &pts[i], obj + 0x10);
                func_00388770(&va);
                func_003886E8(&va, &va, 0.8f);
                vec_add_ab(&pts[i], &va, obj + 0x10);
                func_00388830(&vb, &va, 1.0f);
                {
                    f32 d = func_00388730(&vb, obj + 0xE0);
                    add = (s32)(d * d * d * d * d * d * 20.0f);
                }
                for (j = 0; j >= 0; j--) {
                    u8 *b;
                    {
                s32 life = ((func_L01_00440878_00445F50(10, 20) + add));
                    s32 ang = func_L01_00440878_00445F50(-10, 10);
                    b = particle_spawn_flame(&pts[i], &zero_vector_us_l01, life, 0x808080, ang, 0x40, 0, 0,
                                          63000.004f, 210000.0f,
                                          func_L01_004408C0_00445F50(-4.0f, -10.0f) * 0.000277777785f);
                }
                    if (b != 0) {
                        if (func_L01_00440848_00445F50(3) != 0) {
                            b[2] = particle_type_textures_us[0x16C / 4][4];
                            b[3] = func_L01_00440848_00445F50(4) != 0 ? 0x44 : 0x48;
                        } else {
                            b[2] = *particle_type_textures_us[0x16C / 4];
                            b[3] = 0x48;
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00445F50 */
