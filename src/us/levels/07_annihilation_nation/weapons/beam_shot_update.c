#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 pad0C[4];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad1C[4];
    u8 b20;
    u8 pad21[3];
    u8 b24;
    u8 pad25;
    u8 b26;
} BeamShotVars;

typedef struct {
    u8 pad00[0x18];
    u8 *p18;
    s32 w1C;
    vu0_v4 v20;
} CollisionLineResult;

/* NTSC-U counterpart of PAL func_L07_003B15A8. */
/* localdecomp:start func_L07_003AFCF0 */
extern CollisionLineResult coll_line_result_us;
extern u8 *hero_moby[];
extern void beam_shot_draw(void *);
extern f32 func_00389380(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void moby_list_coll_on(void);
extern s32 func_003CE740(void *, void *, s32, s32, s32);
extern void moby_list_coll_off(void);
extern f32 func_003887C8(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern void moby_set_triggered(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 beam_shot_update_blast(u8 *);
extern void draw_callback_add(void *, void *);
extern void func_003BD360(void *);

void beam_shot_update(u8 *obj) {
    vu0_v4 v0;
    vu0_v4 v10;
    BeamShotVars *p;
    u8 *e;
    s32 hit;
    s32 w;

    p = *(BeamShotVars **)(obj + 0x68);
    switch (obj[0x20]) {
    case 0:
        p->f18 = func_00389380(p->f18, 0.104719765f);
        p->f10 = p->f10 + 1.3333334f;
        func_003886E8(&v0, obj + 0xC0, p->f10);
        w = *(s32 *)(obj + 0xB8);
        vec_add_ba(&v0, obj + 0x10, &v0);
        moby_list_coll_on();
        hit = func_003CE740(obj + 0x10, &v0, 0, w, 0);
        if (hit != 0) {
            e = coll_line_result_us.p18;
            if (e != 0 && *(s16 *)(e + 0xAA) == 0x186D && e[0x20] != 2 && e[0x20] != 5) {
                e[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            p->f10 = func_003887C8(obj + 0x10, &coll_line_result_us.v20);
            if (coll_line_result_us.w1C > 0) {
                *(vu0_q *)p = *(vu0_q *)&coll_line_result_us.v20;
                p->b24 = 1;
                p->f08 = p->f08 + 0.1f;
            }
            if (coll_line_result_us.p18 == hero_moby[0]) {
                func_00388830(&v10, obj + 0xC0, 0.083333336f);
                damage_queue_add((s32)coll_line_result_us.p18, *(s32 *)(obj + 0xB8), 1, &coll_line_result_us.v20, &v10, (f32)p->b26);
                moby_set_triggered(*(s32 *)(obj + 0xB8), 1);
            }
            moby_set_state(obj, 1, -1);
        } else {
            *(u16 *)(obj + 0x96) += 1;
            if (*(u16 *)(obj + 0x96) >= 0x3D) {
                moby_set_state(obj, 1, -1);
            }
        }
        draw_callback_add(beam_shot_draw, obj);
        break;
    case 1:
        if (p->f14 < 0.5f) {
            func_003886E8(&v0, obj + 0xC0, p->f10);
            vec_add_ba(&v0, obj + 0x10, &v0);
            if (func_003CE740(obj + 0x10, &v0, 0, *(s32 *)(obj + 0xB8), 0) != 0) {
                if (coll_line_result_us.p18 == hero_moby[0]) {
                    func_00388830(&v10, obj + 0xC0, 0.083333336f);
                    damage_queue_add((s32)coll_line_result_us.p18, *(s32 *)(obj + 0xB8), 1, &coll_line_result_us.v20, &v10, (f32)p->b26);
                    moby_set_triggered(*(s32 *)(obj + 0xB8), 1);
                }
            }
        }
        beam_shot_update_blast(obj);
        p->f18 = func_00389380(p->f18, 0.104719765f);
        p->f14 = p->f14 + 0.08f;
        if (p->f14 >= 1.0f) {
            p->f14 = 1.0f;
            if (p->b24 != 0) {
                moby_set_state(obj, 2, -1);
            } else {
                moby_set_state(obj, 3, -1);
            }
        }
        draw_callback_add(beam_shot_draw, obj);
        break;
    case 2:
        if (beam_shot_update_blast(obj) != 0) {
            moby_set_state(obj, 3, -1);
        }
        draw_callback_add(beam_shot_draw, obj);
        break;
    case 3:
        func_003BD360(obj);
        break;
    }
}
/* localdecomp:end func_L07_003AFCF0 */
