#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L31_003494B0 */

typedef struct {
    u8 pad0[0x24];
    f32 unk_24;
} VidcomicEnemySpawnClass;

typedef struct {
    u8 pad0[0xA0];
    s32 unk_A0;
    u8 padA4[0xB8 - 0xA4];
    s32 unk_B8;
    s32 unk_BC;
    s32 cuboid;
} VidcomicEnemySpawnVars;


extern struct Moby *moby_spawn(s32, s32);
extern void vidcomic_l31_enemy_set_state(void *, s32);

/* Spawns a vid-comic enemy (class 0x1644, 1.5 times size) at pos with cuboid a1 and returns it,
   or 0 if no moby slot is free. */
struct Moby *vidcomic_enemy_spawn(vu0_q *pos, s32 cuboid) {
    struct Moby *moby = moby_spawn(0x1644, 0xD0);
    VidcomicEnemySpawnVars *vars;

    if (moby == 0) {
        return 0;
    }
    *(u8 *)&moby->update_dist = 0xFF;
    *(s16 *)&moby->draw_dist = 0x40;
    *(f32 *)&moby->scale = (*(VidcomicEnemySpawnClass **)&moby->pclass)->unk_24 * 1.5f;
    vars = *(VidcomicEnemySpawnVars **)&moby->pvar;
    *(vu0_q *)&moby->position = *pos;
    vars->unk_A0 = 3;
    vars->cuboid = cuboid;
    vars->unk_BC = -1;
    vars->unk_B8 = 0;
    vidcomic_l31_enemy_set_state(moby, 0);
    return moby;
}
/* localdecomp:end func_L31_003494B0 */

/* localdecomp:start func_L31_00349560 */
typedef struct {
    u8 pad0[0x28];
    s32 unk_28;
    s32 unk_2C;
    f32 unk_30;
    u8 pad34[0x40 - 0x34];
    u8 unk_40[4];
    s32 unk_44;
} VidcomicArcHazardVars;


extern s32 vidcomic_spawner_frame_counter __attribute__((section(".data")));
extern s32 vidcomic_arc_history_period;
extern f32 vidcomic_arc_hazard_anim_speed;
__asm__(".extern D_L31_001DD0D4, 4");
__asm__(".extern D_L31_001DD098, 4");
extern void vidcomic_arc_hazard_init(void);
extern void vidcomic_arc_hazard_cycle(void *);
extern void vidcomic_arc_point(struct Moby *o, f32 *out1, f32 *out2, f32 t);
extern void vidcomic_arc_history_push(void *, f32);
extern void vidcomic_arc_hazard_trail(u8 *);
extern void light_release(void *);
extern void vidcomic_arc_hazard_damage(s32);
extern void vidcomic_arc_hazard_light(struct Moby *);

/* Update of a swinging vid-comic hazard: advances its travel cycle, flies along its arc (leaving
   a trail of segments), damages the hero and keeps its glow light. */
void vidcomic_arc_hazard_update(struct Moby *moby) {
    VidcomicArcHazardVars *vars = moby->pvar;

    if (vars->unk_44 != 0) {
        return;
    }
    if (moby->state == 0) {
        vidcomic_arc_hazard_init();
    }
    vidcomic_arc_hazard_cycle(moby);
    switch (moby->state) {
    case 1:
        vidcomic_arc_point((struct Moby *)moby, (u8 *)&moby->position, (u8 *)&moby->rotation,
                          vars->unk_28 ? (vars->unk_2C ? 1.0f - vars->unk_30 : vars->unk_30) : vars->unk_30);
        if (vidcomic_spawner_frame_counter % vidcomic_arc_history_period == 0) {
            vidcomic_arc_history_push(moby, vars->unk_28 ? (vars->unk_2C ? 1.0f - vars->unk_30 : vars->unk_30) : vars->unk_30);
        }
        vidcomic_arc_hazard_trail((u8 *)moby);
        break;
    case 2:
        if (vidcomic_spawner_frame_counter % vidcomic_arc_history_period == 0) {
            vidcomic_arc_history_push(moby, vars->unk_28 ? (vars->unk_2C ? 1.0f - vars->unk_30 : vars->unk_30) : vars->unk_30);
        }
        vidcomic_arc_hazard_trail((u8 *)moby);
        break;
    case 0x42:
        light_release(vars->unk_40);
        break;
    }
    vidcomic_arc_hazard_damage((s32)moby);
    vidcomic_arc_hazard_light(moby);
    moby->anim_speed = vidcomic_arc_hazard_anim_speed;
}
/* localdecomp:end func_L31_00349560 */

/* localdecomp:start func_L31_003496E8 */
/*
 * Matches except the two nops retail has before its one div.s (needs ``vidcomic_arc_hazard_cycle`
 * 2` in config/levels/divs_nops.txt).
 */
extern void moby_set_state(void *, s32, s32);

/* Sets the hazard's place in its repeating cycle from the frame counter: fly out, wait, fly
   back, wait. Stores the progress and return flag, switches between moving and waiting states
   and snaps the position when a wait begins. */
void vidcomic_arc_hazard_cycle(void *moby) {
    struct Moby *m = moby;
    struct VidcomicArcHazardVars *vars = m->pvar;
    s32 travel_frames = vars->travel_frames;
    s32 wait_frames = vars->wait_frames;
    s32 phase = (vidcomic_spawner_frame_counter + vars->unk_34) % ((travel_frames + wait_frames) * 2);
    if (phase < travel_frames) {
        vars->unk_2C = 0;
        vars->unk_30 = (f32)phase / (f32)travel_frames;
        if (m->state != 1) {
            moby_set_state(m, 1, -1);
        }
        return;
    }
    phase -= travel_frames;
    if (phase < wait_frames) {
        vars->unk_2C = 0;
        vars->unk_30 = 1.0f;
        if (m->state != 2) {
            m->position = vars->position;
            moby_set_state(m, 2, -1);
        }
        return;
    }
    phase -= wait_frames;
    if (phase < travel_frames) {
        vars->unk_2C = 1;
        vars->unk_30 = (f32)phase / (f32)travel_frames;
        if (m->state != 1) {
            moby_set_state(m, 1, -1);
        }
        return;
    }
    vars->unk_30 = 0.0f;
    vars->unk_2C = 1;
    if (m->state != 2) {
        m->position = vars->position2;
        moby_set_state(m, 2, -1);
    }
}
/* localdecomp:end func_L31_003496E8 */

/* localdecomp:start func_L31_00349830 */
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);
/* Damages whatever the hazard touches, pushing along `zero_vector_vidcomic_boss`, with its damage and radius
   settings. */
void vidcomic_arc_hazard_damage(s32 moby) {
    vidcomic_ball_damage(moby, zero_vector_vidcomic_boss, 1, -1, 0, 0, vidcomic_hazard_damage, vidcomic_hazard_radius);
}
/* localdecomp:end func_L31_00349830 */

/* localdecomp:start func_L31_00349868 */
typedef union {
    vu0_q q;
    f32 f[4];
} VidcomicArcLightPos;


extern f32 vidcomic_arc_light_height;
extern f32 vidcomic_arc_light_pulse_rate;
extern s32 vidcomic_arc_light_color_a;
extern s32 vidcomic_arc_light_color_b;
extern f32 vidcomic_arc_light_radius;
extern f32 D_L31_001DD0C4;
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, s32, s32);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);

/* Keeps the hazard's glow light just above it, with a color that pulses with its progress along
   the arc. */
void vidcomic_arc_hazard_light(struct Moby *moby) {
    VidcomicArcLightPos pos;
    struct VidcomicArcHazardVars *vars;
    f32 wave;
    s32 colour;

    vars = moby->pvar;
    pos.q = *(vu0_q *)&moby->position;
    pos.f[2] += vidcomic_arc_light_height * 0.5f;
    wave = fast_sin(angle_wrap_front(vidcomic_arc_light_pulse_rate * vars->unk_30));
    colour = colour_lerp(wave * 0.5f + 0.5f, vidcomic_arc_light_color_a, vidcomic_arc_light_color_b);
    vidcomic_light_update(&pos, &vars->light_handle, colour, vidcomic_arc_light_radius, D_L31_001DD0C4);
}
/* localdecomp:end func_L31_00349868 */
