#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "structs/enemy.h"

#include "vu0.h"

/* localdecomp:start func_L20_003E8318 */
extern f32 D_001DF27C_sda;
__asm__(".extern D_001DF27C_sda, 4");
extern f32 D_001DF280_sda;
__asm__(".extern D_001DF280_sda, 4");
extern s32 final_boss_zero_vector;
__asm__(".extern D_L20_001D66B0, 16");
extern void shockwave_ring_draw(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove_us(void *);
extern void draw_callback2_add(void (*)(void *), void *);
extern struct DamageRecord *moby_damage_record_us(s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 angle_add_us(f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);

/* Updates an expanding ring moby: on first call saves its position and goes to state 3, then each
 * frame grows a radius, draws it, and tests a 12-segment circle with coll_line; removes the moby
 * when the radius passes a limit. */
void shockwave_ring_update_us(struct Moby *obj) {
    u8 buf[0x30];
    vu0_v4 q;
    vu0_v4 r;
    struct ShockwaveRingVars *vars;
    struct DamageRecord *e;
    f32 ang;
    f32 k;
    f32 sc;
    s32 i;

    vars = obj->pvar;
    switch (obj->state) {
    case 0:
        vars->position = obj->position;
        obj->state = 3;
        vars->unk_18 = 0x14;
        break;
    case 3:
        obj->collision = 0;
        obj->mode_flags = (obj->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(obj, 1);
        if (vars->unk_1C > D_001DF27C_sda) {
            moby_remove_us(obj);
            return;
        }
        draw_callback2_add(shockwave_ring_draw, obj);
        k = D_001DF280_sda * NTSC_FRAME_TIME;
        vars->unk_1C = vars->unk_1C + k;
        vars->unk_20 = vars->unk_20 + k;
        sc = 2.0f;
        if (obj->parent != 0) {
            e = moby_damage_record_us((s32)obj->parent);
            if (e != 0) {
                sc = (f32)e->damage3;
            }
        }
        damage_info_fill(buf, obj, 0x08000001, sc, &final_boss_zero_vector);
        ang = 0.0f;
        q.x = fast_cos_us(ang) * vars->unk_1C;
        q.y = fast_sin_us(ang) * vars->unk_1C;
        q.z = 0.0f;
        ang = DEG_TO_RAD(30.0f);
        vec_add_ba(&q, &q, &obj->position);
        for (i = 11; i >= 0; i--) {
            r.x = fast_cos_us(ang) * vars->unk_1C;
            r.y = fast_sin_us(ang) * vars->unk_1C;
            r.z = 0.0f;
            vec_add_ba(&r, &r, &obj->position);
            coll_line_us(&q, &r, 9, obj, buf);
            ang = angle_add_us(ang, DEG_TO_RAD(30.0f));
            q = r;
        }
        break;
    }
}
/* localdecomp:end func_L20_003E8318 */
