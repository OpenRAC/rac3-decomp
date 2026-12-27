#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"

#include "vu0.h"
#include "vu0.h"
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern s32 func_L01_0032FE90_003DC808(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound_us(s32, s32, s32);

/* localdecomp:start func_L09_003DC808 */
extern u8 D_L09_001D66B0_003DC808;
extern u8 camera_transform_tyhrranosis_us[];
extern s16 D_001A4DBC[];
extern u8 *D_001E011C_sda;
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern void hero_change_state_tyhrranosis_us(s32, s32);
extern void moby_spawn_fire_bursts(struct Moby *a0, f32 a2, f32 a3, f32 a4, f32 a5, s32 a1);
extern s32 timer_tick_us(void *);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove_us(void *);

/* Update for a large object that blows up in stages. Triggered from state 2 (which also holds the
   hero in state 0x74) or by its linked moby, it throws fire bursts, explodes and hides, keeps
   burning for a while and is then removed. */
void exploding_structure_update_us(struct Moby *o) {
    struct ExplodingStructureVars *p = o->pvar;
    vu0_v4 v;
    s32 k;
    s32 idx;

    switch (o->state) {
    case 0:
        o->update_dist = 0xFF;
        moby_set_state(o, 1, -1);
        break;
    case 1:
        idx = p->trigger_index;
        if (idx != -1 && moby_is_triggered(D_001E011C_sda + idx * 0x100) != 0) {
            moby_set_state(o, 6, -1);
        }
        break;
    case 2:
        D_001A4DBC[0] = 0x1E;
        hero_change_state_tyhrranosis_us(0x74, 1);
        moby_set_state(o, 3, -1);
        break;
    case 3: {
        f32 r;
        if (moby_state_entered(o) != 0) {
            o->class_byte = 0;
            p->timer = 200;
            D_001A4DBC[0] = 200;
            moby_set_triggered(o, 1);
        }
        r = o->scale / o->pclass->scale;
        if (p->timer % 30 == 0) {
            moby_spawn_fire_bursts(o, r * 28.0f, r * 6.0f, r * 10.0f, r * 3.0f, 5);
        }
        if (timer_tick_us(&p->timer) != 0) {
            struct CameraTransformTyhrranosi *g = camera_transform_tyhrranosis_us;
            f32 t;
            g->unk_28 = 0x2D;
            g->unk_20 = 0.8f;
            g->unk_2C = 0;
            o->mode_flags |= 0x41;
            o->collision = 0;
            t = rand_range_us(10.0f, 20.0f);
            k = rand_int_us(0x5A, 0x96);
            crate_debris_spawn_us(o, 0x1FFF, &D_L09_001D66B0_003DC808, 2.0f, 3.0f, 5.0f, 7.0f, 0xFF, 6.0f, t, k, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            ((s32 (*)(s32, s32, void *))moby_play_sound_us)(0, 0x10, o);
            p->timer = 150;
            D_001A4DBC[0] = 0xB4;
            v = *(vu0_v4 *)&o->position;
            o->class_byte = 0;
            v.z += 7.0f;
            func_L01_0032FE90_003DC808(&v, 3.0f, 0, 0x1E, 0x14, 0x14, 0x14, 0xF, 4, 0.0f, 30.0f, 15.0f,
                0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            ((s32 (*)(s32, s32, void *))moby_play_sound_us)(0, 0, o);
            moby_set_state(o, 4, -1);
        }
        break;
    }
    case 4: {
        f32 r;
        if (o->class_byte == 0) {
            r = o->scale / o->pclass->scale;
            if (p->timer % 15 == 0) {
                moby_spawn_fire_bursts(o, r * 28.0f * 1.5f, r * 6.0f, r * 10.0f, r * 3.0f, 10);
            }
            if (timer_tick_us(&p->timer) != 0) {
                p->timer = 30;
                o->class_byte = 1;
            }
        } else if (o->class_byte == 1) {
            if (timer_tick_us(&p->timer) != 0) {
                moby_set_state(o, 5, -1);
            }
        }
        break;
    }
    case 5:
        D_001A4DBC[0] = 0x1E;
        hero_change_state_tyhrranosis_us(0, 1);
        moby_set_state(o, 7, -1);
        break;
    case 6: {
        f32 r;
        if (moby_state_entered(o) != 0) {
            o->class_byte = 0;
            p->timer = rand_int_us(0xA0, 0xF0);
        }
        r = o->scale / o->pclass->scale;
        if (p->timer % 30 == 0) {
            moby_spawn_fire_bursts(o, r * 28.0f, r * 6.0f, r * 10.0f, r * 3.0f, 5);
        }
        if (timer_tick_us(&p->timer) != 0) {
            struct CameraTransformTyhrranosi *g = camera_transform_tyhrranosis_us;
            f32 t;
            g->unk_28 = 0x2D;
            g->unk_20 = 0.8f;
            g->unk_2C = 0;
            o->mode_flags |= 0x41;
            o->collision = 0;
            t = rand_range_us(10.0f, 20.0f);
            k = rand_int_us(0x50, 0x6E);
            crate_debris_spawn_us(o, 0x1FFF, &D_L09_001D66B0_003DC808, 2.0f, 3.0f, 5.0f, 7.0f, 0xFF, 6.0f, t, k, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            ((s32 (*)(s32, s32, void *))moby_play_sound_us)(0, 0x10, o);
            p->timer = 150;
            v = *(vu0_v4 *)&o->position;
            o->class_byte = 0;
            v.z += r * 28.0f;
            func_L01_0032FE90_003DC808(&v, 10.0f, 0, 0xF, 0xA, 0, 0xA, 0, 4, 0.0f, 30.0f, 15.0f,
                0, 1, 1, 1, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_set_state(o, 4, -1);
        }
        break;
    }
    case 7:
        moby_remove_us(o);
        break;
    }
}
/* localdecomp:end func_L09_003DC808 */
