#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l30_001d6740.h"
#include "names/levels/single/d_l30_001dbba8.h"
#include "names/levels/single/d_l30_001dbbac.h"
#include "names/levels/single/d_l30_001dbcc0.h"
#include "names/levels/single/d_l30_001dbcc8.h"
#include "names/variants/levels/shared/hero/hero_change_state_vidcomic.h"

/* localdecomp:start func_L30_004CF4B0 */
/* `hero_change_state_vidcomic`: hero state entry, the vidcomic levels' copy (L30-L36, 7 places) (family C, docs/prep/FAMILIES.md; root
   `hero_change_state_aquatos`, src/levels/08_aquatos/L08_004DD0C0.c). Opus family C, 2026-11-08: the root's C with
   this level's data, callee names and jump-table order, corrected case by case against retail.
   Build needs, as the root: "-mvu0-use-vf0-vf2 ... @ps2as" on this file, its config/levels/divs_nops.txt
   row, include/vu0.h (vec_add_ab, qzero, fabs_asm) and the two .data core externs (docs/GLOBALS.md).
   The root's last fixes carry over (`hero_yaw_back` takes one argument; the 7-group's parameter-block
   order; the head's zero stores before f[0x135]; 0x11's 7.0 limit as a local).
   Corrected from retail: state 1's animation in a fresh local, 0xA7's f[0x135] = f[0x13c] = 0.028
   chain, 0xA2's f[0x128] = f[0x127] chain, 0x9D's switch on h[0x5EE] with its frame count an int (n = 2),
   and the store orders of 0x9D, 0xA3 and the 0x3E/0x4E clear.
*/
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));



typedef u128_t HeroVecQword;
typedef struct {
    char pad0[35];        /* 0   */
    unsigned char f35;    /* 35  */
    char pad36[8];        /* 36  */
    float f44;            /* 44  */
    unsigned char f48;    /* 48  */
    unsigned char f49;    /* 49  */
    unsigned short f50;   /* 50  */
    unsigned short f52;   /* 52  */
    char pad54[2];        /* 54  */
    long long f56;        /* 56  */
    char pad64[34];       /* 64  */
    unsigned char f98;    /* 98  */
    char pad99[21];       /* 99  */
    int f120;             /* 120 */
    unsigned short f124;  /* 124 */
    char pad126[26];      /* 126 */
    int f152;             /* 152 */
    char pad156[14];      /* 156 */
    short f170;           /* 170 */
} TrailMoby;

typedef struct {
    char pad0[256];       /* 0   */
    int a[4];             /* 256 */
    int b[4];             /* 272 */
    TrailMoby *c[4];            /* 288 */
    float d[4];           /* 304 */
    int pad320;           /* 320 */
    TrailMoby *src;             /* 324 */
    int count;            /* 328 */
} MobyTransformTrail;
extern char D_00189F30[];
extern s32 moby_play_sound(s32, s32, u8 *);
extern void fill_words(unsigned int *, unsigned int, int);
extern u8 hero_jump_sequence_by_frame[8];
extern u8 D_L30_001DBCE8[8];
extern s32 hero_attack_rows[][11];
extern s32 D_L22_001A9010;
extern s32 gravity_cylinder_mode;
extern f32 hero_state86_jump_height;
extern f32 hero_state86_jump_gravity;
extern f32 hero_anim_blend_curves[][25];
extern s32 hero_attack_rows[][11];
extern f32 func_00282C48(f32);
extern void spline_advance(s32, f32 *, s32 *, f32 *, s32, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void *damage_queue_get(void *, u32, s32);
extern void vec_clamp_length(float *, float);
extern s32 hero_sequence_passthrough(s32);
extern void hero_glance_reset(void);
extern u32 hero_item_moby_in_slot(s32);
extern s32 hero_hand_blocks_firing(void);
extern f32 hero_yaw_back(s32);
extern void hero_fire_stop(void);
extern s32 moby_is_wrench(u8 *);
extern void hero_scale_velocity(f32);
extern void hero_stop_motion(void);
extern void func_L01_004F4EF8(void);
extern void hero_eye_update(void);
extern f32 hero_frame_yaw(void *, int);
extern int hero_play_sound(int, int);
extern int hero_strafe_side(void);
extern void hero_queue_sequence(s32, s32);
extern f32 hero_frame_length_xy(char *);
extern void hero_set_up_component(HeroVecQword *, HeroVecQword *, float);
extern int rumble_start_id(unsigned int, int);
extern void hero_guise_end(void);
extern void initialize_moby_transform_history(void *, char *);
extern void moby_trail_add(MobyTransformTrail *, int, int, float);
extern void clear_moby_transform_history(void *);
extern int func_L00_0035F5A0(int, int, int);
extern void hero_change_to_idle_vidcomic(int);
extern void vec_scale(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_anim_blend(void *, int, int, int);
/* These calls use side effects only; their original scalar return contracts remain unqualified. */
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern void hero_damage(int);
extern void hero_footstep_sound(int, int, int, int);
extern void hero_sounds_stop(void);
extern void hero_water_splash(int, int, int);
extern void hero_fire_layers_resume(int, int);
extern void hero_stick_move_vidcomic(int, f32);
extern void hero_auto_aim(f32, f32, f32);
extern s32 ammo_get(s32);
extern int func_L01_00507268(void);
extern void hero_anim_set(int, int, f32);
extern void func_L00_0041E958(f32, f32, f32);
extern s32 hero_l30_idle_sequence(int);
extern s32 play_time_ticks;
extern s32 D_001A7B90;
extern u8 D_001D5464[8];
extern u8 *water_tiles;
extern s32 water_tile_count;
extern u32 level_current;
typedef struct { u16 count; u16 pad; u32 maximum; u32 levels; } Statistics;
extern Statistics usage_records[];
extern s32 hero_walk_start_keyframes[2];
extern f32 hero_anim_blend_curves[][25];
extern u8 D_L22_0025FD30[];
typedef struct { u8 pad0[8]; f32 f8; u8 padC[0x450 - 0xC]; s32 i450; } L19State_1B9900;
extern s32 hero_can_change_state(s32, s32);
extern void hero_state_history_push(void);
extern void rumble_stop_all(s32);
extern L19State_1B9900 camera_transform_vidcomic;



/* All resident fields below are views of the single player-state object. */
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero;
extern Hero hero;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern f32 hero_jump_height_override, hero_jump_height_max_override, D_L30_001DBB78, hero_state86_jump_height, hero_state86_jump_gravity;
__asm__(".extern D_L30_001DBB70, 4");
__asm__(".extern D_L30_001DBB74, 4");
__asm__(".extern D_L30_001DBB78, 4");
__asm__(".extern D_L30_001DBBA8, 4");
__asm__(".extern D_L30_001DBBAC, 4");
extern u8 hero_jump_sequence_by_frame[8];
__asm__(".extern D_L30_001DBCC8, 8");
extern u8 D_L30_001DBCE8[8];
__asm__(".extern D_L30_001DBCE8, 8");
extern s32 gravity_cylinder_mode;
__asm__(".extern D_L30_001D6740, 4");
extern u8 camera_setting __attribute__((section(".data")));
extern s32 display_is_50hz __attribute__((section(".data")));
extern u8 level_current_b[] __attribute__((section(".sdata")));
extern void pad_history_clear(s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 D_L30_001DDA64;
extern void ammo_use(s32, s32);
extern void whip_throw(void);
extern void wrench_throw(void);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern f32 D_L30_001DBCCC;
__asm__(".extern D_L30_001DBCCC, 4");
extern s32 hero_was_in_state_within(s32, s32);
extern u8 player_bolts[];
extern s32 vidcomic_armed_sequence(s32);
extern s32 hero_walk_start_keyframes[2];
__asm__(".extern D_L30_001DBCC0, 8");
extern s32 hero_low_health(void);
extern void fps_cam_init(void *, V4 *, f32, u8 *, f32);
extern void fps_cam_reset(void *, V4 *, f32, f32);


/* Changes the player's action, initializes its movement parameters and selects animation. */
s32 hero_change_state_vidcomic(s32 action, s32 animate) {
    f32 dir[4];
    f32 pos[4];
    u8 *ratchet_moby;
    u8 *damage_hurt, *damage_knock, *hit_44, *hit_45, *damage_launch;
    s32 old_state_step;
    u8 was_gliding;
    u8 footstep_set;
    s32 start_keyframe, combo_step, frame_index;
    f32 aim_angle;
    u32 combo_item_moby;
    u32 throw_item_moby;
    s32 combo_blend_frames;
    s32 throw_blend_frames;
    s32 second_blend_frames;
    s32 state_88_blend_frames;
    s32 blend_frames, splash_drops, run_blend_frames, walk_sequence, goal_sequence, selected_52;
    u32 idle_sequence, previous_sequence, goal_previous_sequence, jump_sequence, animation_43, animation_53;
    f32 frames;
    f32 knock_yaw;
    f32 heading_change, anim_frame, goal_anim_frame, value_37;
    u8 wasFlag;
    /* Hero words used throughout: i[0x971] is the state, i[0x973] its type, i[0x974] and
       i[0x975] the previous state and type; `animate` is 0 to change state without starting an
       animation. */
    if (!hero_can_change_state(action, animate)) return 0;
    ratchet_moby = hero.ptr[0x970];
    hero_state_history_push();
    old_state_step = hero.i[0x972];
    was_gliding = hero.b[0x25e8];
    wasFlag = hero.b[0x25e7];
    hero.i[0x971] = action;
    hero.i[0x972] = 0;
    if (hero.b[0x25e5] == 1) hero.b[0x25e5] = 0;
    hero.b[0x25ed] = 0;
    if (hero.b[0x25e4] == 0) {
        *(s32 *)(hero.ptr[0x970] + 0x9C) = 0;
        hero.b[0x25ee] = 0;
        hero.b[0x25e8] = 0;
        hero.b[0x25f3] = 0;
        hero.b[0x25f0] = 0;
        if (hero.i[0xd8]) hero.b[0x25e7] = 0;
        clear_moby_transform_history((void *)(hero.b + 0x1b90));
    }
    if (hero.h[0xfd] == 0) rumble_stop_all(0);
    if (hero.b[0x25e4] == 3 && (u32)(hero.i[0x971] - 0x51) >= 9 && (u32)(hero.i[0x971] - 0x66) >= 4 &&
        hero.i[0x971] != 0 && hero.i[0x971] != 1) { hero_guise_end(); hero.i[0x971] = action; }
    hero_fire_layers_resume(hero.i[0x974], hero.i[0x971]);
    hero.i[0x45a] = 0;
    switch (action) {
    case 0xaf:
        hero.b[0x25e4] = 0;
        goto finish;
    case 0x0:
        hero.i[0x973] = 0;
        hero.u[0xa03] = 0;
        if (hero.i[0x48a] == 0x27) hero_fire_stop();
        hero.b[0x2877] = 0;
        hero.i[0x460] = rand_int(0x2a, 0x53);
        hero_glance_reset();
        if (hero.b[0x25e4]) { hero_change_to_idle_vidcomic(0); return 1; }
        (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120));
        if (hero.b[0x1474] && vec_length_xy(hero.b + 0x160) > 0.010000001f) { hero_change_state_vidcomic(0x2e, 1); return 0; }
        if (hero.b[0x147c] && hero.h[0x1b6] == 0) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        hero.i[0x45a] = 0x68;
        if (!animate) goto finish;
        if (hero_l30_idle_sequence(0) == 0x4a) hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x68:
        hero.i[0x973] = 0;
        qzero(hero.b + 0x160);
        hero.u[0xa03] = 0;
        hero_scale_velocity(0.0f);
        hero.i[0x45a] = 0x68;
        if (!animate) goto finish;
        if (hero_l30_idle_sequence(0) == 0x4a) hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x3d:
        hero_anim_set(hero_l30_idle_sequence(0), 0, 7.0f);
        if (hero.ptr[0x681]) moby_anim_blend(hero.ptr[0x681], 0, 0, 7);
        goto finish;
    case 0x39:
        hero.i[0x973] = 20; (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120)); hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x40, 0, 10.0f); goto finish;
    case 0x82:
        hero_guise_end();
        hero.i[0x973] = 20; hero.u[0xa03] = 0; hero.i[0xa14] = 0; (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120));
        vec_clamp_length((f32 *)(hero.b + 0x160), 0.07000001f);
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 10.0f); goto finish;
    case 0xb1:
        hero.i[0x973] = 7; hero.u[0xa03] = 0;
        hero_stop_motion();
        func_L01_004F4EF8();
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 10.0f); goto finish;
    case 0x81:
        hero.i[0x973] = 20; hero.u[0xa03] = 0;
        hero.f[0x1cb] = hero.f[0xd4] - 0.37f; hero.i[0xa14] = 0;
        hero.f[0x1c9] = hero.f[0x46] * 0.2f;
        if (hero.f[0x1c9] < -0.14000002f) hero.f[0x1c9] = -0.14000002f;
        hero.b[0x25e8] = 1; hero.f[0x1c8] = hero.f[0x22] - hero.f[0x1cb]; hero.u[0x1cc] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x5b, 0, 9.0f); goto finish;
    case 0x50:
        hero.i[0x973] = 20; hero.uh[0xf8] = 10000; hero.u[0xa03] = 0;
        hero.f[0x1cb] = hero.f[0xd4] - 0.15f; hero.i[0xa14] = 0;
        hero.f[0x1c9] = hero.f[0x46] * 0.2f;
        if (hero.f[0x1c9] < -0.14000002f) hero.f[0x1c9] = -0.14000002f;
        hero.u[0x1cc] = 0; hero.f[0x1c8] = hero.f[0x22] - hero.f[0x1cb];
        if (!animate) goto finish;
        hero_anim_set(0x23, 0, 9.0f); goto finish;
    case 0x32: {
        s32 ticks;
        hero.i[0x973] = 17; hero.u[0xa03] = 11; hero.b[0x25e8] = 1; hero.u[0x26f] = 0;
        if (hero.i[0x975] == 0x12) { hero_play_sound(3, 0); hero.i[0x972] = 1; }
        else hero.i[0x26d] = 37;
        hero.i[0x45a] = 0x68; hero.u[0x268] = 0;
        ticks = 10;
        if (!animate) goto finish;
        hero_anim_set(0x36, 0, ticks); goto finish; }
    case 0x34: {
        s32 f;
        hero.i[0x973] = 17; hero.u[0xa03] = 11; hero.b[0x25e8] = 1; hero.i[0x26d] = 50;
        if (hero.i[0x975] == 0x12) { hero_play_sound(3, 0); hero.i[0x972] = 1; }
        hero.i[0x45a] = 0x68; hero.u[0x268] = 0;
        f = hero.i[0x974] == 0x32 ? 12 : 9;
        if (animate) hero_anim_set(0x38, 0, f);
        goto finish;
    }
    case 0x33:
        hero.i[0x973] = 17; hero.u[0xa03] = 11; hero.b[0x25e8] = 1;
        (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120)); hero.i[0x45a] = 0x68;
        blend_frames = hero.i[0x974] == 0x34 ? -2 : 29;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, (f32)blend_frames); goto finish;
    case 0x36:
        hero.i[0x973] = 18; hero.b[0x25e8] = 1; hero.u[0xa03] = 0; hero.uh[0x4e5] = 0;
        if (hero.i[0x975] == 0x11) {
            hero_water_splash(3, 10, 0);
            if (water_tiles) water_grid_disturb(water_tiles, water_tile_count, 0, hero.f[0x20], hero.f[0x21], 0.4f, 0.3f);
        } else if (hero.f[0x46] < -0.010000001f) {
            splash_drops = (s32)(fabs_asm(hero.f[0x46]) * 300.0f);
            if (splash_drops > 40) splash_drops = 40;
            hero_water_splash(3, splash_drops, 1);
            if (water_tiles) water_grid_disturb(water_tiles, water_tile_count, 0, hero.f[0x20], hero.f[0x21], 0.5f, -0.4f);
            hero.uh[0x4e5] = 62;
        }
        hero.f[0x1c9] = hero.f[0x46] * 0.37f; hero.i[0x1ca] = 0;
        if (hero.f[0x1c9] < -0.14000002f) hero.f[0x1c9] = -0.14000002f;
        hero.f[0x1cb] = hero.f[0xd4]; hero.u[0x1cc] = 0;
        hero.f[0x1c8] = (hero.f[0x22] - hero.f[0xd4]) - -0.12f;
        (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120)); hero.f[0x5a] = 0;
        vec_clamp_length((f32 *)(hero.b + 0x160), 0.11000001f);
        hero.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x35, 0, 18.0f); goto finish;
    case 0x77: case 0x78:
        hero.i[0x973] = 7; hero.u[0xa03] = 0;
        hero_scale_velocity(0.5f); hero.b[0x25e8] = 1; (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x110));
        damage_hurt = damage_queue_get(hero.ptr[0x970], 1, 0);
        if (damage_hurt) hero_damage((s32)(*(f32 *)(damage_hurt + 0x2C)));
        else hero_damage(1);
        hero.uh[0xee] = 64;
        if (animate) {
            if (hero.i[0x971] == 0x77) hero_anim_set(0x57, 3, -3.0f);
            else hero_anim_set(0x56, 3, -3.0f);
            *(f32 *)(hero.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero.i[0x304]][hero.i[0x305]++];
            goto finish;
        }
        goto finish;
    case 0x35:
        hero.i[0x973] = 18; hero.u[0xa03] = 0; hero.u[0x26f] = 0;
        hero.b[0x25e8] = 1; hero.i[0x1ca] = 37; hero.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x52, 0, 14.0f); goto finish;
    case 0x6c:
        hero.i[0x973] = 20; hero.b[0x25e8] = 1; hero.u[0xa03] = 0;
        if (hero.h[0x4e7] > 42 && usage_records[12].count < 0xFFFF) usage_records[12].count++;
        if (usage_records[12].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[12].maximum = (play_time_ticks * 5 + 2) / 6;
        usage_records[12].levels = (usage_records[12].levels | (1u << level_current)) | 0x80000000u;
        if (hero.i[0x274] > 2 && usage_records[29].count < 0xFFFF) usage_records[29].count++;
        if (usage_records[29].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[29].maximum = (play_time_ticks * 5 + 2) / 6;
        usage_records[29].levels = (usage_records[29].levels | (1u << level_current)) | 0x80000000u;
        (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x4f, 0, 8.0f); goto finish;
    case 0x84:
        hero.i[0x973] = 20; (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120)); hero.b[0x25e8] = 1; hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x64, 0, 8.0f); goto finish;
    case 0x1:
        hero.u[0xa03] = 4;
        hero.i[0x973] = 0;
        if (hero.b[0x25e4]) {
            vec_set_length(dir, hero.b + 0x20, hero.f[0x5b3]);
            vec_add_ab(dir, dir, hero.b + 0x80);
            fps_cam_init(hero.b + 0x1540, (V4 *)dir, hero.f[0x26], hero.ptr[0x970], 0.0f);
            fps_cam_reset(hero.b + 0x1540, (V4 *)dir, hero.f[0x26], 0.0f);
            hero_eye_update();
        }
        if (hero.b[0x25eb]) goto finish;
        {
            u32 stand_sequence = hero_l30_idle_sequence(1);
            if (hero.ptr[0x970][0x43] == stand_sequence || !animate) goto finish;
            hero_anim_set(stand_sequence, 0, 15.0f); goto finish;
        }
    case 0x2f:
        hero.i[0x973] = 8; (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x110)); hero.u[0xa03] = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 4.0f); hero.uh[0xf6] = 6;
        goto finish;
    case 0x2: case 0x2e: case 0x75:
        hero.i[0x973] = 1;
        hero.u[0xa03] = 0;
        if (hero.i[0x975] != 0x4 && hero.i[0x978] != 0x4) hero.f[0x6d] = hero_frame_length_xy((char *)(hero.b + 0x120));
        (*(u128_t *)(hero.b + 0x3d0) = *(u128_t *)(hero.b + 0x0));
        hero.u[0xfc] = 0;
        hero.f[0xfa] = hero.f[0x26];
        if (hero.f[0x6d] > 0.14000002f) hero.f[0x6d] = 0.14000002f;
        hero.b[0x3ef] = 0;
        hero_stick_move_vidcomic(0, 1.0f);
        heading_change = angle_between(hero.f[0x26], hero.f[0x68]);
        if (heading_change > 1.5707964f &&
            (hero.i[0x975] == 0x4 || hero.i[0x974] == 0x3 || hero.i[0x977] == 0x3)) hero.f[0x6d] = 0;
        hero.i[0x45a] = 0x68;
        if (hero.b[0x147c]) {
            if (hero.h[0x1b6] == 0 || hero.f[0xcf] < 0.3f) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        }
        if (hero.b[0x1474] || hero.i[0x971] == 0x2e) {
            if (hero.f[0x6d] > 0.15400001f) hero.f[0x6d] = 0.15400001f;
            hero.u[0x3e] = 0;
            vec_clamp_length((f32 *)(hero.b + 0xf0), 0.15400001f);
            hero.i[0x971] = 0x2e; hero.u[0xf9] = 0;
            if ((hero.h[0xa1a] || (hero.i[0x5ac] == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero.b[0x1436]) hero_anim_set(0x7b, 0, 7.0f);
            else hero_anim_set(0x32, 0, 7.0f);
            goto finish;
        }
        if (hero.b[0x25ea] || hero.i[0x971] == 0x75) {
            hero.i[0x971] = 0x75;
            hero_anim_set(!*(s32 *)(*(u8 **)(hero.ptr[0x970] + 0x24) + 0x188) ? 3 : 0x50, 0, 7.0f); goto finish;
        }
        hero.i[0x972] = 0;
        hero.b[0x3ec] = 0; hero.b[0x3ee] = 0;
        if (!animate) goto finish;
        run_blend_frames = 7;
        if (hero_low_health()) run_blend_frames = 10;
        if (hero.i[0x977] == 0x22 || hero.i[0x974] == 0x22) run_blend_frames = 12;
        if (hero.i[0x977] == 0x88 || hero.i[0x974] == 0x88) run_blend_frames = 12;
        if (hero.i[0x974] == 0x13) run_blend_frames = 11;
        if (hero.i[0x977] == 0x6 || hero.i[0x977] == 0x2c) run_blend_frames = 15;
        if (hero.i[0x978] == 0x4 && hero.b[0x46c] > 4) run_blend_frames = 11;
        hero_anim_set(hero.i[0x972] + 3, hero_walk_start_keyframes[hero.i[0x972]], (f32)run_blend_frames); goto finish;
    case 0x80: {
        s32 ticks;
        hero.i[0x973] = 28; hero.i[0x45a] = 0x68; (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x110)); hero.u[0xa03] = 0;
        hero.i[0x261] = 0;
        if (hero.i[0x49e] != 0x1d) { hero.i[0x98d] = hero.i[0x49e]; hero.i[0x97f] = 0x1d; }
        ticks = -2;
        if (!animate) goto finish;
        hero_anim_set(0x69, 0, ticks); goto finish; }
    case 0x66:
        hero.i[0x973] = 1; hero.u[0xa03] = 0; hero.f[0x6d] = vec_length_xy((hero.b + 0x120));
        hero.b[0x25ed] = 1;
        if (!hero.b[0x25e4]) hero_fire_stop();
        if (!animate) goto finish;
        if (hero.b[0x25e4] == 3) { hero_anim_set(5, 0, 7.0f); goto finish; }
        if (hero.b[0x25e4] == 1) { hero_anim_set(0x19, 0, 7.0f); goto finish; }
        if (hero.b[0x25e4] != 0) goto finish;
        hero_anim_set(hero.i[0x972] + 3, hero_walk_start_keyframes[hero.i[0x972]], 7.0f); goto finish;
    case 0x30:
        hero.i[0x973] = 16; hero.u[0xa03] = 3; hero.b[0x25e8] = 1;
        fill_words((unsigned int *)(hero.b + 0xb20), 0, 0x20);
        (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x110));
        if (!animate) goto finish;
        hero_anim_set(0x51, 0, 12.0f); goto finish;
    case 0x3:
        hero.i[0x973] = 1; hero.u[0xa03] = 0;
        (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120));
        if (hero.b[0x1474]) { hero_change_state_vidcomic(0x2e, 1); return 0; }
        if (hero.b[0x147c] && hero.h[0x1b6] == 0) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        if (func_L01_00507268()) return 0;
        if (hero_l30_idle_sequence(0) == 0x4a) {
            if (!animate) goto finish;
            if (hero_change_state_vidcomic(0x0, 0)) hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f);
            return 0;
        }
        if (!animate) goto finish;
        previous_sequence = ratchet_moby[0x42];
        {
            anim_frame = hero.f[0x306]; walk_sequence = 6;
            if (hero_sequence_passthrough(previous_sequence) == 4 && anim_frame > 3.0f && anim_frame < 16.0f) walk_sequence = 5;
            hero_anim_set(walk_sequence, 4, 7.0f);
            goto finish;
        }
    case 0x67:
        hero.i[0x973] = 1; hero.u[0xa03] = 0;
        hero.f[0x6d] = hero_frame_length_xy((char *)(hero.b + 0x120)); (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120));
        if (!animate) goto finish;
        goal_previous_sequence = ratchet_moby[0x42]; {
            goal_anim_frame = hero.f[0x306]; goal_sequence = 6;
            if (hero_sequence_passthrough(goal_previous_sequence) == 4 && goal_anim_frame > 3.0f && goal_anim_frame < 16.0f) goal_sequence = 5;
            hero_anim_set(goal_sequence, 4, 7.0f);
            goto finish;
        }
    case 0x4:
        hero.i[0x973] = 12; hero.u[0xa03] = 0;
        hero.f[0x6d] = vec_length_xy((hero.b + 0x120));
        if (hero.f[0x6d] > 0.14000002f) hero.f[0x6d] = 0.14000002f;
        if (hero.b[0x147c] && hero.h[0x1b6] == 0) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        hero.i[0x45a] = 0x68;
        (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120));
        vec_clamp_length((float *)(hero.b + 0x160), 0.14000002f);
        if (hero.f[0x5e] > 0.07000001f) hero_play_sound(9, 0);
        if (animate) {
            if (hero.ptr[0x970][0x42] == hero_l30_idle_sequence(0)) hero_anim_set(13, 2, 7.0f);
            else hero_anim_set(13, 2, 12.0f);
            hero_queue_sequence(3, 18);
        }
        goto finish;
    case 0x8f:
        hero.i[0x973] = 33; hero.u[0xa03] = 0;
        
        hero.f[0x68] = fast_atan2(*(f32 *)(hero.ptr[0x2a4] + 0x10) - hero.f[0x20],
                                    *(f32 *)(hero.ptr[0x2a4] + 0x14) - hero.f[0x21]);
        hero.u[0x2a7] = 0; { if (animate) { hero_anim_set(0x2a, 2, 4.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x90:
        hero.i[0x973] = 33; hero.b[0x25ed] = 1; hero.u[0xa03] = 0;
        goto finish;
    case 0x23:
        hero.i[0x973] = 13; hero.u[0xa03] = 7;
        
        hero.f[0x68] = fast_atan2(*(f32 *)(hero.ptr[0x289] + 0x10) - hero.f[0x20],
                                    *(f32 *)(hero.ptr[0x289] + 0x14) - hero.f[0x21]);
        if (hero.i[0x974] == 0x28) (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0xf0));
        { if (animate) { hero_anim_set(0x2a, 2, 4.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x24:
        hero.i[0x973] = 13;
        hero.u[0xa03] = 7;
        hero.i[0x288] = 0;
        hero.i[0x28d] = 0;
        hero.b[0x25ed] = 1;
        if (!animate) goto finish;
        hero_anim_set(0x2b, 0, 8.0f); goto finish;
    case 0x25:
        hero.i[0x973] = 13; hero.u[0xa03] = 7; hero.b[0x25ed] = 1; hero.i[0x288] = 0; hero.i[0x28d] = 0;
        hero.f[0x28f] = vec_distance(hero.b + 0x80, hero.ptr[0x289] + 0x10);
        if (!animate) goto finish;
        hero_anim_set(0x2b, 1, 4.0f); goto finish;
    case 0x2b: {
        u8 *target_moby = hero.ptr[0x294], *target_pvars; f32 t;
        hero.u[0x29a] = 0; hero.i[0x973] = 14; hero.u[0xa03] = 7; hero.ptr[0x295] = target_moby; hero.uh[0x52e] = 0;
        hero.uh[0x53e] = 0; hero.uh[0x53f] = 1; hero.b[0x25ed] = 1; hero.u[0x29d] = 0; hero.u[0x29e] = 0;
        target_pvars = *(u8 **)(target_moby + 0x68);
        hero.f[0x298] = *(f32 *)(target_pvars + 4);
        if (*(f32 *)(target_pvars + 0x10) == hero.f[0x29a]) *(f32 *)(target_pvars + 0x14) = *(f32 *)(target_pvars + 0xc); else *(f32 *)(target_pvars + 0x14) = *(f32 *)(target_pvars + 0x10);
        hero.f[0x2a1] = 0.036000002f; hero.f[0x2a2] = 0.47520003f; qzero(hero.b + 0xa0); hero.f[0x2a3] = 0.22000001f;
        hero.uh[0x103] = 0x21;
        if (*(f32 *)(target_pvars + 0x24) != 0.0f) hero.f[0x2a1] = *(f32 *)(target_pvars + 0x24);
        if (*(f32 *)(target_pvars + 0x28) != 0.0f) hero.f[0x2a2] = *(f32 *)(target_pvars + 0x28);
        if (*(f32 *)(target_pvars + 0x2c) != 0.0f) hero.f[0x2a3] = *(f32 *)(target_pvars + 0x2c);
        hero.f[0x29b] = fast_atan2(*(f32 *)(hero.ptr[0x295] + 0x10) - hero.f[0x20], *(f32 *)(hero.ptr[0x295] + 0x14) - hero.f[0x21]);
        hero.f[0x299] = vec_distance(hero.b + 0x80, hero.ptr[0x295] + 0x10);
        hero.f[0x29c] = 0.0108f;
        if (hero.i[0x975] == 4) hero.f[0x29c] = hero.f[0x13c];
        else if (hero.i[0x975] == 2) hero.f[0x29c] = hero.f[0x280];
        if (!animate) goto finish;
        hero_anim_set(0x2f, 0, 9.0f); hero.f[0x300] = 0.7f;
        goto finish; }
    case 0x2c:
        hero.i[0x973] = 2; qzero(hero.b + 0xa0); hero.u[0xa03] = 7; (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0xb, 0, 12.0f); goto finish;
    case 0x27: {
        s32 count;
        f32 value;
        f32 start;
        hero.i[0x973] = 15; hero.u[0xa03] = 3; hero.i[0x45a] = 0x68; hero.i[0x17a] = 1; hero.f[0x17e] = -1.5707964f; hero.i[0x178] = 0; hero.i[0x19a] = 0; hero.i[0x17f] = 0;
        if (hero.i[0x975] != 0xf) { hero.i[0x185] = 0; hero.i[0x187] = -1; hero.f[0x188] = 0.0f; }
        start = hero.f[0x176]; hero.i[0x194] = 0; hero.i[0x195] = 0; hero.uh[0x32f] = 0; hero.i[0x189] = 0; hero.i[0x18a] = 0; hero.uh[0x316] = 0; hero.i[0x18c] = 0; count = hero.i[0x175]; value = start;
        spline_advance(hero.i[0x174], pos, &count, &value, hero.i[0x17d], 1.0f);
        vec_sub_ab(dir, pos, hero.b + 0x80);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            if (hero.i[0x975] != 0xf) hero.f[0x188] = vec3_dot((hero.b + 0x110), dir);
        }
        if (hero.ptr[0x192]) {
            f32 target_yaw = fast_atan2(*(f32 *)(hero.ptr[0x192] + 0x10) - hero.f[0x20], *(f32 *)(hero.ptr[0x192] + 0x14) - hero.f[0x21]);
            if (angle_between(target_yaw, angle_add(hero.f[0x17e], fast_atan2(dir[0], dir[1]))) > 1.5707964f) {
                hero.f[0x17e] = 1.5707964f; hero.i[0x17f] = 1;
            }
        }
        if (!animate) goto finish;
        hero_anim_set(hero.i[0x17f] + 0x2c, 0, 5.0f); goto finish; }
    case 0x76: {
        s32 count;
        f32 value;
        f32 start;
        hero.i[0x973] = 26; hero.u[0xa03] = 3; hero.b[0x25e8] = 1; hero.i[0x45a] = 0x68; hero.i[0x1a8] = 0; hero.i[0x1ae] = 0;
        start = hero.f[0x1a6]; count = hero.i[0x1a5]; value = start;
        spline_advance(hero.i[0x1a4], pos, &count, &value, hero.i[0x1ab], 1.0f);
        vec_sub_ab(dir, pos, hero.b + 0x80);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            hero.f[0x1a9] = vec3_dot((hero.b + 0x110), dir);
        }
        hero.f[0x1a9] = hero.f[0x1a9] * 0.5f;
        if (hero.f[0x1a9] < 0.0f) hero.f[0x1a9] = 0.0f;
        hero_anim_set(0x5a, 0, 7.0f); goto finish; }
    case 0x17:
        hero.i[0x973] = 3; hero.u[0xa03] = 13;
        hero.f[0x14b] = 0.0088f; hero.f[0x14c] = hero.f[0x22];
        if (hero.i[0x975] == 0x4) { hero.f[0x14b] = hero.f[0x13c]; hero.f[0x14c] = hero.f[0x118]; }
        hero.b[0x25f0] = 1; hero.b[0x25ed] = 1;
        if (!animate) goto finish;
        if (hero.f[0x5d] > 0.07000001f) hero_anim_set(0x20, 0, 7.0f);
        else hero_anim_set(0x20, 1, 9.0f);
        goto finish;
    case 0x18:
        hero.i[0x973] = 3; hero.b[0x25f0] = 1; hero.u[0xa03] = 13;
        hero.b[0x25ed] = 1; hero.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x21, 0, 5.0f); goto finish;
    case 0x19:
        hero.i[0x973] = 3; hero.u[0xa03] = 13; hero.b[0x25f0] = 1; hero.b[0x25ed] = 1;
        if (!animate) goto finish;
        hero_anim_set(0x24, 0, 5.0f); goto finish;
    case 0x1a:
        hero.i[0x973] = 3; hero.u[0xa03] = 13; hero.b[0x25f0] = 1; hero.b[0x25ed] = 1;
        if (!animate) goto finish;
        hero_anim_set(0x25, 0, 5.0f); goto finish;
    case 0x7b:
        hero.i[0x973] = 2; (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120)); hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 10.0f); goto finish;
    case 0x6: case 0x79:
        hero.i[0x973] = 2; hero.u[0xa03] = 0;
        if (hero.i[0x971] == 0x79) hero.i[0x973] = 0x14;
        hero.f[0x280] = 0.0088f;
        hero.f[0x281] = 0.0028000001f;
        if (hero.i[0x971] == 0x79) {
            if (!hero.b[0x25e4]) hero.uh[0x142d] = hero_play_sound(14, 0x20);
            hero.f[0x284] = rand_range_signed(0.06283186f, 0.08726647f);
            hero.f[0x285] = rand_range_signed(0.06283186f, 0.08726647f);
        }
        hero.i[0x45a] = 0x68; hero.i[0x972] = 0;
        (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120));
        if (!animate) goto finish;
        if (hero.b[0x25e4] == 1) { hero_anim_set(4, 0, 7.0f); return 1; }
        if (hero.b[0x25e4] == 3) { hero_anim_set(0x15, 0, 7.0f); return 1; }
        if (hero.f[0xcf] > 1.75f) { hero_anim_set(11, 0, 10.0f); hero.i[0x972] = 1; goto finish; }
        hero_anim_set(10, 0, 8.0f); goto finish;
    case 0xb0:
        hero.i[0x973] = 0x25; qzero(hero.b + 0xf0); hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x7a, 0, 6.0f); goto finish;
    case 0x8: {
        s32 ticks = -2;
        hero.i[0x973] = 5; hero.i[0x45a] = 0x68; hero.u[0xa03] = 0;
        if (hero.f[0x5c] > 0.09f) hero_scale_velocity(0.09f / hero.f[0x5c]);
        hero.i[0xa13] = 0; (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x110));
        if (!animate) goto finish;
        hero_anim_set(0x13, 0, ticks); goto finish; }
    case 0x7: case 0x9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x1b: case 0x28: case 0x29: case 0x38: case 0x45: case 0x48: case 0x54: case 0x5f: case 0x69: case 0x6b: case 0x73: case 0x86: case 0xa2: case 0xa7: case 0xac:
        if (hero.i[0x971] != 0x86 && hero.ptr[0xd7] &&
            (*(s16 *)(hero.ptr[0xd7] + 0xAA) == 0x9B9 || *(s16 *)(hero.ptr[0xd7] + 0xAA) == 0xF05)) {
            hero_change_state_vidcomic(0x86, 1); return 0;
        }
        if (hero.b[0x147c] && hero.h[0x101] < 12) {
            if (hero.h[0x1b6] == 0 || hero.f[0xcf] < 1.0f) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        }
        if (hero.i[0x971] != 0x73 && hero.h[0x1b4] == 1 && action != 0xe &&
            action != 0x38 && !gravity_cylinder_mode) { hero_change_state_vidcomic(0x73, 1); return 0; }
        if (hero.i[0x974] == 0x11 && !hero.b[0x285e]) hero.b[0x285f]++;
        else hero.b[0x285f] = 0;
        if (hero.h[0x109]) {
            hero.i[0x971] = hero.i[0x974]; hero.i[0x972] = old_state_step; hero.i[0x6e] = hero.i[0x976];
            return 0;
        }
        hero.i[0x973] = 4;
        if ((u32)(action - 0x28) < 2) hero.u[0xa03] = 3; else hero.u[0xa03] = 0x50;
        if (hero.i[0x971] == 0x7 || hero.i[0x971] == 0xf || hero.i[0x971] == 0xd ||
            (hero.i[0x971] == 0xb && hero.i[0x975] != 0x4) || hero.i[0x971] == 0x69) {
            footstep_set = hero.b[0x147f];
            hero_footstep_sound(footstep_set, 0, 0, 30);
            hero_footstep_sound(footstep_set, 1, 0, 30);
        }
        (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120));
        if (hero.i[0x971] != 0x12 && hero.b[0x1476] && hero.f[0x22] < hero.f[0xd4] + 0.5f)
            hero_water_splash(3, 0x10, 0);
        if (hero.i[0x971] == 0x6b) hero_play_sound(8, 0);
        hero.f[0x118] = hero.f[0x22]; hero.f[0x13c] = 0.011880001f; hero.i[0x106] = -1; hero.f[0x134] = 0.008f; hero.b[0x46e] = 0; hero.b[0x46c] = 0; hero.u[0x120] = 0; hero.u[0x121] = 0; hero.b[0x46d] = 0; hero.f[0x135] = 0.0044f; hero.f[0x138] = 2.5f; hero.uh[0x27c] = hero.b[0x1474]; hero.uh[0x275] = 0x43; hero.uh[0x27a] = 0; hero.b[0x4fc] = 0; hero.b[0x4fe] = 0; hero.b[0x4ff] = 0; hero.uh[0x27d] = 0x3a; hero.uh[0x27b] = 0; hero.f[0x139] = 0.5f; hero.f[0x11d] = 0.12340001f; hero.f[0x119] = 0.30019665f; hero.f[0x11c] = 1.0000001f; hero.f[0x10a] = 0.0f; hero.b[0x46f] = 0; hero.uh[0x142e] = 0;
        if (hero.i[0x971] == 0x7 || hero.i[0x971] == 0x69) {
            hero.f[0x11e] = 1.42f; hero.f[0x122] = 0.6f; hero.f[0x126] = 18.0f; hero.f[0x127] = 30.0f;
            hero.f[0x128] = 12.0f; hero.f[0x137] = 2.7f; hero.f[0x136] = 1.42f; hero.uh[0x274] = 14; hero.h[0x23e] = 1;
            hero.b[0x4fc] = 1; hero.b[0x4fe] = 1; hero.b[0x4ff] = 1;
            if (level_current == 0) {
                hero.f[0x136] = hero_jump_height_override; hero.uh[0x27b] = 0x8e; hero.uh[0x27d] = 0x8e; hero.f[0x137] = hero_jump_height_max_override;
                hero.f[0x11e] = hero_jump_height_override; hero.f[0x13c] = D_L30_001DBB78 * 0.00040000002f; hero.u[0xa03] = 0;
            }
            hero.f[0x10a] = hero.f[0x13c] * 1.17f;
        }
        else if (hero.i[0x971] == 0x86) {
            hero.f[0x11e] = hero_state86_jump_height; hero.h[0x23e] = 1; hero.f[0x122] = 0.6f; hero.f[0x126] = 18.0f;
            hero.f[0x127] = 30.0f; hero.f[0x128] = 12.0f; hero.f[0x137] = hero_state86_jump_height + 0.5f;
            hero.f[0x136] = hero_state86_jump_height; hero.uh[0x274] = 14; hero.uh[0x275] = 333; hero.f[0x138] = 300.0f;
            hero.f[0x13c] = hero_state86_jump_gravity * 0.00040000002f; hero.uh[0x27b] = 1000; hero.uh[0x27d] = 1000;
            hero.f[0x11d] = 0.14000002f;
            if (camera_setting != 2) {
                initialize_moby_transform_history(hero.ptr[0x970], (char *)(hero.b + 0x1b90));
                moby_trail_add((MobyTransformTrail *)(hero.b + 0x1b90), 70, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero.b + 0x1b90), 35, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero.b + 0x1b90), 17, 6, 0.0f);
            }
        }
        else if (hero.i[0x971] == 0x12) {
            hero.f[0x11e] = 0.1f; hero.h[0x23e] = 2; hero.f[0x122] = 0.6f; hero.f[0x126] = 18.0f; hero.f[0x127] = 28.0f;
            hero.f[0x128] = 14.0f; hero.f[0x137] = 0.2f; hero.f[0x136] = 0.1f; hero.uh[0x274] = 8; hero.b[0x4ff] = 1;
            if (hero.f[0xa12] < 1.25f) {
                hero.f[0x136] = 1.95f; hero.h[0x23e] = 4; hero.f[0x137] = 1.98f; hero.f[0x11e] = hero.f[0x136];
            } else {
                hero_set_up_component((HeroVecQword *)(hero.b + 0xf0), (HeroVecQword *)(hero.b + 0xf0), hero.f[0x120]);
                hero.f[0x136] = 1.95f; hero.h[0x23e] = 4; hero.f[0x137] = 1.98f; hero.f[0x11e] = hero.f[0x136];
            }
            hero.b[0x25e8] = 1;
        }
        else if (hero.i[0x971] == 0x38) {
            hero.f[0x11e] = 5.5f; hero.h[0x23e] = 4; hero.f[0x122] = 0.6f; hero.f[0x126] = 18.0f;
            hero.f[0x127] = 26.0f; hero.f[0x128] = 13.0f; hero.f[0x137] = 5.55f; hero.f[0x136] = 5.5f;
            hero.uh[0x274] = 2; hero.uh[0x275] = 100; hero.b[0x46f] = 1;
            hero_damage(1);
            player_bolts[0x5a] = 0; player_bolts[0x5b] = 0;
            if (hero_was_in_state_within(0x38, 100) || hero.i[0xa14] == 0) {
                hero.i[0x6dc]++;
                if (hero.i[0x6dc] > 2 || hero.i[0xa14] == 0) {
                    if (*(s32 *)(*(u8 **)(hero.ptr[0x970] + 0x24) + 0x1A8)) hero_change_state_vidcomic(0x7e, 1);
                    else hero_change_state_vidcomic(0x39, 1);
                    return 0;
                }
            } else hero.i[0x6dc] = 0;
            hero.uh[0x27d] = 125; hero.f[0x13c] = 0.006f; hero.uh[0x276] = 4; hero.uh[0x277] = 3;
        }
        else if (hero.i[0x971] == 0x6b) {
            f32 height;
            hero.i[0x973] = 25;
            if (hero.f[0x22] < hero.f[0xd5]) height = hero.f[0xd5] - hero.f[0x22]; else height = hero.f[0x120];
            hero.f[0x11e] = height + 1.7f; hero.h[0x23e] = 4; hero.f[0x122] = 0.6f; hero.f[0x126] = 18.0f; hero.f[0x127] = 30.0f;
            hero.f[0x128] = 12.0f; hero.f[0x137] = height + 1.75f; hero.f[0x136] = height + 1.7f; hero.uh[0x274] = 16; hero.b[0x46f] = 1;
        }
        else if (hero.i[0x971] == 0x28) {
            hero.f[0x11e] = 2.4f; hero.h[0x23e] = 4; hero.f[0x122] = 0.8f; hero.f[0x126] = 18.0f;
            hero.f[0x127] = 28.0f; hero.f[0x128] = 14.0f; hero.f[0x137] = 2.45f; hero.f[0x136] = 2.4f;
            hero.uh[0x274] = 14; hero.i[0x973] = 15; hero.f[0x13c] = 0.0108f; hero.i[0x18d] = 0;
        }
        else if (hero.i[0x971] == 0x29) {
            hero.f[0x11e] = 2.5f; hero.h[0x23e] = 2; hero.f[0x122] = 0.8f; hero.f[0x126] = 18.0f;
            hero.f[0x127] = 31.0f; hero.f[0x128] = 14.0f; hero.f[0x137] = 2.55f; hero.f[0x136] = 2.5f;
            hero.uh[0x274] = 8; hero.i[0x973] = 15; hero.f[0x13c] = 0.0096f; hero.i[0x18d] = 0;
        }
        else if (hero.i[0x971] == 0x9) {
            hero.f[0x11e] = 1.42f; hero.h[0x23e] = 1; hero.f[0x122] = 0.6f; hero.f[0x126] = 18.0f;
            hero.f[0x127] = 29.0f; hero.f[0x128] = 11.0f; hero.f[0x137] = 2.7f; hero.f[0x136] = 1.42f;
            hero.uh[0x274] = 14; hero.f[0x11d] = 0.12340001f;
            if (level_current == 0) {
                hero.f[0x136] = hero_jump_height_override; hero.uh[0x27b] = 0x8e; hero.uh[0x27d] = 0x8e; hero.f[0x137] = hero_jump_height_max_override;
                hero.f[0x11e] = hero_jump_height_override; hero.f[0x13c] = D_L30_001DBB78 * 0.00040000002f;
            }
            hero.b[0x4fc] = 1;
            hero.b[0x4fe] = 1;
            hero.b[0x4ff] = 1;
        }
        else if (hero.i[0x971] == 0x73) {
            hero.f[0x122] = 0.6f; hero.f[0x126] = 18.0f; hero.f[0x127] = 30.0f; hero.f[0x128] = 12.0f; hero.f[0x137] = 2.75f; hero.f[0x11e] = 2.7f; hero.h[0x23e] = 4; hero.f[0x136] = 2.7f; hero.uh[0x274] = 4; hero.b[0x4fc] = 1; hero.b[0x46f] = 1; hero.b[0x4fe] = 0; hero.b[0x4ff] = 0;
            if (level_current == 0x15) {
                hero.f[0x11d] = 0.070338f;
                if (hero.f[0x6d] > 0.070338f) hero.f[0x6d] = 0.070338f;
            }
        }
        else if (hero.i[0x971] == 0x45) {
            hero.f[0x11e] = 1.8f; hero.h[0x23e] = 1; hero.f[0x122] = 0.6f; hero.f[0x126] = 15.0f; hero.f[0x127] = 22.0f;
            hero.f[0x128] = 12.0f; hero.f[0x137] = 1.85f; hero.f[0x136] = 1.8f; hero.uh[0x274] = 12;
            hero.f[0x13c] = 0.0076f;
            pad_history_clear(0);
            hero.f[0x135] = 0.020000001f; hero.f[0x11d] = 0.06600001f;
        }
        else if (hero.i[0x971] == 0x54) {
            hero.f[0x11e] = 2.7f; hero.f[0x127] = 20.0f; hero.h[0x23e] = 1; hero.f[0x122] = 0.5f; hero.f[0x126] = 15.5f;
            hero.f[0x128] = 20.0f; hero.f[0x137] = 2.75f; hero.f[0x136] = 2.7f; hero.uh[0x274] = 8;
            hero.f[0x13c] = 0.010000001f; hero.f[0x139] = 1.0f; hero.f[0x135] = 0.020000001f; hero.f[0x11d] = 0.10000001f;
        }
        else if (hero.i[0x971] == 0xa2) {
            hero.f[0x11e] = 3.5f; hero.h[0x23e] = 1; hero.f[0x122] = 1.2f; hero.f[0x126] = 13.0f;
            hero.f[0x127] = 18.0f; hero.f[0x128] = 18.0f; hero.f[0x137] = 7.5f; hero.f[0x136] = 3.5f;
            hero.uh[0x274] = 19; hero.f[0x13c] = 0.0388f; hero.f[0x11c] = 0.6f; hero.f[0x139] = 1.0f;
            hero_play_sound(12, 0);
            hero.f[0x135] = 0.028f; hero.f[0x11d] = 0.18f;
        }
        else if (hero.i[0x971] == 0xac) {
            hero.f[0x11e] = 7.5f; hero.h[0x23e] = 1; hero.f[0x122] = 1.2f; hero.f[0x126] = 14.0f;
            hero.f[0x127] = 20.0f; hero.f[0x128] = 20.0f; hero.f[0x137] = 7.7f; hero.f[0x136] = 7.5f;
            hero.uh[0x274] = 2; hero.f[0x13c] = 0.020000001f; hero.f[0x11c] = 0.6f; hero.f[0x139] = 1.0f;
            hero.f[0x135] = 0.028f; hero.f[0x11d] = 0.18f;
        }
        else if (hero.i[0x971] == 0xa7) {
            hero.f[0x11e] = 7.7f; hero.h[0x23e] = 8; hero.f[0x122] = 1.2f; hero.f[0x126] = 13.0f;
            hero.f[0x127] = 22.0f; hero.f[0x128] = 35.0f; hero.f[0x137] = 7.75f; hero.f[0x136] = 7.7f;
            hero.uh[0x274] = 4; hero.f[0x11c] = 0.6f; hero.f[0x139] = 1.0f; hero.f[0x135] = hero.f[0x13c] = 0.028f;
            hero.h[0xd95] = 30; hero.i[0x6cb] = hero.h[0xd94];
            hero.f[0x12e] = angle_add(hero.f[0x26], 3.1415927f);
            hero.f[0x11d] = 0.18f;
        }
        else if (hero.i[0x971] == 0xa) {
            hero.f[0x11e] = 1.9f; hero.h[0x23e] = 4; hero.f[0x122] = 0.6f; hero.f[0x126] = 18.0f; hero.f[0x127] = 29.0f;
            hero.f[0x128] = 10.0f; hero.f[0x137] = 1.95f; hero.f[0x136] = 1.9f; hero.uh[0x274] = 12;
            hero.f[0x13c] = 0.0044f; hero.b[0x4fe] = 1; hero.uh[0x275] = 100; hero.uh[0x27d] = 75;
            hero.uh[0x27b] = 0x3a;
        }
        else if (hero.i[0x971] == 0x10) {
            hero.h[0x23e] = 4; hero.f[0x11e] = 1.5f; hero.f[0x122] = 0.8f; hero.f[0x126] = 18.0f; hero.f[0x127] = 30.0f;
            hero.f[0x128] = 11.0f; hero.f[0x137] = 1.55f; hero.f[0x136] = 1.5f; hero.uh[0x274] = 1;
            rumble_start_id(20, 0);
            hero.f[0x137] = 0.9f; hero.f[0x11e] = 0.4f; hero.f[0x136] = 0.4f;
            if (hero.f[0x61] < 0.40000004f && camera_setting != 2) {
                initialize_moby_transform_history(hero.ptr[0x970], (char *)(hero.b + 0x1b90));
                moby_trail_add((MobyTransformTrail *)(hero.b + 0x1b90), 40, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero.b + 0x1b90), 20, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero.b + 0x1b90), 10, 6, 0.0f);
            }
            hero.b[0x4fe] = 1; hero.f[0x109] = 0.23000002f; hero.f[0x13c] = 0.0034000003f; hero.f[0x134] = 0.0176f;
            hero.f[0x135] = 0.020000001f;
        }
        else if (hero.i[0x971] == 0x1b) {
            hero.f[0x11e] = 2.0f; hero.h[0x23e] = 3; hero.f[0x122] = 0.85f; hero.f[0x126] = 20.0f;
            hero.f[0x127] = 29.0f; hero.f[0x128] = 19.0f; hero.f[0x137] = 2.05f; hero.f[0x136] = 2.0f;
            hero.f[0x139] = 1.0f; hero.f[0x13c] = 0.010000001f; hero.uh[0x274] = 1; hero.i[0x123] = 0;
            hero.b[0x46f] = 1; hero.b[0x25f0] = 1; hero.b[0x25ed] = 1; hero.b[0x4fe] = 1;
        }
        else if (hero.i[0x971] == 0x48) {
            hero.f[0x11e] = 1.55f; hero.f[0x127] = 14.0f; hero.h[0x23e] = 11; hero.f[0x122] = 0.85f;
            hero.f[0x126] = 8.0f; hero.f[0x128] = 14.0f; hero.f[0x137] = 1.59f; hero.f[0x136] = 1.55f;
            hero.uh[0x274] = 1; hero.i[0x123] = 0; hero.f[0x13c] = 0.0112000005f;
        }
        else if (hero.i[0x971] == 0x11) {
            hero.h[0x23e] = 7; hero.f[0x122] = 0.6f; hero.f[0x126] = 12.0f; hero.f[0x127] = 20.0f;
            hero.f[0x128] = 10.0f; hero.uh[0x274] = 10;
            if (hero.b[0x285e]) {
                f32 limit = 7.0f, w = hero.f[0xa18];
                hero.f[0x11a] = 0.09800001f; hero.f[0x137] = 3.35f; hero.f[0x136] = 3.3f;
                if (w > limit) {
                    f32 t = (w - limit) / 4.2f;
                    if (t > 0.7f) t = 0.7f;
                    t += 1.0f;
                    hero.f[0x11a] = t * 0.09800001f;
                }
            } else {
                hero.f[0x11a] = 0.034f; hero.f[0x137] = 1.85f; hero.f[0x136] = 1.8f;
            }
            hero.b[0x46f] = 1; hero.f[0x11e] = hero.f[0x136];
            rumble_start_id(0x1b, 0);
            hero.uh[0x27d] = 0x43; hero.f[0x13c] = 0.011600001f; (*(u128_t *)(hero.b + 0x4c0) = *(u128_t *)(hero.b + 0x4b0));
            hero.uh[0x142e] = 1; hero.b[0x25e8] = 1; hero.b[0x4fc] = 1;
        }
        else if (hero.i[0x971] == 0xd) {
            hero.h[0x23e] = 7; hero.f[0x122] = 0.6f; hero.f[0x126] = 26.0f; hero.f[0x127] = 38.0f;
            hero.f[0x128] = 18.0f; hero.f[0x137] = 4.07f; hero.uh[0x274] = 12; hero.f[0x11e] = 4.0f;
            hero.f[0x136] = 4.0f;
            rumble_start_id(20, 0);
            hero.f[0x138] = 4.5f; hero.uh[0x275] = 100; hero.f[0x11d] = 0.038000003f; hero.uh[0x27b] = 31;
            if (hero.f[0x61] < 0.40000004f && camera_setting != 2) {
                initialize_moby_transform_history(hero.ptr[0x970], (char *)(hero.b + 0x1b90));
                moby_trail_add((MobyTransformTrail *)(hero.b + 0x1b90), 40, 3, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero.b + 0x1b90), 20, 5, 0.0f);
            }
            hero.b[0x4fe] = 1;
        }
        else if (hero.i[0x971] == 0xf) {
            hero.f[0x11e] = 1.65f; hero.h[0x23e] = 7; hero.f[0x122] = 0.6f; hero.f[0x126] = 50.0f;
            hero.f[0x127] = 64.0f; hero.f[0x128] = 28.0f; hero.f[0x137] = 1.7f; hero.f[0x136] = 1.65f;
            hero.uh[0x274] = 4; hero.f[0x138] = 4.5f; hero.uh[0x275] = 0x6c; hero.f[0x11d] = 0.06600001f;
            hero.uh[0x27b] = 0x47; hero.uh[0xe8] = 0x3a; hero.b[0x46d] = 1;
            if (display_is_50hz) hero.i[0x100] = 0x1c; else hero.i[0x100] = 0x1d;
            hero.i[0x101] = hero.i[0x100] + 0x1e;
            hero.f[0x102] = 29.0f;
            hero.f[0x103] = 50.0f;
            hero.u[0x104] = 0x48;
            hero.ptr[0x105] = D_L30_001DBCE8;
            hero.b[0x4fe] = 1;

        }
        else if (hero.i[0x971] == 0xe) {
            f32 h = hero.f[0xcf], jump_height = 0.7f;
            if (h < 2.0f) jump_height = (2.5f - h) * 0.5f + jump_height;
            hero.f[0x11e] = jump_height; hero.h[0x23e] = -1; hero.f[0x122] = 0.6f; hero.f[0x126] = 32.0f; hero.f[0x127] = 43.0f; hero.f[0x128] = 19.0f; hero.f[0x137] = jump_height + 0.05f; hero.f[0x136] = jump_height; hero.uh[0x274] = 12; hero.f[0x139] = 1.0f; hero.f[0x11d] = 0.095000006f; hero.uh[0x27b] = 0x19;
        }
        else if (hero.i[0x971] == 0xb) {
            hero.f[0x11e] = 3.2f; hero.h[0x23e] = 1; hero.f[0x122] = 0.6f; hero.f[0x126] = 18.0f; hero.f[0x127] = 31.0f; hero.f[0x128] = 24.0f; hero.f[0x137] = 3.25f; hero.f[0x136] = 3.2f; hero.uh[0x274] = 12; hero.f[0x138] = 4.5f; hero.uh[0x27d] = 0x2a; hero.f[0x139] = 1.0f; hero.b[0x46f] = 1;
            hero.f[0x125] = hero_yaw_back(8);
            (*(u128_t *)(hero.b + 0x450) = *(u128_t *)(hero.b + 0x0));
            hero.i[0x129] = hero_strafe_side();
            hero.f[0x124] = hero.f[0x68];
            (*(u128_t *)(hero.b + 0x440) = *(u128_t *)(hero.b + 0x190));
            if (hero.f[0x5d] > 0.030000001f) hero.f[0x12a] = hero.f[0x5d];
            else hero.f[0x12a] = 0.0f;
            hero.u[0x12b] = 0;
            hero.b[0x4fc] = 1;
            if ((hero.h[0xa1a] || (hero.i[0x5ac] == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero.f[0xa0e] > 0.3f) {
                hero_stick_move_vidcomic(0, hero.f[0x6c]);

                hero.f[0x124] = hero.f[0x68];
                (*(u128_t *)(hero.b + 0x440) = *(u128_t *)(hero.b + 0x1420));
                hero.f[0x12b] = 0.10000001f;
                hero.b[0x4fd] = 1;
            } else hero.b[0x4fd] = 0;
            hero.b[0x4fe] = 1;
        }
        if (hero.f[0x138] == 0.0f) hero.f[0x138] = hero.f[0x11e] * 1.5f;
        if (!animate) goto finish;
        if (hero.i[0x971] == 0x7 || hero.i[0x971] == 0x69) hero_anim_set(7, 1, -4.0f);
        else if (hero.i[0x971] == 0x73) hero_anim_set(7, 0, 4.0f);
        else if (hero.i[0x971] == 0x86) hero_anim_set(7, 0, 4.0f);
        else if (hero.i[0x971] == 0x12) hero_anim_set(0x59, 1, -4.0f);
        else if (hero.i[0x971] == 0x38) hero_anim_set(0x3e, 0, 3.0f);
        else if (hero.i[0x971] == 0x6b) hero_anim_set(7, 0, 4.0f);
        else if (hero.i[0x971] == 0x28) hero_anim_set(0x48, 4, 4.0f);
        else if (hero.i[0x971] == 0x29) {
            s32 turn_sequence = 0x1e;
            if (angle_between(hero.f[0x26], fast_atan2(hero.f[0x15c] - hero.f[0x16c], hero.f[0x15d] - hero.f[0x16d])) > 1.5707964f) turn_sequence = 0x1f;
            hero_anim_set(turn_sequence, 0, 4.0f);
        }
        else if (hero.i[0x971] == 0x9) {
            frame_index = (s32)hero.f[0x306];
            jump_sequence = 8;
            if (hero_sequence_passthrough(ratchet_moby[0x42]) == 4) jump_sequence = hero_jump_sequence_by_frame[frame_index];
            hero_anim_set(jump_sequence, 0, 4.0f);
        }
        else if (hero.i[0x971] == 0x45) hero_anim_set(0x16, 5, 4.0f);
        else if (hero.i[0x971] == 0x54) hero_anim_set(3, 5, 2.0f);
        else if (hero.i[0x971] == 0xa2) {
            if (hero.i[0x975] == 1) {
                hero.f[0x126] = 14.0f; hero.f[0x128] = hero.f[0x127] = 20.0f;
                hero_anim_set(vidcomic_armed_sequence(0x3c), 5, 3.0f);
            } else hero_anim_set(vidcomic_armed_sequence(0x2c), 4, 2.0f);
        }
        else if (hero.i[0x971] == 0xac) hero_anim_set(0x41, 0, 4.0f);
        else if (hero.i[0x971] == 0xa7) hero_anim_set(0x32, 6, 3.0f);
        else if (hero.i[0x971] == 0xa) hero_anim_set(0x12, 0, 4.0f);
        else if (hero.i[0x971] == 0x10) {
            if (hero.i[0x975] == 4 || (hero.i[0x974] == 4 && hero.i[0x6e] < 6)) {
                hero_anim_set(0x26, 0, 7.0f);
                hero.uh[0x23e] += 2;
            } else hero_anim_set(0x26, 0, 4.0f);
        }
        else if (hero.i[0x971] == 0x1b) hero_anim_set(0x22, 2, 2.0f);
        else if (hero.i[0x971] == 0x48) hero_anim_set(9, 0, 3.0f);
        else if (hero.i[0x971] == 0x11) hero_anim_set(0x23, 2, 6.0f);
        else if (hero.i[0x971] == 0xd) hero_anim_set(0x11, 0, 4.0f);
        else if (hero.i[0x971] == 0xe) { hero_anim_set(0x16, 3, 6.0f); hero.f[0x300] = 0.96000004f; }
        else if (hero.i[0x971] == 0xf) hero_anim_set(0x15, 0, 4.0f);
        else if (hero.i[0x971] == 0xb) {
            s32 a = hero.i[0x129] + 0x1c;
            if (level_current_b[0xd]) {
                if (a == 0x1c) a = 0x1d;
                else if (a == 0x1d) a = 0x1c;
            }
            if (hero.i[0x975] == 4) { hero_anim_set(a, 1, 3.0f); hero.h[0x23e] = 1; }
            else hero_anim_set(a, 0, 4.0f);
        }
        goto finish;
    case 0x13: case 0x14: case 0x15: case 0x22: case 0x4d: case 0x88:
        if (hero.h[0x1445] && hero.i[0x971] == 0x15) {
            hero.i[0x971] = hero.i[0x974]; hero.i[0x972] = old_state_step; hero.i[0x6e] = hero.i[0x976];
            return 0;
        }
        hero.i[0x973] = 6;
        if (hero.i[0x5ac] == 2 && (u32)(hero.i[0x971] - 0x13) < 3) {
            if (usage_records[1].count < 0xFFFF) usage_records[1].count++;
            if (usage_records[1].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[1].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[1].levels = (usage_records[1].levels | (1u << level_current)) | 0x80000000u;
            if (hero.i[0x48a] == 0x7f && ammo_get(-1)) whip_throw();
            else wrench_throw();
            hero.i[0x971] = hero.i[0x974]; hero.i[0x973] = hero.i[0x975];
            return 0;
        }
        if (hero.i[0x48a] == 0x7f && !ammo_get(-1)) {
            hero.i[0x971] = hero.i[0x974]; hero.i[0x973] = hero.i[0x975];
            return 0;
        }
        if (action != 0x88) hero.u[0xa03] = 0;
        hero.f[0x2f5] = 1.0f; hero.i[0x2f2] = 0; hero.u[0x2f1] = 0; hero.uh[0x5ef] = 0;
        switch (hero.i[0x971]) {
        case 0x14:
            if (usage_records[0].count < 0xFFFF) usage_records[0].count++;
            if (usage_records[0].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[0].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[0].levels = (usage_records[0].levels | (1u << level_current)) | 0x80000000u;
            hero.u[0xa03] = 0x50; hero.h[0x5ee] = 4; hero.i[0x98c] = 0;
            hero_auto_aim(8.0f, 1.0471976f, -1.0f); hero.u[0x2f8] = 0;
            if (animate) {
                throw_blend_frames = hero.i[0x974] == 0xb && hero.i[0x976] < 35 ? 14 : 9;
                ammo_use(-1, 1);
                D_L30_001DDA64 = 1;
                hero_anim_set(0x28, 4, (f32)throw_blend_frames);
                throw_item_moby = hero_item_moby_in_slot(0);
                if (moby_is_wrench((u8 *)throw_item_moby)) moby_anim_blend((u8 *)throw_item_moby, 10, 4, throw_blend_frames + 2);
            }
            goto finish;
        case 0x15:
            if (usage_records[1].count < 0xFFFF) usage_records[1].count++;
            if (usage_records[1].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[1].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[1].levels = (usage_records[1].levels | (1u << level_current)) | 0x80000000u;
            hero.h[0x5ee] = 3; hero.i[0x98c] = 0;
            hero_auto_aim(14.0f, 0.5235988f, -1.0f);
            hero.u[0x2fb] = hero.u[0x2fb] == 0;
            if (hero.h[0xa1a] || (hero.i[0x5ac] == 1 && pad_pressed_within(0x28, 2, 0, 0))) {
                hero.i[0x2f2] = 1; hero.f[0x2f3] = hero.f[0x26];
            }
            if (animate) {
                second_blend_frames = hero.ptr[0x970][0x43] == 0x1A ? 2 : 4;
                if (hero.i[0x974] == 0x1) second_blend_frames = 14;
                hero_anim_set(0x1A, 0, (f32)second_blend_frames); hero_queue_sequence(6, 21);
            }
            goto finish;
        case 0x88:
            hero.h[0x5ee] = 3;
            if (animate) {
                state_88_blend_frames = hero.ptr[0x970][0x43] == 0x1A ? 2 : 8;
                if (hero.i[0x974] == 0x1) state_88_blend_frames = 14;
                hero_anim_set(0x1A, 0, (f32)state_88_blend_frames);
            }
            goto finish;
        case 0x13:
        {
        s32 *attack_data = hero_attack_rows[hero.h[0x5ee]];
        hero.i[0x98c] = 0; combo_step = 0;
        if ((hero.i[0x974] == 0x13 && (f32)attack_data[2] > hero.f[0x306]) ||
            (hero.i[0x977] == 0x13 && hero.i[0x6e] + hero.i[0x976] < 22)) combo_step = (attack_data[1] + 1) % 3;
        }
        hero.h[0x5ee] = combo_step;
        hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
        if (animate) {
            start_keyframe = 0;
            if (combo_step == 0) { ammo_use(-1, 1); combo_blend_frames = 4; D_L30_001DDA64 = 1; }
            else if (combo_step == 1) { ammo_use(-1, 1); start_keyframe = 2; D_L30_001DDA64 = 1; combo_blend_frames = 6; }
            else { ammo_use(-1, 1); start_keyframe = 4; D_L30_001DDA64 = 1; combo_blend_frames = 6; }
            if (hero.i[0x2f2] && combo_step < 2) {
                if (hero.b[0x25f4]) aim_angle = hero_frame_yaw((hero.b + 0xba0), 0);
                else aim_angle = angle_between(hero.f[0x2f3], hero.f[0x26]);
                combo_blend_frames += (s32)(aim_angle * 1.5f);
            }
            start_keyframe /= 2;
            hero_anim_set(combo_step + 0x17, start_keyframe, (f32)combo_blend_frames);
            combo_item_moby = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)combo_item_moby)) moby_anim_blend_flags((u8 *)combo_item_moby, combo_step + 3, start_keyframe, combo_blend_frames, 0x10);
        }
        goto finish;
        case 0x4d: {
            s32 alt_step;
            s32 *alt_attack_data = hero_attack_rows[hero.h[0x5ee]];
            alt_step = 0;
            if ((hero.i[0x975] == 0x6 || (hero.i[0x978] == 0x6 && (u32)(hero.ptr[0x970][0x43] - 15) < 2)) &&
                alt_attack_data[0] == 0 && (f32)alt_attack_data[2] > hero.f[0x306]) alt_step = (alt_attack_data[1] + 1) % 2;
            hero.h[0x5ee] = alt_step + 7;
            hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            if (animate) hero_anim_set(alt_step + 0xF, 2, 3.0f);
            goto finish; }
        case 0x22:
            if (animate) hero_anim_set(0x29, 7, 7.0f);
            goto finish;
        }
        goto finish;
    case 0x72:
        hero.i[0x973] = 6; hero.uh[0x5ef] = 0;
        if (hero.i[0x974] == 0x72) hero.h[0x5ee] = hero_attack_rows[hero.h[0x5ee]][1] == 0 ? 6 : 5;
        else hero.h[0x5ee] = 5;
        {
            s32 attack_variant = hero_attack_rows[hero.h[0x5ee]][1];
            s32 first_keyframe;
            u32 item_moby;
            if (!animate) goto finish;
            first_keyframe = attack_variant == 0;
            hero_anim_set(attack_variant + 0x17, first_keyframe, 4.0f);
            item_moby = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)item_moby)) moby_anim_blend((u8 *)item_moby, attack_variant + 0xC, first_keyframe, 4);
        }
        goto finish;
    case 0x2a:
        hero.i[0x973] = 15; hero.uh[0x5ef] = 0;
        if (hero.i[0x974] == 0x2a) hero.h[0x5ee] = hero.h[0x5ee] == 0; else hero.h[0x5ee] = 0;
        if (!animate) goto finish;
        hero_anim_set(hero.h[0x5ee] + 0x46, 0, 3.0f);
        {
            u32 item_moby = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)item_moby)) moby_anim_blend((u8 *)item_moby, hero.h[0x5ee] + 0xC, 0, 3);
        }
        goto finish;
    case 0x7c:
        hero.i[0x973] = 10; hero.u[0xa03] = 0;
        hero.f[0x2f4] = angle_add(hero.f[0x26], 3.1415927f);
        vec_scale((hero.b + 0xbb0), (hero.b + 0x0), -1.0f); hero.f[0x6d] = 0.18f;
        if (!animate) goto finish;
        hero_anim_set(0x27, 5, 7.0f); goto finish;
    case 0x16:
        hero.u[0xa03] = 0; hero.i[0x973] = 7;
        hero_scale_velocity(0.5f); rumble_start_id(18, 0);
        hero.uh[0x107] = 0x25; (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120)); vec_clamp_length((f32 *)(hero.b + 0xf0), 0.14000002f);
        hit_44 = damage_queue_get(hero.ptr[0x970], 1, 0);
        if (hit_44) hero_damage((s32)(*(f32 *)(hit_44 + 0x2C)));
        else hero_damage(1);
        hero.uh[0xee] = 64;
        if (!animate) goto finish;
        hero_anim_set(0x10, 3, -3.0f);
        *(f32 *)(hero.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero.i[0x304]][hero.i[0x305]++];
        goto finish;
    case 0x91:
        hero.i[0x973] = 7; hero.u[0xa03] = 0; hero_scale_velocity(0.5f);
        hero.b[0x25ed] = 1; rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero.ptr[0x970], 8, 0);
        if (hit_45) hero_damage((s32)(*(f32 *)(hit_45 + 0x2C)));
        else hero_damage(1);
        hero.uh[0xee] = 64;
        if (!animate) goto finish;
        hero_anim_set(0x74, 1, -3.0f);
        *(f32 *)(hero.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero.i[0x304]][hero.i[0x305]++];
        goto finish;
    case 0x6a:
        hero.i[0x973] = 0x19; hero.u[0xa03] = 0; hero.i[0x6dc]++;
        hero_play_sound(7, 0);
        hero.i[0xf0] = 0; hero.u[0x6c] = 0; hero.u[0x6d] = 0; hero.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7d:
        hero.i[0x973] = 0x19; hero.uh[0xf8] = 10000; hero.u[0xa03] = 0;
        hero_play_sound(7, 0);
        hero.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7e:
        hero.i[0x973] = 20; hero.f[0xd5] = hero.f[0xce]; hero.uh[0xf8] = 10000;
        hero.i[0xa14] = 0; hero.u[0xa03] = 0; hero_play_sound(7, 0);
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7f:
        hero.i[0x973] = 20; hero.uh[0xf8] = 10000; hero.f[0xd5] = hero.f[0xce];
        hero.u[0xa03] = 0; hero.i[0xa14] = 0;
        *(u128_t *)(hero.ptr[0x2fe] + 0x10) = *(u128_t *)(hero.b + 0x80);
        moby_play_sound(7, 0, hero.ptr[0x2fe]);
        if (!animate) goto finish;
        hero_anim_set(0x11, 0, 7.0f); goto finish;
    case 0x3f:
        hero.i[0x973] = 0; hero.u[0xa03] = 0;
        if (hero.b[0x147c] && hero.h[0x1b6] == 0) { hero_change_state_vidcomic(0x4e, 1); return 0; }
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 7.0f); goto finish;
    case 0x4b:
        hero.i[0x973] = 5; hero.u[0xa03] = 0;
        if (hero.f[0x5c] > 0.09f) hero_scale_velocity(0.09f / hero.f[0x5c]);
        (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x110));
        if (!animate) goto finish;
        hero_anim_set(14, 0, 10.0f); goto finish;
    case 0x4f:
        hero.i[0x973] = 0; hero.u[0xa03] = 0; qzero(hero.b + 0xf0);
        if (!animate) goto finish;
        hero_anim_set(0x20, 2, 3.0f); goto finish;
    case 0x41:
        hero.i[0x973] = 2; (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120)); hero.f[0x281] = 0.0028000001f; hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 7.0f); goto finish;
    case 0x44:
        hero.i[0x973] = 2; hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 7.0f); goto finish;
    case 0x4e:
        hero.i[0x973] = 2; (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120)); hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 10.0f); goto finish;
    case 0x42:
        hero.i[0x973] = 7; hero.u[0xa03] = 0;
        hero_scale_velocity(0.5f);
        (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120)); vec_clamp_length((f32 *)(hero.b + 0xf0), 0.10000001f);
        damage_launch = damage_queue_get(hero.ptr[0x970], 1, 0);
        if (damage_launch) hero_damage((s32)(*(f32 *)(damage_launch + 0x2C)));
        else hero_damage(1);
        hero.uh[0x107] = 0x25;
        if (hero.i[0xa14] <= 0) { hero_change_state_vidcomic(0x43, 1); rumble_start_id(18, 0); return 0; }
        rumble_start_id(18, 0);
        hero.uh[0xee] = 0x2a;
        if (!animate) goto finish;
        hero_anim_set(6, 3, -3.0f);
        *(f32 *)(hero.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero.i[0x304]][hero.i[0x305]++];
        goto finish;
    case 0x40:
        if (hero.b[0x147c] && hero.h[0x1b6] == 0) { hero_change_state_vidcomic(0x4e, 1); return 0; }
        hero.i[0x973] = 1; hero.u[0xa03] = 0;
        hero.f[0x6d] = vec_length_xy((hero.b + 0x120));
        if (hero.i[0x974] == 0x3) hero.u[0x6d] = 0;
        if (hero.i[0x975] == 0x0) hero.f[0x6d] = vec_length_xy((hero.b + 0x160));
        hero.b[0x3ec] = 0; hero.b[0x3ef] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x19, 0, 7.0f); goto finish;
    case 0x43:
        hero.i[0x973] = 20; (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120)); hero.i[0xa14] = 0; hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 2, 3.0f); goto finish;
    case 0x46:
        hero.i[0x973] = 3; hero.u[0xa03] = 13;
        hero.f[0x14b] = 0.0048f; hero.f[0x14c] = hero.f[0x22];
        if (hero.i[0x975] == 0x4) { hero.f[0x14b] = hero.f[0x13c]; hero.f[0x14c] = hero.f[0x118]; }
        if (!animate) goto finish;
        hero_anim_set(8, 14, 6.0f); goto finish;
    case 0x47:
        hero.i[0x973] = 3; hero.u[0xa03] = 13;
        if (!animate) goto finish;
        hero_anim_set(10, 0, 5.0f); goto finish;
    case 0x49:
        hero.i[0x973] = 3; hero.u[0xa03] = 13;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 5.0f); goto finish;
    case 0x4a:
        hero.i[0x973] = 3; hero.u[0xa03] = 13;
        if (!animate) goto finish;
        hero_anim_set(12, 0, 5.0f); goto finish;
    /* a is the animation sequence and b its start keyframe; both depend on the current attack
       row (h[0x5ee]). */
    case 0x9d: {
        s32 a, b, new_attack_row, ticks = 2;
        hero.i[0x973] = 6; hero.u[0xa03] = 0; a = 0x21; b = 0x13; new_attack_row = 0; hero.i[0x6e] = 0;
        if (hero_was_in_state_within(0x9d, 8)) {
            switch (hero.h[0x5ee]) {
            case 0: a = 0x22; b = 9; new_attack_row = 1; break;
            case 1: a = 0x23; b = 5; new_attack_row = 2; break;
            }
        }
        hero.h[0x5ee] = new_attack_row;
        pad_history_clear(0);
        if (animate) hero_anim_set(a, b, ticks);
        goto finish; }
    case 0xab:
        hero.i[0x973] = 0x24; hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, 7.0f); goto finish;
    case 0xad: {
        s32 count;
        f32 value;
        f32 start;
        hero.i[0x973] = 0x1a; hero.i[0x1a8] = 0; hero.i[0x1ae] = 0;
        start = hero.f[0x1a6]; count = hero.i[0x1a5]; value = start;
        spline_advance(hero.i[0x1a4], pos, &count, &value, hero.i[0x1ab], 1.0f);
        vec_sub_ab(dir, pos, hero.b + 0x80);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            hero.f[0x1a9] = vec3_dot((hero.b + 0x110), dir);
        }
        hero.f[0x1a9] = hero.f[0x1a9] * 0.7f;
        if (hero.f[0x1a9] < 0.0f) hero.f[0x1a9] = 0.0f;
        hero_anim_set(0x45, 4, 4.0f); hero.f[0x300] = 0.7f;
        goto finish; }
    case 0xa8:
        hero.i[0x973] = 3; hero.f[0x14b] = 0.0228f; hero.u[0xa03] = 0;
        if (hero.i[0x975] == 4) hero.f[0x14b] = hero.f[0x13c];
        hero.h[0xd95] = 8; hero.i[0x6cb] = hero.h[0xd94];
        if (animate) hero_anim_set(0x34, 8, 3.0f);
        goto finish;
    case 0xa9:
        hero.i[0x973] = 3; hero.i[0x6cb] = hero.h[0xd94]; hero.h[0xd95] = 8; hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x33, 0, 4.0f); goto finish;
    case 0xa3:
        hero.i[0x973] = 0; hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x10, 0, -4.0f); goto finish;
    case 0x9e:
        hero.i[0x973] = 7; hero.u[0xa03] = 0;
        hero_scale_velocity(0.0f); rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero.ptr[0x970], 1, 0);
        if (hit_45) hero_damage((s32)(*(f32 *)(hit_45 + 0x2C)));
        else hero_damage(1);
        hero.uh[0xee] = 0x53;
        if (!animate) goto finish;
        hero_anim_set(0x27, 2, 4.0f); goto finish;
    case 0x9a:
        hero.uh[0x104] = 0x3a; hero.u[0xa03] = 0; hero.i[0x973] = 0;
        if (!animate) goto finish;
        hero_anim_set(vidcomic_armed_sequence(1), 0, 7.0f); goto finish;
    case 0x9b:
        hero.i[0x973] = 1; hero.u[0xa03] = 0;
        hero.f[0x6d] = vec_length_xy((hero.b + 0x120));
        if (!animate) goto finish;
        hero.i[0x6e] = 0;
        idle_sequence = vidcomic_armed_sequence(7);
        if (hero_was_in_state_within(0xa2, 6)) hero_anim_set(idle_sequence, 0, -4.0f);
        else hero_anim_set(idle_sequence, 0, 4.0f);
        goto finish;
    case 0xa6:
        hero.i[0x973] = 0x23; hero.u[0xa03] = 0;
        hero.f[0x6d] = vec_length_xy((hero.b + 0x120));
        hero.uh[0xd91] = 0; hero.uh[0xd90] = 0;
        pad_history_clear(0);
        hero.i[0x3e] = 0; hero.i[0x4e] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x20, 0, 6.0f); goto finish;
    case 0x9c: case 0xa1:
        hero.i[0x973] = 2; hero.f[0x280] = 0.0228f; hero.f[0x281] = 0.0028000001f; hero.u[0xa03] = 0; hero.uh[0xd9f] = 0;
        if (hero.i[0x971] == 0xa1) hero_play_sound(0x21, 0);
        (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x2d, 0, 8.0f); goto finish;
    case 0x9f:
        hero.i[0x973] = 20; hero.u[0xa03] = 0; hero_scale_velocity(0.0f);
        (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x28, 0, 6.0f); goto finish;
    case 0xa0:
        hero.i[0x973] = 20; hero.u[0xa03] = 0; hero_scale_velocity(0.0f);
        (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x2d, 0, 6.0f); goto finish;
    case 0x51:
        hero.i[0x973] = 0; hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 12.0f); goto finish;
    case 0x59:
        hero.i[0x973] = 0; hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x12, 0, 6.0f); hero_queue_sequence(12, 19); goto finish;
    case 0x57:
        hero.i[0x973] = 2; (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120)); hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 10.0f); goto finish;
    case 0x58:
        hero.i[0x973] = 9; qzero(hero.b + 0xf0); hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 6.0f); goto finish;
    case 0x53:
        hero.i[0x973] = 2; hero.u[0xa03] = 0; hero.f[0x280] = 0.0088f; hero.f[0x281] = 0.0028000001f;
        (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 6.0f); goto finish;
    case 0x52:
        hero.i[0x973] = 1; hero.u[0xa03] = 0;
        hero.f[0x6d] = vec_length_xy((hero.b + 0x120));
        if (hero.f[0x6d] > 0.10000001f) hero.f[0x6d] = 0.10000001f;
        hero.b[0x3ec] = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 0, 7.0f); goto finish;
    case 0x56:
        hero.i[0x973] = 20; (*(u128_t *)(hero.b + 0x160) = *(u128_t *)(hero.b + 0x120)); hero.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x14, 0, 10.0f); goto finish;
    case 0x55:
        hero.i[0x973] = 7; hero.u[0xa03] = 0;
        hero_scale_velocity(0.5f);
        (*(u128_t *)(hero.b + 0xf0) = *(u128_t *)(hero.b + 0x120)); vec_clamp_length((f32 *)(hero.b + 0xf0), 0.10000001f);
        damage_knock = damage_queue_get(hero.ptr[0x970], 1, 0);
        if (damage_knock) hero_damage((s32)(*(f32 *)(damage_knock + 0x2C)));
        else hero_damage(1);
        hero.uh[0xee] = 64;
        if (!animate) goto finish;
        hero_anim_set(0x13, 3, -3.0f);
        *(f32 *)(hero.ptr[0x970] + 0x44) = hero_anim_blend_curves[hero.i[0x304]][hero.i[0x305]++];
        goto finish;
    case 0x3e:
        hero.i[0x973] = 15; hero.u[0xa03] = 0;
        if (!hero.i[0x178]) {
            if (hero.ptr[0x199]) { hero_damage((s32)(*(f32 *)(hero.ptr[0x199] + 0x2C))); hero.ptr[0x199] = 0; }
            else hero_damage(1);
        }
        hero_play_sound(20, 0);
        if (hero.i[0xa14] < 1) {
            knock_yaw = angle_add(fast_atan2(hero.f[0x3c], hero.f[0x3d]), 3.1415927f);
            knock_yaw = angle_add(knock_yaw, rand_range_signed(0.5235988f, 0.61086524f));
            hero.f[0x48] = fast_cos(knock_yaw) * (hero.f[0x179] * 0.7f);
            hero.f[0x49] = fast_sin(knock_yaw) * (hero.f[0x179] * 0.7f); hero.f[0x4a] = 0.09f;
            if (hero.i[0x178] > 12 && hero.i[0xa14] < 2) hero.i[0xa14] = 2;
            hero.ptr[0x970][0xA8] = 255; hero_change_state_vidcomic(0x16, 1); hero.uh[0xfa] = 0x7d; hero.uh[0xe8] = 0x3a;
            return 0;
        }
        hero.uh[0xee] = 64; hero.f[0x18f] = 0.050000004f;
        if (hero.f[0x188] > 0.050000004f) hero.f[0x188] = 0.050000004f;
        qzero(hero.b + 0xf0); hero.u[0x185] = 0; qzero(hero.b + 0x110);
        hero.f[0x3e] = 0.22000001f; hero.f[0x4a] = 0.22000001f;
        if (!animate) goto finish;
        hero_anim_set(0x10, 2, -3.0f); goto finish;
    case 0x1c:
        hero.i[0x973] = 9; hero.b[0x25ed] = 1; hero.u[0xa03] = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x1d:
        hero.u[0xa03] = 0x51; hero.i[0x973] = 0;
        if (hero_sequence_passthrough(hero.ptr[0x970][0x42]) == hero_l30_idle_sequence(0)) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 4.0f); goto finish;
    case 0x1e:
        hero.i[0x973] = 9; hero.u[0xa03] = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x74:
        hero.i[0x973] = 9; hero.b[0x25ed] = 1; hero.u[0xa03] = 0;
        hero_fire_stop();
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x31:
        hero.i[0x973] = 9; hero.u[0xa03] = 0; hero.b[0x25e8] = 1;
        hero.b[0x25ee] = 1; hero.b[0x25ed] = 1; clear_moby_transform_history((void *)(hero.b + 0x1ce0));
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f); goto finish;
    case 0x7a:
        hero.i[0x973] = 9; hero.u[0xa03] = 0; hero.b[0x25e8] = 1; hero.b[0x25ed] = 1; qzero(hero.b + 0xf0);
        if (!animate) goto finish;
        hero_anim_set(11, 0, -1.0f); goto finish;
    case 0x37:
        hero.i[0x973] = 9; hero.b[0x25e8] = 1; hero.b[0x25ed] = 1;
        hero_anim_set(0x3f, 2, 7.0f);
        { u8 *a = hero.ptr[0x480]; if (moby_is_wrench(a)) moby_anim_blend(a, 11, 2, 11); }
        goto finish;
    case 0x64: case 0x65:
        hero.i[0x973] = 24; hero.b[0x25ed] = 1;
        clear_moby_transform_history((void *)(hero.b + 0x1ce0)); hero_fire_stop();
        if (animate) hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    default:
        goto finish;
    }
finish:
    if (was_gliding && !hero.b[0x25e8]) hero.i[0x993] = 1;
    if (wasFlag && !hero.b[0x25e7]) hero.i[0x993] = 1;
    if (hero.i[0x975] == 0x1A && hero.i[0x973] != hero.i[0x975] && hero.i[0x98d]) hero.i[0x993] = 1;
    if (hero.h[0x1b4] == 0 && hero.i[0x49e] == 0xD && hero.i[0x98d]) hero.i[0x994] = 1;
    if ((u32)(hero.i[0x973] - 13) > 2 && (hero.i[0x971] != 6 || hero.i[0x974] != 0x24) &&
        hero.i[0x49e] == 0xE && hero.i[0x98d]) hero.i[0x994] = 1;
    if (hero.i[0x973] == 20) { hero_fire_stop(); hero.b[0x25ed] = 1; }
    if ((!hero_hand_blocks_firing() || hero.i[0x973] == 18) &&
        (hero.f[0xd4] < camera_transform_vidcomic.f8 || hero.i[0x973] == 0)) camera_transform_vidcomic.i450 = 0;
    if (hero.i[0x973] != hero.i[0x975]) hero_sounds_stop();
    hero.i[0x6e] = 0;
    hero.u[0x70] = 0;
    if (hero.i[0x973] != hero.i[0x975]) hero.u[0x6f] = 0;
    hero.u[0x71] = 0;
    return 1;
}
/* localdecomp:end func_L30_004CF4B0 */

/* localdecomp:start func_L30_004D4690 */
extern s32 hero_change_state_vidcomic(s32, s32);
extern u8 hero_body_kind[];

/* Puts the hero back into the idle state of the body he is in: 0 for Ratchet, 63 for Clank, 81
   for the disguise, 154 for body 5 (probably the vid-comic Qwark). The state is entered with
   mode 2 when the flag is set, otherwise 1. */
void hero_change_to_idle_vidcomic(s32 flag) {
    s32 mode = 1;
    if (flag != 0) {
        mode = 2;
    }
    switch (hero_body_kind[0]) {
    case 0:
        hero_change_state_vidcomic(0, mode);
        break;
    case 3:
        hero_change_state_vidcomic(81, mode);
        break;
    case 1:
        hero_change_state_vidcomic(63, mode);
        break;
    case 5:
        hero_change_state_vidcomic(154, mode);
        break;
    }
}
/* localdecomp:end func_L30_004D4690 */
