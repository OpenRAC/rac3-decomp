#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "common.h"

/* NTSC-U counterpart of func_L06_00358098 with regional motion and particle timing. */

/* localdecomp:start func_L06_00357398 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00357398;
typedef struct {
    V_00357398 dir;
    u8 pad10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[4];
    s32 flags;
    u8 pad24[0x30 - 0x24];
} D_00357398;
typedef struct { u8 pad[0x18]; u8 *target; } MegabotCollOutput;
extern void ball_damage_pushed(f32, f32, f32, u8 *, u8 *, s32, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void func_00388830(void *, void *, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern f32 func_00389380(f32, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern s32 func_003CF790(void *, f32, s32, void *, void *);
extern void func_0039FB08(s32);
extern void func_003BD360(void *);
extern MegabotCollOutput coll_output_megabot_us;
extern u8 *D_L06_0021E63C[];
extern u8 sound_slots_base_us[];

void ninjabot_projectile_update_us(u8 *a0) {
    u8 *v = *(u8 **)(a0 + 0x68);
    V_00357398 d;
    V_00357398 e;
    V_00357398 np;
    D_00357398 dd;
    V_00357398 q;
    D_00357398 ee;
    u8 *p;
    u8 *m;
    u8 *owner;
    s32 hit;
    s32 slot;
    MegabotCollOutput *g;

    if (++*(s32 *)(v + 0x24) > 0xF0) {
        ball_damage_pushed(0.6f, *(f32 *)(v + 0x14), 0.0f, a0, a0 + 0x10, *(s32 *)(v + 0x2C), *(s32 *)(v + 0x34), 1, 0);
        moby_set_state(a0, 1, -1);
    }
    switch (a0[0x20]) {
    case 0:
        func_00388830(&d, v, 0.016666668f);
        p = particle_spawn_sprite(a0 + 0x10, &d, 0x14, 0x406080, 0, 0x30, 0, 105000.0f, 5250.0f, 0.0f, 0);
        if (p != 0) {
            p[2] = *D_L06_0021E63C[0];
            p[3] = 0x48;
        }
        func_00388830(&d, &d, -1.0f);
        func_00388830(&d, &d, 0.25f);
        vec_add_ab(&e, &d, a0 + 0x10);
        func_00388830(&d, v, 0.016666668f);
        p = particle_spawn_sprite(&e, &d, 0x14, 0x406080, 0, 0x30, 0, 105000.0f, 5250.0f, 0.0f, 0);
        if (p != 0) {
            p[2] = *D_L06_0021E63C[0];
            p[3] = 0x48;
        }
        *(f32 *)(a0 + 0xF8) = func_00389380(*(f32 *)(a0 + 0xF8), 0.93084234f);
        vec_add_ba(&np, a0 + 0x10, v);
        damage_info_fill(&dd, a0, *(s32 *)(v + 0x2C), *(f32 *)(v + 0x14), v);
        dd.b18 = v[0x34];
        dd.h1A = *(u16 *)(a0 + 0xAA);
        owner = *(u8 **)(a0 + 0xB8);
        moby_list_coll_on();
        hit = func_003CE740(a0 + 0x10, &np, 0, owner, &dd);
        if (hit) {
            m = coll_output_megabot_us.target;
            if (m != 0 && *(s16 *)(m + 0xAA) == 0x186D && m[0x20] != 2 && m[0x20] != 5) {
                m[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit) {
            g = &coll_output_megabot_us;
            if (g->target != 0) {
                if (g->target != *(u8 **)(v + 0x10)) {
                    q = *(V_00357398 *)v;
                    func_003886E8(&q, &q, 2.0f);
                    q.w = 5627.925f;
                    damage_info_fill(&ee, a0, *(s32 *)(v + 0x2C), *(f32 *)(v + 0x14), &q);
                    ee.b18 = v[0x34];
                    ee.b19 = 1;
                    ee.h1A = *(u16 *)(a0 + 0xAA);
                    func_003CF790((u8 *)g + 0x20, 0.3f, 0, *(u8 **)(a0 + 0xB8), &ee);
                    moby_set_state(a0, 1, -1);
                    return;
                }
            } else {
                q = *(V_00357398 *)v;
                func_003886E8(&q, &q, 3.0f);
                q.w = 5627.925f;
                damage_info_fill(&ee, a0, *(s32 *)(v + 0x2C), *(f32 *)(v + 0x14), &q);
                ee.b18 = v[0x34];
                ee.b19 = 1;
                ee.h1A = *(u16 *)(a0 + 0xAA);
                func_003CF790((u8 *)g + 0x20, 0.6f, 0, *(u8 **)(a0 + 0xB8), &ee);
                moby_set_state(a0, 1, -1);
                return;
            }
        }
        *(V_00357398 *)(a0 + 0x10) = np;
        return;
    case 1:
        slot = *(s32 *)(v + 0x30);
        if (slot != -1) {
            u8 *entry = sound_slots_base_us + slot * 0x80;
            if (*(u8 **)(entry + 0xDC) == a0 && entry[0xD0] != 0) {
                func_0039FB08(slot);
            }
        }
        *(s32 *)(v + 0x30) = -1;
        func_003BD360(a0);
        return;
    }
}
/* localdecomp:end func_L06_00357398 */
