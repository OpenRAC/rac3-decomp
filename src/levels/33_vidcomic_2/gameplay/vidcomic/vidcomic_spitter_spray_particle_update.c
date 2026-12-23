#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_0034EE00 */
/* Caller aliases distinguish NTSC-U objects from other callers' same-name data. */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} VidcomicSpitterSprayParticle;

typedef struct {
    u8 *owner;
    s32 w4;
    s16 lifetime;
    u16 flags;
    u8 b0C;
    u8 pad0D;
    u16 hE;
    f32 velocity_x;
    f32 velocity_z;
    s32 start_color;
    s32 w1C;
} VidcomicSpitterSprayData;

extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_color_between(s32, s32);
extern f32 lerp(f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void color_unpack_floats(void *, s32);
extern void color_pack_dithered(void *, void *);
extern void vidcomic_ball_damage(void *, void *, s32, s32, void *, s32, f32, f32);
extern f32 progress_ease_in(s32, s32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 vidcomic_spitter_spray_roll_rate;
__asm__(".extern D_L33_001DD688, 4");
extern f32 vidcomic_spitter_spray_end_size_min;
__asm__(".extern D_L33_001DD690, 4");
extern f32 vidcomic_spitter_spray_end_size_max;
__asm__(".extern D_L33_001DD68C, 4");
extern f32 vidcomic_spitter_spray_spread_angle;
__asm__(".extern D_L33_001DD6AC, 4");
extern f32 D_L33_001DD6BC_0034EE00;
__asm__(".extern D_L33_001DD6BC_0034EE00, 4");
extern f32 vidcomic_spitter_spray_speed_max;
__asm__(".extern D_L33_001DD6B8, 4");
extern f32 vidcomic_spitter_spray_spawn_radius;
__asm__(".extern D_L33_001DD6A4, 4");
extern f32 D_L33_001DD6C0_0034EE00;
__asm__(".extern D_L33_001DD6C0_0034EE00, 4");
extern f32 vidcomic_spitter_yaw_facing_neg_x;
__asm__(".extern D_L33_001DD580, 4");
extern f32 vidcomic_spitter_yaw_facing_pos_x;
__asm__(".extern D_L33_001DD584, 4");
extern s32 D_L33_001DD660_0034EE00[2];
__asm__(".extern D_L33_001DD660_0034EE00, 8");
extern s32 D_L33_001DD670_0034EE00[2];
__asm__(".extern D_L33_001DD670_0034EE00, 8");
extern s32 D_L33_001DD640_0034EE00[2];
__asm__(".extern D_L33_001DD640_0034EE00, 8");
extern s32 D_L33_001DD650_0034EE00[2];
__asm__(".extern D_L33_001DD650_0034EE00, 8");
extern f32 vidcomic_spitter_spray_extra_distance;
__asm__(".extern D_L33_001DD598, 4");
extern f32 D_L33_001DD5E0_0034EE00;
__asm__(".extern D_L33_001DD5E0_0034EE00, 4");
extern f32 D_L33_001DD5E4_0034EE00;
__asm__(".extern D_L33_001DD5E4_0034EE00, 16");
extern f32 D_L33_001DD5E8_0034EE00;
__asm__(".extern D_L33_001DD5E8_0034EE00, 16");
extern s32 vidcomic_spitter_spray_damage_min_alpha;
__asm__(".extern D_L33_001DD634, 4");
extern f32 vidcomic_spitter_spray_damage_radius;
__asm__(".extern D_L33_001DD70C, 4");
extern f32 vidcomic_spitter_spray_start_size;
__asm__(".extern D_L33_001DD694, 4");
typedef struct {
    u8 pad0[0x18];
    s32 w18;
    u8 pad1C[8];
    f32 f24;
} VidcomicSpitterCollResult;

extern VidcomicSpitterCollResult vidcomic_spitter_coll_result;

/* Particle update for a jet of damaging droplets: on the first frame launches from the owner's
   joint 1 in a random direction within a narrow spread, then flies, deflects off what it hits,
   damages the hero while still bright enough, and animates color, size and roll. */
void vidcomic_spitter_spray_particle_update(u8 *particle, u8 *particle_data) {
    VidcomicSpitterSprayParticle *droplet = (VidcomicSpitterSprayParticle *)particle;
    VidcomicSpitterSprayData *data = (VidcomicSpitterSprayData *)particle_data;
    vu0_v4 next_position;
    vu0_v4 offset;
    vu0_v4 motion;
    u8 *owner;
    u8 *pvars;
    s32 active;
    f32 base_roll;
    f32 roll_range;
    f32 end_size;

    if (data == 0) return;
    owner = data->owner;
    pvars = *(u8 **)(owner + 0x68);
    active = data->w4;
    if (owner == 0) return;
    if (active == 0) return;

    base_roll = (f32)(data->hE & 0xFF);
    roll_range = vidcomic_spitter_spray_roll_rate * (f32)data->lifetime * (f32)(data->hE >> 8) * 0.00390625f;
    end_size = lerp(vidcomic_spitter_spray_end_size_min, vidcomic_spitter_spray_end_size_max, (f32)data->b0C * 0.00390625f);

    if (data->flags & 1) {
        f32 spread_angle;
        f32 speed;
        f32 slot_angle;

        spread_angle = angle_add(*(f32 *)(pvars + 0xA0), rand_range(-vidcomic_spitter_spray_spread_angle, vidcomic_spitter_spray_spread_angle));
        speed = rand_range(D_L33_001DD6BC_0034EE00, vidcomic_spitter_spray_speed_max);
        slot_angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        moby_point_position(owner, 1, &droplet->pos);
        offset.x = fast_cos(slot_angle) * vidcomic_spitter_spray_spawn_radius;
        offset.z = fast_sin(slot_angle) * vidcomic_spitter_spray_spawn_radius;
        offset.y = 0.0f;
        vec_add_ab(&droplet->pos, &droplet->pos, &offset);
        droplet->pos.y += D_L33_001DD6C0_0034EE00;
        data->velocity_x = speed * fast_cos(spread_angle);
        if (fabs_asm(angle_sub(vidcomic_spitter_yaw_facing_neg_x, *(f32 *)(owner + 0xF8))) < fabs_asm(angle_sub(vidcomic_spitter_yaw_facing_pos_x, *(f32 *)(owner + 0xF8)))) {
            data->velocity_x = -data->velocity_x;
        }
        data->velocity_z = speed * fast_sin(spread_angle);
        data->start_color = rand_color_between(D_L33_001DD670_0034EE00[*(s32 *)(pvars + 0xA4)], D_L33_001DD660_0034EE00[*(s32 *)(pvars + 0xA4)]);
        *(s32 *)((u8 *)data + 0x1C) = rand_color_between(D_L33_001DD650_0034EE00[*(s32 *)(pvars + 0xA4)], D_L33_001DD640_0034EE00[*(s32 *)(pvars + 0xA4)]);
        droplet->frames_left = data->lifetime = data->lifetime + (s32)(vidcomic_spitter_spray_extra_distance / speed);
    }

    *(u128_t *)&next_position = *(u128_t *)&droplet->pos;
    next_position.x += data->velocity_x;
    next_position.z += data->velocity_z;
    if (coll_line(&droplet->pos, &next_position, 1, owner, 0) != 0 && vidcomic_spitter_coll_result.w18 != 0) {
        f32 z = next_position.z;
        f32 deflect = data->velocity_x * 0.74f;

        next_position.x = droplet->pos.x + deflect;
        next_position.z = (droplet->pos.y <= vidcomic_spitter_coll_result.f24) ? z - deflect : z + deflect;
        color_unpack_floats(&offset, data->w1C);
        offset.x += D_L33_001DD5E0_0034EE00;
        offset.y += D_L33_001DD5E4_0034EE00;
        offset.z += D_L33_001DD5E8_0034EE00;
        color_pack_dithered(&data->w1C, &offset);
        vec_sub_ab(&motion, &next_position, &droplet->pos);
        if (vidcomic_spitter_spray_damage_min_alpha < ((u8 *)droplet)[7]) {
            vidcomic_ball_damage(data->owner, &motion, 1, -1, &droplet->pos, 0, (f32)pvars[0x24], vidcomic_spitter_spray_damage_radius);
        }
    }
    *(u128_t *)&droplet->pos = *(u128_t *)&next_position;
    droplet->size = lerp(vidcomic_spitter_spray_start_size, end_size, progress_ease_in(droplet->frames_left, data->lifetime, 0.0f));
    droplet->color = colour_lerp(data->start_color, data->w1C, progress_ease_in(droplet->frames_left, data->lifetime, 0.0f));
    droplet->roll = (s32)lerp(base_roll, base_roll + roll_range, progress_ease_in(droplet->frames_left, data->lifetime, 0.0f)) % 256;
}
/* localdecomp:end func_L33_0034EE00 */

/* localdecomp:start func_L33_0034F250 */
/* Caller aliases distinguish NTSC-U objects from other callers' same-name data. */
#include "vu0.h"
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} VidcomicSpitterChargeParticle;

typedef struct {
    u8 *owner;
    s32 w4;
    s16 lifetime;
    u16 flags;
    u8 padC[2];
    u16 hE;
    u8 pad10[8];
    f32 velocity_x;
    f32 velocity_z;
} VidcomicSpitterChargeData;

extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern void moby_point_position(void *, s32, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_color_between(s32, s32);
extern f32 lerp(f32, f32, f32);
extern void color_unpack_floats(void *, s32);
extern void color_pack_dithered(void *, void *);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 vidcomic_spitter_charge_speed_min;
__asm__(".extern D_L33_001DD704, 4");
extern f32 vidcomic_spitter_charge_speed_max;
__asm__(".extern D_L33_001DD700, 4");
extern f32 vidcomic_spitter_charge_spawn_radius;
__asm__(".extern D_L33_001DD6F8, 4");
extern s32 D_L33_001DD6C4_0034F250;
__asm__(".extern D_L33_001DD6C4_0034F250, 4");
extern s32 vidcomic_spitter_charge_color_b;
__asm__(".extern D_L33_001DD6C8, 4");
extern s32 vidcomic_spitter_default_charge_frames;
__asm__(".extern D_L33_001DD760, 4");
extern f32 D_L33_001DD6E8_0034F250;
__asm__(".extern D_L33_001DD6E8_0034F250, 4");
extern f32 vidcomic_spitter_charge_size_max;
__asm__(".extern D_L33_001DD6EC, 4");
extern f32 vidcomic_spitter_charge_z_accel;
__asm__(".extern D_L33_001DD6D4, 4");
extern f32 vidcomic_spitter_charge_shrink;
__asm__(".extern D_L33_001DD708, 4");
extern f32 D_L33_001DD6D0;
__asm__(".extern D_L33_001DD6D0, 4");
extern f32 D_L33_001DD6CC;
__asm__(".extern D_L33_001DD6CC, 4");
extern f32 vidcomic_spitter_charge_roll_rate;
__asm__(".extern D_L33_001DD6E4, 4");

/* Particle update for the spitter's charge-up effect (probably): starts on a small ring round
   joint 1, drifts with acceleration along z while shrinking and fading, and rolls. */
void vidcomic_spitter_charge_particle_update(u8 *particle, u8 *particle_data) {
    VidcomicSpitterChargeParticle *spark = (VidcomicSpitterChargeParticle *)particle;
    VidcomicSpitterChargeData *data = (VidcomicSpitterChargeData *)particle_data;
    vu0_v4 color;
    vu0_v4 offset;
    u8 *owner;
    u8 *pvars;
    s32 n;
    s32 active;
    s32 n2;

    if (data == 0) return;
    owner = data->owner;
    pvars = *(u8 **)(owner + 0x68);
    active = data->w4;
    if (owner == 0) return;
    if (active == 0) return;

    if (data->flags & 1) {
        f32 heading;
        f32 slot_angle;
        f32 speed;

        heading = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        speed = rand_range(vidcomic_spitter_charge_speed_min, vidcomic_spitter_charge_speed_max);
        slot_angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        moby_point_position(owner, 1, &spark->pos);
        offset.x = fast_cos(slot_angle) * vidcomic_spitter_charge_spawn_radius;
        offset.z = fast_sin(slot_angle) * vidcomic_spitter_charge_spawn_radius;
        offset.y = 0.0f;
        vec_add_ab(&spark->pos, &spark->pos, &offset);
        data->velocity_x = speed * fast_cos(heading);
        data->velocity_z = speed * fast_sin(heading);
        spark->color = rand_color_between(D_L33_001DD6C4_0034F250, vidcomic_spitter_charge_color_b);
        spark->size = lerp(D_L33_001DD6E8_0034F250, vidcomic_spitter_charge_size_max, (f32)*(s32 *)(pvars + 0xA8) / (f32)vidcomic_spitter_default_charge_frames);
    }

    spark->pos.x += data->velocity_x;
    data->velocity_z += vidcomic_spitter_charge_z_accel;
    spark->pos.z += data->velocity_z;
    n = spark->frames_left;
    spark->size *= 1.0f - vidcomic_spitter_charge_shrink * (1.0f - (f32)n / (f32)(n + 1));
    color_unpack_floats(&color, spark->color);
    n2 = spark->frames_left;
    color.x *= D_L33_001DD6D0;
    color.y *= D_L33_001DD6CC;
    color.w *= (f32)n2 / (f32)(n2 + 1);
    color_pack_dithered(&spark->color, &color);
    {
        f32 base_roll = (f32)(data->hE & 0xFF);
        f32 roll_rate = (f32)(data->hE >> 8);
        f32 roll_range = vidcomic_spitter_charge_roll_rate * (f32)data->lifetime * roll_rate * 0.00390625f;
        spark->roll = (s32)lerp(base_roll, base_roll + roll_range, progress_ease_in(spark->frames_left, data->lifetime, 0.0f)) % 256;
    }
}
/* localdecomp:end func_L33_0034F250 */
