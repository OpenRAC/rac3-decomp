#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L10_003B5B48 (src/levels/10_zeldrin_starport/L10_003B5B48.c). */
#include "common.h"

/* localdecomp:start func_L10_003B3B38 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos;     /* 0x00 */
    vu0_v4 vel;     /* 0x10 */
    s32 life;       /* 0x20 */
    s32 delay;      /* 0x24 */
    s32 pad28[2];
} CutsceneBurstEmitter;

typedef struct {
    f32 x, y, z;
    u8 padC[0x10];
    u8 b1C;
    u8 b1D;
    u8 pad1E[2];
} Mark_003B5B48;

extern f32 D_L10_001DECD8_003B3B38;
typedef struct { u8 pad[0x34]; s32 state; } CutsceneScene;
extern CutsceneScene D_L10_001E5F80_003B3B38;
extern Mark_003B5B48 *D_L10_001E01D4_003B3B38;
extern Mark_003B5B48 *D_L10_001E01D8_003B3B38;
extern u8 D_L10_0023A380_003B3B38[];
typedef struct { u8 pad[0x184]; u8 *p184; } S_21EB98;
extern S_21EB98 D_L10_0021EC18_003B3B38;
extern CutsceneBurstEmitter D_L10_002A1FA0_003B3B38[4];
extern s32 D_L10_001E1580_003B3B38;
extern s32 D_L10_001E1590_003B3B38;

static __inline__ void vcopy_3B5B48(vu0_v4 *d, vu0_v4 *s) { *(vu0_q *)d = *(vu0_q *)s; }
void cutscene_burst_emitters_update(void *arg) {
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern f32 rand_range_signed(f32, f32);
    extern void func_003886E8(void *, void *, f32);
    extern void func_00388830(void *, void *, f32);
    extern void vec_add_dir_from_angles(void *, void *, f32, f32, f32);
    extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_003BF6A8(void *, f32);

    s32 st;
    s32 i;

    st = D_L10_001E5F80_003B3B38.state;
    if (st == 1) {
        vu0_v4 mn;
        vu0_v4 mx;
        vu0_v4 c;
        vu0_v4 center;
        vu0_v4 size;
        Mark_003B5B48 *r;
        s32 cnt;

        cnt = 0;
        for (r = D_L10_001E01D4_003B3B38; r < D_L10_001E01D8_003B3B38; r++) {
            r->b1C = 0xFF;
            if (D_L10_0023A380_003B3B38[0x1834] == r->b1D) {
                cnt++;
            }
        }
        mx.z = mx.y = mx.x = -9999.0f;
        mn.z = mn.y = mn.x = 9999.0f;
        if (cnt != 0) {
            Mark_003B5B48 *q;
            for (q = D_L10_001E01D4_003B3B38; q < D_L10_001E01D8_003B3B38; q++) {
                if (D_L10_0023A380_003B3B38[0x1834] == q->b1D) {
                    c.x = q->x;
                    c.y = q->y;
                    c.z = q->z;
                    if (c.x > mx.x) mx.x = c.x;
                    if (c.y > mx.y) mx.y = c.y;
                    if (c.z > mx.z) mx.z = c.z;
                    if (c.x < mn.x) mn.x = c.x;
                    if (c.y < mn.y) mn.y = c.y;
                    if (c.z < mn.z) mn.z = c.z;
                }
            }
        }
        center = mx;
        size = mx;
        center.x = mn.x;
        vec_sub_ab(&D_L10_001E1590_003B3B38, &size, &center);
        center.y = (mx.y + mn.y) * 0.5f;
        center.z = (mx.z + mn.z) * 0.5f;
        *(vu0_v4 *)&D_L10_001E1580_003B3B38 = center;
        for (i = 0; i < 4; i++) {
            D_L10_002A1FA0_003B3B38[i].life = 0;
            D_L10_002A1FA0_003B3B38[i].delay = 0;
        }
    } else if ((u32)(st - 0x18B) < 6) {
        D_L10_001DECD8_003B3B38 = (f32)(st - 0x18B) / 5.0f;
    } else if ((u32)(st - 0x191) < 12) {
        D_L10_001DECD8_003B3B38 = (f32)(0x19C - st) / 10.0f;
        if (1.0f < D_L10_001DECD8_003B3B38) {
            D_L10_001DECD8_003B3B38 = 1.0f;
        }
    }
    if (D_L10_001E5F80_003B3B38.state < 0x47) {
        return;
    }
    for (i = 0; i < 4; i++) {
                vu0_v4 t;
        vu0_v4 d;
        u8 *res;

        if (D_L10_002A1FA0_003B3B38[i].life == 0 && D_L10_002A1FA0_003B3B38[i].delay == 0) {
            s32 n;
            s32 k;
            f32 g;
            f32 a0, b0;

            D_L10_002A1FA0_003B3B38[i].life = func_0037E208(20, 25);
            D_L10_002A1FA0_003B3B38[i].delay = func_0037E208(10, 5);
            func_003886E8(&t, &D_L10_001E1590_003B3B38, func_0037E250(0.0f, 1.8f));
            vec_add_ba(&D_L10_002A1FA0_003B3B38[i].pos, &D_L10_001E1580_003B3B38, &t);
            qzero(&D_L10_002A1FA0_003B3B38[i].vel);
            a0 = func_0037E250(25.0f, 30.0f);
            b0 = func_0037E250(-3.1415927f, 3.1415927f);
            vec_add_dir_from_angles(&D_L10_002A1FA0_003B3B38[i].vel, &D_L10_002A1FA0_003B3B38[i].vel, a0, b0, func_0037E250(-3.1415927f, 3.1415927f));
            D_L10_002A1FA0_003B3B38[i].vel.x = 0.0f;
            vec_add_ab(&D_L10_002A1FA0_003B3B38[i].pos, &D_L10_002A1FA0_003B3B38[i].pos, &D_L10_002A1FA0_003B3B38[i].vel);
            func_00388830(&D_L10_002A1FA0_003B3B38[i].vel, &D_L10_002A1FA0_003B3B38[i].vel, func_0037E250(4.0f, 6.0f));
            n = func_0037E208(20, 30);
            g = func_0037E250(0.0f, 0.25f);
            for (k = 0; k < n; k++) {
                s32 lt;
                f32 a, b, s, h;

                lt = func_0037E208(90, 120);
                a = func_0037E250(15.0f, 18.0f);
                b = a + a;
                vcopy_3B5B48(&t, &D_L10_002A1FA0_003B3B38[i].pos);
                s = func_0037E250(10.0f, 14.0f);
                h = func_0037E250(-3.1415927f, 3.1415927f);
                vec_add_dir_from_angles(&t, &t, s, h, func_0037E250(-3.1415927f, 3.1415927f));
                vec_sub_ab(&d, &t, &D_L10_002A1FA0_003B3B38[i].pos);
                func_00388830(&d, &d, g);
                d.z += func_0037E250(0.0f, 0.2f);
                res = particle_spawn_spinning_sprite(&t, &d, lt, func_0037E208(-1, 1), 0x7F407FFF, 0x1020FF,
                                        a * 210000.0f, b * 210000.0f, 0.0f, 0);
                if (res != 0) {
                    res[9] = 0xF2;
                    res[2] = D_L10_0021EC18_003B3B38.p184[3];
                    if (func_0037E1D8(2) == 0) {
                        res[3] = 0x44;
                    }
                }
                if (func_0037E1D8(2) == 0) {
                    s32 lt2, life2;

                    func_00388830(&d, &d, func_0037E250(1.5f, 3.0f));
                    lt2 = rand_range_signed(2.0f, 5.0f);
                    life2 = func_0037E208(40, 65);
                    res = particle_spawn_sprite(&t, &d, life2, 0x7F407FFF, lt2, 0x7F, 0x7F,
                                            func_0037E250(2.0f, 5.0f) * 210000.0f, 0.0f, 0.0f, 1);
                    if (res != 0) {
                        res[9] = 0xF2;
                        if (func_0037E1D8(2) == 0) {
                            res[3] = 0x44;
                        }
                    }
                }
            }
        } else if (D_L10_002A1FA0_003B3B38[i].life > 0) {
            D_L10_002A1FA0_003B3B38[i].life--;
            if (D_L10_002A1FA0_003B3B38[i].life >= 11) {
                s32 lt;
                f32 a, b, f;

                t = D_L10_002A1FA0_003B3B38[i].pos;
                qzero(&d);
                func_003BF6A8(&d, 0.15f);
                d.z += func_0037E250(0.0f, 0.2f);
                lt = func_0037E208(50, 70);
                a = func_0037E250(16.0f, 20.0f);
                b = a + a;
                f = (f32)D_L10_002A1FA0_003B3B38[i].life / 20.0f * 0.8f + 0.2f;
                a *= f;
                b *= f;
                res = particle_spawn_spinning_sprite(&t, &d, lt, func_0037E208(-1, 1), 0x7F407FFF, 0x1020FF,
                                        a * 210000.0f, b * 210000.0f, 0.0f, 0);
                if (res != 0) {
                    res[9] = 0xF2;
                    res[2] = D_L10_0021EC18_003B3B38.p184[3];
                    if (func_0037E1D8(2) == 0) {
                        res[3] = 0x44;
                    }
                }
                vec_add_ab(&D_L10_002A1FA0_003B3B38[i].pos, &D_L10_002A1FA0_003B3B38[i].vel, &D_L10_002A1FA0_003B3B38[i].pos);
            }
        } else {
            D_L10_002A1FA0_003B3B38[i].delay--;
        }
    }
}
/* localdecomp:end func_L10_003B3B38 */
