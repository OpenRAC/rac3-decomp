#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_0034B180 (src/levels/shared/L07_0034B180.c) */
typedef int Q128_34B180 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_34B180;
typedef struct {
    s16 f0, f2, f4;
    u8 pad6[2];
    f32 f8, fC, f10, f14;
    s32 f18, f1C, f20, f24, f28, f2C, f30, f34, f38;
} MiniExplosionVars;
typedef struct {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 pad1C[0x68 - 0x1C];
    MiniExplosionVars *v;
    u8 pad6C[0xC0 - 0x6C];
    V4_34B180 q0;
    V4_34B180 q1;
} MiniExplosionMoby;
typedef struct { f32 x, y; u8 pad[0x458]; } MiniExplosionViewXY;

/* localdecomp:start func_L07_0034A648 */
#include "vu0.h"


__asm__(".extern D_L07_001D66B0_0034A648, 16");
extern u8 D_L07_001D66B0_0034A648;

extern MiniExplosionViewXY D_L07_001E1EC0_0034A648[];
extern s32 current_view_index_us;
extern u8 *D_L07_0021EC98_0034A648[];
extern u8 *D_L07_0021EE08_0034A648[];
__asm__(".extern D_L07_001DD548, 4");
extern f32 explosion_mini_flame_start_size_us;
__asm__(".extern D_L07_001DD54C, 4");
extern f32 explosion_mini_flame_end_size_us;
__asm__(".extern D_L07_001DD550, 4");
extern s32 explosion_mini_flame_life_frames_us;

extern f32 func_00388A28(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void func_003886E8(void *, void *, f32);
extern void func_003BF2F8(void *, void *, f32);
extern void func_00389118(void *, void *, void *);
extern u8 *particle_spawn_glare_us(void *, void *, s32, f32);
extern void explosion_dome_spawn_us(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern void blast_pieces_spawn_us(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void func_0037E4B8(void *, f32, f32, f32);

void explosion_mini_burst(u8 *mb)
{
    MiniExplosionMoby *m = (MiniExplosionMoby *)mb;
    MiniExplosionVars *v = m->v;
    V4_34B180 pos, vel, tmp;
    u8 *r0;
    f32 fa, fb, heading, speed;

    fa = explosion_mini_flame_start_size_us * v->f14 * 210000.0f;
    fb = explosion_mini_flame_end_size_us * v->f14 * 210000.0f;
    r0 = particle_spawn_flame(&m->x, &D_L07_001D66B0_0034A648, explosion_mini_flame_life_frames_us,
                           0x388EF7, 0, 0x64, 0, fa, fb, 0, 0.0f);
    if (r0 != 0) {
        r0[2] = D_L07_0021EE08_0034A648[0][0];
    }
    r0 = particle_spawn_flame(&m->x, &D_L07_001D66B0_0034A648, explosion_mini_flame_life_frames_us,
                           0xF76300, 0, 0x64, 0, fa, fb, 0, 0.0f);
    if (r0 != 0) {
        r0[2] = D_L07_0021EE08_0034A648[0][0];
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            r0 = particle_spawn_flame(&m->x, &D_L07_001D66B0_0034A648, explosion_mini_flame_life_frames_us,
                                   0xF78E38, 0, 0x7F, 0, fa, fb, 0, 0.0f);
            if (r0 != 0) {
                r0[2] = D_L07_0021EC98_0034A648[0x5C][5];
            }
        }
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            r0 = particle_spawn_flame(&m->x, &D_L07_001D66B0_0034A648, explosion_mini_flame_life_frames_us,
                                   0xF78E38, 0, 0x7F, 0, fa, fb, 0, 0.0f);
            if (r0 != 0) {
                r0[2] = D_L07_0021EC98_0034A648[0x5C][6];
            }
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        u8 *rr;
        for (i = 0; i < v->f20; i++) {
            MiniExplosionViewXY *tab = D_L07_001E1EC0_0034A648;
            MiniExplosionViewXY *pl = &tab[current_view_index_us];
            head = func_00388A28(pl->x - m->x, pl->y - m->y);
            r = (s32)rand_range_signed(2.0f, 5.0f);
            n = func_0037E208(30, 50);
            pos.x = m->x + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.y = m->y + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.z = m->z + rand_range_signed(0.0f, 0.1f) * v->f14;
            speed = func_0037E250(0.6f, 1.0f) * v->f14;
            mag = func_0037E250(9.0f, 12.0f) * v->f14;
            heading = func_00389380(head, rand_range_signed(0.0f, 1.3962634f));
            mag = mag * 0.016666668f;
            vel.x = func_00388960(heading) * mag;
            vel.y = func_00388978(heading) * mag;
            vel.z = 0.0f;
            mag = func_0037E250(0.0f, 12.0f) * v->f14;
            vel.z = mag * 0.016666668f;
            particle_spawn_sprite(&pos, &vel, n, 0xFF7F40,
                              r, 0x7F, 0x7F, speed * 210000.0f, v->f14 * 0.01f * 210000.0f, 0.004055556f, 1);
            speed *= 6.0f;
            rr = particle_spawn_sprite(&pos, &vel, n, 0xFF2000,
                                   -(r * 2), 0x30, 0x30, speed * 210000.0f,
                                   v->f14 * 0.02f * 210000.0f, 0.004055556f, 0);
            if (rr != 0) {
                rr[2] = D_L07_0021EC98_0034A648[0x35][0];
            }
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        for (i = 0; i < v->f24; i++) {
            MiniExplosionViewXY *tab = D_L07_001E1EC0_0034A648;
            MiniExplosionViewXY *pl = &tab[current_view_index_us];
            head = func_00388A28(pl->x - m->x, pl->y - m->y);
            r = (s32)rand_range_signed(2.0f, 5.0f);
            n = func_0037E208(30, 50);
            pos.x = m->x + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.y = m->y + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.z = m->z + rand_range_signed(0.0f, 0.1f) * v->f14;
            speed = func_0037E250(0.75f, 1.5f) * v->f14;
            mag = func_0037E250(9.0f, 12.0f) * v->f14;
            heading = func_00389380(head, rand_range_signed(0.0f, 1.3962634f));
            mag = mag * 0.016666668f;
            vel.x = func_00388960(heading) * mag;
            vel.y = func_00388978(heading) * mag;
            vel.z = 0.0f;
            mag = func_0037E250(0.0f, 12.0f) * v->f14;
            vel.z = mag * 0.016666668f;
            particle_spawn_sprite(&pos, &vel, n, 0xFF8F00,
                              r, 0x7F, 0x7F, speed * 210000.0f, v->f14 * 0.01f * 210000.0f, 0.004055556f, 5);
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        for (i = 0; i < v->f28; i++) {
            MiniExplosionViewXY *tab = D_L07_001E1EC0_0034A648;
            MiniExplosionViewXY *pl = &tab[current_view_index_us];
            head = func_00388A28(pl->x - m->x, pl->y - m->y);
            r = (s32)rand_range_signed(2.0f, 5.0f);
            n = func_0037E208(30, 50);
            pos.x = m->x + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.y = m->y + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.z = m->z + rand_range_signed(0.0f, 0.1f) * v->f14;
            speed = func_0037E250(0.6f, 1.0f) * v->f14;
            mag = func_0037E250(9.0f, 12.0f) * v->f14;
            heading = func_00389380(head, rand_range_signed(0.0f, 1.3962634f));
            mag = mag * 0.016666668f;
            vel.x = func_00388960(heading) * mag;
            vel.y = func_00388978(heading) * mag;
            vel.z = 0.0f;
            mag = func_0037E250(0.0f, 12.0f) * v->f14;
            vel.z = mag * 0.016666668f;
            particle_spawn_sprite(&pos, &vel, n, 0xFF6430,
                              r, 0x7F, 0x7F, speed * 210000.0f, v->f14 * 2100.0f, 0.004055556f, 3);
        }
    }
    {
        s32 i;
        f32 speed, qa, qb;
        for (i = 0; i < v->f30; i++) {
            u8 *rr;
            speed = func_0037E250(15.0f, 20.0f) * v->f14;
            func_003886E8(&pos, &m->q0, speed * 0.016666668f);
            qa = rand_range_signed(0.2617994f, 1.3962634f);
            qb = rand_range_signed(0.2617994f, 1.3962634f);
            func_003BF2F8(&tmp, &m->q1, qa);
            func_00389118(&vel, &pos, &tmp);
            func_003BF2F8(&tmp, &m->q0, qb);
            func_00389118(&vel, &vel, &tmp);
            particle_spawn_glare_us(&m->x, &vel, func_0037E208(20, 35),
                              0.004055556f);
        }
    }
    if (v->f34 != 0) {
        *(Q128_34B180 *)&vel = 0;
        vel.z = v->f14 * 8.0f * 0.016666668f;
        pos = vel;
        explosion_dome_spawn_us(v->f14 * 3.5f, mb, &m->x, &pos, 0x10,
                          0, 0, 0xFF, 0x28);
    }
    {
        s32 i, r;
        f32 speed, tilt, angle;

        r = 1;
        blast_pieces_spawn_us(mb, &D_L07_001D66B0_0034A648, &m->x, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                          -1, 0, 0, -1, 0, 0x1010001, 9.0f, 0.0f, v->f14 * 20.0f);
        {
            MiniExplosionViewXY *tab = D_L07_001E1EC0_0034A648;
            MiniExplosionViewXY *pl = &tab[current_view_index_us];
            heading = func_00388A28(pl->x - m->x, pl->y - m->y);
        }
        for (i = 0; i < v->f2C; i++) {
            u8 *rr;
            r = -r;
            pos.x = m->x + rand_range_signed(0.0f, 1.0f) * v->f14;
            pos.y = m->y + rand_range_signed(0.0f, 1.0f) * v->f14;
            pos.z = m->z + rand_range_signed(0.0f, 1.0f) * v->f14;
            speed = func_0037E250(0.016666668f, 0.033333335f) * v->f14;
            tilt = rand_range_signed(0.0f, 1.3962634f);
            angle = func_00389380(heading, rand_range_signed(0.0f, 1.5707964f));
            func_0037E4B8(&vel, speed, angle, tilt);
            rr = particle_spawn_smoke_us(&pos, 0.0f, 1.0f, 1.01f, v->f14 * 1.5f * 210000.0f,
                                   r, &vel, 0x7FFFA060, 0);
            if (rr != 0) {
                u8 *q = rr + 0x20;
                *(s16 *)(rr + 0xA) = func_0037E208(40, 70);
                rr[9] = 0x44;
                *(s32 *)(q + 4) = 3;
                *(f32 *)(q + 0x1C) = func_0037E208(1, 10);
                q[0xA] = 0x40;
                q[0xB] = rr[0xA];
            }
        }
    }
}
/* localdecomp:end func_L07_0034A648 */
