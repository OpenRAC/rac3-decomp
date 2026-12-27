#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_camera_records.h"
#include "common.h"

#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 v[4];
} HeroGroundProbeVec4_3A8;
typedef struct {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 count;
    /* 0x20 */ u8 unk_20[0x20];
    /* 0x40 */ vu0_v4 normal;
} HeroGroundProbeHit_3A8;
extern HeroGroundProbeHit_3A8 D_L01_001EAA00_3A8[] __asm__("D_L01_001EAA80");
extern struct HeroGroundProbeHero hero_us;
#include "vu0.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/hero_types.h"
extern s32 level_custom_gravity_us;
extern void vec_set_length_us(void *, void *, f32);


/* localdecomp:start func_L01_004EBA68 */
typedef struct {
    /* 0x0000 */ u8 unk_00[0x80];
    /* 0x0080 */ vu0_v4 pos;
    /* 0x0090 */ u8 unk_90[0xB0 - 0x90];
    /* 0x00B0 */ vu0_v4 gravity_point;
    /* 0x00C0 */ u8 unk_C0[0x284 - 0xC0];
    /* 0x0284 */ f32 radius;
    /* 0x0288 */ u8 unk_288[0x2C0 - 0x288];
    /* 0x02C0 */ vu0_v4 ground_normal;
    /* 0x02D0 */ vu0_v4 water_surface_normal;
    /* 0x02E0 */ vu0_v4 down;
    /* 0x02F0 */ vu0_v4 ground_point;
    /* 0x0300 */ vu0_v4 last_ground;
    /* 0x0310 */ vu0_v4 gravity_dir_override;
    /* 0x0320 */ f32 unk_320[2];
    /* 0x0328 */ f32 unk_328[2];
    /* 0x0330 */ f32 unk_330[2];
    /* 0x0338 */ f32 ground_z;
    /* 0x033C */ f32 ground_clearance;
    /* 0x0340 */ f32 ground_slope;
    /* 0x0344 */ f32 ground_pitch;
    /* 0x0348 */ f32 ground_roll;
    /* 0x034C */ f32 downhill_yaw;
    /* 0x0350 */ f32 water_height;
    /* 0x0354 */ f32 quicksand_height;
    /* 0x0358 */ s32 in_water_frames;
    /* 0x035C */ u8 *ground_moby;
    /* 0x0360 */ s32 ground_frames;
    /* 0x0364 */ u8 unk_364[0x36A - 0x364];
    /* 0x036A */ s16 on_no_walk_moby;
    /* 0x036C */ s16 frames_off_any;
    /* 0x036E */ s16 air_frames;
    /* 0x0370 */ u8 unk_370[0x46C - 0x370];
    /* 0x046C */ u8 landed_frames;
    /* 0x046D */ u8 unk_46D[0xBF0 - 0x46D];
    /* 0x0BF0 */ u8 *last_landed_moby;
    /* 0x0BF4 */ u8 unk_BF4[0x1470 - 0xBF4];
    /* 0x1470 */ s16 ground_type;
    /* 0x1472 */ u8 unk_1472[0x147F - 0x1472];
    /* 0x147F */ u8 ground_sound_class;
    /* 0x1480 */ u8 unk_1480[0x1B70 - 0x1480];
    /* 0x1B70 */ s32 sink_jump_count;
    /* 0x1B74 */ u8 unk_1B74[0x25C0 - 0x1B74];
    /* 0x25C0 */ void *moby;
    /* 0x25C4 */ s32 state;
    /* 0x25C8 */ u8 unk_25C8[4];
    /* 0x25CC */ s32 stype;
    /* 0x25D0 */ u8 unk_25D0[0x25F4 - 0x25D0];
    /* 0x25F4 */ u8 gravity_mode;
} HeroGroundProbeHero;
extern s32 level_current_us;
static __inline__ void vec_sub_ba_004EF840(struct CameraVehicleAimRecord *d, struct StormVars *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %1, %3\n\tlqc2 %0, %2\n\tvsub.xyz %0, %0, %1"
            : "=&j"(qa), "=&j"(qb)
            : "m"(a->velocity), "m"(*(vu0_v4 *)b));
    __asm__("sqc2 %1, %0" : "=m"(d->unk_00) : "j"(qa));
}
/* Casts down for the ground under the hero and records what it finds: the ground point, height
   above it, normal and slope, material, the moby stood on and the footstep sound set. Then
   updates the gravity-down vector and, when close to the ground, probes either side to get each
   foot's height and tilt. */
void hero_ground_probe_us(void) {
    extern s32 hero_hand_blocks_firing(void);
    extern void func_L01_004EB918_004EBA68(vu0_v4 *, vu0_v4 *, s32, f32, f32);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern s32 coll_hit_footstep_set(void);
    extern s32 collision_hit_material_us(void);
    extern f32 surface_height_at_us(void *, void *);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern void *moby_damage_record_us(void *);
    extern void *moby_moving_collision_us(void *);
    extern f32 gravity_height_at(void *);
    extern f32 vec_distance_us(void *, void *);
    extern void func_0012FE98(void *, void *);
    extern f32 hero_frame_angle_from_up(void *);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 vec3_dot_us(void *, void *);
    extern s32 hero_was_in_state_within(s32, s32);
    extern void approach_float_us(f32 *, f32, f32);
    extern void vec_scale_us(HeroGroundProbeVec4_3A8 *, HeroGroundProbeVec4_3A8 *, f32);
    extern void hero_local_tilt_angles(vu0_v4 *, f32 *);
    extern void hero_point_in_front(void *, f32, f32, f32, s32);
    vu0_v4 low, high, tmp20, probeA, probeB, ang50, norm60;
    f32 height;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->air_frames++;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->frames_off_any++;
    qzero(&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_point);
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_normal.x = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_normal.y = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_normal.z = 1.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_slope = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_z = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_clearance = 32.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->on_no_walk_moby = 0;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_moby = 0;
    if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->in_water_frames != 0)
        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->in_water_frames++;
    height = ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->radius * 2.2f;
    if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->stype == 2)
        height = ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->radius * 2.9f;
    if (hero_hand_blocks_firing()) height = 0.0f;
    func_L01_004EB918_004EBA68(&high, &low, 1, height, -48.0f);
    if (coll_line_us(&high, &low, 2, ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->moby, 0)) {
        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = coll_hit_footstep_set();
        if (((CollisionHit *)D_L01_001EAA00_3A8)->moby != 0) {
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 0;
            if (level_current_us == 2) {
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x18C6)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 2;
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x18AF)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 2;
            }
            if (level_current_us == 5) {
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x1607)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 2;
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x1681)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 2;
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x15F7)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 2;
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x16BB)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 3;
            }
            if (level_current_us == 8) {
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x1A44)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 2;
            }
            if (level_current_us == 10) {
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x1645)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 3;
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x162E)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 1;
            }
            if (level_current_us == 21) {
                if (((struct Moby *)((CollisionHit *)D_L01_001EAA00_3A8)->moby)->oclass == 0x1BA9)
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = 3;
            }
        }
        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_type = collision_hit_material_us();
        if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_type == 0) {
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->water_height = surface_height_at_us(&((CollisionHit *)D_L01_001EAA00_3A8)->pos, &((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->water_surface_normal);
            if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->pos.z < ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->water_height && ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->in_water_frames <= 0)
                ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->in_water_frames = 1;
            if (!coll_line_us(&high, &low, 0x24, ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->moby, 0))
                goto after_hit;
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_sound_class = coll_hit_footstep_set();
        }
        if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_type == 13) {
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->water_height = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z;
            high.z = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z - 0.01f;
            if (!coll_line_us(&high, &low, 4, ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->moby, 0))
                goto after_hit;
        }
        if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_type == 3) {
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->quicksand_height = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z;
            high.z = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z - 0.01f;
            if (!coll_line_us(&high, &low, 4, ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->moby, 0))
                goto after_hit;
        }
        if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_type == 11) {
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->quicksand_height = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z;
            goto after_hit;
        }
        if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_type == 1) {
            if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->state == 126 || ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->state == 127)
                goto after_hit;
        }
        if (((CollisionHit *)D_L01_001EAA00_3A8)->moby != 0) {
            struct HeroGroundProbeRecord *p;
            if (moby_is_class_500_to_540_us(((CollisionHit *)D_L01_001EAA00_3A8)->moby))
                ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->on_no_walk_moby = 1;
            p = moby_damage_record_us(((CollisionHit *)D_L01_001EAA00_3A8)->moby);
            if (p != 0 && (p->unk_1E & 8))
                ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->on_no_walk_moby = 1;
            p = moby_moving_collision_us(((CollisionHit *)D_L01_001EAA00_3A8)->moby);
            if (p != 0 && (p->unk_3C & 8))
                ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->on_no_walk_moby = 1;
        }
        if (((CollisionHit *)D_L01_001EAA00_3A8)->surface > 0) {
            *(vu0_q *)&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_point = *(vu0_q *)&((CollisionHit *)D_L01_001EAA00_3A8)->pos;
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_z = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z;
            if (level_custom_gravity_us)
                ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_z = gravity_height_at(&((CollisionHit *)D_L01_001EAA00_3A8)->pos);
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_clearance = vec_distance_us(&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->pos, &((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_point);
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_moby = ((CollisionHit *)D_L01_001EAA00_3A8)->moby;
            func_0012FE98(&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_normal, &((CollisionHit *)D_L01_001EAA00_3A8)->normal);
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_slope = hero_frame_angle_from_up(&((CollisionHit *)D_L01_001EAA00_3A8)->normal);
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->downhill_yaw = fast_atan2_us(((CollisionHit *)D_L01_001EAA00_3A8)->normal.x, ((CollisionHit *)D_L01_001EAA00_3A8)->normal.y);
            vec_sub_ba(&tmp20, &((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_point, &((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->pos);
            if (vec3_dot_us(&tmp20, &((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_normal) > 0.0f)
                ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_clearance = -((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_clearance;
            if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_clearance < 0.02f) {
                ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->frames_off_any = 0;
                if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_slope <= 0.87266463f || ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->gravity_mode != 0) {
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->air_frames = 0;
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->last_landed_moby = ((CollisionHit *)D_L01_001EAA00_3A8)->moby;
                }
            }
        }
    }
after_hit:
    if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->pos.z > ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->water_height)
        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->in_water_frames = 0;
    if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->air_frames != 0) {
        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_frames = 0;
    } else {
        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_frames++;
        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->last_ground = ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_point;
        if (!hero_was_in_state_within(0x38, 120))
            ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->sink_jump_count = 0;
    }
    qzero(&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down);
    switch (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->gravity_mode) {
    case 0:
        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down.z = -1.0f;
        break;
    case 1:
        if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->gravity_dir_override.w != 0.0f) {
            approach_float_us(&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->gravity_dir_override.w, 0.0f, 1.0f);
            *(vu0_q *)&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down = *(vu0_q *)&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->gravity_dir_override;
            vec_scale_us((HeroGroundProbeVec4_3A8 *)&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_normal, (HeroGroundProbeVec4_3A8 *)&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down, -1.0f);
        } else {
            *(vu0_q *)&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down = *(vu0_q *)&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_normal;
            vec_scale_us((HeroGroundProbeVec4_3A8 *)&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down, (HeroGroundProbeVec4_3A8 *)&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down, -1.0f);
        }
        break;
    case 2:
        {
            f32 s = (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->gravity_point.w > 0.0f) ? 1.0f : -1.0f;
            vec_sub_ba_004EF840(&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down, &((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->gravity_point, &((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->pos);
            vec_set_length_us(&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down, &((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->down, s);
        }
        break;
    }
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_pitch = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_roll = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_330[0] = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_330[1] = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_328[0] = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_328[1] = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_320[0] = 0.0f;
    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_320[1] = 0.0f;
    if (((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_clearance < 0.25f) {
        s32 stype = ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->stype;
        if (stype == 0 || stype == 12 || stype == 9 || stype == 7 || (stype == 4 && ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->landed_frames != 0) || stype == 1) {
            s32 i;
            hero_local_tilt_angles(&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_normal, (f32 *)&tmp20);
            if (tmp20.y > -0.7853981852531433f && tmp20.y < 0.7853981852531433f)
                ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_pitch = tmp20.y;
            if (tmp20.x > -0.7853981852531433f && tmp20.x < 0.7853981852531433f)
                ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_roll = tmp20.x;
            for (i = 0; i < 2; i++) {
                f32 yaw = 1.5707963705062866f;
                if (i == 1) yaw = -yaw;
                hero_point_in_front(&probeA, 0.2f, yaw, 0.45f, 1);
                hero_point_in_front(&probeB, 0.2f, yaw, -0.45f, 1);
                if (coll_line_us(&probeA, &probeB, 0x22, ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->moby, 0)) {
                    if (level_custom_gravity_us)
                        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_320[i] = gravity_height_at(&((CollisionHit *)D_L01_001EAA00_3A8)->pos) - gravity_height_at(&((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_point);
                    else
                        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_320[i] = ((CollisionHit *)D_L01_001EAA00_3A8)->pos.z - ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_z;
                    if (fabs_asm(((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_320[i]) > 0.4f)
                        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_320[i] = 0.0f;
                    func_0012FE98(&norm60, &((CollisionHit *)D_L01_001EAA00_3A8)->normal);
                    hero_local_tilt_angles(&norm60, (f32 *)&ang50);
                    if (ang50.y > -0.7853981852531433f && ang50.y < 0.7853981852531433f)
                        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_328[i] = ang50.y;
                    if (ang50.x > -0.7853981852531433f && ang50.x < 0.7853981852531433f)
                        ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_330[i] = ang50.x;
                } else {
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_320[i] = 0.0f;
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_328[i] = ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_pitch;
                    ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->unk_330[i] = ((HeroGroundProbeHero *)&(*(struct HeroGroundProbeHero *)&hero_us))->ground_roll;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004EBA68 */
