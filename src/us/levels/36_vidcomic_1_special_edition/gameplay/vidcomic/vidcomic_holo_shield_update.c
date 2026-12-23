#include "common.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L36_0037BDF0 (src/levels/36_vidcomic_1_special_edition/L36_0037BDF0.c) */
#include "vu0.h"

/* localdecomp:start func_L36_0037AB30 */
typedef struct { u8 pad0[0x10]; vu0_v4 pos; } VidcomicHoloShieldMoby;
typedef struct { u8 pad[0x18]; u8 kind, count; u16 id; u8 tail[0x14]; } VidcomicHoloShieldDamage;
typedef struct { vu0_v4 normal; vu0_v4 pad; vu0_v4 offset; } VidcomicCollisionContact;
typedef struct { f32 r,g,b,zero; vu0_v4 pos; } VidcomicPointLight;
extern VidcomicCollisionContact D_L36_001E9560_0037AB30[];
extern VidcomicPointLight D_L36_001F0580_0037AB30[];
extern f32 func_00388770(void *);
extern f32 func_00389380(f32, f32);
extern f32 func_00388978(f32);
extern void func_00388830(void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern void light_remove(s32);
extern void holo_shield_slot_remove(void *);
extern void func_003BD360(void *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void func_003CF790(void *, s32, void *, void *, f32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern s32 func_003894E8(void *, f32);
extern void draw_callback_add(void *, u8 *);
extern void vidcomic_holo_shield_flight_draw(u8 *);
extern void vidcomic_holo_shield_particles_us(u8 *, vu0_v4 *, vu0_v4 *);
extern f32 func_0037E250(f32, f32);
extern s32 holo_shield_slots_full(void);
extern void holo_shield_slot_add(void *);
extern void vidcomic_holo_shield_wall_animate(u8 *, s32);
extern s32 func_00388398(void *);
void vidcomic_holo_shield_update_us(u8 *a0) {
    vu0_v4 previous, temp, velocity;
    VidcomicHoloShieldDamage hit;
    u8 *s = *(u8 **)(a0 + 0x68);
    s32 i;
    f32 length;
    VidcomicHoloShieldMoby *m = (VidcomicHoloShieldMoby *)a0;

    switch (a0[0x20]) {
    case 0:
        previous = m->pos;
        length = func_00388770(s);
        vec_add_ab(&m->pos, s, &m->pos);
        *(f32 *)(s + 0x40) = func_00389380(*(f32 *)(s + 0x40), 0.58177644f);
        func_00388830(s + 0x10, s + 0x10, func_00388978(*(f32 *)(s + 0x40)) * 0.05f);
        func_00388830(s + 0x20, s + 0x20, func_00388978(*(f32 *)(s + 0x40)) * 0.05f);
        vec_add_ab(s, s + 0x10, s);
        vec_add_ab(s, s + 0x20, s);
        func_00388830(s, s, length);
        func_00388830(s, s, length * 0.800000012f);
        if (m->pos.x < 2.0f || m->pos.x > 1021.0f ||
            m->pos.y < 2.0f || m->pos.y > 1021.0f ||
            m->pos.z < 2.0f || m->pos.z > 1021.0f) {
            if (*(s32 *)(s + 0x48) != -1) light_remove(*(s32 *)(s + 0x48));
            *(s32 *)(s + 0x48) = -1;
            holo_shield_slot_remove(a0);
            func_003BD360(a0);
            break;
        }
        (*(s32 *)(s + 0x34))++;
        if (func_003CE740(&previous, &m->pos, 0, a0, 0)) {
            m->pos = D_L36_001E9560_0037AB30[0].normal;
            temp = D_L36_001E9560_0037AB30[0].offset;
            func_00388830(&temp, &temp, 0.5f);
            vec_add_ab(&m->pos, &m->pos, &temp);
            *(s32 *)(s + 0x34) = 0;
            moby_set_state(a0, 1, -1);
            velocity = *(vu0_v4 *)s;
            func_003886E8(&velocity, &velocity, 3.0f);
            velocity.w = 5627.925f;
            damage_info_fill(&hit, a0, 0x10000, 5.0f, &velocity);
            hit.count = 1;
            hit.id = *(u16 *)(a0 + 0xAA);
            hit.kind = 0;
            if (*(s32 *)((u8 *)D_L36_001E9560_0037AB30 - 8) != 0) {
                if (*(s32 *)((u8 *)D_L36_001E9560_0037AB30 - 8) != *(s32 *)(s + 0x38)) {
                    func_003CF790(D_L36_001E9560_0037AB30, 0, a0, &hit, 1.0f);
                }
            } else {
                func_003CF790(D_L36_001E9560_0037AB30, 0, a0, &hit, 1.0f);
            }
        }
        if (*(s32 *)(s + 0x48) == -1) {
            *(s32 *)(s + 0x48) = light_add_floats(&m->pos, 5.0f, 0.0f, 0.5f, 0.25f, 0.125f);
        } else {
            VidcomicPointLight *light = &D_L36_001F0580_0037AB30[*(s32 *)(s + 0x48)];
            light->pos = m->pos;
            light->pos.w = 5.0f;
            light->r = 0.5f;
            light->g = 0.25f;
            light->b = 0.125f;
            light->zero = 0.0f;
        }
        temp = m->pos;
        temp.w = 0.5f;
        if (func_003894E8(&temp, 96.0f) > 0) {
            draw_callback_add(vidcomic_holo_shield_flight_draw, a0);
            velocity = m->pos;
            vidcomic_holo_shield_particles_us(a0, &velocity, &previous);
        }
        if (*(s32 *)(s + 0x34) > 120) {
            *(s32 *)(s + 0x34) = 0;
            moby_set_state(a0, 1, -1);
        }
        break;
    case 1:
        for (i = 0; i < 28; i++) {
            temp.x = m->pos.x + func_0037E250(-0.5f, 0.5f);
            temp.y = m->pos.y + func_0037E250(-0.5f, 0.5f);
            temp.z = m->pos.z + func_0037E250(-0.5f, 0.5f);
            ((vu0_v4 *)(s + 0x60))[i] = temp;
            ((f32 *)(s + 0x220))[i] = func_0037E250(0.0872664675f, 0.159988523f);
        }
        if (!holo_shield_slots_full()) holo_shield_slot_add(a0);
        moby_set_state(a0, 2, -1);
        break;
    case 2:
        if (++*(s32 *)(s + 0x34) > 3000) {
            *(s32 *)(s + 0x34) = 0;
            moby_set_state(a0, 4, -1);
        }
        temp = m->pos;
        temp.w = 0.5f;
        if (func_003894E8(&temp, 96.0f) > 0) vidcomic_holo_shield_wall_animate(a0, 0);
        break;
    case 3:
        if (++*(s32 *)(s + 0x34) > 3000) {
            *(s32 *)(s + 0x34) = 0;
            moby_set_state(a0, 4, -1);
        }
        if (func_00388398(s + 0x58)) {
            moby_set_state(a0, 2, -1);
            *(s32 *)(s + 0x58) = 30;
        }
        temp = m->pos;
        temp.w = 0.5f;
        if (func_003894E8(&temp, 96.0f) > 0) vidcomic_holo_shield_wall_animate(a0, 1);
        break;
    case 4:
        if (++*(s32 *)(s + 0x34) > 20) {
            if (*(s32 *)(s + 0x48) != -1) light_remove(*(s32 *)(s + 0x48));
            *(s32 *)(s + 0x48) = -1;
            holo_shield_slot_remove(a0);
            func_003BD360(a0);
        }
        break;
    }
}

/* localdecomp:end func_L36_0037AB30 */
