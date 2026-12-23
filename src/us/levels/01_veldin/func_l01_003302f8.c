#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_003302F8 */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0xC];
    f32 f0C;
    s16 type;
    u8 pad12[2];
    s16 f14;
    s16 f16;
    u8 pad18[0x2C - 0x18];
    s32 f2C;
    s16 f30;
    s16 f32;
    u8 pad34[2];
    s16 f36;
    void *f38;
    s16 f3C;
    u8 pad3E[0x58 - 0x3E];
    s32 f58;
    u8 pad5C[4];
    s32 f60;
} Fx_L01_003302F8;

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 pad20[0x68 - 0x20];
    Fx_L01_003302F8 *f68;
    u8 pad6C[0xF0 - 0x6C];
    f32 vel[4];
} Obj_L01_003302F8;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 fB;
    u8 padC[0x1C - 0xC];
    f32 f1C;
} Sub_L01_003302F8;

typedef struct {
    u8 pad0[9];
    u8 f9;
    s16 fA;
    u8 padC[0x20 - 0xC];
    Sub_L01_003302F8 sub;
} Eff_L01_003302F8;

typedef struct {
    f32 pos[4];
    u8 pad10[0x460 - 0x10];
} Cam_L01_003302F8;

typedef struct {
    u8 pad0[0x170];
    u8 *f170;
} Glob_L01_00221118;

extern Cam_L01_003302F8 camera_transform_us[];
extern Glob_L01_00221118 particle_type_textures_us;
extern f32 coll_hit_normal_us[];
extern u8 D_L01_003317C8[];
extern s32 current_view_index_us;
extern s32 D_001D52F0_sda;
__asm__(".extern D_001D52F0_sda, 4");
extern s32 D_001DCF40_sda;
__asm__(".extern D_001DCF40_sda, 4");
extern f32 D_L01_002AF490[];
extern s32 hero_moby[];

extern void moby_carry_pose(void *, void *, void *, void *, void *, void *);
extern void moby_carry_delta(void *, void *, void *, void *);
extern s32 func_003883C8(void *);
extern void func_0037E2F0(void *, f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 particle_spawn_glare_us(void *, void *, s32, f32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern s32 coll_sphere_push(void *, f32, s32, s32);
extern void func_00388758(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern void func_00389158(void *, void *, void *, f32);
extern f32 func_00389380(f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void *, void *);
extern void func_003BD360(void *);
extern f32 func_00388A28(f32, f32);
extern Eff_L01_003302F8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, s32, s32);

void func_L01_003302F8(Obj_L01_003302F8 *obj) {
    Fx_L01_003302F8 *p = obj->f68;
    f32 v0[4];
    f32 v10[4];
    f32 v20[4];
    f32 v30[4];
    f32 v40[4];
    f32 v50[4];
    f32 a;
    f32 ang;
    f32 ra;
    f32 rb;
    f32 rc;
    f32 *cam;
    Eff_L01_003302F8 *e;
    Sub_L01_003302F8 *q;
    s32 z;
    s32 sign;
    s32 v;
    f32 b;
    f32 c;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 l;
    s32 n;
    s32 n2;
    s32 n3;
    u8 *o;

    if (p->f38 != 0) {
        moby_carry_pose(obj, p->f38, obj->pos, obj->vel, obj->pos, obj->vel);
    }
    if (func_003883C8(&p->type) == 0) {
        cam = camera_transform_us[D_001D52F0_sda].pos;
        ang = func_00388A28(cam[0] - obj->pos[0], cam[1] - obj->pos[1]);
        qzero(v0);
        if (p->f38 != 0) {
            moby_carry_delta(obj, p->f38, obj->pos, v0);
        }
        if (p->type == 0x3A) {
            for (i = 0; i < p->f32; i++) {
                func_0037E2F0(v10, p->f0C * 0.25f, p->f0C * 0.333333343f);
                vec_add_ab(v10, v10, v0);
                particle_spawn_glare_us(obj->pos, v10, func_0037E208(25, 40), 0.00405555591f);
            }
        }
        if (p->type == 0x39) {
            sign = 1;
            for (z = 0; z < p->f2C; z++) {
                sign = -sign;
                D_001DCF40_sda = (D_001DCF40_sda + 1) % 44;
                v10[0] = obj->pos[0] + D_L01_002AF490[D_001DCF40_sda] * p->f0C;
                D_001DCF40_sda = (D_001DCF40_sda + 1) % 44;
                v10[1] = obj->pos[1] + D_L01_002AF490[D_001DCF40_sda] * p->f0C;
                D_001DCF40_sda = (D_001DCF40_sda + 1) % 44;
                v10[2] = obj->pos[2] + D_L01_002AF490[D_001DCF40_sda] * p->f0C;
                ra = func_0037E250(0.0166666675f, 0.0333333358f) * p->f0C;
                rb = rand_range_signed(0.0f, 1.39626336f);
                rc = rand_range_signed(0.0f, 1.57079637f);
                func_0037E4B8(v20, ra, func_00389380(ang, rc), rb);
                vec_add_ab(v20, v20, v0);
                e = particle_spawn_smoke_us(v10, 0.0f, 1.0f, 1.01000001f, p->f0C * 1.5f * 210000.0f, sign, v20, p->f58, 0);
                if (e != 0) {
                    q = &e->sub;
                    e->fA = func_0037E208(40, 70);
                    e->f9 = 0x44;
                    q->f4 = 3;
                    v = func_0037E208(1, 10);
                    q->fA = 0x40;
                    q->f1C = (f32)v;
                    q->fB = (u8)e->fA;
                }
            }
        }
        if (p->type == 0x38) {
            for (j = 0; j < p->f30; j++) {
                a = func_0037E250(0.436332315f, 0.785398185f);
                b = func_0037E2A8();
                c = func_0037E250(10.0f, 20.0f);
                func_0037E4B8(v10, c * 0.0166666675f * p->f0C, b, a);
                vec_add_ab(v10, v10, v0);
                debris_piece_spawn_us(obj->pos, v10, func_0037E208(120, 150), 2, 0, 1);
            }
        }
        if (p->type == 0x37 && p->f3C != 0) {
            a = func_0037E2A8();
            func_0037E2F0(v10, 1.0f, 1.0f);
            vec_sub_ba(v20, camera_transform_us[current_view_index_us].pos, obj->pos);
            func_00388758(v30, v20, v10);
            func_00388830(v30, v30, 1.0f);
            for (k = 0; k < 100; k++) {
                n = (s32)rand_range_signed(2.0f, 5.0f);
                func_00389158(v40, v30, v10, a);
                func_00388830(v40, v40, p->f0C * 0.25f);
                o = particle_spawn_sprite(obj->pos, v40, func_0037E208(20, 27), p->f60, n, 0x4F, 0, p->f0C * 231000.0f,
                                      p->f0C * 252000.016f, 0.0f, 1);
                if (o != 0) {
                    o[2] = *particle_type_textures_us.f170;
                }
                a = func_00389380(a, 0.0634665191f);
            }
        }
        if (p->type == 0x36 && p->f16 != 0) {
            a = func_0037E2A8();
            if (coll_sphere_push(obj->pos, 1.0f, 20, hero_moby[0]) != 0) {
                *(s128 *)v10 = *(s128 *)coll_hit_normal_us;
                *(s128 *)v20 = *(s128 *)(coll_hit_normal_us - 8);
            } else {
                func_0037E2F0(v10, 1.0f, 1.0f);
                *(s128 *)v20 = *(s128 *)obj->pos;
            }
            func_00388830(v10, v10, 0.0500000007f);
            vec_add_ba(v20, v20, v10);
            func_00388830(v10, v10, 1.0f);
            vec_sub_ba(v30, camera_transform_us[current_view_index_us].pos, obj->pos);
            func_00388758(v40, v30, v10);
            func_00388830(v40, v40, 1.0f);
            if (p->f36 != 0) {
                for (m = 0; m < 100; m++) {
                    n2 = (s32)rand_range_signed(2.0f, 5.0f);
                    func_00389158(v50, v40, v10, a);
                    func_00388830(v50, v50, func_0037E250(5.0f, 9.0f) * 0.0166666675f * p->f0C);
                    if (m % 3 == 0) {
                        o = particle_spawn_sprite(v20, v50, func_0037E208(20, 27), p->f60, n2, 0x4F, 0, p->f0C * 231000.0f,
                                              p->f0C * 252000.016f, 0.0f, 1);
                        if (o != 0) {
                            o[2] = *particle_type_textures_us.f170;
                        }
                    }
                    a = func_00389380(a, 0.0634665191f);
                }
            } else {
                for (l = 0; l < 100; l++) {
                    n3 = (s32)rand_range_signed(2.0f, 5.0f);
                    func_00389158(v50, v40, v10, a);
                    func_00388830(v50, v50, p->f0C * 0.25f);
                    o = particle_spawn_sprite(v20, v50, func_0037E208(20, 27), p->f60, n3, 0x4F, 0, p->f0C * 231000.0f,
                                          p->f0C * 252000.016f, 0.0f, 1);
                    if (o != 0) {
                        o[2] = *particle_type_textures_us.f170;
                    }
                    a = func_00389380(a, 0.0634665191f);
                }
            }
        }
        func_003883C8(&p->f14);
        draw_callback_add(D_L01_003317C8, obj);
    } else {
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L01_003302F8 */
