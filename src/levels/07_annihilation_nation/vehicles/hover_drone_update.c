#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/vehicles/hover_drone_update.h"

/* localdecomp:start func_L07_003E2B80 */
typedef int Q_003E2B80 __attribute__((mode(TI)));
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003E2B80;
extern V_003E2B80 hero_position;
extern f32 D_L07_001E1ED8[];
extern void moby_set_state(u8 *, s32, s32);
/* Update for a hovering drone. It idles facing the hero (state 2), trails the hero at a set
   distance and height while the hero is inside its cuboid (3), and falls when shot (4). */
void hover_drone_update(u8 *moby) {
    void hover_drone_init(u8 *);
    extern void hover_drone_check_damage(u8 *);
    extern void hover_drone_face_hero_003E2B80(u8 *, void *);
    extern void hover_drone_level_out(u8 *);
    s32 point_in_cuboid(void *, s32, s32);
    f32 angle_sub(f32, f32);
    f32 angle_add(f32, f32);
    f32 fast_cos(f32);
    f32 fast_sin(f32);
    void hover_drone_bank(u8 *, void *, f32);
    void hover_drone_fall(u8 *);
    void joint_layer_drive(u8 *, void *, s32, f32, f32);
    extern void hover_drone_exhaust_003E2B80(u8 *, s32);
    u8 *pvars;
    V_003E2B80 offset, offset_build;
    f32 angle;
    if (moby[0x20] == 0) hover_drone_init(moby);
    hover_drone_check_damage(moby);
    if (moby[0x31] || (u32)(moby[0x20]-3) < 2) {
        pvars = *(u8 **)(moby+0x68);
        switch (moby[0x20]) {
        case 1: break;
        case 2:
            hover_drone_face_hero_003E2B80(moby,moby+0x10);
            hover_drone_level_out(moby);
            if (point_in_cuboid(&hero_position,*(s32 *)(pvars+0x258),0)) moby_set_state(moby,3,-1);
            break;
        case 3:
            angle = angle_sub(D_L07_001E1ED8[0],*(f32 *)(pvars+0x260)*0.017453292f);
            { f32 delta = angle * *(f32 *)(pvars+0x26C);
            angle = angle_add(*(f32 *)(pvars+0x260)*0.017453292f,delta); }
            *(Q_003E2B80 *)&offset_build = 0;
            offset_build.x = *(f32 *)(pvars+0x264) * fast_cos(angle);
            offset_build.y = *(f32 *)(pvars+0x264) * fast_sin(angle);
            offset_build.z = *(f32 *)(pvars+0x268);
            *(Q_003E2B80 *)&offset = *(Q_003E2B80 *)&offset_build;
            { Q_003E2B80 x, y, r;
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(hero_position));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(offset));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(y), "j"(x));
            __asm__("sqc2 %1, %0" : "=m"(*(V_003E2B80 *)(pvars+0x220)) : "j"(r)); }
            hover_drone_face_hero_003E2B80(moby,pvars+0x220);
            hover_drone_bank(moby,pvars+0xD0,*(f32 *)(pvars+0xE4));
            if (!point_in_cuboid(&hero_position,*(s32 *)(pvars+0x258),0)) moby_set_state(moby,2,-1);
            break;
        case 4:
            hover_drone_fall(moby);
            break;
        }
        joint_layer_drive(moby,pvars+0x120,0,0.0432f,0.43200004f);
        joint_layer_drive(moby,pvars+0x1A0,1,0.0432f,0.43200004f);
        hover_drone_exhaust_003E2B80(moby,2);
        hover_drone_exhaust_003E2B80(moby,3);
    }
}
/* localdecomp:end func_L07_003E2B80 */

/* localdecomp:start func_L07_003E2DB0 */
typedef s32 Q_003E2DB0 __attribute__((mode(TI)));
typedef struct { f32 f0,f4,f8,fC,f10,f14,f18,f1C,f20,f24,f28,f2C,f30,f34; u32 flags; } HoverDroneFlightTuning;
extern s32 hover_drone_crash_count;
__asm__(".extern D_L07_001E18B8, 16");
/* First-frame setup of the drone: records its home position and rotation, randomizes the
   bobbing, sets its movement limits and hides it. */
void hover_drone_init(u8 *moby) {
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern void hover_drone_deactivate(u8 *);
    u8 *pvars = *(u8 **)(moby+0x68);
    HoverDroneFlightTuning *motion;
    *(Q_003E2DB0 *)(pvars+0x230) = *(Q_003E2DB0 *)(moby+0x10);
    *(Q_003E2DB0 *)(pvars+0x240) = *(Q_003E2DB0 *)(moby+0xF0);
    *(Q_003E2DB0 *)(pvars+0x220) = *(Q_003E2DB0 *)(moby+0x10);
    *(f32 *)(pvars+0x270) = rand_angle();
    *(f32 *)(pvars+0x278) = rand_range(0.041887905448675156f,0.08377581089735031f);
    *(f32 *)(pvars+0x27C) = rand_range(0.35f,0.65f);
    motion=(HoverDroneFlightTuning *)(pvars+0x30);
    hover_drone_crash_count=0;
    motion->flags |= 0x414;
    motion->f20 = 0.002f;
    motion->f24 = 0.002f;
    motion->f1C = 0.12566371262073517f;
    motion->f14 = 0.0025132743176072836f;
    motion->f28 = 0.20000001788139343f;
    motion->f18 = 0.0025132743176072836f;
    *(f32 *)(pvars+0x30) = 2.2f;
    motion->f4 = -2.2f;
    hover_drone_deactivate(moby);
}
/* localdecomp:end func_L07_003E2DB0 */

/* localdecomp:start func_L07_003E2EC8 */
extern s32 damage_queue_get(u8 *, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void vec_set_length(void *, void *, f32);

/* When the drone takes damage, knocks it along the hit direction and starts it falling (state
   4). */
void hover_drone_check_damage(u8 *moby) {
    u8 *pvars;
    s32 damage_entry;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] != 4) {
        damage_entry = damage_queue_get(moby, -1, 0);
        if (damage_entry != 0) {
            vec_set_length(pvars + 0x220, (void *)(damage_entry + 0x10), 0.50000006f);
            *(s16 *)(pvars + 0x25C) = 0x2A;
            moby[0x30] = 0xFF;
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
extern u8 hero[];

/* Bobs the drone up and down, turns it toward the hero and sets the pitch that aims at the hero. */
void hover_drone_face_hero(u8 *moby) {
    u8 *pvars;
    u8 *yaw;
    u8 *hero_pos;
    f32 phase;
    f32 y;
    f32 heading;
    f32 distance;

    pvars = *(u8 **)(moby + 0x68);
    yaw = moby + 0xF8;

    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x274);
    walker_step(*(f32 *)(moby + 0xF8));
    phase = angle_add(*(f32 *)(pvars + 0x270), *(f32 *)(pvars + 0x278));
    *(f32 *)(pvars + 0x270) = phase;
    *(f32 *)(pvars + 0x274) = fast_sin(phase) * *(f32 *)(pvars + 0x27C);
    y = *(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0x274);
    *(f32 *)(moby + 0x18) = y;

    hero_pos = hero;
    heading = fast_atan2(*(f32 *)(hero_pos + 0x80) - *(f32 *)(moby + 0x10),
                        *(f32 *)(hero_pos + 0x84) - *(f32 *)(moby + 0x14));
    angle_approach(yaw, pvars + 0xE4, 0, heading, 0.0025132743f, 0.0025132743f,
                  0.12566371f);

    distance = vec_distance_xy(moby + 0x10, hero_pos + 0x80);
    *(f32 *)(pvars + 0x184) = -fast_atan2(distance, *(f32 *)(hero_pos + 0x88) - *(f32 *)(moby + 0x18));
}
/* localdecomp:end func_L07_003E2F48 */

/* localdecomp:start func_L07_003E3050 */
/* Tilts the drone as it moves: pitches and rolls it according to how velocity lines up with its
   own axes, smoothed over frames; turn_rate also pitches it. */
void hover_drone_bank(u8 *moby, void *velocity, f32 turn_rate) {
    extern f32 vec3_dot(void *,void *);
    u8 *pvars=*(u8 **)(moby+0x68);
    f32 pitch_target,roll_target;
    *(f32 *)(moby+0xf0)-=(turn_rate*6.0f)*0.035999953746795654f;
    if (vec3_dot(velocity,moby+0xd0)/0.20000001788139343f<1.0f)
        pitch_target=(vec3_dot(velocity,moby+0xd0)/0.20000001788139343f)*-0.3490658402442932f;
    else pitch_target=-0.3490658402442932f;
    *(f32 *)(moby+0xf0)=*(f32 *)(moby+0xf0)*0.9640000462532043f+pitch_target*0.035999953746795654f;
    if (vec3_dot(velocity,moby+0xc0)/0.20000001788139343f<1.0f)
        roll_target=(vec3_dot(velocity,moby+0xc0)/0.20000001788139343f)*0.3490658402442932f;
    else roll_target=0.3490658402442932f;
    *(f32 *)(moby+0xf4)=*(f32 *)(moby+0xf4)*0.9640000462532043f+roll_target*0.035999953746795654f;
    *(f32 *)(pvars+0x204)=roll_target*1.5f;
}
/* localdecomp:end func_L07_003E3050 */

/* localdecomp:start func_L07_003E31F8 */
/* Eases the drone's pitch and roll back toward level. */
void hover_drone_level_out(u8 *moby) {
    f32 damping = 0.96400005f;
    *(f32 *)(moby + 0xF0) *= damping;
    *(f32 *)(moby + 0xF4) *= damping;
}
/* localdecomp:end func_L07_003E31F8 */

/* localdecomp:start func_L07_003E3220 */
#include "vu0.h"
extern s32 hover_drone_crash_count;
__asm__(".extern D_L07_001E18B8, 4");
/* Moves a shot-down drone under gravity while it spins; when its timer runs out or it hits
   something it explodes, drops bolts and is removed. The fifth such crash probably awards a
   skill point. */
void hover_drone_fall(u8 *moby) {
    extern f32 angle_wrap_front(f32);
    extern s32 timer_tick_short(void *);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void skill_point_award(s32);
    extern void vec_set_length(void *, void *, f32);
    extern void moby_debris_throw(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 moby_play_sound(s32, s32, void *);
    extern void func_L01_00451E78(void *, s32, f32);
    extern void moby_remove(void *);
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 debris_velocity;
    vu0_v4 *position = (vu0_v4 *)(moby + 0x10);
    vu0_v4 *velocity = (vu0_v4 *)(pvars + 0x220);
    *(f32 *)(moby + 0xF4) = angle_wrap_front(*(f32 *)(moby + 0xF4) - 0.3f);
    *(f32 *)(pvars + 0x228) -= 0.006000000052f;
    __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
        : "=m"(*position) : "m"(*position), "m"(*velocity) : "vf1", "vf2");
    if (timer_tick_short(pvars + 0x25C) || coll_sphere_push(position, 0, moby, *(f32 *)(pvars + 0x30))) {
        hover_drone_crash_count++;
        if (hover_drone_crash_count >= 5) skill_point_award(11);
        vec_set_length(&debris_velocity, velocity, 0.100000009f);
        moby_debris_throw(moby, 31, &debris_velocity, 5, 2, 255, 180, 0, 5.0f, 8.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f);
        moby_play_sound(0, 0, moby);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L07_003E3220 */

/* localdecomp:start func_L07_003E3388 */
typedef int Q_003E3388 __attribute__((mode(TI)));
extern Q_003E3388 D_L07_001DE9C0 __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE9C0,4");
/* Emits three exhaust particles from joint arg1 of the moby, pointing back along the joint's
   third axis. */
void hover_drone_exhaust(void *moby,void *joint) {
    extern void moby_joint_matrix(void *,void *,void *);
    extern f32 rand_range(f32,f32);
    extern void vec_scale(void *,void *,f32);
    extern void vec_jitter(void *,f32);
    extern void particle_spawn_jet(void *,void *,void *,void *,s32);
    Q_003E3388 matrix[4];
    Q_003E3388 velocity;
    Q_003E3388 position;
    Q_003E3388 *color=&D_L07_001DE9C0;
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
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad0[0x250]; u8 f250[16]; } HoverDroneVars;
extern void moby_set_state(u8 *, s32, s32);

/* If the pvars byte for arg1 is set, brings the drone back at its home position, visible and
   solid, in state 2. */
void hover_drone_activate(u8 *moby, s32 slot) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (((HoverDroneVars *)pvars)->f250[(u8)slot] != 0) {
        u8 *moby_class;
        s32 flags;

        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x230);
        flags = *(u16 *)(moby + 0x34);
        moby_class = *(u8 **)(moby + 0x24);
        *(u128_t *)(moby + 0xF0) = *(u128_t *)(pvars + 0x240);
        *(u8 *)(moby + 0x30) = 0x40;
        flags = flags & 0xFFBE;
        *(u16 *)(moby + 0x34) = flags;
        flags = flags | (*(u16 *)(moby_class + 0x44) & 0x1000);
        *(u16 *)(moby + 0x34) = flags;
        flags = flags & 0xFFF9;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(u16 *)(moby + 0x34) = flags;
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L07_003E3458 */

/* localdecomp:start func_L07_003E34D8 */
extern void moby_stop_all_sound_slots(void *);
extern void moby_sounds_stop(void *, s32);

/* Puts the drone out of play: no collision, hidden, sounds stopped, state 1. */
void hover_drone_deactivate(u8 *moby) {
    moby_stop_all_sound_slots(moby);
    *(s32 *)(moby + 0x98) = 0;
    moby[0xA8] = 0xFF;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    *(u16 *)(moby + 0x34) |= 6;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003E34D8 */
