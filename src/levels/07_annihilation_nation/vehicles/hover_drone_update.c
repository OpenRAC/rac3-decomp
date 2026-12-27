#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/vehicles/hover_drone_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L07_003E2B80 */
extern vu0_v4 hero_position;
extern f32 D_L07_001E1ED8[];
extern void moby_set_state(struct Moby *, s32, s32);
/* Update for a hovering drone. It idles facing the hero (state 2), trails the hero at a set
   distance and height while the hero is inside its cuboid (3), and falls when shot (4). */
void hover_drone_update(struct Moby *moby) {
    void hover_drone_init(struct Moby *);
    extern void hover_drone_check_damage(struct Moby *);
    extern void hover_drone_face_hero_003E2B80(struct Moby *, void *);
    extern void hover_drone_level_out(struct Moby *);
    s32 point_in_cuboid(void *, s32, s32);
    f32 angle_sub(f32, f32);
    f32 angle_add(f32, f32);
    f32 fast_cos(f32);
    f32 fast_sin(f32);
    void hover_drone_bank(struct Moby *, void *, f32);
    void hover_drone_fall(struct Moby *);
    void joint_layer_drive(struct Moby *, void *, s32, f32, f32);
    extern void hover_drone_exhaust_003E2B80(struct Moby *, s32);
    struct HoverDroneVars *pvars;
    vu0_v4 offset, offset_build;
    f32 angle;
    if (moby->state == 0) hover_drone_init(moby);
    hover_drone_check_damage(moby);
    if (moby->in_view || (u32)(moby->state-3) < 2) {
        pvars = moby->pvar;
        switch (moby->state) {
        case 1: break;
        case 2:
            hover_drone_face_hero_003E2B80(moby,&moby->position);
            hover_drone_level_out(moby);
            if (point_in_cuboid(&hero_position,pvars->cuboid_index,0)) moby_set_state(moby,3,-1);
            break;
        case 3:
            angle = angle_sub(D_L07_001E1ED8[0],pvars->unk_260*0.017453292f);
            { f32 delta = angle * pvars->unk_26C;
            angle = angle_add(pvars->unk_260*0.017453292f,delta); }
            *(vu0_q *)&offset_build = 0;
            offset_build.x = pvars->unk_264 * fast_cos(angle);
            offset_build.y = pvars->unk_264 * fast_sin(angle);
            offset_build.z = pvars->unk_268;
            offset = offset_build;
            { vu0_q x, y, r;
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(hero_position));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(offset));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(y), "j"(x));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&pvars->velocity2) : "j"(r)); }
            hover_drone_face_hero_003E2B80(moby,&pvars->velocity2);
            hover_drone_bank(moby,&pvars->walker.velocity.x,pvars->walker.turn_speed);
            if (!point_in_cuboid(&hero_position,pvars->cuboid_index,0)) moby_set_state(moby,2,-1);
            break;
        case 4:
            hover_drone_fall(moby);
            break;
        }
        joint_layer_drive(moby,&pvars->layer_120,0,0.0432f,0.43200004f);
        joint_layer_drive(moby,&pvars->layer_1A0,1,0.0432f,0.43200004f);
        hover_drone_exhaust_003E2B80(moby,2);
        hover_drone_exhaust_003E2B80(moby,3);
    }
}
/* localdecomp:end func_L07_003E2B80 */

/* localdecomp:start func_L07_003E2DB0 */
typedef s32 Q_003E2DB0 __attribute__((mode(TI)));
typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ u32 flags;
} HoverDroneFlightTuning;
extern s32 hover_drone_crash_count;
__asm__(".extern D_L07_001E18B8, 16");
/* First-frame setup of the drone: records its home position and rotation, randomizes the
   bobbing, sets its movement limits and hides it. */
void hover_drone_init(struct Moby *moby) {
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern void hover_drone_deactivate(struct Moby *);
    struct HoverDroneVars *pvars = moby->pvar;
    HoverDroneFlightTuning *motion;
    pvars->position = moby->position;
    pvars->rotation = moby->rotation;
    pvars->velocity2 = moby->position;
    pvars->phase = rand_angle();
    pvars->angle = rand_range(0.041887905448675156f,0.08377581089735031f);
    pvars->unk_27C = rand_range(0.35f,0.65f);
    motion=(HoverDroneFlightTuning *)&pvars->walker.radius;
    hover_drone_crash_count=0;
    motion->flags |= 0x414;
    motion->unk_20 = 0.002f;
    motion->unk_24 = 0.002f;
    motion->unk_1C = 0.12566371262073517f;
    motion->unk_14 = 0.0025132743176072836f;
    motion->unk_28 = 0.20000001788139343f;
    motion->unk_18 = 0.0025132743176072836f;
    pvars->walker.radius = 2.2f;
    motion->unk_04 = -2.2f;
    hover_drone_deactivate(moby);
}
/* localdecomp:end func_L07_003E2DB0 */

/* localdecomp:start func_L07_003E2EC8 */
extern s32 damage_queue_get(struct Moby *, s32, s32);
extern void vec_set_length(void *, void *, f32);

/* When the drone takes damage, knocks it along the hit direction and starts it falling (state
   4). */
void hover_drone_check_damage(struct Moby *moby) {
    struct HoverDroneVars *pvars;
    s32 damage_entry;

    pvars = moby->pvar;
    if (moby->state != 4) {
        damage_entry = damage_queue_get(moby, -1, 0);
        if (damage_entry != 0) {
            vec_set_length(&pvars->velocity2, (void *)(damage_entry + 0x10), 0.50000006f);
            pvars->timer = 0x2A;
            moby->update_dist = 0xFF;
            moby_set_state(moby, 4, -1);
        }
    }
}
/* localdecomp:end func_L07_003E2EC8 */

/* localdecomp:start func_L07_003E2F48 */
extern void walker_step(f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern struct Hero hero;

/* Bobs the drone up and down, turns it toward the hero and sets the pitch that aims at the hero. */
void hover_drone_face_hero(struct Moby *moby) {
    struct HoverDroneVars *pvars;
    u8 *yaw;
    struct Hero *hero_pos;
    f32 phase;
    f32 y;
    f32 heading;
    f32 distance;

    pvars = moby->pvar;
    yaw = &moby->rotation.z;

    moby->position.z = moby->position.z - pvars->unk_274;
    walker_step(moby->rotation.z);
    phase = angle_add(pvars->phase, pvars->angle);
    pvars->phase = phase;
    pvars->unk_274 = fast_sin(phase) * pvars->unk_27C;
    y = moby->position.z + pvars->unk_274;
    moby->position.z = y;

    hero_pos = &hero;
    heading = fast_atan2(hero_pos->pos.x - moby->position.x,
                        hero_pos->pos.y - moby->position.y);
    angle_approach(yaw, &pvars->walker.turn_speed, 0, heading, 0.0025132743f, 0.0025132743f,
                  0.12566371f);

    distance = vec_distance_xy(&moby->position, &hero_pos->pos);
    pvars->layer_120.target.y = -fast_atan2(distance, hero_pos->pos.z - moby->position.z);
}
/* localdecomp:end func_L07_003E2F48 */

/* localdecomp:start func_L07_003E3050 */
/* Tilts the drone as it moves: pitches and rolls it according to how velocity lines up with its
   own axes, smoothed over frames; turn_rate also pitches it. */
void hover_drone_bank(struct Moby *moby, void *velocity, f32 turn_rate) {
    extern f32 vec3_dot(void *,void *);
    struct HoverDroneVars *pvars=moby->pvar;
    f32 pitch_target,roll_target;
    moby->rotation.x-=(turn_rate*6.0f)*0.035999953746795654f;
    if (vec3_dot(velocity,&moby->matrix[1])/0.20000001788139343f<1.0f)
        pitch_target=(vec3_dot(velocity,&moby->matrix[1])/0.20000001788139343f)*-0.3490658402442932f;
    else pitch_target=-0.3490658402442932f;
    moby->rotation.x=moby->rotation.x*0.9640000462532043f+pitch_target*0.035999953746795654f;
    if (vec3_dot(velocity,moby->matrix)/0.20000001788139343f<1.0f)
        roll_target=(vec3_dot(velocity,moby->matrix)/0.20000001788139343f)*0.3490658402442932f;
    else roll_target=0.3490658402442932f;
    moby->rotation.y=moby->rotation.y*0.9640000462532043f+roll_target*0.035999953746795654f;
    pvars->layer_1A0.target.y=roll_target*1.5f;
}
/* localdecomp:end func_L07_003E3050 */

/* localdecomp:start func_L07_003E31F8 */
/* Eases the drone's pitch and roll back toward level. */
void hover_drone_level_out(struct Moby *moby) {
    f32 damping = 0.96400005f;
    moby->rotation.x *= damping;
    moby->rotation.y *= damping;
}
/* localdecomp:end func_L07_003E31F8 */

/* localdecomp:start func_L07_003E3220 */
#include "vu0.h"
__asm__(".extern D_L07_001E18B8, 4");
/* Moves a shot-down drone under gravity while it spins; when its timer runs out or it hits
   something it explodes, drops bolts and is removed. The fifth such crash probably awards a
   skill point. */
void hover_drone_fall(struct Moby *moby) {
    extern f32 angle_wrap_front(f32);
    extern s32 timer_tick_short(void *);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void skill_point_award(s32);
    extern void vec_set_length(void *, void *, f32);
    extern void moby_debris_throw(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void bolts_drop_level(void *, s32, f32);
    extern void moby_remove(void *);
    struct HoverDroneVars *pvars = moby->pvar;
    vu0_v4 debris_velocity;
    vu0_v4 *position = &moby->position;
    vu0_v4 *velocity = &pvars->velocity2;
    moby->rotation.y = angle_wrap_front(moby->rotation.y - 0.3f);
    pvars->velocity2.z -= 0.006000000052f;
    __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
        : "=m"(*position) : "m"(*position), "m"(*velocity) : "vf1", "vf2");
    if (timer_tick_short(&pvars->timer) || coll_sphere_push(position, 0, moby, pvars->walker.radius)) {
        hover_drone_crash_count++;
        if (hover_drone_crash_count >= 5) skill_point_award(11);
        vec_set_length(&debris_velocity, velocity, 0.100000009f);
        moby_debris_throw(moby, 31, &debris_velocity, 5, 2, 255, 180, 0, 5.0f, 8.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f);
        moby_play_sound(0, 0, moby);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L07_003E3220 */

/* localdecomp:start func_L07_003E3388 */
extern vu0_q D_L07_001DE9C0 __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE9C0,4");
/* Emits three exhaust particles from joint arg1 of the moby, pointing back along the joint's
   third axis. */
void hover_drone_exhaust(struct Moby *moby,void *joint) {
    extern void moby_joint_matrix(void *,void *,void *);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern void vec_jitter(void *,f32);
    extern void particle_spawn_jet(void *,void *,void *,void *,s32);
    vu0_q matrix[4];
    vu0_q velocity;
    vu0_q position;
    vu0_q *color=&D_L07_001DE9C0;
    s32 i;
    f32 speed;
    moby_joint_matrix(moby,joint,matrix);
    speed=rand_range(0.18000000715255737f,0.24000000953674316f);
    vec_scale(&velocity,&matrix[2],-speed);
    for(i=2;i>=0;i--) {
        position=matrix[3];
        vec_jitter(&position,0.02500000037252903f);
        particle_spawn_jet(moby,&position,&velocity,color,1);
        color++;
    }
}
/* localdecomp:end func_L07_003E3388 */

/* localdecomp:start func_L07_003E3458 */
typedef struct {
    /* 0x000 */ u8 pad0[0x250];
    /* 0x250 */ u8 unk_250[16];
} HoverDroneVars;

/* If the pvars byte for arg1 is set, brings the drone back at its home position, visible and
   solid, in state 2. */
void hover_drone_activate(struct Moby *moby, s32 slot) {
    struct VarsRecord *pvars = moby->pvar;

    if ((pvars->unk_250)[(u8)slot] != 0) {
        struct MobyClass *moby_class;
        s32 flags;

        moby->position = pvars->unk_230;
        flags = moby->mode_flags;
        moby_class = moby->pclass;
        moby->rotation = pvars->layer;
        moby->update_dist = 0x40;
        flags = flags & 0xFFBE;
        moby->mode_flags = flags;
        flags = flags | (moby_class->mode_flags & 0x1000);
        moby->mode_flags = flags;
        flags = flags & 0xFFF9;
        moby->collision = moby_class->collision;
        moby->mode_flags = flags;
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L07_003E3458 */

/* localdecomp:start func_L07_003E34D8 */
extern void moby_stop_all_sound_slots(void *);
extern void moby_sounds_stop(void *, s32);

/* Puts the drone out of play: no collision, hidden, sounds stopped, state 1. */
void hover_drone_deactivate(struct Moby *moby) {
    moby_stop_all_sound_slots(moby);
    moby->collision = 0;
    moby->hit = 0xFF;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    moby->mode_flags |= 6;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003E34D8 */
