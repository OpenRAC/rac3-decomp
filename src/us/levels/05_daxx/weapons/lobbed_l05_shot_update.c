#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_00360748 */
#include "vu0.h"
__asm__(".extern D_L05_001DDA04_00360748, 4");
__asm__(".extern D_L05_001DDA08_00360748, 4");
__asm__(".extern D_L05_001DDA10_00360748, 4");
__asm__(".extern D_L05_001DDA20_00360748, 4");
__asm__(".extern D_L05_001DDA24_00360748, 4");
__asm__(".extern D_L05_001DDA28_00360748, 4");
__asm__(".extern D_L05_001DDA2C_00360748, 4");
__asm__(".extern D_L05_001DDA30_00360748, 1");
__asm__(".extern D_L05_001DDA34_00360748, 4");
__asm__(".extern D_L05_001DDA38, 4");
__asm__(".extern D_L05_001DDA3C, 4");
__asm__(".extern D_L05_001DDA40, 4");
__asm__(".extern D_L05_001DDA44, 4");
__asm__(".extern D_L05_001DDA48, 4");
__asm__(".extern D_L05_001DDA4C, 4");
__asm__(".extern D_L05_001DDA50, 4");
__asm__(".extern D_L05_001DDA54, 4");
__asm__(".extern D_L05_001DDA58, 4");
__asm__(".extern D_L05_001DDA5C, 4");
__asm__(".extern D_L05_001DDA60, 4");
__asm__(".extern D_L05_001DDA64, 4");
extern f32 D_L05_001DDA04_00360748;
extern f32 D_L05_001DDA08_00360748;
extern f32 D_L05_001DDA10_00360748;
extern f32 D_L05_001DDA20_00360748;
extern s32 D_L05_001DDA24_00360748;
extern s32 D_L05_001DDA28_00360748;
extern s32 D_L05_001DDA2C_00360748;
extern u8 D_L05_001DDA30_00360748;
extern s32 D_L05_001DDA34_00360748;
extern f32 lobbed_l05_shot_flash_size_us;
extern f32 D_L05_001DDA3C;
extern f32 sharpshooter_bolt_speed;
extern f32 sharpshooter_bolt_tail_speed;
extern f32 sharpshooter_bolt_extend_frames;
extern f32 lobbed_l05_shot_debris_speed_us;
extern f32 lobbed_l05_shot_spark_speed_us;
extern s32 sharpshooter_bolt_ripple_size_max;
extern f32 lobbed_l05_shot_debris_size_us;
extern f32 lobbed_l05_shot_spark_size_us;
extern f32 sharpshooter_bolt_ripple_chance;
extern f32 lobbed_l05_shot_blast_angle_min_us;
extern u8 *coll_hit_moby_daxx_us __attribute__((section(".data")));
extern u8 D_L05_001D66B0_00360748[8];

extern void moby_set_state(s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern void moby_remove_us(void *);
extern void vec_jitter_us(void *, f32);
extern void moby_set_triggered(void *, s32);
extern void vec_cubic(void *, void *, void *, void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void lobbed_shot_marker_draw(u8 *);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);

typedef struct {
    s32 id;
    u8 *target;
    s16 timer;
    s16 pad_a;
    f32 scale;
    vu0_v4 unk_10;
    vu0_v4 unk_20;
    vu0_v4 unk_30;
    vu0_v4 unk_40;
    f32 spin;
    s32 unk_54;
    f32 unk_58;
} LobbedShotVars;

/* Update of the lobbed shot (class 0x169C): it flies along a cubic curve to its end point,
   trailing smoke and testing for collisions. On a hit, or on arrival when it has a target or the
   burst flag, it explodes into embers and sprites, damages what is around it and is removed. */
void lobbed_l05_shot_update_us(struct Moby *o) {
    vu0_v4 p;
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 vel; /* never written: retail reads its stack slot (sp+0x30) uninitialised too */
    vu0_v4 b;
    vu0_v4 r;
    struct LobbedShotVars *v;
    struct Moby *t;
    s32 id;
    s32 hit;
    s32 i;
    s32 j;

    v = o->pvar;
    switch (o->state) {
    case 0:
        moby_set_state((s32)o, 1, -1);
        class_sound_play(0, 4, o, 0x169C);
        break;
    case 1:
        if (o->position.z < 0.0f) {
            /* BUG: no return here: the removed shot goes on for the rest of the frame. */
            moby_remove_us(o);
        }
        if (--v->timer <= 0 && (v->target != 0 || v->burst_at_end == 1)) {
            p = v->end_point;
            vec_jitter_us(&p, 0.045f);
            if (v->target != 0) {
                moby_set_triggered(v->target, 1);
            }
            moby_set_state((s32)o, 2, -1);
            break;
        }
        p = o->position;
        vec_cubic(&o->position, &v->end_point, &v->unk_20, &v->unk_30, &v->bow,
                          (f32)v->timer * v->t_per_frame);
        vec_sub_ba(&d, &o->position, &p);
        v->spin = angle_add_us(v->spin, D_L05_001DDA08_00360748 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        o->rotation.x = angle_add_us(o->rotation.x, D_L05_001DDA04_00360748 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        o->rotation.z = fast_atan2_us(d.x, d.y);
        o->rotation.y = -fast_atan2_us(vec_distance_xy_us(&p, &o->position), d.z);
        *(vu0_q *)&r = 0;
        r.x = rand_range_us(-1.0f, 1.0f);
        r.y = rand_range_us(-1.0f, 1.0f);
        r.z = rand_range_us(-1.0f, 1.0f);
        b = r;
        vec_set_length_us(&b, &b, rand_range_us(0.1f, 0.2f) * NTSC_FRAME_TIME);
        vec_set_length_us(&a, &vel, -rand_range_us(0.0016666668f, NTSC_FRAME_TIME));
        vec_add_ba(&b, &b, &a);
        vec_set_length_us(&a, &vel, rand_range_us(0.0f, 1.0f) * vec_length_us(&d));
        vec_add_ab(&a, &a, &o->position);
        particle_spawn_smoke_puff(&a, &b, 0x6F00AFFF, 0x100000FF, rand_int_us(0x1C, 0x28), 0x28, rand_int_us(0x28, 0x46), 1);
        id = v->owner;
        moby_list_coll_on();
        hit = coll_line_us(&p, &o->position, 0, id, 0);
        if (hit != 0) {
            t = coll_hit_moby_daxx_us;
            if (t != 0 && t->oclass == 0x186D && t->state != 2 && t->state != 5) {
                t->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (v->target != 0 && coll_hit_moby_daxx_us == (void *)v->target) {
                moby_set_triggered(coll_hit_moby_daxx_us, 1);
            }
            moby_set_state((s32)o, 2, -1);
        } else if ((u8 *)(void *)v->target != 0 || v->burst_at_end == 1) {
            draw_callback_add(lobbed_shot_marker_draw, o);
        }
        break;
    case 2:
        class_sound_play(1, 0, o, 0x169C);
        p = o->position;
        p.z += D_L05_001DDA20_00360748;
        particle_spawn_ember_us(&p, D_L05_001D66B0_00360748, D_L05_001DDA24_00360748, D_L05_001DDA30_00360748, D_L05_001DDA34_00360748, 0,
                          lobbed_l05_shot_flash_size_us * 210000.0f, lobbed_l05_shot_flash_size_us * D_L05_001DDA3C, 0.0f,
                          sharpshooter_bolt_tail_speed * 0.00027777778f, 0.0f);
        for (i = 0; i < D_L05_001DDA28_00360748; i++) {
            d = p;
            vec_jitter_us(&d, sharpshooter_bolt_ripple_chance);
            dir_from_angles_us(&a, lobbed_l05_shot_debris_speed_us * NTSC_FRAME_TIME, rand_angle_us(), rand_range_us(lobbed_l05_shot_blast_angle_min_us * 3.1415927f, 3.1415927f));
            particle_spawn_ember_us(&d, &a, sharpshooter_bolt_ripple_size_max, D_L05_001DDA30_00360748, D_L05_001DDA34_00360748, rand_below_us(2) ? -1 : 1,
                              lobbed_l05_shot_debris_size_us * 210000.0f, 0.0f, sharpshooter_bolt_speed, sharpshooter_bolt_tail_speed * 0.00027777778f, 0.0f);
        }
        for (j = 0; j < D_L05_001DDA2C_00360748; j++) {
            d = p;
            vec_jitter_us(&d, sharpshooter_bolt_ripple_chance);
            dir_from_angles_us(&a, lobbed_l05_shot_spark_speed_us * NTSC_FRAME_TIME, rand_angle_us(), rand_range_us(lobbed_l05_shot_blast_angle_min_us * 3.1415927f, 3.1415927f));
            particle_spawn_sprite_us(&d, &a, sharpshooter_bolt_ripple_size_max, D_L05_001DDA34_00360748, rand_below_us(2) ? -1 : 1, D_L05_001DDA30_00360748, 0, lobbed_l05_shot_spark_size_us * 210000.0f,
                              lobbed_l05_shot_spark_size_us * 0.5f * 210000.0f, sharpshooter_bolt_extend_frames * 0.00027777778f, 0);
        }
        ball_damage_pushed(o, &o->position, 0x08000001, D_L05_001DDA10_00360748, v->damage, 1.0f, 0, 1, 0);
        moby_remove_us(o);
        break;
    }
}
/* localdecomp:end func_L05_00360748 */
