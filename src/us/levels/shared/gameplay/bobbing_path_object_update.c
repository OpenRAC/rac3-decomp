#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* localdecomp:start func_L14_003C1828 */
#include "vu0.h"

typedef struct {
    f32 angle;         /* 0x00 */
    f32 pos_z;         /* 0x04 */
    f32 unk_08;         /* 0x08 */
    f32 offset_x;         /* 0x0C */
    s32 path;       /* 0x10 */
    s32 point;      /* 0x14 */
    f32 speed;      /* 0x18 */
} BobbingPathVars;


extern s32 level_current_us;
extern s32 D_001D6694;
extern u8 progress_flags_us[];
extern s32 D_00142C48[];
extern s32 D_00142C4C[];
extern s32 D_00142C5C[];
__asm__(".extern D_L14_001DEC10, 4");
extern f32 D_L14_001DEC10;
extern f32 D_L14_001DEC14;
extern struct MapPathTable *D_L14_0021DF80[];
extern void func_L01_004450F0(void *, s32, s32);
extern void moby_remove_us(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void func_L01_004436F4(void *);

/* Update of a bobbing, color-pulsing object. On level 0x10, once progress bit 0x4000 is set, it
   follows its path point by point, slowing near the end. In other cases it is removed or hidden
   depending on the level and progress flags. */
void bobbing_path_object_update_us(struct Moby *m) {
    BobbingPathVars *v = *(BobbingPathVars **)&m->pvar;
    struct MapPathTable *path;
    vu0_v4 tgt;
    vu0_v4 d;
    f32 s;

    if (m->state == 0 && level_current_us == 0x10) {
        if (progress_flags_us[m->mission + 0x100] & 0x80) {
            moby_remove_us(m);
            return;
        }
        v->pos_z = m->position.z;
        func_L01_004450F0(m, 1, -1);
    }
    if (D_001D6694 == 2 && level_current_us == 0x16) {
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
        func_L01_004AA7E8(m, 1);
    }
    if (level_current_us == 0x16 && D_00142C5C[0] < 0) {
        moby_remove_us(m);
        return;
    }
    if (level_current_us == 0xE && (D_00142C48[0] & 0x800)) {
        moby_remove_us(m);
        return;
    }
    if (level_current_us == 0x10) {
        if (!(D_00142C4C[0] & 0x4000) || D_001D6694 == 2) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & ~0x1000;
            func_L01_004AA7E8(m, 1);
        } else {
            m->mode_flags &= ~0x41;
            m->mode_flags |= *(u16 *)&((struct Moby *)*(u8 **)&m->pclass)->anim_time & 0x1000;
            m->collision = *(s32 *)&((struct Moby *)*(u8 **)&m->pclass)->position.x;
        }
    }
    if (m->state != 2) {
        func_L01_0044EAE0(m, &v->unk_08, &v->offset_x, D_L14_001DEC10, D_L14_001DEC14 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, v->pos_z);
    }
    v->angle = angle_add_us(v->angle, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME);
    s = fast_sin_us(v->angle);
    m->glow_color = colour_lerp_us(0x8000A0A0, 0x80005050, (s + 1.0f) * 0.5f);
    if (level_current_us == 0x10 && m->state == 1 && (D_00142C4C[0] & 0x4000) && D_001D6694 != 2) {
        v->speed = 0.200000018f;
        func_L01_004450F0(m, 2, -1);
    }
    if (level_current_us == 0x10 && m->state == 2) {
        path = D_L14_0021DF80[v->path];
        if (v->point >= path->count) {
            func_L01_004450F0(m, 3, -1);
            return;
        }
        tgt = *(((vu0_v4 *)&path->pts[0].x) + v->point);
        vec_sub_ba(&d, &tgt, &m->position);
        vec_set_length_us(&d, &d, v->speed);
        vec_add_ab(&m->position, &m->position, &d);
        if (vec_distance_xy_us(&m->position, &tgt) < 0.5f) {
            v->point++;
        }
        if (v->point >= path->count - 6 && v->speed >= 0.0500000045f) {
            v->speed -= 0.00222222228f;
        }
        func_L01_004436F4(m);
    }
}
/* localdecomp:end func_L14_003C1828 */
