#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L11_003510D0 (src/levels/11_obani_moons/L11_00350EE0.c) */
#include "vu0.h"
extern u8 *hero_pad_us;
extern void obani_laser_beam_draw(u8 *);
extern void moby_set_triggered(void *, s32);

/* localdecomp:start func_L11_00350058 */
#include "vu0.h"
typedef struct { u8 pad0[0x18]; u8 *m; u8 pad1C[4]; vu0_v4 pos; } LaserCollHit;
typedef struct { u8 pad0[0x80]; vu0_v4 pos; u8 pad90[0x1200 - 0x90]; u8 *gadget; u8 pad1204[0x25C0 - 0x1204]; u8 *hero; } LaserHeroView;
extern LaserCollHit D_L11_001E84C0_00350058;
extern u8 D_L11_001D66B0_00350058[8];
extern u8 *D_L11_0021E558_00350058[];
extern LaserHeroView hero_us;
extern vu0_v4 hero_position_us;
extern u8 *hero_pad_us;
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_003BD9A0(void *, s32, void *);
extern void func_00388830(void *, void *, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern u8 *redirected_beam_spawn();
extern void moby_set_triggered(void *, s32);
extern u8 *particle_spawn_darkening_smoke_us(void *, void *, s32, f32);
extern u8 *particle_spawn_ranged_ember_smoke_us(void *, void *, s32, s32, f32);
extern void particle_spawn_ash_flake_us(void *, void *, s32);

void obani_laser_beam_draw(u8 *a0)
{
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 hit;
    vu0_v4 mtx[4];
    vu0_v4 p;
    s32 color = 0x3F2020FF;
    s32 n = 0;
    u8 *m;
    u8 *r;
    vu0_v4 *pp;
    s16 id;

    from = *(vu0_v4 *)(a0 + 0x10);
    to = *(vu0_v4 *)(*(u8 **)(a0 + 0x68) + 0x100);
    do {
        if (func_003CE740(&from, &to, 0, a0, 0) == 0) {
            goto miss;
        }
        pp = &D_L11_001E84C0_00350058.pos;
        hit = *pp;
        fx_beam(&from, &hit, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
        m = ((u8 **)pp)[-2];
        if (m == 0) {
            goto sparks;
        }
        if (m == hero_us.hero && color != 0x3FFF2020) {
            if ((*(s32 *)(hero_pad_us + 0x1A8) & 0x20) || (*(s32 *)(hero_pad_us + 0x1B0) & 0x20)) {
                if (hero_us.gadget != 0) {
                    func_003BD9A0(hero_us.gadget, 0, mtx);
                    from = mtx[3];
                    func_00388830(&hit, &mtx[1], -100.0f);
                    vec_add_ab(&to, &hit, &from);
                    if (*(s32 *)(hero_pad_us + 0x1A8) & 0x20) {
                        p = hero_us.pos;
                        p.z += 2.0f;
                        hero_teleport(&p, (u8 *)&hero_us + 0x90, 0, 1);
                        redirected_beam_spawn((void *)mtx, (void *)&from, (void *)&to);
                    }
                    goto next;
                }
            }
            vec_sub_ab(&hit, &hero_position_us, &D_L11_001E84C0_00350058.pos);
            func_00388830(&hit, &hit, 1.0f);
            return;
        }
        m = D_L11_001E84C0_00350058.m;
        id = *(s16 *)(m + 0xAA);
        if (id == 0x168D) {
            from = D_L11_001E84C0_00350058.pos;
            func_00388830(&hit, m + 0xC0, 100.0f);
            color = 0x3F2020FF;
        } else if (id == 0x1695) {
            u8 *q = *(u8 **)(m + 0x68);
            color = 0x3FFF2020;
            from = *(vu0_v4 *)(q + 0x40);
            to = *(vu0_v4 *)(q + 0x50);
            goto next;
        } else if (id == 0x1682) {
            if (*(s32 *)(hero_pad_us + 0x1B0) & 0x20) {
                goto next;
            }
            moby_set_triggered(m, 1);
            return;
        } else {
            from = D_L11_001E84C0_00350058.pos;
            func_00388830(&hit, m + 0xC0, 100.0f);
        }
        vec_add_ab(&to, &hit, &from);
        goto next;
sparks:
            hit = *(vu0_v4 *)D_L11_001D66B0_00350058;
            hit.z = 0.01250000111758709f;
            r = particle_spawn_darkening_smoke_us(pp, &hit, 0x44, 0.1f);
            if (r != 0) {
                r[2] = *D_L11_0021E558_00350058[0x170 / 4];
            }
            r = particle_spawn_ranged_ember_smoke_us(pp, D_L11_001D66B0_00350058, 0x44, 0x32, 0.3f);
            if (r != 0) {
                r[2] = *D_L11_0021E558_00350058[0x170 / 4];
            }
            hit = *(vu0_v4 *)D_L11_001D66B0_00350058;
            hit.z = -0.02500000223517418f;
            particle_spawn_ash_flake_us(pp, &hit, 0x19);
            return;
miss:
    fx_beam(&from, &to, 0xE, 1, color, color, color, color, 0.1f, 1.0f, 0.5f);
    return;
next:
        n++;
    } while (n < 16);
}
/* localdecomp:end func_L11_00350058 */
