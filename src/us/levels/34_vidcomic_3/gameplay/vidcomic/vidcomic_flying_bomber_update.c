#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/vidcomic_3_records.h"

/* localdecomp:start func_L34_0034DFD0 */
typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 pad15[0x50-0x15];
    /* 0x50 */ vu0_q pos;
    /* 0x60 */ s32 flags;
    /* 0x64 */ s32 gate;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ s32 timer;
    /* 0x70 */ f32 speed;
    /* 0x74 */ s32 mode;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 phase;
    /* 0x80 */ s32 duration;
    /* 0x84 */ s32 cooldown;
    /* 0x88 */ s32 timeout;
} State;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_q pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad21[3];
    /* 0x24 */ u8 *model;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u16 flags;
    /* 0x36 */ u8 pad36[0xD];
    /* 0x43 */ u8 anim;
    /* 0x44 */ u8 pad44[0x1C];
    /* 0x60 */ u8 status;
    /* 0x61 */ u8 pad61[7];
    /* 0x68 */ State *vars;
    /* 0x6C */ u8 pad6c[0x28];
    /* 0x94 */ u8 previous;
    /* 0x95 */ u8 pad95[3];
    /* 0x98 */ s32 collision;
} Moby_34DFD0;
extern s32 vidcomic_flying_bomber_anim_blend_frames_us;
extern f32 vidcomic_flying_bomber_fire_anim_frame_us;
extern s32 vidcomic_flying_bomber_hit_cooldown_frames_us;
extern s32 vidcomic_flying_bomber_shot_color_us;
extern f32 vidcomic_flying_bomber_shot_speed_us;
__asm__(".extern D_L34_001DD740, 4");
__asm__(".extern D_L34_001DD744, 4");
__asm__(".extern D_L34_001DD74C, 4");
__asm__(".extern D_L34_001DD750, 4");
__asm__(".extern D_L34_001DD754, 4");
extern u8 hero_position_us[];
extern s32 moby_state_entered(void *);
extern s32 explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32,
    f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 func_L30_0034C9F8_0034DFD0(void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void vidcomic_flying_bomber_init_us(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void vidcomic_flying_bomber_weave(void *);
extern s32 anim_frame_reached_us(void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vidcomic_shot_spawn_us(void *, void *, void *, f32, s32, s32);
extern void vidcomic_flying_bomber_fly_straight(void *);
extern void vidcomic_flying_bomber_entry_arc(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void vidcomic_flying_bomber_upkeep(void *);

/* Steps a moby's state machine (states 0x42, 0 to 5): on 0x42 bursts an effect and decides to stay
 * or be removed, state 1 plays its animation and advances a phase from its timer and speed, others
 * follow in later states. */
void vidcomic_flying_bomber_update_us(Moby_34DFD0 *m) {
    State *s = m->vars;
    switch (m->state) {
    case 0x42:
        if (moby_state_entered(m)) {
            explosion_spawn_us(&m->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1,
                0.9f, 0.0f, 0.0f, 2.0f,
                1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            m->pos = s->pos;
            s->flags &= ~4;
            if ((s->flags & 2) || (((*(u8 *)&s->flags) ^ 1) & 1)) {
                moby_remove_us(m);
                return;
            }
            m->collision = 0;
            m->flags = (m->flags | 0x41) & ~0x1000;
            moby_sounds_stop(m, 1);
        }
        if (func_L30_0034C9F8_0034DFD0(&m->pos, 1.5f)) {
            if ((s->flags & 1) == 0) break;
            if (s->flags & 4) {
                m->flags &= ~0x41;
                m->flags |= ((struct VidcomicFlyingBomberModel *)m->model)->unk_44 & 0x1000;
                m->collision = ((struct VidcomicFlyingBomberModel *)m->model)->collision;
                moby_set_state(m, 0, -1);
            }
        } else {
            s->flags |= 4;
        }
        break;
    case 0:
        vidcomic_flying_bomber_init_us(m);
        moby_set_state(m, 5, -1);
        break;
    case 1:
        if (moby_state_entered(m)) {
            if (m->anim != 1) moby_anim_blend_us(m, 1, 0, vidcomic_flying_bomber_anim_blend_frames_us);
            s->cooldown = s->duration;
            if (m->previous != 4) s->timer = 0;
        }
        s->timer += 1;
        s->phase = (f32)s->timer * s->speed /
            ((fabs_asm(s->unk_78) + fabs_asm(s->unk_68)) * 3.1415927410125732f);
        vidcomic_flying_bomber_weave(m);
        if (s->cooldown == 0) {
            if (m->anim != 2) moby_anim_blend_us(m, 2, 0, vidcomic_flying_bomber_anim_blend_frames_us);
            else {
                if (s->duration != -1 && anim_frame_reached_us(m, vidcomic_flying_bomber_fire_anim_frame_us)) {
                    f32 v[4] __attribute__((aligned(16)));
                    f32 *p = v;
                    qzero(v);
                    v[2] = -1.0f;
                    vec_set_length_us(p, p, vidcomic_flying_bomber_shot_speed_us);
                    vidcomic_shot_spawn_us(m, p, &m->pos, (f32)s->unk_14, vidcomic_flying_bomber_shot_color_us, vidcomic_flying_bomber_shot_color_us);
                }
                if (m->status & 2) {
                    s->cooldown = s->duration;
                    if (m->anim != 1) moby_anim_blend_us(m, 1, 0, vidcomic_flying_bomber_anim_blend_frames_us);
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered(m)) {
            if (m->anim != 1) moby_anim_blend_us(m, 1, 0, vidcomic_flying_bomber_anim_blend_frames_us);
            s->cooldown = s->duration;
        }
        if (s->cooldown == 0) {
            if (m->anim != 2) moby_anim_blend_us(m, 2, 0, vidcomic_flying_bomber_anim_blend_frames_us);
            else {
                if (s->duration != -1 && anim_frame_reached_us(m, vidcomic_flying_bomber_fire_anim_frame_us)) {
                    f32 v[4] __attribute__((aligned(16)));
                    f32 *p = v;
                    qzero(v);
                    v[2] = -1.0f;
                    vec_set_length_us(p, p, vidcomic_flying_bomber_shot_speed_us);
                    vidcomic_shot_spawn_us(m, p, &m->pos, (f32)s->unk_14, vidcomic_flying_bomber_shot_color_us, vidcomic_flying_bomber_shot_color_us);
                }
                if (m->status & 2) {
                    s->cooldown = s->duration;
                    if (m->anim != 1) moby_anim_blend_us(m, 1, 0, vidcomic_flying_bomber_anim_blend_frames_us);
                }
            }
        }
        vidcomic_flying_bomber_fly_straight(m);
        break;
    case 3:
        if (moby_state_entered(m)) {
            if (m->anim != 1) moby_anim_blend_us(m, 1, 0, vidcomic_flying_bomber_anim_blend_frames_us);
            if (m->previous != 4) s->timer = 0;
        }
        s->timer += 1;
        s->phase = s->speed * (f32)s->timer /
            ((fabs_asm(s->unk_68) + fabs_asm(s->unk_78)) * 0.7853981852531433f);
        if (s->phase > 1.0f) moby_set_state(m, 2, -1);
        else vidcomic_flying_bomber_entry_arc(m);
        break;
    case 4:
        if (moby_state_entered(m)) {
            if (m->anim != 3) moby_anim_blend_us(m, 3, 0, vidcomic_flying_bomber_anim_blend_frames_us);
            s->timeout = vidcomic_flying_bomber_hit_cooldown_frames_us;
        }
        if (m->status & 2) moby_set_state(m, m->previous, -1);
        break;
    case 5:
        if (moby_state_entered(m)) {
            if (m->anim != 0) moby_anim_blend_us(m, 0, 0, vidcomic_flying_bomber_anim_blend_frames_us);
        }
        if (!(s->gate ? point_in_cuboid_us(hero_position_us, s->gate, 0) : func_L30_0034C9F8_0034DFD0(&m->pos, 1.5f))) break;
        if (s->mode) moby_set_state(m, 1, -1);
        else moby_set_state(m, 3, -1);
        break;
    }
    vidcomic_flying_bomber_upkeep(m);
}
/* localdecomp:end func_L34_0034DFD0 */
