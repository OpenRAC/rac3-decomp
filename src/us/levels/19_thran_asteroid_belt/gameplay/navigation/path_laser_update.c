#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003CFC58: the path timer takes f24 and f28 as they are, without PAL's
 * (x * 5 + 2) / 6, and the cooldown is 20 frames instead of 17. */

/* localdecomp:start func_L19_003CDA90 */
#include "vu0.h"
typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_v4 pts[1];
} PathLaserPath;

typedef struct {
    s32 w0;
    u8 pad4[0x1C];
    s32 w20;
    f32 f24;
    f32 f28;
    u8 b2C;
    u8 b2D;
    u8 b2E;
    u8 b2F;
    u8 pad30[0x24];
    PathLaserPath *w54;
    f32 f58;
    s32 w5c;
    s32 w60;
    s32 w64;
    u8 pad68[8];
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 va0;
    s32 wb0;
    s32 wb4;
    s32 wb8;
    s32 wbc;
} PathLaser;

extern PathLaserPath *map_path_table_thran_us[];
extern u8 sound_slots_base_us[];
extern u8 zero_vector_thran_us[8];
extern s32 hero_max_health_us[];
extern u8 *coll_hit_moby_thran_us[];
extern char jagged_curve_params_thran_us[] __attribute__((section(".sdata")));
extern void fe_func_003C2880(void *);
extern void fe_func_003C7DD8(void *);
extern void fx_curve_wobble_init_us(void *, void *);
extern void curve_handles_wobble(void *, void *);
extern s32 timer_tick_seconds(void *);
extern void moby_set_state(void *, s32, s32);
extern void fe_func_003A4F28(s32);
extern s32 fe_func_003A52A0(s32, s32, u8 *);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void draw_callback_add(void *, void *);
extern void path_laser_draw(void *arg0);
extern s32 damage_scale_for_armor(s32 a);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);

void path_laser_update(u8 *obj) {
    PathLaser *v = *(PathLaser **)(obj + 0x68);
    u8 *s;
    s32 off;

    switch (obj[0x20]) {
    case 0:
        if (v->w0 == -1) {
            fe_func_003C2880(obj);
            return;
        }
        obj[0x31] = 0;
        *(u16 *)(obj + 0x34) |= 1;
        v->w5c = 0;
        v->w54 = map_path_table_thran_us[v->w0];
        v->v90 = v->v70 = v->w54->pts[0];
        v->va0 = v->v80 = v->w54->pts[1];
        v->wb0 = -1;
        v->wb4 = -1;
        v->wb8 = (v->b2F << 24) | (v->b2E << 16) | (v->b2D << 8) | v->b2C;
        v->wbc = (v->b2F << 24) | (v->b2E << 16) | (v->b2D << 8) | v->b2C;
        fx_curve_wobble_init_us(&v->v90, jagged_curve_params_thran_us);
        if (v->w20 == 0) {
            v->f58 = v->f28;
            moby_set_state(obj, 2, -1);
        } else {
            v->f58 = v->f24;
            moby_set_state(obj, 1, -1);
        }
        return;
    case 2:
        if (v->w60 != -1) {
            s = sound_slots_base_us + (v->w60 << 7);
            if (*(u8 **)(s + 0xDC) == obj && s[0xD0] != 0) {
                fe_func_003A4F28(v->w60);
            }
        }
        v->w60 = -1;
        if (timer_tick_seconds(&v->f58) != 0) {
            v->f58 = v->f24;
            moby_set_state(obj, 1, -1);
        }
        return;
    case 1:
        if (timer_tick_seconds(&v->f58) != 0) {
            v->w5c = v->w5c + 1;
            if (v->w5c >= v->w54->count - 1) {
                v->w5c = 0;
                v->f58 = v->f28;
                moby_set_state(obj, 2, -1);
            } else {
                v->f58 = v->f24;
            }
            /* Byte offset of the current point in the path block, then of the next one. */
            off = (v->w5c << 4) + 0x10;
            v->v90 = v->v70 = *(vu0_v4 *)((u8 *)v->w54 + off);
            off += 0x10;
            v->va0 = v->v80 = *(vu0_v4 *)((u8 *)v->w54 + off);
            *(vu0_v4 *)(obj + 0x10) = v->v80;
            fe_func_003C7DD8(obj);
            if (obj[0x20] == 2) {
                return;
            }
        }
        if (v->w60 == -1 || (s = sound_slots_base_us + (v->w60 << 7), *(u8 **)(s + 0xDC) != obj) || s[0xD0] == 0) {
            v->w60 = fe_func_003A52A0(0, 4, obj);
        }
        particle_spawn_sparkle((u8 *)&v->v70, 1, 1.0f, 1.0f, (v->b2F << 24) | (v->b2E << 16) | (v->b2D << 8) | v->b2C,
                          0, 0, zero_vector_thran_us, 0.0f, 0);
        particle_spawn_sparkle((u8 *)&v->v80, 1, 1.0f, 1.0f, (v->b2F << 24) | (v->b2E << 16) | (v->b2D << 8) | v->b2C,
                          0, 0, zero_vector_thran_us, 0.0f, 0);
        curve_handles_wobble(&v->v90, jagged_curve_params_thran_us);
        draw_callback_add(path_laser_draw, obj);
        if (coll_line_damage(obj, &v->v70, &v->v80, 0x410001, 0, 1, 0,
                              (f32)damage_scale_for_armor(hero_max_health_us[0] / 5 + 1), 1.0f) != 0
            && coll_hit_moby_thran_us[0] != 0 && v->w64 <= 0) {
            fe_func_003A52A0(1, 0, obj);
            v->w64 = 0x14;
        }
        break;
    }
}
/* localdecomp:end func_L19_003CDA90 */
