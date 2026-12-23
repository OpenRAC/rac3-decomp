#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L39_0052D4E8 (src/levels/shared/L39_0052D348.c). */
/* localdecomp:start func_L39_0052CF88 */

extern int rumble_start_id(s32, s32);
extern void func_003886E8(void *, void *, f32);
extern void *hero_aim_target_mp(void *, s32, s32, f32, f32, f32, f32, f32, s32);
extern void func_003888C8(void *, void *, void *);
extern f32 func_003887C8(void *, void *);
extern u8 *func_0037E0B8(u8 *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern f32 func_00388770(void *);
extern s32 moby_get_guber(void *);
extern u8 *vehicle_find_by_moby(s32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *laser_bolt_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, u32, f32, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern s32 shot_event_send(u8 *, s32, s32, s32, s32);
extern s32 func_003883C8(void *);
__asm__(".extern D_L39_0024AD00_0052D4E8, 4");
extern vu0_v4 D_L39_0024AD00_0052D4E8[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AC4C_0052D4E8, 4");
extern f32 D_L39_0024AC4C_0052D4E8;
__asm__(".extern D_L39_0024ACE4_0052D4E8, 4");
extern f32 D_L39_0024ACE4_0052D4E8;
__asm__(".extern D_L39_0024AC48_0052D4E8, 4");
extern s32 D_L39_0024AC48_0052D4E8;
__asm__(".extern D_L39_0024ACE0_0052D4E8, 2");
extern u16 D_L39_0024ACE0_0052D4E8;

void func_L39_0052CF88(u8 *a0)
{
    u8 *g = *(u8 **)(a0 + 0x68);
    u8 *c = *(u8 **)(g + 0x6D0);
    u8 *pl = *(u8 **)(c + 0x2D8);
    u8 *m;
    u8 *r;
    u8 *t;
    u8 *hit;
    u8 *h;
    u8 *e;
    s32 st;
    s32 id;
    s16 oc;
    f32 sc;
    f32 d;
    f32 a;
    s32 mask;
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;

    if (pl[0x1A14] == 0) {
        return;
    }
    if (*(s16 *)(pl + 0x320) > 0) {
        return;
    }
    if (*(f32 *)(c + 0x308) <= 0.0f) {
        return;
    }
    st = a0[0xBC];
    if (st == 10) {
        return;
    }
    if (st == 11) {
        return;
    }
    if (st == 7) {
        return;
    }
    if (st == 8) {
        return;
    }
    *(s32 *)(*(u8 **)(c + 0x2D0) + 0x98) = 0;
    *(vu0_q *)&v20 = *(vu0_q *)(*(u8 **)(c + 0x2D0) + 0xC0);
    func_003886E8(&v0, *(u8 **)(c + 0x2D0) + 0xE0, 0.5f);
    vec_add_ab(&v0, &v0, *(u8 **)(c + 0x2D0) + 0x10);
    r = hero_aim_target_mp(pl, (s32)&v0, (s32)&v20, 0.08726646f, 0.17453292f, 70.0f, 0.6981317f, 0.2617994f, 1);
    *(s32 *)(*(u8 **)(c + 0x2D0) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(c + 0x2D0) + 0x24) + 0x10);
    func_003888C8(&v0, &D_L39_0024AD00_0052D4E8[c[0x2FE]], a0 + 0xC0);
    vec_add_ab(&v0, &v0, a0 + 0x10);
    if (r != 0) {
        sc = 0.1f;
        d = func_003887C8(*(void **)(pl + 0x2530), r + 0x10) / 150.0f;
        h = func_0037E0B8(r);
        if (h != 0) {
            sc = *(f32 *)(h + 0x10);
        }
        func_003886E8(&v30, r + 0xE0, sc);
        vec_add_ab(&v30, r + 0x10, &v30);
        a = fabs_asm(0.9f - d * 0.65f);
        m = *(u8 **)(c + 0x2D0);
        if (pl[0x1A14] != 0) {
            reticle_marker_add(pl[0x24C9], m, 0xFF0FFF0F, &v30, 0x26, -1, 4,
                              a, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        vec_sub_ab(&v10, &v30, &v0);
        sc = func_00388770(&v10);
        qzero(&v40);
        e = (u8 *)moby_get_guber(r);
        t = 0;
        if (e != 0) {
            t = (e[3] & 0xF) ? 0 : e;
        }
        if (t != 0) {
            *(vu0_q *)&v40 = *(vu0_q *)(t + 0x140);
            v40.z += 0.015f;
        } else {
            oc = *(s16 *)(r + 0xAA);
            if (oc < 0x1080) {
                if (oc >= 0x107C) {
                    *(vu0_q *)&v40 = *(vu0_q *)(vehicle_find_by_moby((s32)r) + 0x270);
                }
            }
        }
        if (0.0f < sc) {
            func_003886E8(&v40, &v40, D_L39_0024AC4C_0052D4E8 / sc);
            func_003886E8(&v10, &v10, (*(f32 *)(c + 0x310) + 1.5000001f) / sc);
        } else {
            func_003886E8(&v40, &v40, D_L39_0024AC4C_0052D4E8);
            func_003886E8(&v10, &v10, *(f32 *)(c + 0x310) + 1.5000001f);
        }
        vec_add_ab(&v10, &v10, &v40);
    } else {
        func_0037E4B8(&v10, *(f32 *)(c + 0x310) + 1.5000001f, *(f32 *)(*(u8 **)(c + 0x2D0) + 0xF8), -(*(f32 *)(*(u8 **)(c + 0x2D0) + 0xF4) + 0.03f));
    }
    if ((*(s32 *)(*(u8 **)(pl + 0x2534) + 0x1A0) & 0x28) && *(s16 *)(g + 0x716) <= 0) {
        id = *(s32 *)(pl + 0x2544);
        mask = 0x80000000;
        hit = laser_bolt_spawn((vu0_q *)&v0, (vu0_q *)&v10, (s32)a0, 1, (s32)&mask, id, 0xFFFFFFFF, 6.0f, D_L39_0024ACE4_0052D4E8);
        moby_play_sound_mp(3, 0, a0);
        rumble_start_id(D_L39_0024AC48_0052D4E8, *(s32 *)(pl + 0x2534));
        if (hit != 0) {
            *(s32 *)(hit + 0x90) = *(s32 *)pl;
            st = shot_event_send(pl, 6, (s32)hit, (s32)r, 0);
            *(s32 *)(*(u8 **)(hit + 0x68) + 0x44) = st;
            *(s32 *)(*(u8 **)(hit + 0x68) + 0x24) = 60;
            *(f32 *)(*(u8 **)(hit + 0x68) + 0x28) = 0.016666668f;
            c[0x2FE] ^= 1;
            *(s16 *)(g + 0x716) = D_L39_0024ACE0_0052D4E8;
        }
    }
    func_003883C8(g + 0x716);
}
/* localdecomp:end func_L39_0052CF88 */
