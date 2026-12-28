#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/sound.h"
extern u8 sound_slots_base_us[];
extern vu0_v4 D_L20_001E9BE0_003F0250;
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void moby_remove_us(void *);
extern void draw_callback_add(void (*)(void *), void *);

/* localdecomp:start func_L20_003F0250 */
typedef struct {
    /* 0x000 */ vu0_v4 vel;
    /* 0x010 */ f32 gravity;
    /* 0x014 */ f32 radius;
    /* 0x018 */ s32 sound;
    /* 0x01C */ u8 pad1C[4];
    /* 0x020 */ f32 angle0;
    /* 0x024 */ f32 angle1;
    /* 0x028 */ u8 pad28[4];
    /* 0x02C */ f32 unk_2C;
    /* 0x030 */ u8 pad30[4];
    /* 0x034 */ u16 timer2;
    /* 0x036 */ s16 unk_36;
    /* 0x038 */ s16 unk_38;
    /* 0x03A */ s16 unk_3A;
    /* 0x03C */ u16 timer22;
    /* 0x03E */ u8 pad3E[2];
    /* 0x040 */ s16 timer;
    /* 0x042 */ s16 hits;
    /* 0x044 */ u8 pad44[8];
    /* 0x04C */ f32 scale;
    /* 0x050 */ u8 pad50[0xC70-0x50];
    /* 0xC70 */ vu0_v4 vectors[12];
    /* 0xD30 */ f32 rates[12];
    /* 0xD60 */ u8 padD60[0x10];
    /* 0xD70 */ vu0_v4 base;
} S_003F22C0;
extern vu0_v4 D_L20_001D66B0_003F0250 __attribute__((section(".sdata")));
extern u8 *D_L20_002202B4_003F0250 __attribute__((section(".data")));
__asm__(".extern D_L20_002202B4_003F0250, 16");
extern vu0_v4 hero_beam_target_block_us;
extern vu0_v4 D_L20_001E2E00_003F0250;
extern s32 D_L20_001DF444_003F0250;
__asm__(".extern D_L20_001DF444_003F0250, 4");
/* Update for a flying energy orb with two crackling ribbons, probably lightning. In state 0 it
   flies under gravity until it hits something; in state 1 it explodes, damages everything within
   its radius and removes itself. It also runs the timing of the ribbon strikes and registers its
   draw callbacks. */
void energy_orb_update_us(struct Moby *m) {
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32, f32);
    extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern s32 coll_line_us(void *, void *, s32, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern void sound_stop_us(s32);
    extern s32 explosion_l04_spawn_us(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
    extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void moby_remove_us(void *);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern f32 rand_angle_us(void);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern void energy_orb_ribbons_reset_us(void *);
    extern s32 timer_tick_short_us(s16 *);
    extern void draw_callback_add(void (*)(void *), void *);
    extern void homing_missile_camera_distance_ease(void *);
    extern void energy_orb_glow_draw_us(void *);
    extern void energy_orb_ribbons_draw(void *);
    extern void energy_orb_ribbons_step(void *);
    S_003F22C0 *s = m->pvar;
    vu0_v4 old, delta;
    vu0_v4 *position = &m->position;
    struct Particle *particle;
    s32 random;
    f32 size;
    s32 i;
    struct SoundSlot *entry;
    random = rand_below_us(40);
    size = rand_range_us(500.0f, 1500.0f);
    particle = particle_spawn_ember_us(position, &D_L20_001D66B0_003F0250, 40, 127, 0x101010, random,
        672000.0f, size, 1.0f, 0.0f, 0.0f);
    if (particle) {
        u8 color = D_L20_002202B4_003F0250[0];
        particle->blend = 0x44;
        particle->texture = color;
    }
    if (s->sound == -1 || (entry = (struct SoundSlot *)(sound_slots_base_us + (s->sound << 7)))->owner != m || !entry->state) {
        s->sound = moby_play_sound_us(0, 4, m);
    }
    switch (m->state) {
    case 0:
        old = m->position;
        vec_add_ab(&m->position, &m->position, &s->vel);
        s->vel.z -= s->gravity;
        if (coll_line_us(&old, &m->position, 0, (s32)m->parent, 0)) {
            m->position = D_L20_001E9BE0_003F0250;
            moby_set_state(m, 1, -1);
        }
        break;
    case 1:
        if (s->sound != -1) {
            entry = (struct SoundSlot *)(sound_slots_base_us + (s->sound << 7));
            if (entry->owner == m && entry->state) sound_stop_us(s->sound);
        }
        s->sound = -1;
        moby_play_sound_us(1, 0, m);
        explosion_l04_spawn_us(&m->position, 1.0f, 0, 25, 20, 20, 20, 45, 1, 1, 0, 0, 0, 20.0f);
        ball_damage_pushed(m, &m->position, 1, 0, 1, 0, 2.0f, s->radius, 1.0f);
        moby_remove_us(m);
        return;
    }
    s->angle0 = angle_add_us(s->angle0, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME);
    s->angle1 = angle_add_us(s->angle1, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
    switch (m->behavior) {
    case 0:
        s->base = hero_beam_target_block_us;
        for (i = 0; i < 12; i++) {
            s->rates[i] = rand_range_us(DEG_TO_RAD(50.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME);
            s->scale = 2.0f;
            old.x = fast_cos_us(m->rotation.z);
            old.y = fast_sin_us(m->rotation.z);
            old.z = 0.0f;
            vec_sub_ba(&delta, &D_L20_001E2E00_003F0250, &m->position);
            vec_set_length_us(&delta, &delta, 1.0f);
            vec3_cross_us(&s->vectors[i], &old, &delta);
            vec_set_length_us(&s->vectors[i], &s->vectors[i], s->scale);
            vec_rotate_axis_us(&s->vectors[i], &s->vectors[i], &delta, rand_angle_us());
        }
        energy_orb_ribbons_reset_us(m);
        s->timer = s->timer22;
        m->behavior = 2;
        s->unk_2C = 2.5f;
        s->unk_38 = 1;
        s->unk_3A = 1;
        break;
    case 2:
        if (timer_tick_short_us(&s->timer)) {
            m->behavior = 1;
            s->timer = s->timer2;
            energy_orb_ribbons_reset_us(m);
        }
        break;
    case 1:
        if (timer_tick_short_us(&s->timer)) {
            if (s->unk_36) {
                m->behavior = 2;
                s->timer = 5;
            } else s->timer = 5;
        } else if (s->hits == 0) {
            energy_orb_ribbons_reset_us(m);
        }
        break;
    }
    draw_callback_add(homing_missile_camera_distance_ease, m);
    draw_callback_add(energy_orb_glow_draw_us, m);
    if (s->hits) {
        energy_orb_ribbons_step(m);
        if (s->hits > D_L20_001DF444_003F0250) draw_callback_add(energy_orb_ribbons_draw, m);
    }
}
/* localdecomp:end func_L20_003F0250 */
