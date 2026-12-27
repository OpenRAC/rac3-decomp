#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L20_003F2CF8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ s16 unk_34;
} O_003F4E60;
extern s32 D_L20_001D6694_003F2CF8;
__asm__(".extern D_L20_001D6694_003F2CF8, 16");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern f32 hero_state86_jump_gravity_final_boss_us;
__asm__(".extern D_L20_001DBD6C, 16");
extern f32 hero_state86_jump_apex_final_boss_us;
__asm__(".extern D_L20_001DBD68, 16");
extern struct Hero hero_us;
extern u8 sound_stream_state_us[];
extern Cuboid *D_L20_001E0380_003F2CF8;
__asm__(".extern D_L20_001E0380_003F2CF8, 16");
extern struct Moby *D_L20_001E029C_003F2CF8;
__asm__(".extern D_L20_001E029C_003F2CF8, 16");
void hero_slide_to_target_point(struct Moby *self, vu0_v4 *out);
extern f32 vec_distance_xy_us(void *, void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void camera_volume_remove(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void stream_voice_play_preloaded_us(void);

typedef struct {
    /* 0x000 */ u8 pad_00[0x400];
    /* 0x400 */ vu0_q unk_400;
} HeroSlideToTargetUpdateVarsView;


/* While the hero is in state 0x86, slides him horizontally to a target point, slowing steadily so
   that he stops there. It also keeps two helper mobys in step and ends the slide when the hero
   leaves that state. */
void hero_slide_to_target_update_us(struct Moby *self) {
    HeroSlideToTargetPvars *p;
    f32 scale;
    f32 t;
    struct Hero *hero;
    vu0_v4 v;
    struct SoundStreamState2 *cam;
    p = self->pvar;
    if (D_L20_001D6694_003F2CF8 == 2) {
        return;
    }
    switch (self->state) {
    case 0:
        p->unk_30 = -1;
        self->update_dist = 0xFF;
        hero_slide_to_target_point(self, &p->unk_20);
        moby_set_state(self, 1, -1);
        break;
    case 1: {
        Cuboid *a;
        struct Moby *m;
        struct Moby *n;
        O_003F4E60 *o;
        vu0_v4 d;
        f32 dist;
        hero = &hero_us;
        if (hero->state != 0x86) {
            break;
        }
        hero_slide_to_target_point(self, &p->unk_20);
        if (++p->counter >= 3) {
            p->counter = 0;
        }
        scale = 0.5f;
        a = &D_L20_001E0380_003F2CF8[p->unk_40[p->counter]];
        v = a->position;
        m = &D_L20_001E029C_003F2CF8[p->moby_index2];
        m->position = v;
        *(vu0_q *)&((HeroSlideToTargetUpdateVarsView *)m->pvar)->unk_400 = *(vu0_q *)&v;
        n = &D_L20_001E029C_003F2CF8[p->moby_index];
        o = n->pvar;
        o->unk_30 = o->unk_34;
        if (level_current_us == 0x10) {
            scale = 0.3f;
        }
        dist = vec_distance_xy_us(&hero->pos, &p->unk_20);
        vec_sub_ba(&d, &p->unk_20, &hero->pos);
        d.z = 0.0f;
        t = hero_state86_jump_gravity_final_boss_us * 0.00027777778450399637f * dist * scale / hero_state86_jump_apex_final_boss_us;
        set_vector_length_xy_us(&p->unk_10, &d, sqrt_asm((t + t) * dist));
        set_vector_length_xy_us(&hero->intended_vel, &hero->intended_vel, 0.0f);
        p->decel = t;
        moby_set_state(self, 2, -1);
        break;
    }
    case 2:
        cam = sound_stream_state_us;
        if ((s16)cam->unk_76 == 0 && (s16)cam->unk_9E == 3 && cam->unk_98 < 7000) {
            p->unk_58 = 1;
            stream_voice_play_preloaded_us();
        }
        hero = &hero_us;
        if (hero->state == 0x86) {
            struct Hero *h;
            scale = vec_length_xy_us(&p->unk_10);
            if (vec_distance_xy_us(&hero->pos, &p->unk_20) < 0.5f) {
                scale = 0.0f;
            } else if (scale != 0.0f) {
                vec_sub_ba(&v, &p->unk_20, &hero->pos);
                v.z = 0.0f;
                if (vec3_dot_us(&v, &p->unk_10) < 0.0f) {
                    scale = 0.0f;
                }
            }
            scale -= p->decel;
            set_vector_length_xy_us(&p->unk_10, &p->unk_10, scale);
            set_vector_length_xy_us(&hero_us.intended_vel, &hero_us.intended_vel, 0.0f);
            *(vu0_q *)&hero_us.carry_accum = *(vu0_q *)&p->unk_10;
            h = &hero_us;
            h->carry_accum.w = 0.0f;
            if (scale != 0.0f) {
                h->move_angle = fast_atan2_us(p->unk_10.x, p->unk_10.y);
            }
            h->invulnerable_frames = 10;
        } else {
            if (p->unk_38 != 0) {
                ((HeroSlideToTargetPvarsVolume *)p->volume)->unk_1A = 0;
                camera_volume_remove(0, (s32)p->volume);
                p->unk_38 = 0;
            }
            moby_set_state(self, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L20_003F2CF8 */
