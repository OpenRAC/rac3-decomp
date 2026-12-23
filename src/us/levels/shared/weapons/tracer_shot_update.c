#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_003CA628 (src/levels/shared/L05_003CA628.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C8498 */
extern s32 moby_state_entered(void *);
extern s32 func_00388398(void *);
extern void func_003BD360(void *);
extern f32 func_00388770(void *);
extern f32 func_003887C8(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern void tracer_impact_debris(void *);
extern void tracer_impact_embers(void *);
extern void draw_callback_add(void *, void *);
extern void tracer_shot_draw(u8 *);
extern u8 D_L05_001D66B0[8];
extern u8 *coll_hit_moby_daxx_us[];
extern vu0_q collision_hit_point_us[];

static __inline__ void scale_003CA628(void *d, void *v, f32 s) {
    func_00388830(d, v, s);
}

void tracer_shot_update(u8 *obj) {
    vu0_v4 old;
    vu0_v4 dest;
    vu0_q work[3];
    u8 *sub;
    u8 *hit;
    s32 result;
    f32 len;

    old = *(vu0_v4 *)(obj + 0x10);
    sub = *(u8 **)(obj + 0x68);
    if (obj[0x20] == 0) {
        if (moby_state_entered(obj) == 0) {
            vec_add_ab(obj + 0x10, obj + 0x10, sub);
        }
        if (func_00388398(sub + 0x24)) {
            func_003BD360(obj);
            return;
        }
        if (*(s32 *)(sub + 0x30) == 0) {
            if (func_00388770(sub) > *(f32 *)(sub + 0x20)) {
                vec_add_ab(&dest, obj + 0x10, sub);
            } else {
                scale_003CA628(&dest, sub, *(f32 *)(sub + 0x20));
                vec_add_ab(&dest, &dest, obj + 0x10);
            }
            damage_info_fill(work, obj, 0x10001, *(f32 *)(sub + 0x34), D_L05_001D66B0);
            moby_list_coll_on();
            result = func_003CE740(obj + 0x10, &dest, 16, obj, work);
            if (result && (hit = coll_hit_moby_daxx_us[0]) && *(s16 *)(hit + 0xAA) == 0x186D && hit[0x20] != 2 && hit[0x20] != 5) {
                hit[0x20] = 4;
            }
            moby_list_coll_off();
            if (result) {
                *(s32 *)(sub + 0x30) = 1;
                *(vu0_q *)(sub + 0x10) = collision_hit_point_us[0];
                len = func_003887C8(obj + 0x10, sub + 0x10);
                len = len / func_00388770(sub);
                *(s32 *)(sub + 0x24) = ((s32)len);
                *(f32 *)(sub + 0x28) = 1.0f / (f32)*(s32 *)(sub + 0x24);
                if (*(u8 **)((u8 *)collision_hit_point_us - 8) == 0) {
                    tracer_impact_debris(obj);
                } else {
                    tracer_impact_embers(sub + 0x10);
                }
            }
        }
        draw_callback_add(tracer_shot_draw, obj);
    }
    if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f ||
        *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f ||
        *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L05_003C8498 */
