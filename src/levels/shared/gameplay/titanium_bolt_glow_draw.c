#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

typedef struct {
    u8 pad0[0x18];
    f32 base_z;
    u8 pad1[0x60 - 0x1C];
    f32 spin_z;
    f32 spin_y;
    f32 spin_x;
} TitaniumBoltGlowDrawTitaniumBoltSpinVars;

typedef union {
    vu0_q whole;
    float f[4];
} Vec;

/* localdecomp:start func_L02_00326430 */
extern void titanium_bolt_spawn_sparkles(struct Moby *a0);
extern float titanium_bolt_scale;
extern float titanium_bolt_hover_height;
extern float titanium_bolt_bob_amplitude;
extern float titanium_bolt_bob_speed;
extern int titanium_bolt_sparkle_odds;
__asm__(".extern D_L02_001DC8F0, 4");
__asm__(".extern D_L02_001DC8F4, 4");
__asm__(".extern D_L02_001DC8F8, 4");
__asm__(".extern D_L02_001DC908, 4");
__asm__(".extern D_L02_001DC91C, 4");
extern float fast_sin(float);
extern float angle_add(float, float);
extern int rand_below(int);
extern void titanium_bolt_glow_draw(struct Moby *);

/* Animates the bolt for one frame: scales it from its class, and in state 1 bobs it up and down
   and spins it. It then draws the glow and now and then spawns sparkles. */
void titanium_bolt_animate(struct Moby *moby)
{
    TitaniumBoltGlowDrawTitaniumBoltSpinVars *pvars = moby->pvar;
    float wave;
    moby->scale = ((TitaniumBoltClass *)moby->pclass)->unk_24 * titanium_bolt_scale;
    if (moby->state == 1) {
        wave = fast_sin(moby->rotation.w);
        moby->position.z = pvars->base_z + titanium_bolt_hover_height + titanium_bolt_bob_amplitude * wave;
        moby->rotation.x = angle_add(moby->rotation.x, pvars->spin_x);
        moby->rotation.y = angle_add(moby->rotation.y, pvars->spin_y);
        moby->rotation.z = angle_add(moby->rotation.z, pvars->spin_z);
        moby->rotation.w = angle_add(moby->rotation.w, titanium_bolt_bob_speed * 0.017453292f * 0.020000001f);
    }
    titanium_bolt_glow_draw(moby);
    if (rand_below(titanium_bolt_sparkle_odds) == 0)
        titanium_bolt_spawn_sparkles(moby);
}
/* localdecomp:end func_L02_00326430 */

/* localdecomp:start func_L02_00326520 */
/* Sets up the four glow layers of the bolt in its pvars: a random rotation, a rotation speed, a
   staggered pulse timer and a size for each. */
void titanium_bolt_glow_init(struct Moby *moby) {
    struct TitaniumBoltGlowVars *pvars = moby->pvar;
    float *rotation;
    int *pulse_timer;
    int timer_start;
    int i;
    int divisor;

    i = 3;
    rotation = (float *)&pvars->unk_00[32];
    do {
        for (; i >= 0; i--) {
            *rotation++ = (float)rand_below(0xFF);
        }
    } while (0);
    pvars->unk_30 = -1.0f;
    pvars->unk_34 = -2.25f;
    pvars->unk_38 = 1.25f;
    pvars->unk_3C = 2.5f;
    divisor = 6;
    pulse_timer = (int *)pvars->unk_40;
    timer_start = 0x13D;
    i = 3;
    for (; i >= 0; i--) {
        *pulse_timer++ = timer_start / divisor;
        timer_start += 0x140;
    }
    pvars->unk_50 = 2.5f;
    pvars->unk_54 = 3.0f;
    pvars->unk_58 = 3.0f;
    pvars->unk_5C = 2.5f;
}
/* localdecomp:end func_L02_00326520 */

/* localdecomp:start func_L02_00326600 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ f32 rotation[4];
    /* 0x30 */ f32 rotation_speed[4];
    /* 0x40 */ s32 pulse_timer[4];
    /* 0x50 */ f32 size[4];
} TitaniumBoltGlowVars;

extern vu0_v4 camera_position;
extern s32 titanium_bolt_glow_colour_a;
__asm__(".extern D_L02_001DC90C, 4");
extern s32 titanium_bolt_glow_colour_b;
__asm__(".extern D_L02_001DC910, 4");
extern s32 titanium_bolt_glow_blend_flag;
__asm__(".extern D_L02_001DC914, 4");
extern s32 titanium_bolt_glow_texture;
__asm__(".extern D_L02_001DC918, 4");
extern void vec_scale(void *, void *, float);
extern void moby_point_position(void *, int, void *);
extern float moby_anim_frame_number(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick(void *);
extern s32 colour_lerp(s32, s32, f32);
extern void particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Draws the bolt's four glow sprites on a line pointing away from the camera, turning each one
   and pulsing its color between two values. Outside state 1 the glow shrinks as the moby's
   animation advances. */
void titanium_bolt_glow_draw(struct Moby *moby) {
    vu0_v4 glow_pos;
    vu0_v4 center;
    vu0_v4 glow_step;
    TitaniumBoltGlowVars *pvars;
    f32 size_scale;
    s32 i;

    size_scale = 1.0f;
    pvars = moby->pvar;
    if (moby->state == 1) {
        vec_scale(&center, moby, 0.0009765625f);
    } else {
        moby_point_position(moby, 0, &center);
        size_scale = (160.0f - moby_anim_frame_number(moby)) / 160.0f * 5.0f;
        if (1.0f < size_scale) {
            size_scale = 1.0f;
        }
    }
    vec_sub_ba(&glow_pos, &camera_position, &center);
    vec_set_length(&glow_pos, &glow_pos, -0.3f);
    vec_set_length(&glow_step, &glow_pos, 0.1f);
    vec_add_ab(&glow_pos, &glow_pos, &center);
    for (i = 0; i < 4; i++) {
        pvars->rotation[i] = pvars->rotation[i] + pvars->rotation_speed[i];
        if (pvars->rotation[i] >= 255.0f) {
            pvars->rotation[i] = pvars->rotation[i] - 255.0f;
        } else if (pvars->rotation[i] <= 0.0f) {
            pvars->rotation[i] = pvars->rotation[i] + 255.0f;
        }
        if (timer_tick(&pvars->pulse_timer[i]) != 0) {
            pvars->pulse_timer[i] = 0xD4;
        }
        particle_spawn_still(&glow_pos, colour_lerp(titanium_bolt_glow_colour_a, titanium_bolt_glow_colour_b, fabs_asm(0.5f - (f32)(0xD4 - pvars->pulse_timer[i]) / 212.0f)),
                          (s32)pvars->rotation[i] & 0xFF, titanium_bolt_glow_texture, titanium_bolt_glow_blend_flag, 2, 0, 0, pvars->size[i] * size_scale);
        vec_add_ab(&glow_pos, &glow_pos, &glow_step);
    }
}
/* localdecomp:end func_L02_00326600 */

/* localdecomp:start func_L02_00326878 */
#include "vu0.h"

extern float angle_sub(float, float);
extern float fast_cos(float);
extern void vec3_lerp(void *, void *, void *, float);
extern void camera_scripted_set_position(int, void *), camera_scripted_set_angles(int, void *);

extern struct Hero hero;
extern char *cuboids __attribute__((section(".sdata")));

/* Places the scripted camera for the collection sequence. With two cuboids set in the pvars it
   interpolates between them as the animation plays; otherwise it looks back at the hero from 5
   units away, swinging slightly. */
void titanium_bolt_camera_update(struct Moby *moby)
{
    struct Moby *object = moby;
    int *pvars = object->pvar;
    Vec position, rotation, start_angles, end_angles;
    float progress, heading, frame;
    if (object->prev_seq == 1)
        frame = moby_anim_frame_number(object);
    else
        frame = 170.0f;
    progress = frame / 170.0f;
    if (pvars[1] == -1 || pvars[2] == -1) {
        heading = angle_add(progress * 0.6981316804885864f - 0.3490658402442932f, hero.rot.z);
        position.f[0] = fast_cos(heading) * 5.0f;
        position.f[1] = fast_sin(heading) * 5.0f;
        position.f[2] = 0;
        vec_add_ab(&position, &position, &hero.pos);
        position.f[2] += 1.0f;
        qzero(&rotation);
        rotation.f[2] = angle_add(heading, 3.141590118408203125f);
        rotation.f[1] = progress * -0.17000000178813934326f;
    } else {
        vec3_lerp(&position, cuboids + pvars[1] * 0x80 + 0x30, cuboids + pvars[2] * 0x80 + 0x30, progress);
        start_angles.whole = ((Vec *)(cuboids + pvars[1] * 0x80 + 0x70))->whole;
        end_angles.whole = ((Vec *)(cuboids + pvars[2] * 0x80 + 0x70))->whole;
        rotation.f[2] = angle_add(angle_sub(end_angles.f[2], start_angles.f[2]) * progress, start_angles.f[2]);
        rotation.f[1] = angle_add(angle_sub(end_angles.f[1], start_angles.f[1]) * progress, start_angles.f[1]);
        rotation.f[0] = angle_add(angle_sub(end_angles.f[0], start_angles.f[0]) * progress, start_angles.f[0]);
    }
    camera_scripted_set_position(0, &position);
    camera_scripted_set_angles(0, &rotation);
}
/* localdecomp:end func_L02_00326878 */

/* localdecomp:start func_L02_00326A80 */
#include "vu0.h"
extern void vec_random_direction_length(void *, float, float);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern float D_001A4CC8 __attribute__((section(".data")));
extern float titanium_bolt_sparkle_speed_min;
extern float titanium_bolt_sparkle_speed_max;
extern float titanium_bolt_sparkle_jitter_min;
extern float titanium_bolt_sparkle_jitter_max;
extern int titanium_bolt_sparkle_life;
extern int titanium_bolt_first_sparkle_colour;
extern int titanium_bolt_extra_sparkle_colour;
extern float titanium_bolt_first_sparkle_size;
extern float titanium_bolt_extra_sparkle_size;
__asm__(".extern D_L02_001DC924, 4");
__asm__(".extern D_L02_001DC928, 4");
__asm__(".extern D_L02_001DC92C, 4");
__asm__(".extern D_L02_001DC930, 4");
__asm__(".extern D_L02_001DC934, 4");
__asm__(".extern D_L02_001DC938, 4");
__asm__(".extern D_L02_001DC93C, 4");
__asm__(".extern D_L02_001DC940, 4");
__asm__(".extern D_L02_001DC944, 4");

/* Spawns four sparkle particles at the bolt: one with a random velocity and three more that each
   add some jitter to it. Outside state 1 nothing spawns below the height in D_001A4CC8. */
void titanium_bolt_spawn_sparkles(struct Moby *moby)
{
    vu0_v4 center, velocity, jitter;
    int i;

    if (moby->state == 1) {
        vec_scale(&center, moby, 0.0009765625f);
    } else {
        moby_point_position(moby, 0, &center);
        if (center.z < D_001A4CC8) return;
    }

    vec_random_direction_length(&velocity, titanium_bolt_sparkle_speed_min * 0.020000001f, titanium_bolt_sparkle_speed_max * 0.020000001f);
    i = 2;
    particle_spawn_drift(&center, &velocity, titanium_bolt_first_sparkle_colour, titanium_bolt_first_sparkle_size, titanium_bolt_sparkle_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
    do {
        i--;
        vec_random_direction_length(&jitter, titanium_bolt_sparkle_jitter_min * 0.020000001f, titanium_bolt_sparkle_jitter_max * 0.020000001f);
        vec_add_ab(&velocity, &velocity, &jitter);
        particle_spawn_drift(&center, &velocity, titanium_bolt_extra_sparkle_colour, titanium_bolt_extra_sparkle_size, titanium_bolt_sparkle_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
    } while (i >= 0);
}
/* localdecomp:end func_L02_00326A80 */
