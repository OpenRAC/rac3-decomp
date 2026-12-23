#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L02_0039FAF0 (src/levels/shared/L02_0039FAF0.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L02_0039DD50 */
typedef struct {
    s32 w0;
    s32 w4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 pad14[3];
    u8 b17;
    u8 b18;
    u8 b19;
    u8 pad1A[2];
    s32 w1C;
    f32 v20[4];
} ItemMachineUpdateVars;
typedef struct ItemMachineUpdateMoby ItemMachineUpdateMoby;
struct ItemMachineUpdateMoby {
    u8 pad0[0x10];
    f32 pos[4];
    u8 b20;
    u8 pad21[0x31 - 0x21];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x43 - 0x36];
    u8 b43;
    u8 pad44[0x60 - 0x44];
    u8 b60;
    u8 pad61[7];
    ItemMachineUpdateVars *p68;
    u8 pad6C[0x95 - 0x6C];
    u8 b95;
    u8 pad96[0xB0 - 0x96];
    u8 bB0;
    u8 padB1[0xC0 - 0xB1];
    vu0_q m[3];
    u8 padF0[0x100 - 0xF0];
};
typedef struct {
    u8 pad0[0xDC];
    s32 wDC;
} ItemMachineProducedVars;

extern ItemMachineUpdateMoby *moby_array_base_l02_us;
extern s32 level_current_us;
extern u8 progress_flags_us[][16];
extern s32 level_chunk_is_current_at(void *);
extern void func_L02_0039E290_0039DD50(void *);
extern void func_003888C8(void *, void *, void *);
extern void item_machine_request_item(void *, s32);
extern void moby_restore_with_holder(void *);
extern void item_machine_set_item_state(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00389380(f32, f32);
extern void item_machine_spawn_ring_burst_us(void *);
extern void item_machine_pose_item(void *, s32, f32, f32, f32, f32, f32, f32, f32);
extern void draw_callback2_add(void *, void *);
extern void item_machine_draw_helix(u8 *);
extern s32 func_0037E1D8(s32);
extern void item_machine_spawn_helix_sparks_us(void *);
extern s32 moby_state_entered(void *);

void item_machine_update_us(ItemMachineUpdateMoby *o) {
    ItemMachineUpdateVars *s;
    ItemMachineUpdateMoby *m;
    ItemMachineUpdateMoby *n;
    f32 tmp[4];
    f32 r;
    ItemMachineProducedVars *p;

    if (level_chunk_is_current_at(o->pos) == 0) {
        return;
    }
    func_L02_0039E290_0039DD50(o);
    s = o->p68;
    if (s->w1C >= 0) {
        m = moby_array_base_l02_us;
        m = m + s->w1C;
        func_003888C8(tmp, s->v20, m->m);
        vec_add_ba(o->pos, tmp, m->pos);
        o->h34 |= 0x100;
        o->m[0] = m->m[0];
        o->m[1] = m->m[1];
        o->m[2] = m->m[2];
    }
    switch (o->b95) {
    case 1:
        if (s->b17 != 0 && o->b31 == 0) {
            if (s->b19 == 0 || (progress_flags_us[level_current_us][o->bB0] & 0x80) == 0) {
                item_machine_request_item(o, 0);
            }
        }
        break;
    case 2:
        if (o->b60 & 2) {
            m = &moby_array_base_l02_us[s->b18 != 0 ? s->w4 : s->w0];
            moby_restore_with_holder(m);
            item_machine_set_item_state(s->b18 != 0 ? s->w4 : s->w0, 2);
            *(vu0_q *)m->pos = *(vu0_q *)o->pos;
            m->pos[2] += -1.1f;
            if (o->b43 != 2) {
                func_003BE4F0(o, 2, 0, 0);
            }
            moby_set_state(o, 2, 3);
        }
        break;
    case 3:
        if (o->b60 & 2) {
            if (o->b43 != 0) {
                func_003BE4F0(o, 0, 0, 0);
            }
            o->b95 = 1;
        }
        break;
    }
    switch (o->b20) {
    case 1:
        break;
    case 2:
        r = func_00389380(s->f10, 0.0523598827f);
        s->f10 = r;
        s->f8 += 0.0250000004f;
        if (s->f8 >= 1.0f) {
            s->f8 = 1.0f;
        }
        if (s->f8 > 0.5f) {
            s->fC += 0.0500000007f;
            if (s->fC >= 1.0f) {
                s->fC = 1.0f;
                item_machine_spawn_ring_burst_us(o);
                moby_set_state(o, 3, -1);
            }
        }
        item_machine_pose_item(o, s->b18 != 0 ? s->w4 : s->w0, 1.0f, 0.1f, 1.0f, 3.0f, -0.55f, 3.0f, s->f8);
        draw_callback2_add(item_machine_draw_helix, o);
        if (func_0037E1D8(3) == 0) {
            item_machine_spawn_helix_sparks_us(o);
        }
        break;
    case 3:
        if (moby_state_entered(o) != 0) {
            s->f8 = 0;
        }
        s->f8 += 0.150000006f;
        if (s->f8 >= 1.0f) {
            s->f8 = 1.0f;
            moby_set_state(o, 4, -1);
        }
        item_machine_pose_item(o, s->b18 != 0 ? s->w4 : s->w0, 0.1f, 2.0f, 3.0f, 0.5f, 3.0f, 3.0f, s->f8);
        break;
    case 4:
        if (moby_state_entered(o) != 0) {
            s->f8 = 0;
        }
        s->f8 += 0.0799999982f;
        if (s->f8 >= 1.0f) {
            item_machine_set_item_state(s->b18 != 0 ? s->w4 : s->w0, 0);
            s->f8 = 1.0f;
            moby_set_state(o, 5, -1);
        }
        item_machine_pose_item(o, s->b18 != 0 ? s->w4 : s->w0, 2.0f, 1.0f, 0.5f, 1.0f, 3.0f, 3.0f, s->f8);
        break;
    case 5:
        n = &moby_array_base_l02_us[s->b18 != 0 ? s->w4 : s->w0];
        if (fabs_asm(n->pos[2] - o->pos[2]) < 0.1f) {
            p = (ItemMachineProducedVars *)n->p68;
            if (s->w1C < 0) {
                p->wDC = 2;
            } else {
                p->wDC = 0;
            }
            moby_set_state(o, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L02_0039DD50 */
