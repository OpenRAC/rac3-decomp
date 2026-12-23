#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004CF4B0 (src/levels/shared/L30_004CF4B0.c) */
/* localdecomp:start func_L30_004CB6E0 */
/* `hero_change_state_vidcomic_us`: hero state entry, the vidcomic levels' copy (L30-L36, 7 places) (family C, docs/prep/FAMILIES.md; root
   func_L08_004DD0C0, src/levels/08_aquatos/L08_004DD0C0.c). Opus family C, 2026-11-08: the root's C with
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
extern s32 func_0039FE80(s32, s32, u8 *);
extern void func_00388440(unsigned int *, unsigned int, int);
extern u8 hero_jump_sequence_by_frame_us[8];
extern u8 D_L30_001DBD28[8];
extern s32 hero_attack_rows_vidcomic_us[][11];
extern s32 D_L30_001D6740_004CB6E0;
extern f32 hero_state86_jump_height_us;
extern f32 hero_state86_jump_gravity_l30_us;
extern f32 hero_anim_blend_curves_vidcomic_us[][25];
extern s32 hero_attack_rows_vidcomic_us[][11];
extern void spline_advance(s32, f32 *, s32 *, f32 *, s32, f32);
extern f32 func_00388730(void *, void *);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern s32 func_0037E208(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void *damage_queue_get(void *, u32, s32);
extern void func_003BF640(float *, float);
extern s32 hero_sequence_passthrough(s32);
extern void hero_glance_reset(void);
extern u32 hero_item_moby_in_slot(s32);
extern s32 hero_hand_blocks_firing(void);
extern f32 hero_yaw_back(s32);
extern void hero_fire_stop(void);
extern s32 moby_is_wrench(u8 *);
extern void hero_scale_velocity(f32);
extern void hero_stop_motion(void);
extern void func_L01_004F10F0(void);
extern void hero_eye_update_us(void);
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
extern void hero_change_to_idle_vidcomic(int);
extern void func_003886E8(void *, void *, f32);
extern f32 func_003887A0(void *);
extern f32 func_003887C8(void *, void *);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_003BE4F0(void *, int, int, int);
/* These calls use side effects only; their original scalar return contracts remain unqualified. */
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern void hero_damage_us(int);
extern void hero_footstep_sound(int, int, int, int);
extern void hero_sounds_stop(void);
extern void hero_water_splash_us(int, int, int);
extern void hero_fire_layers_resume_us(int, int);
extern void hero_stick_move_vidcomic(int, f32);
extern void hero_auto_aim(f32, f32, f32);
extern s32 ammo_get(s32);
extern int func_L01_00503310(void);
extern void hero_anim_set(int, int, f32);
extern s32 hero_l30_idle_sequence(int);
extern s32 play_time_ticks_us;
extern u8 *D_L30_001E0790_004CB6E0;
extern s32 D_L30_001E0798_004CB6E0;
extern u32 level_current_us;
typedef struct { u16 count; u16 pad; u32 maximum; u32 levels; } Statistics;
extern Statistics usage_records_us[];
extern s32 hero_walk_start_keyframes_us[2];
extern f32 hero_anim_blend_curves_vidcomic_us[][25];
typedef struct { u8 pad0[8]; f32 f8; u8 padC[0x450 - 0xC]; s32 i450; } HeroCameraView;
extern s32 hero_can_change_state(s32, s32);
extern void hero_state_history_push(void);
extern void rumble_stop_all(s32);
extern HeroCameraView D_L30_001E22C0_004CB6E0;



/* All resident fields below are views of the single player-state object. */
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero;
extern Hero hero_us;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern f32 hero_jump_height_override_us, hero_jump_height_max_override_us, D_L30_001DBBB8, hero_state86_jump_height_us, hero_state86_jump_gravity_l30_us;
__asm__(".extern D_L30_001DBBB0, 4");
__asm__(".extern D_L30_001DBBB4, 4");
__asm__(".extern D_L30_001DBBB8, 4");
__asm__(".extern D_L30_001DBBE8, 4");
__asm__(".extern D_L30_001DBBEC, 4");
extern u8 hero_jump_sequence_by_frame_us[8];
__asm__(".extern D_L30_001DBD08, 8");
extern u8 D_L30_001DBD28[8];
__asm__(".extern D_L30_001DBD28, 8");
extern s32 D_L30_001D6740_004CB6E0;
__asm__(".extern D_L30_001D6740_004CB6E0, 4");
extern u8 camera_setting_us __attribute__((section(".data")));
extern s32 display_is_50hz_us __attribute__((section(".data")));
extern u8 D_001D545C_b[] __attribute__((section(".sdata")));
extern void pad_history_clear(s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 D_L30_001DDAA4_004CB6E0;
extern void ammo_use(s32, s32);
extern void whip_throw_us(void);
extern void wrench_throw_us(void);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern s32 hero_was_in_state_within(s32, s32);
extern u8 player_bolts_us[];
extern s32 vidcomic_armed_sequence(s32);
extern s32 hero_walk_start_keyframes_us[2];
__asm__(".extern D_L30_001DBD00, 8");
extern s32 hero_low_health(void);
extern void fps_cam_init_us(void *, V4 *, f32, u8 *, f32);
extern void fps_cam_reset(void *, V4 *, f32, f32);


/* Changes the player's action, initializes its movement parameters and selects animation. */
s32 hero_change_state_vidcomic_us(s32 action, s32 animate) {
    f32 dir[4];
    f32 pos[4];
    u8 *objectSnapshot;
    u8 *hit_10, *hit_29, *hit_44, *hit_45, *hit_52;
    s32 oldStep;
    u8 wasGliding;
    u8 oldWeapon;
    s32 current, mode, index;
    f32 angle_13;
    u32 animation_13;
    u32 animation_14;
    s32 selected_13;
    s32 selected_14;
    s32 selected_15;
    s32 selected_83;
    s32 selected_8, selected_9, selected_18, selected_21, selected_22, selected_52;
    u32 animation_16, animation_21, animation_22, animation_41, animation_43, animation_53;
    f32 frames;
    f32 angle_53;
    f32 value_18, value_21, value_22, value_37;
    u8 wasFlag;
    if (!hero_can_change_state(action, animate)) return 0;
    objectSnapshot = hero_us.ptr[0x970];
    hero_state_history_push();
    oldStep = hero_us.i[0x972];
    wasGliding = hero_us.b[0x25e8];
    wasFlag = hero_us.b[0x25e7];
    hero_us.i[0x971] = action;
    hero_us.i[0x972] = 0;
    if (hero_us.b[0x25e5] == 1) hero_us.b[0x25e5] = 0;
    hero_us.b[0x25ed] = 0;
    if (hero_us.b[0x25e4] == 0) {
        *(s32 *)(hero_us.ptr[0x970] + 0x9C) = 0;
        hero_us.b[0x25ee] = 0;
        hero_us.b[0x25e8] = 0;
        hero_us.b[0x25f3] = 0;
        hero_us.b[0x25f0] = 0;
        if (hero_us.i[0xd8]) hero_us.b[0x25e7] = 0;
        clear_moby_transform_history((void *)(hero_us.b + 0x1b90));
    }
    if (hero_us.h[0xfd] == 0) rumble_stop_all(0);
    if (hero_us.b[0x25e4] == 3 && (u32)(hero_us.i[0x971] - 0x51) >= 9 && (u32)(hero_us.i[0x971] - 0x66) >= 4 &&
        hero_us.i[0x971] != 0 && hero_us.i[0x971] != 1) { hero_guise_end(); hero_us.i[0x971] = action; }
    hero_fire_layers_resume_us(hero_us.i[0x974], hero_us.i[0x971]);
    hero_us.i[0x45a] = 0;
    switch (action) {
    case 0xaf:
        hero_us.b[0x25e4] = 0;
        goto finish;
    case 0x0:
        hero_us.i[0x973] = 0;
        hero_us.u[0xa03] = 0;
        if (hero_us.i[0x48a] == 0x27) hero_fire_stop();
        hero_us.b[0x2877] = 0;
        hero_us.i[0x460] = func_0037E208(0x32, 0x64);
        hero_glance_reset();
        if (hero_us.b[0x25e4]) { hero_change_to_idle_vidcomic(0); return 1; }
        (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120));
        if (hero_us.b[0x1474] && func_003887A0(hero_us.b + 0x160) > 0.008333334f) { hero_change_state_vidcomic_us(0x2e, 1); return 0; }
        if (hero_us.b[0x147c] && hero_us.h[0x1b6] == 0) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        hero_us.i[0x45a] = 0x68;
        if (!animate) goto finish;
        if (hero_l30_idle_sequence(0) == 0x4a) hero_anim_set(hero_l30_idle_sequence(0), 0, 18.0f); else hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x68:
        hero_us.i[0x973] = 0;
        qzero(hero_us.b + 0x160);
        hero_us.u[0xa03] = 0;
        hero_scale_velocity(0.0f);
        hero_us.i[0x45a] = 0x68;
        if (!animate) goto finish;
        if (hero_l30_idle_sequence(0) == 0x4a) hero_anim_set(hero_l30_idle_sequence(0), 0, 18.0f); else hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x3d:
        hero_anim_set(hero_l30_idle_sequence(0), 0, 9.0f);
        if (hero_us.ptr[0x681]) func_003BE4F0(hero_us.ptr[0x681], 0, 0, 9);
        goto finish;
    case 0x39:
        hero_us.i[0x973] = 20; (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120)); hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x40, 0, 12.0f); goto finish;
    case 0x82:
        hero_guise_end();
        hero_us.i[0x973] = 20; hero_us.u[0xa03] = 0; hero_us.i[0xa14] = 0; (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120));
        func_003BF640((f32 *)(hero_us.b + 0x160), 0.058333337f);
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 12.0f); goto finish;
    case 0xb1:
        hero_us.i[0x973] = 7; hero_us.u[0xa03] = 0;
        hero_stop_motion();
        func_L01_004F10F0();
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 12.0f); goto finish;
    case 0x81:
        hero_us.i[0x973] = 20; hero_us.u[0xa03] = 0;
        hero_us.f[0x1cb] = hero_us.f[0xd4] - 0.37f; hero_us.i[0xa14] = 0;
        hero_us.f[0x1c9] = hero_us.f[0x46] * 0.2f;
        if (hero_us.f[0x1c9] < -0.116666675f) hero_us.f[0x1c9] = -0.116666675f;
        hero_us.b[0x25e8] = 1; hero_us.f[0x1c8] = hero_us.f[0x22] - hero_us.f[0x1cb]; hero_us.u[0x1cc] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x5b, 0, 11.0f); goto finish;
    case 0x50:
        hero_us.i[0x973] = 20; hero_us.uh[0xf8] = 10000; hero_us.u[0xa03] = 0;
        hero_us.f[0x1cb] = hero_us.f[0xd4] - 0.15f; hero_us.i[0xa14] = 0;
        hero_us.f[0x1c9] = hero_us.f[0x46] * 0.2f;
        if (hero_us.f[0x1c9] < -0.116666675f) hero_us.f[0x1c9] = -0.116666675f;
        hero_us.u[0x1cc] = 0; hero_us.f[0x1c8] = hero_us.f[0x22] - hero_us.f[0x1cb];
        if (!animate) goto finish;
        hero_anim_set(0x23, 0, 11.0f); goto finish;
    case 0x32: {
        s32 n;
        hero_us.i[0x973] = 17; hero_us.u[0xa03] = 11; hero_us.b[0x25e8] = 1; hero_us.u[0x26f] = 0;
        if (hero_us.i[0x975] == 0x12) { hero_play_sound(3, 0); hero_us.i[0x972] = 1; }
        else hero_us.i[0x26d] = 45;
        hero_us.i[0x45a] = 0x68; hero_us.u[0x268] = 0;
        n = 12;
        if (!animate) goto finish;
        hero_anim_set(0x36, 0, n); goto finish; }
    case 0x34: {
        s32 f;
        hero_us.i[0x973] = 17; hero_us.u[0xa03] = 11; hero_us.b[0x25e8] = 1; hero_us.i[0x26d] = 60;
        if (hero_us.i[0x975] == 0x12) { hero_play_sound(3, 0); hero_us.i[0x972] = 1; }
        hero_us.i[0x45a] = 0x68; hero_us.u[0x268] = 0;
        f = hero_us.i[0x974] == 0x32 ? 15 : 11;
        if (animate) hero_anim_set(0x38, 0, f);
        goto finish;
    }
    case 0x33:
        hero_us.i[0x973] = 17; hero_us.u[0xa03] = 11; hero_us.b[0x25e8] = 1;
        (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120)); hero_us.i[0x45a] = 0x68;
        selected_8 = hero_us.i[0x974] == 0x34 ? -2 : 35;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, (f32)selected_8); goto finish;
    case 0x36:
        hero_us.i[0x973] = 18; hero_us.b[0x25e8] = 1; hero_us.u[0xa03] = 0; hero_us.uh[0x4e5] = 0;
        if (hero_us.i[0x975] == 0x11) {
            hero_water_splash_us(3, 10, 0);
            if (D_L30_001E0790_004CB6E0) water_grid_disturb(D_L30_001E0790_004CB6E0, D_L30_001E0798_004CB6E0, 0, hero_us.f[0x20], hero_us.f[0x21], 0.4f, 0.3f);
        } else if (hero_us.f[0x46] < -0.008333334f) {
            selected_9 = (s32)(fabs_asm(hero_us.f[0x46]) * 300.0f);
            if (selected_9 > 40) selected_9 = 40;
            hero_water_splash_us(3, selected_9, 1);
            if (D_L30_001E0790_004CB6E0) water_grid_disturb(D_L30_001E0790_004CB6E0, D_L30_001E0798_004CB6E0, 0, hero_us.f[0x20], hero_us.f[0x21], 0.5f, -0.4f);
            hero_us.uh[0x4e5] = 75;
        }
        hero_us.f[0x1c9] = hero_us.f[0x46] * 0.37f; hero_us.i[0x1ca] = 0;
        if (hero_us.f[0x1c9] < -0.116666675f) hero_us.f[0x1c9] = -0.116666675f;
        hero_us.f[0x1cb] = hero_us.f[0xd4]; hero_us.u[0x1cc] = 0;
        hero_us.f[0x1c8] = (hero_us.f[0x22] - hero_us.f[0xd4]) - -0.12f;
        (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120)); hero_us.f[0x5a] = 0;
        func_003BF640((f32 *)(hero_us.b + 0x160), 0.09166667f);
        hero_us.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x35, 0, 22.0f); goto finish;
    case 0x77: case 0x78:
        hero_us.i[0x973] = 7; hero_us.u[0xa03] = 0;
        hero_scale_velocity(0.5f); hero_us.b[0x25e8] = 1; (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x110));
        hit_10 = damage_queue_get(hero_us.ptr[0x970], 1, 0);
        if (hit_10) hero_damage_us((s32)(*(f32 *)(hit_10 + 0x2C)));
        else hero_damage_us(1);
        hero_us.uh[0xee] = 77;
        if (animate) {
            if (hero_us.i[0x971] == 0x77) hero_anim_set(0x57, 3, -3.0f);
            else hero_anim_set(0x56, 3, -3.0f);
            *(f32 *)(hero_us.ptr[0x970] + 0x44) = hero_anim_blend_curves_vidcomic_us[hero_us.i[0x304]][hero_us.i[0x305]++];
            goto finish;
        }
        goto finish;
    case 0x35:
        hero_us.i[0x973] = 18; hero_us.u[0xa03] = 0; hero_us.u[0x26f] = 0;
        hero_us.b[0x25e8] = 1; hero_us.i[0x1ca] = 45; hero_us.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x52, 0, 17.0f); goto finish;
    case 0x6c:
        hero_us.i[0x973] = 20; hero_us.b[0x25e8] = 1; hero_us.u[0xa03] = 0;
        if (hero_us.h[0x4e7] > 50 && usage_records_us[12].count < 0xFFFF) usage_records_us[12].count++;
        if (usage_records_us[12].maximum < play_time_ticks_us) usage_records_us[12].maximum = play_time_ticks_us;
        usage_records_us[12].levels = (usage_records_us[12].levels | (1u << level_current_us)) | 0x80000000u;
        if (hero_us.i[0x274] > 2 && usage_records_us[29].count < 0xFFFF) usage_records_us[29].count++;
        if (usage_records_us[29].maximum < play_time_ticks_us) usage_records_us[29].maximum = play_time_ticks_us;
        usage_records_us[29].levels = (usage_records_us[29].levels | (1u << level_current_us)) | 0x80000000u;
        (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x4f, 0, 1e+01f); goto finish;
    case 0x84:
        hero_us.i[0x973] = 20; (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120)); hero_us.b[0x25e8] = 1; hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x64, 0, 1e+01f); goto finish;
    case 0x1:
        hero_us.u[0xa03] = 4;
        hero_us.i[0x973] = 0;
        if (hero_us.b[0x25e4]) {
            func_00388830(dir, hero_us.b + 0x20, hero_us.f[0x5b3]);
            vec_add_ab(dir, dir, hero_us.b + 0x80);
            fps_cam_init_us(hero_us.b + 0x1540, (V4 *)dir, hero_us.f[0x26], hero_us.ptr[0x970], 0.0f);
            fps_cam_reset(hero_us.b + 0x1540, (V4 *)dir, hero_us.f[0x26], 0.0f);
            hero_eye_update_us();
        }
        if (hero_us.b[0x25eb]) goto finish;
        {
            u32 animation = hero_l30_idle_sequence(1);
            if (hero_us.ptr[0x970][0x43] == animation || !animate) goto finish;
            hero_anim_set(animation, 0, 18.0f); goto finish;
        }
    case 0x2f:
        hero_us.i[0x973] = 8; (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x110)); hero_us.u[0xa03] = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 5.0f); hero_us.uh[0xf6] = 7;
        goto finish;
    case 0x2: case 0x2e: case 0x75:
        hero_us.i[0x973] = 1;
        hero_us.u[0xa03] = 0;
        if (hero_us.i[0x975] != 0x4 && hero_us.i[0x978] != 0x4) hero_us.f[0x6d] = hero_frame_length_xy((char *)(hero_us.b + 0x120));
        (*(u128_t *)(hero_us.b + 0x3d0) = *(u128_t *)(hero_us.b + 0x0));
        hero_us.u[0xfc] = 0;
        hero_us.f[0xfa] = hero_us.f[0x26];
        if (hero_us.f[0x6d] > 0.116666675f) hero_us.f[0x6d] = 0.116666675f;
        hero_us.b[0x3ef] = 0;
        hero_stick_move_vidcomic(0, 1.0f);
        value_18 = func_00389468(hero_us.f[0x26], hero_us.f[0x68]);
        if (value_18 > 1.5707964f &&
            (hero_us.i[0x975] == 0x4 || hero_us.i[0x974] == 0x3 || hero_us.i[0x977] == 0x3)) hero_us.f[0x6d] = 0;
        hero_us.i[0x45a] = 0x68;
        if (hero_us.b[0x147c]) {
            if (hero_us.h[0x1b6] == 0 || hero_us.f[0xcf] < 0.3f) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        }
        if (hero_us.b[0x1474] || hero_us.i[0x971] == 0x2e) {
            if (hero_us.f[0x6d] > 0.12833333f) hero_us.f[0x6d] = 0.12833333f;
            hero_us.u[0x3e] = 0;
            func_003BF640((f32 *)(hero_us.b + 0xf0), 0.12833333f);
            hero_us.i[0x971] = 0x2e; hero_us.u[0xf9] = 0;
            if ((hero_us.h[0xa1a] || (hero_us.i[0x5ac] == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero_us.b[0x1436]) hero_anim_set(0x7b, 0, 8.0f);
            else hero_anim_set(0x32, 0, 8.0f);
            goto finish;
        }
        if (hero_us.b[0x25ea] || hero_us.i[0x971] == 0x75) {
            hero_us.i[0x971] = 0x75;
            hero_anim_set(!*(s32 *)(*(u8 **)(hero_us.ptr[0x970] + 0x24) + 0x188) ? 3 : 0x50, 0, 8.0f); goto finish;
        }
        hero_us.i[0x972] = 0;
        hero_us.b[0x3ec] = 0; hero_us.b[0x3ee] = 0;
        if (!animate) goto finish;
        selected_18 = 8;
        if (hero_low_health()) selected_18 = 12;
        if (hero_us.i[0x977] == 0x22 || hero_us.i[0x974] == 0x22) selected_18 = 15;
        if (hero_us.i[0x977] == 0x88 || hero_us.i[0x974] == 0x88) selected_18 = 15;
        if (hero_us.i[0x974] == 0x13) selected_18 = 13;
        if (hero_us.i[0x977] == 0x6 || hero_us.i[0x977] == 0x2c) selected_18 = 18;
        if (hero_us.i[0x978] == 0x4 && hero_us.b[0x46c] > 5) selected_18 = 13;
        hero_anim_set(hero_us.i[0x972] + 3, hero_walk_start_keyframes_us[hero_us.i[0x972]], (f32)selected_18); goto finish;
    case 0x80: {
        s32 n;
        hero_us.i[0x973] = 28; hero_us.i[0x45a] = 0x68; (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x110)); hero_us.u[0xa03] = 0;
        hero_us.i[0x261] = 0;
        if (hero_us.i[0x49e] != 0x1d) { hero_us.i[0x98d] = hero_us.i[0x49e]; hero_us.i[0x97f] = 0x1d; }
        n = -2;
        if (!animate) goto finish;
        hero_anim_set(0x69, 0, n); goto finish; }
    case 0x66:
        hero_us.i[0x973] = 1; hero_us.u[0xa03] = 0; hero_us.f[0x6d] = func_003887A0((hero_us.b + 0x120));
        hero_us.b[0x25ed] = 1;
        if (!hero_us.b[0x25e4]) hero_fire_stop();
        if (!animate) goto finish;
        if (hero_us.b[0x25e4] == 3) { hero_anim_set(5, 0, 8.0f); goto finish; }
        if (hero_us.b[0x25e4] == 1) { hero_anim_set(0x19, 0, 8.0f); goto finish; }
        if (hero_us.b[0x25e4] != 0) goto finish;
        hero_anim_set(hero_us.i[0x972] + 3, hero_walk_start_keyframes_us[hero_us.i[0x972]], 8.0f); goto finish;
    case 0x30:
        hero_us.i[0x973] = 16; hero_us.u[0xa03] = 3; hero_us.b[0x25e8] = 1;
        func_00388440((unsigned int *)(hero_us.b + 0xb20), 0, 0x20);
        (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x110));
        if (!animate) goto finish;
        hero_anim_set(0x51, 0, 15.0f); goto finish;
    case 0x3:
        hero_us.i[0x973] = 1; hero_us.u[0xa03] = 0;
        (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120));
        if (hero_us.b[0x1474]) { hero_change_state_vidcomic_us(0x2e, 1); return 0; }
        if (hero_us.b[0x147c] && hero_us.h[0x1b6] == 0) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        if (func_L01_00503310()) return 0;
        if (hero_l30_idle_sequence(0) == 0x4a) {
            if (!animate) goto finish;
            if (hero_change_state_vidcomic_us(0x0, 0)) hero_anim_set(hero_l30_idle_sequence(0), 0, 18.0f);
            return 0;
        }
        if (!animate) goto finish;
        animation_21 = objectSnapshot[0x42];
        {
            value_21 = hero_us.f[0x306]; selected_21 = 6;
            if (hero_sequence_passthrough(animation_21) == 4 && value_21 > 3.0f && value_21 < 16.0f) selected_21 = 5;
            hero_anim_set(selected_21, 4, 9.0f);
            goto finish;
        }
    case 0x67:
        hero_us.i[0x973] = 1; hero_us.u[0xa03] = 0;
        hero_us.f[0x6d] = hero_frame_length_xy((char *)(hero_us.b + 0x120)); (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120));
        if (!animate) goto finish;
        animation_22 = objectSnapshot[0x42]; {
            value_22 = hero_us.f[0x306]; selected_22 = 6;
            if (hero_sequence_passthrough(animation_22) == 4 && value_22 > 3.0f && value_22 < 16.0f) selected_22 = 5;
            hero_anim_set(selected_22, 4, 9.0f);
            goto finish;
        }
    case 0x4:
        hero_us.i[0x973] = 12; hero_us.u[0xa03] = 0;
        hero_us.f[0x6d] = func_003887A0((hero_us.b + 0x120));
        if (hero_us.f[0x6d] > 0.116666675f) hero_us.f[0x6d] = 0.116666675f;
        if (hero_us.b[0x147c] && hero_us.h[0x1b6] == 0) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        hero_us.i[0x45a] = 0x68;
        (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120));
        func_003BF640((float *)(hero_us.b + 0x160), 0.116666675f);
        if (hero_us.f[0x5e] > 0.058333337f) hero_play_sound(9, 0);
        if (animate) {
            if (hero_us.ptr[0x970][0x42] == hero_l30_idle_sequence(0)) hero_anim_set(13, 2, 9.0f);
            else hero_anim_set(13, 2, 14.0f);
            hero_queue_sequence(3, 18);
        }
        goto finish;
    case 0x8f:
        hero_us.i[0x973] = 33; hero_us.u[0xa03] = 0;
        
        hero_us.f[0x68] = func_00388A28(*(f32 *)(hero_us.ptr[0x2a4] + 0x10) - hero_us.f[0x20],
                                    *(f32 *)(hero_us.ptr[0x2a4] + 0x14) - hero_us.f[0x21]);
        hero_us.u[0x2a7] = 0; { if (animate) { hero_anim_set(0x2a, 2, 5.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x90:
        hero_us.i[0x973] = 33; hero_us.b[0x25ed] = 1; hero_us.u[0xa03] = 0;
        goto finish;
    case 0x23:
        hero_us.i[0x973] = 13; hero_us.u[0xa03] = 7;
        
        hero_us.f[0x68] = func_00388A28(*(f32 *)(hero_us.ptr[0x289] + 0x10) - hero_us.f[0x20],
                                    *(f32 *)(hero_us.ptr[0x289] + 0x14) - hero_us.f[0x21]);
        if (hero_us.i[0x974] == 0x28) (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0xf0));
        { if (animate) { hero_anim_set(0x2a, 2, 5.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x24:
        hero_us.i[0x973] = 13;
        hero_us.u[0xa03] = 7;
        hero_us.i[0x288] = 0;
        hero_us.i[0x28d] = 0;
        hero_us.b[0x25ed] = 1;
        if (!animate) goto finish;
        hero_anim_set(0x2b, 0, 10.0f); goto finish;
    case 0x25:
        hero_us.i[0x973] = 13; hero_us.u[0xa03] = 7; hero_us.b[0x25ed] = 1; hero_us.i[0x288] = 0; hero_us.i[0x28d] = 0;
        hero_us.f[0x28f] = func_003887C8(hero_us.b + 0x80, hero_us.ptr[0x289] + 0x10);
        if (!animate) goto finish;
        hero_anim_set(0x2b, 1, 5.0f); goto finish;
    case 0x2b: {
        u8 *p = hero_us.ptr[0x294], *q; f32 t;
        hero_us.u[0x29a] = 0; hero_us.i[0x973] = 14; hero_us.u[0xa03] = 7; hero_us.ptr[0x295] = p; hero_us.uh[0x52e] = 0;
        hero_us.uh[0x53e] = 0; hero_us.uh[0x53f] = 1; hero_us.b[0x25ed] = 1; hero_us.u[0x29d] = 0; hero_us.u[0x29e] = 0;
        q = *(u8 **)(p + 0x68);
        hero_us.f[0x298] = *(f32 *)(q + 4);
        if (*(f32 *)(q + 0x10) == hero_us.f[0x29a]) *(f32 *)(q + 0x14) = *(f32 *)(q + 0xc); else *(f32 *)(q + 0x14) = *(f32 *)(q + 0x10);
        hero_us.f[0x2a1] = 0.025f; hero_us.f[0x2a2] = 0.33f; qzero(hero_us.b + 0xa0); hero_us.f[0x2a3] = 0.18333334f;
        hero_us.uh[0x103] = 0x28;
        if (*(f32 *)(q + 0x24) != 0.0f) hero_us.f[0x2a1] = *(f32 *)(q + 0x24);
        if (*(f32 *)(q + 0x28) != 0.0f) hero_us.f[0x2a2] = *(f32 *)(q + 0x28);
        if (*(f32 *)(q + 0x2c) != 0.0f) hero_us.f[0x2a3] = *(f32 *)(q + 0x2c);
        hero_us.f[0x29b] = func_00388A28(*(f32 *)(hero_us.ptr[0x295] + 0x10) - hero_us.f[0x20], *(f32 *)(hero_us.ptr[0x295] + 0x14) - hero_us.f[0x21]);
        hero_us.f[0x299] = func_003887C8(hero_us.b + 0x80, hero_us.ptr[0x295] + 0x10);
        hero_us.f[0x29c] = 0.0075000003f;
        if (hero_us.i[0x975] == 4) hero_us.f[0x29c] = hero_us.f[0x13c];
        else if (hero_us.i[0x975] == 2) hero_us.f[0x29c] = hero_us.f[0x280];
        if (!animate) goto finish;
        hero_anim_set(0x2f, 0, 11.0f); hero_us.f[0x300] = 0.7f;
        goto finish; }
    case 0x2c:
        hero_us.i[0x973] = 2; qzero(hero_us.b + 0xa0); hero_us.u[0xa03] = 7; (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0xb, 0, 15.0f); goto finish;
    case 0x27: {
        s32 count;
        f32 value;
        f32 start;
        hero_us.i[0x973] = 15; hero_us.u[0xa03] = 3; hero_us.i[0x45a] = 0x68; hero_us.i[0x17a] = 1; hero_us.f[0x17e] = -1.5707964f; hero_us.i[0x178] = 0; hero_us.i[0x19a] = 0; hero_us.i[0x17f] = 0;
        if (hero_us.i[0x975] != 0xf) { hero_us.i[0x185] = 0; hero_us.i[0x187] = -1; hero_us.f[0x188] = 0.0f; }
        start = hero_us.f[0x176]; hero_us.i[0x194] = 0; hero_us.i[0x195] = 0; hero_us.uh[0x32f] = 0; hero_us.i[0x189] = 0; hero_us.i[0x18a] = 0; hero_us.uh[0x316] = 0; hero_us.i[0x18c] = 0; count = hero_us.i[0x175]; value = start;
        spline_advance(hero_us.i[0x174], pos, &count, &value, hero_us.i[0x17d], 1.0f);
        vec_sub_ab(dir, pos, hero_us.b + 0x80);
        if (func_00388770(dir) > 0.001f) {
            func_00388830(dir, dir, 1.0f);
            if (hero_us.i[0x975] != 0xf) hero_us.f[0x188] = func_00388730((hero_us.b + 0x110), dir);
        }
        if (hero_us.ptr[0x192]) {
            f32 toward = func_00388A28(*(f32 *)(hero_us.ptr[0x192] + 0x10) - hero_us.f[0x20], *(f32 *)(hero_us.ptr[0x192] + 0x14) - hero_us.f[0x21]);
            if (func_00389468(toward, func_00389380(hero_us.f[0x17e], func_00388A28(dir[0], dir[1]))) > 1.5707964f) {
                hero_us.f[0x17e] = 1.5707964f; hero_us.i[0x17f] = 1;
            }
        }
        if (!animate) goto finish;
        hero_anim_set(hero_us.i[0x17f] + 0x2c, 0, 6.0f); goto finish; }
    case 0x76: {
        s32 count;
        f32 value;
        f32 start;
        hero_us.i[0x973] = 26; hero_us.u[0xa03] = 3; hero_us.b[0x25e8] = 1; hero_us.i[0x45a] = 0x68; hero_us.i[0x1a8] = 0; hero_us.i[0x1ae] = 0;
        start = hero_us.f[0x1a6]; count = hero_us.i[0x1a5]; value = start;
        spline_advance(hero_us.i[0x1a4], pos, &count, &value, hero_us.i[0x1ab], 1.0f);
        vec_sub_ab(dir, pos, hero_us.b + 0x80);
        if (func_00388770(dir) > 0.001f) {
            func_00388830(dir, dir, 1.0f);
            hero_us.f[0x1a9] = func_00388730((hero_us.b + 0x110), dir);
        }
        hero_us.f[0x1a9] = hero_us.f[0x1a9] * 0.5f;
        if (hero_us.f[0x1a9] < 0.0f) hero_us.f[0x1a9] = 0.0f;
        hero_anim_set(0x5a, 0, 8.0f); goto finish; }
    case 0x17:
        hero_us.i[0x973] = 3; hero_us.u[0xa03] = 13;
        hero_us.f[0x14b] = 0.0061111115f; hero_us.f[0x14c] = hero_us.f[0x22];
        if (hero_us.i[0x975] == 0x4) { hero_us.f[0x14b] = hero_us.f[0x13c]; hero_us.f[0x14c] = hero_us.f[0x118]; }
        hero_us.b[0x25f0] = 1; hero_us.b[0x25ed] = 1;
        if (!animate) goto finish;
        if (hero_us.f[0x5d] > 0.058333337f) hero_anim_set(0x20, 0, 9.0f);
        else hero_anim_set(0x20, 1, 11.0f);
        goto finish;
    case 0x18:
        hero_us.i[0x973] = 3; hero_us.b[0x25f0] = 1; hero_us.u[0xa03] = 13;
        hero_us.b[0x25ed] = 1; hero_us.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x21, 0, 6.0f); goto finish;
    case 0x19:
        hero_us.i[0x973] = 3; hero_us.u[0xa03] = 13; hero_us.b[0x25f0] = 1; hero_us.b[0x25ed] = 1;
        if (!animate) goto finish;
        hero_anim_set(0x24, 0, 6.0f); goto finish;
    case 0x1a:
        hero_us.i[0x973] = 3; hero_us.u[0xa03] = 13; hero_us.b[0x25f0] = 1; hero_us.b[0x25ed] = 1;
        if (!animate) goto finish;
        hero_anim_set(0x25, 0, 6.0f); goto finish;
    case 0x7b:
        hero_us.i[0x973] = 2; (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120)); hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 12.0f); goto finish;
    case 0x6: case 0x79:
        hero_us.i[0x973] = 2; hero_us.u[0xa03] = 0;
        if (hero_us.i[0x971] == 0x79) hero_us.i[0x973] = 0x14;
        hero_us.f[0x280] = 0.0061111115f;
        hero_us.f[0x281] = 0.0019444445f;
        if (hero_us.i[0x971] == 0x79) {
            if (!hero_us.b[0x25e4]) hero_us.uh[0x142d] = hero_play_sound(14, 0x20);
            hero_us.f[0x284] = rand_range_signed(0.052359883f, 0.072722055f);
            hero_us.f[0x285] = rand_range_signed(0.052359883f, 0.072722055f);
        }
        hero_us.i[0x45a] = 0x68; hero_us.i[0x972] = 0;
        (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120));
        if (!animate) goto finish;
        if (hero_us.b[0x25e4] == 1) { hero_anim_set(4, 0, 8.0f); return 1; }
        if (hero_us.b[0x25e4] == 3) { hero_anim_set(0x15, 0, 8.0f); return 1; }
        if (hero_us.f[0xcf] > 1.75f) { hero_anim_set(11, 0, 12.0f); hero_us.i[0x972] = 1; goto finish; }
        hero_anim_set(10, 0, 10.0f); goto finish;
    case 0xb0:
        hero_us.i[0x973] = 0x25; qzero(hero_us.b + 0xf0); hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x7a, 0, 7.0f); goto finish;
    case 0x8: {
        s32 n = -2;
        hero_us.i[0x973] = 5; hero_us.i[0x45a] = 0x68; hero_us.u[0xa03] = 0;
        if (hero_us.f[0x5c] > 0.075f) hero_scale_velocity(0.075f / hero_us.f[0x5c]);
        hero_us.i[0xa13] = 0; (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x110));
        if (!animate) goto finish;
        hero_anim_set(0x13, 0, n); goto finish; }
    case 0x7: case 0x9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x1b: case 0x28: case 0x29: case 0x38: case 0x45: case 0x48: case 0x54: case 0x5f: case 0x69: case 0x6b: case 0x73: case 0x86: case 0xa2: case 0xa7: case 0xac:
        if (hero_us.i[0x971] != 0x86 && hero_us.ptr[0xd7] &&
            (*(s16 *)(hero_us.ptr[0xd7] + 0xAA) == 0x9B9 || *(s16 *)(hero_us.ptr[0xd7] + 0xAA) == 0xF05)) {
            hero_change_state_vidcomic_us(0x86, 1); return 0;
        }
        if (hero_us.b[0x147c] && hero_us.h[0x101] < 15) {
            if (hero_us.h[0x1b6] == 0 || hero_us.f[0xcf] < 1.0f) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        }
        if (hero_us.i[0x971] != 0x73 && hero_us.h[0x1b4] == 1 && action != 0xe &&
            action != 0x38 && !D_L30_001D6740_004CB6E0) { hero_change_state_vidcomic_us(0x73, 1); return 0; }
        if (hero_us.i[0x974] == 0x11 && !hero_us.b[0x285e]) hero_us.b[0x285f]++;
        else hero_us.b[0x285f] = 0;
        if (hero_us.h[0x109]) {
            hero_us.i[0x971] = hero_us.i[0x974]; hero_us.i[0x972] = oldStep; hero_us.i[0x6e] = hero_us.i[0x976];
            return 0;
        }
        hero_us.i[0x973] = 4;
        if ((u32)(action - 0x28) < 2) hero_us.u[0xa03] = 3; else hero_us.u[0xa03] = 0x50;
        if (hero_us.i[0x971] == 0x7 || hero_us.i[0x971] == 0xf || hero_us.i[0x971] == 0xd ||
            (hero_us.i[0x971] == 0xb && hero_us.i[0x975] != 0x4) || hero_us.i[0x971] == 0x69) {
            oldWeapon = hero_us.b[0x147f];
            hero_footstep_sound(oldWeapon, 0, 0, 30);
            hero_footstep_sound(oldWeapon, 1, 0, 30);
        }
        (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120));
        if (hero_us.i[0x971] != 0x12 && hero_us.b[0x1476] && hero_us.f[0x22] < hero_us.f[0xd4] + 0.5f)
            hero_water_splash_us(3, 0x10, 0);
        if (hero_us.i[0x971] == 0x6b) hero_play_sound(8, 0);
        hero_us.f[0x118] = hero_us.f[0x22]; hero_us.f[0x13c] = 0.00825f; hero_us.i[0x106] = -1; hero_us.f[0x134] = 0.0055555557f; hero_us.b[0x46e] = 0; hero_us.b[0x46c] = 0; hero_us.u[0x120] = 0; hero_us.u[0x121] = 0; hero_us.b[0x46d] = 0; hero_us.f[0x135] = 0.0030555557f; hero_us.f[0x138] = 2.5f; hero_us.uh[0x27c] = hero_us.b[0x1474]; hero_us.uh[0x275] = 0x50; hero_us.uh[0x27a] = 0; hero_us.b[0x4fc] = 0; hero_us.b[0x4fe] = 0; hero_us.b[0x4ff] = 0; hero_us.uh[0x27d] = 0x46; hero_us.uh[0x27b] = 0; hero_us.f[0x139] = 0.5f; hero_us.f[0x11d] = 0.10283334f; hero_us.f[0x119] = 0.25016388f; hero_us.f[0x11c] = 0.8333334f; hero_us.f[0x10a] = 0.0f; hero_us.b[0x46f] = 0; hero_us.uh[0x142e] = 0;
        if (hero_us.i[0x971] == 0x7 || hero_us.i[0x971] == 0x69) {
            hero_us.f[0x11e] = 1.42f; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 18.0f; hero_us.f[0x127] = 30.0f;
            hero_us.f[0x128] = 12.0f; hero_us.f[0x137] = 2.7f; hero_us.f[0x136] = 1.42f; hero_us.uh[0x274] = 17; hero_us.h[0x23e] = 1;
            hero_us.b[0x4fc] = 1; hero_us.b[0x4fe] = 1; hero_us.b[0x4ff] = 1;
            if (level_current_us == 0) {
                hero_us.f[0x136] = hero_jump_height_override_us; hero_us.uh[0x27b] = 0xaa; hero_us.uh[0x27d] = 0xaa; hero_us.f[0x137] = hero_jump_height_max_override_us;
                hero_us.f[0x11e] = hero_jump_height_override_us; hero_us.f[0x13c] = D_L30_001DBBB8 * 0.00027777778f; hero_us.u[0xa03] = 0;
            }
            hero_us.f[0x10a] = hero_us.f[0x13c] * 1.17f;
        }
        else if (hero_us.i[0x971] == 0x86) {
            hero_us.f[0x11e] = hero_state86_jump_height_us; hero_us.h[0x23e] = 1; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 18.0f;
            hero_us.f[0x127] = 30.0f; hero_us.f[0x128] = 12.0f; hero_us.f[0x137] = hero_state86_jump_height_us + 0.5f;
            hero_us.f[0x136] = hero_state86_jump_height_us; hero_us.uh[0x274] = 17; hero_us.uh[0x275] = 400; hero_us.f[0x138] = 300.0f;
            hero_us.f[0x13c] = hero_state86_jump_gravity_l30_us * 0.00027777778f; hero_us.uh[0x27b] = 1200; hero_us.uh[0x27d] = 1200;
            hero_us.f[0x11d] = 0.116666675f;
            if (camera_setting_us != 2) {
                initialize_moby_transform_history(hero_us.ptr[0x970], (char *)(hero_us.b + 0x1b90));
                moby_trail_add((MobyTransformTrail *)(hero_us.b + 0x1b90), 70, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_us.b + 0x1b90), 35, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_us.b + 0x1b90), 17, 6, 0.0f);
            }
        }
        else if (hero_us.i[0x971] == 0x12) {
            hero_us.f[0x11e] = 0.1f; hero_us.h[0x23e] = 2; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 18.0f; hero_us.f[0x127] = 28.0f;
            hero_us.f[0x128] = 14.0f; hero_us.f[0x137] = 0.2f; hero_us.f[0x136] = 0.1f; hero_us.uh[0x274] = 10; hero_us.b[0x4ff] = 1;
            if (hero_us.f[0xa12] < 1.25f) {
                hero_us.f[0x136] = 1.95f; hero_us.h[0x23e] = 5; hero_us.f[0x137] = 1.98f; hero_us.f[0x11e] = hero_us.f[0x136];
            } else {
                hero_set_up_component((HeroVecQword *)(hero_us.b + 0xf0), (HeroVecQword *)(hero_us.b + 0xf0), hero_us.f[0x120]);
                hero_us.f[0x136] = 1.95f; hero_us.h[0x23e] = 5; hero_us.f[0x137] = 1.98f; hero_us.f[0x11e] = hero_us.f[0x136];
            }
            hero_us.b[0x25e8] = 1;
        }
        else if (hero_us.i[0x971] == 0x38) {
            hero_us.f[0x11e] = 5.5f; hero_us.h[0x23e] = 5; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 18.0f;
            hero_us.f[0x127] = 26.0f; hero_us.f[0x128] = 13.0f; hero_us.f[0x137] = 5.55f; hero_us.f[0x136] = 5.5f;
            hero_us.uh[0x274] = 2; hero_us.uh[0x275] = 120; hero_us.b[0x46f] = 1;
            hero_damage_us(1);
            player_bolts_us[0x5a] = 0; player_bolts_us[0x5b] = 0;
            if (hero_was_in_state_within(0x38, 120) || hero_us.i[0xa14] == 0) {
                hero_us.i[0x6dc]++;
                if (hero_us.i[0x6dc] > 2 || hero_us.i[0xa14] == 0) {
                    if (*(s32 *)(*(u8 **)(hero_us.ptr[0x970] + 0x24) + 0x1A8)) hero_change_state_vidcomic_us(0x7e, 1);
                    else hero_change_state_vidcomic_us(0x39, 1);
                    return 0;
                }
            } else hero_us.i[0x6dc] = 0;
            hero_us.uh[0x27d] = 150; hero_us.f[0x13c] = 0.004166667f; hero_us.uh[0x276] = 5; hero_us.uh[0x277] = 4;
        }
        else if (hero_us.i[0x971] == 0x6b) {
            f32 height;
            hero_us.i[0x973] = 25;
            if (hero_us.f[0x22] < hero_us.f[0xd5]) height = hero_us.f[0xd5] - hero_us.f[0x22]; else height = hero_us.f[0x120];
            hero_us.f[0x11e] = height + 1.7f; hero_us.h[0x23e] = 5; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 18.0f; hero_us.f[0x127] = 30.0f;
            hero_us.f[0x128] = 12.0f; hero_us.f[0x137] = height + 1.75f; hero_us.f[0x136] = height + 1.7f; hero_us.uh[0x274] = 19; hero_us.b[0x46f] = 1;
        }
        else if (hero_us.i[0x971] == 0x28) {
            hero_us.f[0x11e] = 2.4f; hero_us.h[0x23e] = 5; hero_us.f[0x122] = 0.8f; hero_us.f[0x126] = 18.0f;
            hero_us.f[0x127] = 28.0f; hero_us.f[0x128] = 14.0f; hero_us.f[0x137] = 2.45f; hero_us.f[0x136] = 2.4f;
            hero_us.uh[0x274] = 17; hero_us.i[0x973] = 15; hero_us.f[0x13c] = 0.0075000003f; hero_us.i[0x18d] = 0;
        }
        else if (hero_us.i[0x971] == 0x29) {
            hero_us.f[0x11e] = 2.5f; hero_us.h[0x23e] = 2; hero_us.f[0x122] = 0.8f; hero_us.f[0x126] = 18.0f;
            hero_us.f[0x127] = 31.0f; hero_us.f[0x128] = 14.0f; hero_us.f[0x137] = 2.55f; hero_us.f[0x136] = 2.5f;
            hero_us.uh[0x274] = 10; hero_us.i[0x973] = 15; hero_us.f[0x13c] = 0.006666667f; hero_us.i[0x18d] = 0;
        }
        else if (hero_us.i[0x971] == 0x9) {
            hero_us.f[0x11e] = 1.42f; hero_us.h[0x23e] = 1; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 18.0f;
            hero_us.f[0x127] = 29.0f; hero_us.f[0x128] = 11.0f; hero_us.f[0x137] = 2.7f; hero_us.f[0x136] = 1.42f;
            hero_us.uh[0x274] = 17; hero_us.f[0x11d] = 0.10283334f;
            if (level_current_us == 0) {
                hero_us.f[0x136] = hero_jump_height_override_us; hero_us.uh[0x27b] = 0xaa; hero_us.uh[0x27d] = 0xaa; hero_us.f[0x137] = hero_jump_height_max_override_us;
                hero_us.f[0x11e] = hero_jump_height_override_us; hero_us.f[0x13c] = D_L30_001DBBB8 * 0.00027777778f;
            }
            hero_us.b[0x4fc] = 1;
            hero_us.b[0x4fe] = 1;
            hero_us.b[0x4ff] = 1;
        }
        else if (hero_us.i[0x971] == 0x73) {
            hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 18.0f; hero_us.f[0x127] = 30.0f; hero_us.f[0x128] = 12.0f; hero_us.f[0x137] = 2.75f; hero_us.f[0x11e] = 2.7f; hero_us.h[0x23e] = 5; hero_us.f[0x136] = 2.7f; hero_us.uh[0x274] = 5; hero_us.b[0x4fc] = 1; hero_us.b[0x46f] = 1; hero_us.b[0x4fe] = 0; hero_us.b[0x4ff] = 0;
            if (level_current_us == 0x15) {
                hero_us.f[0x11d] = 0.058615003f;
                if (hero_us.f[0x6d] > 0.058615003f) hero_us.f[0x6d] = 0.058615003f;
            }
        }
        else if (hero_us.i[0x971] == 0x45) {
            hero_us.f[0x11e] = 1.8f; hero_us.h[0x23e] = 1; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 15.0f; hero_us.f[0x127] = 22.0f;
            hero_us.f[0x128] = 12.0f; hero_us.f[0x137] = 1.85f; hero_us.f[0x136] = 1.8f; hero_us.uh[0x274] = 14;
            hero_us.f[0x13c] = 0.005277778f;
            pad_history_clear(0);
            hero_us.f[0x135] = 0.013888889f; hero_us.f[0x11d] = 0.055000003f;
        }
        else if (hero_us.i[0x971] == 0x54) {
            hero_us.f[0x11e] = 2.7f; hero_us.f[0x127] = 20.0f; hero_us.h[0x23e] = 1; hero_us.f[0x122] = 0.5f; hero_us.f[0x126] = 15.5f;
            hero_us.f[0x128] = 20.0f; hero_us.f[0x137] = 2.75f; hero_us.f[0x136] = 2.7f; hero_us.uh[0x274] = 10;
            hero_us.f[0x13c] = 0.0069444445f; hero_us.f[0x139] = 1.0f; hero_us.f[0x135] = 0.013888889f; hero_us.f[0x11d] = 0.083333336f;
        }
        else if (hero_us.i[0x971] == 0xa2) {
            hero_us.f[0x11e] = 3.5f; hero_us.h[0x23e] = 1; hero_us.f[0x122] = 1.2f; hero_us.f[0x126] = 13.0f;
            hero_us.f[0x127] = 18.0f; hero_us.f[0x128] = 18.0f; hero_us.f[0x137] = 7.5f; hero_us.f[0x136] = 3.5f;
            hero_us.uh[0x274] = 23; hero_us.f[0x13c] = 0.026944445f; hero_us.f[0x11c] = 0.5f; hero_us.f[0x139] = 1.0f;
            hero_play_sound(12, 0);
            hero_us.f[0x135] = 0.019444445f; hero_us.f[0x11d] = 0.15f;
        }
        else if (hero_us.i[0x971] == 0xac) {
            hero_us.f[0x11e] = 7.5f; hero_us.h[0x23e] = 1; hero_us.f[0x122] = 1.2f; hero_us.f[0x126] = 14.0f;
            hero_us.f[0x127] = 20.0f; hero_us.f[0x128] = 20.0f; hero_us.f[0x137] = 7.7f; hero_us.f[0x136] = 7.5f;
            hero_us.uh[0x274] = 3; hero_us.f[0x13c] = 0.013888889f; hero_us.f[0x11c] = 0.5f; hero_us.f[0x139] = 1.0f;
            hero_us.f[0x135] = 0.019444445f; hero_us.f[0x11d] = 0.15f;
        }
        else if (hero_us.i[0x971] == 0xa7) {
            hero_us.f[0x11e] = 7.7f; hero_us.h[0x23e] = 10; hero_us.f[0x122] = 1.2f; hero_us.f[0x126] = 13.0f;
            hero_us.f[0x127] = 22.0f; hero_us.f[0x128] = 35.0f; hero_us.f[0x137] = 7.75f; hero_us.f[0x136] = 7.7f;
            hero_us.uh[0x274] = 5; hero_us.f[0x11c] = 0.5f; hero_us.f[0x139] = 1.0f; hero_us.f[0x135] = hero_us.f[0x13c] = 0.019444445f;
            hero_us.h[0xd95] = 37; hero_us.i[0x6cb] = hero_us.h[0xd94];
            hero_us.f[0x12e] = func_00389380(hero_us.f[0x26], 3.1415927f);
            hero_us.f[0x11d] = 0.15f;
        }
        else if (hero_us.i[0x971] == 0xa) {
            hero_us.f[0x11e] = 1.9f; hero_us.h[0x23e] = 5; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 18.0f; hero_us.f[0x127] = 29.0f;
            hero_us.f[0x128] = 10.0f; hero_us.f[0x137] = 1.95f; hero_us.f[0x136] = 1.9f; hero_us.uh[0x274] = 14;
            hero_us.f[0x13c] = 0.0030555557f; hero_us.b[0x4fe] = 1; hero_us.uh[0x275] = 120; hero_us.uh[0x27d] = 90;
            hero_us.uh[0x27b] = 0x46;
        }
        else if (hero_us.i[0x971] == 0x10) {
            hero_us.h[0x23e] = 5; hero_us.f[0x11e] = 1.5f; hero_us.f[0x122] = 0.8f; hero_us.f[0x126] = 18.0f; hero_us.f[0x127] = 30.0f;
            hero_us.f[0x128] = 11.0f; hero_us.f[0x137] = 1.55f; hero_us.f[0x136] = 1.5f; hero_us.uh[0x274] = 1;
            rumble_start_id(20, 0);
            hero_us.f[0x137] = 0.9f; hero_us.f[0x11e] = 0.4f; hero_us.f[0x136] = 0.4f;
            if (hero_us.f[0x61] < 0.33333334f && camera_setting_us != 2) {
                initialize_moby_transform_history(hero_us.ptr[0x970], (char *)(hero_us.b + 0x1b90));
                moby_trail_add((MobyTransformTrail *)(hero_us.b + 0x1b90), 40, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_us.b + 0x1b90), 20, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_us.b + 0x1b90), 10, 6, 0.0f);
            }
            hero_us.b[0x4fe] = 1; hero_us.f[0x109] = 0.19166668f; hero_us.f[0x13c] = 0.002361111f; hero_us.f[0x134] = 0.012222223f;
            hero_us.f[0x135] = 0.013888889f;
        }
        else if (hero_us.i[0x971] == 0x1b) {
            hero_us.f[0x11e] = 2.0f; hero_us.h[0x23e] = 4; hero_us.f[0x122] = 0.85f; hero_us.f[0x126] = 20.0f;
            hero_us.f[0x127] = 29.0f; hero_us.f[0x128] = 19.0f; hero_us.f[0x137] = 2.05f; hero_us.f[0x136] = 2.0f;
            hero_us.f[0x139] = 1.0f; hero_us.f[0x13c] = 0.0069444445f; hero_us.uh[0x274] = 1; hero_us.i[0x123] = 0;
            hero_us.b[0x46f] = 1; hero_us.b[0x25f0] = 1; hero_us.b[0x25ed] = 1; hero_us.b[0x4fe] = 1;
        }
        else if (hero_us.i[0x971] == 0x48) {
            hero_us.f[0x11e] = 1.55f; hero_us.f[0x127] = 14.0f; hero_us.h[0x23e] = 13; hero_us.f[0x122] = 0.85f;
            hero_us.f[0x126] = 8.0f; hero_us.f[0x128] = 14.0f; hero_us.f[0x137] = 1.59f; hero_us.f[0x136] = 1.55f;
            hero_us.uh[0x274] = 1; hero_us.i[0x123] = 0; hero_us.f[0x13c] = 0.007777778f;
        }
        else if (hero_us.i[0x971] == 0x11) {
            hero_us.h[0x23e] = 9; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 12.0f; hero_us.f[0x127] = 20.0f;
            hero_us.f[0x128] = 10.0f; hero_us.uh[0x274] = 12;
            if (hero_us.b[0x285e]) {
                f32 lim = 7.0f, w = hero_us.f[0xa18];
                hero_us.f[0x11a] = 0.08166667f; hero_us.f[0x137] = 3.35f; hero_us.f[0x136] = 3.3f;
                if (w > lim) {
                    f32 t = (w - lim) / 4.2f;
                    if (t > 0.7f) t = 0.7f;
                    t += 1.0f;
                    hero_us.f[0x11a] = t * 0.08166667f;
                }
            } else {
                hero_us.f[0x11a] = 0.028333336f; hero_us.f[0x137] = 1.85f; hero_us.f[0x136] = 1.8f;
            }
            hero_us.b[0x46f] = 1; hero_us.f[0x11e] = hero_us.f[0x136];
            rumble_start_id(0x1b, 0);
            hero_us.uh[0x27d] = 0x50; hero_us.f[0x13c] = 0.008055556f; (*(u128_t *)(hero_us.b + 0x4c0) = *(u128_t *)(hero_us.b + 0x4b0));
            hero_us.uh[0x142e] = 1; hero_us.b[0x25e8] = 1; hero_us.b[0x4fc] = 1;
        }
        else if (hero_us.i[0x971] == 0xd) {
            hero_us.h[0x23e] = 9; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 26.0f; hero_us.f[0x127] = 38.0f;
            hero_us.f[0x128] = 18.0f; hero_us.f[0x137] = 4.07f; hero_us.f[0x11e] = 4.0f;
            hero_us.f[0x136] = 4.0f; hero_us.uh[0x274] = 14;
            rumble_start_id(20, 0);
            hero_us.f[0x138] = 4.5f; hero_us.uh[0x275] = 120; hero_us.f[0x11d] = 0.031666666f; hero_us.uh[0x27b] = 37;
            if (hero_us.f[0x61] < 0.33333334f && camera_setting_us != 2) {
                initialize_moby_transform_history(hero_us.ptr[0x970], (char *)(hero_us.b + 0x1b90));
                moby_trail_add((MobyTransformTrail *)(hero_us.b + 0x1b90), 40, 3, 0.0f);
                moby_trail_add((MobyTransformTrail *)(hero_us.b + 0x1b90), 20, 5, 0.0f);
            }
            hero_us.b[0x4fe] = 1;
        }
        else if (hero_us.i[0x971] == 0xf) {
            hero_us.f[0x11e] = 1.65f; hero_us.h[0x23e] = 9; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 50.0f;
            hero_us.f[0x127] = 64.0f; hero_us.f[0x128] = 28.0f; hero_us.f[0x137] = 1.7f; hero_us.f[0x136] = 1.65f;
            hero_us.uh[0x274] = 5; hero_us.f[0x138] = 4.5f; hero_us.uh[0x275] = 0x82; hero_us.f[0x11d] = 0.055000003f;
            hero_us.uh[0x27b] = 0x55; hero_us.uh[0xe8] = 0x46; hero_us.b[0x46d] = 1;
            if (display_is_50hz_us) hero_us.i[0x100] = 0x22; else hero_us.i[0x100] = 0x23;
            hero_us.i[0x101] = hero_us.i[0x100] + 0x24;
            hero_us.f[0x102] = 29.0f;
            hero_us.f[0x103] = 50.0f;
            hero_us.u[0x104] = 0x56;
            hero_us.ptr[0x105] = D_L30_001DBD28;
            hero_us.b[0x4fe] = 1;

        }
        else if (hero_us.i[0x971] == 0xe) {
            f32 h = hero_us.f[0xcf], v = 0.7f;
            if (h < 2.0f) v = (2.5f - h) * 0.5f + v;
            hero_us.f[0x11e] = v; hero_us.h[0x23e] = -1; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 32.0f; hero_us.f[0x127] = 43.0f; hero_us.f[0x128] = 19.0f; hero_us.f[0x137] = v + 0.05f; hero_us.f[0x136] = v; hero_us.uh[0x274] = 14; hero_us.f[0x139] = 1.0f; hero_us.f[0x11d] = 0.07916667f; hero_us.uh[0x27b] = 0x1e;
        }
        else if (hero_us.i[0x971] == 0xb) {
            hero_us.f[0x11e] = 3.2f; hero_us.h[0x23e] = 1; hero_us.f[0x122] = 0.6f; hero_us.f[0x126] = 18.0f; hero_us.f[0x127] = 31.0f; hero_us.f[0x128] = 24.0f; hero_us.f[0x137] = 3.25f; hero_us.f[0x136] = 3.2f; hero_us.uh[0x274] = 14; hero_us.f[0x138] = 4.5f; hero_us.uh[0x27d] = 0x32; hero_us.f[0x139] = 1.0f; hero_us.b[0x46f] = 1;
            hero_us.f[0x125] = hero_yaw_back(10);
            (*(u128_t *)(hero_us.b + 0x450) = *(u128_t *)(hero_us.b + 0x0));
            hero_us.i[0x129] = hero_strafe_side();
            hero_us.f[0x124] = hero_us.f[0x68];
            (*(u128_t *)(hero_us.b + 0x440) = *(u128_t *)(hero_us.b + 0x190));
            if (hero_us.f[0x5d] > 0.025000002f) hero_us.f[0x12a] = hero_us.f[0x5d];
            else hero_us.f[0x12a] = 0.0f;
            hero_us.u[0x12b] = 0;
            hero_us.b[0x4fc] = 1;
            if ((hero_us.h[0xa1a] || (hero_us.i[0x5ac] == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero_us.f[0xa0e] > 0.3f) {
                hero_stick_move_vidcomic(0, hero_us.f[0x6c]);

                hero_us.f[0x124] = hero_us.f[0x68];
                (*(u128_t *)(hero_us.b + 0x440) = *(u128_t *)(hero_us.b + 0x1420));
                hero_us.f[0x12b] = 0.083333336f;
                hero_us.b[0x4fd] = 1;
            } else hero_us.b[0x4fd] = 0;
            hero_us.b[0x4fe] = 1;
        }
        if (hero_us.f[0x138] == 0.0f) hero_us.f[0x138] = hero_us.f[0x11e] * 1.5f;
        if (!animate) goto finish;
        if (hero_us.i[0x971] == 0x7 || hero_us.i[0x971] == 0x69) hero_anim_set(7, 1, -4.0f);
        else if (hero_us.i[0x971] == 0x73) hero_anim_set(7, 0, 5.0f);
        else if (hero_us.i[0x971] == 0x86) hero_anim_set(7, 0, 5.0f);
        else if (hero_us.i[0x971] == 0x12) hero_anim_set(0x59, 1, -4.0f);
        else if (hero_us.i[0x971] == 0x38) hero_anim_set(0x3e, 0, 4.0f);
        else if (hero_us.i[0x971] == 0x6b) hero_anim_set(7, 0, 5.0f);
        else if (hero_us.i[0x971] == 0x28) hero_anim_set(0x48, 4, 5.0f);
        else if (hero_us.i[0x971] == 0x29) {
            s32 turn = 0x1e;
            if (func_00389468(hero_us.f[0x26], func_00388A28(hero_us.f[0x15c] - hero_us.f[0x16c], hero_us.f[0x15d] - hero_us.f[0x16d])) > 1.5707964f) turn = 0x1f;
            hero_anim_set(turn, 0, 5.0f);
        }
        else if (hero_us.i[0x971] == 0x9) {
            index = (s32)hero_us.f[0x306];
            animation_41 = 8;
            if (hero_sequence_passthrough(objectSnapshot[0x42]) == 4) animation_41 = hero_jump_sequence_by_frame_us[index];
            hero_anim_set(animation_41, 0, 5.0f);
        }
        else if (hero_us.i[0x971] == 0x45) hero_anim_set(0x16, 5, 5.0f);
        else if (hero_us.i[0x971] == 0x54) hero_anim_set(3, 5, 3.0f);
        else if (hero_us.i[0x971] == 0xa2) {
            if (hero_us.i[0x975] == 1) {
                hero_us.f[0x126] = 14.0f; hero_us.f[0x128] = hero_us.f[0x127] = 20.0f;
                hero_anim_set(vidcomic_armed_sequence(0x3c), 5, 4.0f);
            } else hero_anim_set(vidcomic_armed_sequence(0x2c), 4, 3.0f);
        }
        else if (hero_us.i[0x971] == 0xac) hero_anim_set(0x41, 0, 5.0f);
        else if (hero_us.i[0x971] == 0xa7) hero_anim_set(0x32, 6, 4.0f);
        else if (hero_us.i[0x971] == 0xa) hero_anim_set(0x12, 0, 5.0f);
        else if (hero_us.i[0x971] == 0x10) {
            if (hero_us.i[0x975] == 4 || (hero_us.i[0x974] == 4 && hero_us.i[0x6e] < 7)) {
                hero_anim_set(0x26, 0, 8.0f);
                hero_us.uh[0x23e] += 3;
            } else hero_anim_set(0x26, 0, 5.0f);
        }
        else if (hero_us.i[0x971] == 0x1b) hero_anim_set(0x22, 2, 3.0f);
        else if (hero_us.i[0x971] == 0x48) hero_anim_set(9, 0, 4.0f);
        else if (hero_us.i[0x971] == 0x11) hero_anim_set(0x23, 2, 7.0f);
        else if (hero_us.i[0x971] == 0xd) hero_anim_set(0x11, 0, 5.0f);
        else if (hero_us.i[0x971] == 0xe) { hero_anim_set(0x16, 3, 7.0f); hero_us.f[0x300] = 0.8f; }
        else if (hero_us.i[0x971] == 0xf) hero_anim_set(0x15, 0, 5.0f);
        else if (hero_us.i[0x971] == 0xb) {
            s32 a = hero_us.i[0x129] + 0x1c;
            if (D_001D545C_b[0xd]) {
                if (a == 0x1c) a = 0x1d;
                else if (a == 0x1d) a = 0x1c;
            }
            if (hero_us.i[0x975] == 4) { hero_anim_set(a, 1, 4.0f); hero_us.h[0x23e] = 1; }
            else hero_anim_set(a, 0, 5.0f);
        }
        goto finish;
    case 0x13: case 0x14: case 0x15: case 0x22: case 0x4d: case 0x88:
        if (hero_us.h[0x1445] && hero_us.i[0x971] == 0x15) {
            hero_us.i[0x971] = hero_us.i[0x974]; hero_us.i[0x972] = oldStep; hero_us.i[0x6e] = hero_us.i[0x976];
            return 0;
        }
        hero_us.i[0x973] = 6;
        if (hero_us.i[0x5ac] == 2 && (u32)(hero_us.i[0x971] - 0x13) < 3) {
            if (usage_records_us[1].count < 0xFFFF) usage_records_us[1].count++;
            if (play_time_ticks_us > usage_records_us[1].maximum) usage_records_us[1].maximum = play_time_ticks_us;
            usage_records_us[1].levels = (usage_records_us[1].levels | (1u << level_current_us)) | 0x80000000u;
            if (hero_us.i[0x48a] == 0x7f && ammo_get(-1)) whip_throw_us();
            else wrench_throw_us();
            hero_us.i[0x971] = hero_us.i[0x974]; hero_us.i[0x973] = hero_us.i[0x975];
            return 0;
        }
        if (hero_us.i[0x48a] == 0x7f && !ammo_get(-1)) {
            hero_us.i[0x971] = hero_us.i[0x974]; hero_us.i[0x973] = hero_us.i[0x975];
            return 0;
        }
        if (action != 0x88) hero_us.u[0xa03] = 0;
        hero_us.f[0x2f5] = 1.0f; hero_us.i[0x2f2] = 0; hero_us.u[0x2f1] = 0; hero_us.uh[0x5ef] = 0;
        switch (hero_us.i[0x971]) {
        case 0x14:
            if (usage_records_us[0].count < 0xFFFF) usage_records_us[0].count++;
            if (play_time_ticks_us > usage_records_us[0].maximum) usage_records_us[0].maximum = play_time_ticks_us;
            usage_records_us[0].levels = (usage_records_us[0].levels | (1u << level_current_us)) | 0x80000000u;
            hero_us.u[0xa03] = 0x50; hero_us.h[0x5ee] = 4; hero_us.i[0x98c] = 0;
            hero_auto_aim(8.0f, 1.0471976f, -1.0f); hero_us.u[0x2f8] = 0;
            if (animate) {
                selected_14 = hero_us.i[0x974] == 0xb && hero_us.i[0x976] < 42 ? 17 : 11;
                ammo_use(-1, 1);
                D_L30_001DDAA4_004CB6E0 = 1;
                hero_anim_set(0x28, 4, (f32)selected_14);
                animation_14 = hero_item_moby_in_slot(0);
                if (moby_is_wrench((u8 *)animation_14)) func_003BE4F0((u8 *)animation_14, 10, 4, selected_14 + 2);
            }
            goto finish;
        case 0x15:
            if (usage_records_us[1].count < 0xFFFF) usage_records_us[1].count++;
            if (play_time_ticks_us > usage_records_us[1].maximum) usage_records_us[1].maximum = play_time_ticks_us;
            usage_records_us[1].levels = (usage_records_us[1].levels | (1u << level_current_us)) | 0x80000000u;
            hero_us.h[0x5ee] = 3; hero_us.i[0x98c] = 0;
            hero_auto_aim(14.0f, 0.5235988f, -1.0f);
            hero_us.u[0x2fb] = hero_us.u[0x2fb] == 0;
            if (hero_us.h[0xa1a] || (hero_us.i[0x5ac] == 1 && pad_pressed_within(0x28, 2, 0, 0))) {
                hero_us.i[0x2f2] = 1; hero_us.f[0x2f3] = hero_us.f[0x26];
            }
            if (animate) {
                selected_15 = hero_us.ptr[0x970][0x43] == 0x1A ? 3 : 5;
                if (hero_us.i[0x974] == 0x1) selected_15 = 17;
                hero_anim_set(0x1A, 0, (f32)selected_15); hero_queue_sequence(6, 21);
            }
            goto finish;
        case 0x88:
            hero_us.h[0x5ee] = 3;
            if (animate) {
                selected_83 = hero_us.ptr[0x970][0x43] == 0x1A ? 3 : 10;
                if (hero_us.i[0x974] == 0x1) selected_83 = 17;
                hero_anim_set(0x1A, 0, (f32)selected_83);
            }
            goto finish;
        case 0x13:
        {
        s32 *entry = hero_attack_rows_vidcomic_us[hero_us.h[0x5ee]];
        hero_us.i[0x98c] = 0; mode = 0;
        if ((hero_us.i[0x974] == 0x13 && (f32)entry[2] > hero_us.f[0x306]) ||
            (hero_us.i[0x977] == 0x13 && hero_us.i[0x6e] + hero_us.i[0x976] < 27)) mode = (entry[1] + 1) % 3;
        }
        hero_us.h[0x5ee] = mode;
        hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
        if (animate) {
            current = 0;
            if (mode == 0) { ammo_use(-1, 1); selected_13 = 5; D_L30_001DDAA4_004CB6E0 = 1; }
            else if (mode == 1) { ammo_use(-1, 1); current = 2; D_L30_001DDAA4_004CB6E0 = 1; selected_13 = 7; }
            else { ammo_use(-1, 1); current = 4; D_L30_001DDAA4_004CB6E0 = 1; selected_13 = 7; }
            if (hero_us.i[0x2f2] && mode < 2) {
                if (hero_us.b[0x25f4]) angle_13 = hero_frame_yaw((hero_us.b + 0xba0), 0);
                else angle_13 = func_00389468(hero_us.f[0x2f3], hero_us.f[0x26]);
                selected_13 += (s32)(angle_13 * 1.5f);
            }
            current /= 2;
            hero_anim_set(mode + 0x17, current, (f32)selected_13);
            animation_13 = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)animation_13)) moby_anim_blend_flags((u8 *)animation_13, mode + 3, current, selected_13, 0x10);
        }
        goto finish;
        case 0x4d: {
            s32 m4d;
            s32 *row = hero_attack_rows_vidcomic_us[hero_us.h[0x5ee]];
            m4d = 0;
            if ((hero_us.i[0x975] == 0x6 || (hero_us.i[0x978] == 0x6 && (u32)(hero_us.ptr[0x970][0x43] - 15) < 2)) &&
                row[0] == 0 && (f32)row[2] > hero_us.f[0x306]) m4d = (row[1] + 1) % 2;
            hero_us.h[0x5ee] = m4d + 7;
            hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            if (animate) hero_anim_set(m4d + 0xF, 2, 4.0f);
            goto finish; }
        case 0x22:
            if (animate) hero_anim_set(0x29, 7, 9.0f);
            goto finish;
        }
        goto finish;
    case 0x72:
        hero_us.i[0x973] = 6; hero_us.uh[0x5ef] = 0;
        if (hero_us.i[0x974] == 0x72) hero_us.h[0x5ee] = hero_attack_rows_vidcomic_us[hero_us.h[0x5ee]][1] == 0 ? 6 : 5;
        else hero_us.h[0x5ee] = 5;
        {
            s32 kind = hero_attack_rows_vidcomic_us[hero_us.h[0x5ee]][1];
            s32 still;
            u32 object;
            if (!animate) goto finish;
            still = kind == 0;
            hero_anim_set(kind + 0x17, still, 5.0f);
            object = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)object)) func_003BE4F0((u8 *)object, kind + 0xC, still, 5);
        }
        goto finish;
    case 0x2a:
        hero_us.i[0x973] = 15; hero_us.uh[0x5ef] = 0;
        if (hero_us.i[0x974] == 0x2a) hero_us.h[0x5ee] = hero_us.h[0x5ee] == 0; else hero_us.h[0x5ee] = 0;
        if (!animate) goto finish;
        hero_anim_set(hero_us.h[0x5ee] + 0x46, 0, 4.0f);
        {
            u32 object = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)object)) func_003BE4F0((u8 *)object, hero_us.h[0x5ee] + 0xC, 0, 4);
        }
        goto finish;
    case 0x7c:
        hero_us.i[0x973] = 10; hero_us.u[0xa03] = 0;
        hero_us.f[0x2f4] = func_00389380(hero_us.f[0x26], 3.1415927f);
        func_003886E8((hero_us.b + 0xbb0), (hero_us.b + 0x0), -1.0f); hero_us.f[0x6d] = 0.15f;
        if (!animate) goto finish;
        hero_anim_set(0x27, 5, 8.0f); goto finish;
    case 0x16:
        hero_us.u[0xa03] = 0; hero_us.i[0x973] = 7;
        hero_scale_velocity(0.5f); rumble_start_id(18, 0);
        hero_us.uh[0x107] = 0x2d; (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120)); func_003BF640((f32 *)(hero_us.b + 0xf0), 0.116666675f);
        hit_44 = damage_queue_get(hero_us.ptr[0x970], 1, 0);
        if (hit_44) hero_damage_us((s32)(*(f32 *)(hit_44 + 0x2C)));
        else hero_damage_us(1);
        hero_us.uh[0xee] = 77;
        if (!animate) goto finish;
        hero_anim_set(0x10, 3, -3.0f);
        *(f32 *)(hero_us.ptr[0x970] + 0x44) = hero_anim_blend_curves_vidcomic_us[hero_us.i[0x304]][hero_us.i[0x305]++];
        goto finish;
    case 0x91:
        hero_us.i[0x973] = 7; hero_us.u[0xa03] = 0; hero_scale_velocity(0.5f);
        hero_us.b[0x25ed] = 1; rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero_us.ptr[0x970], 8, 0);
        if (hit_45) hero_damage_us((s32)(*(f32 *)(hit_45 + 0x2C)));
        else hero_damage_us(1);
        hero_us.uh[0xee] = 77;
        if (!animate) goto finish;
        hero_anim_set(0x74, 1, -3.0f);
        *(f32 *)(hero_us.ptr[0x970] + 0x44) = hero_anim_blend_curves_vidcomic_us[hero_us.i[0x304]][hero_us.i[0x305]++];
        goto finish;
    case 0x6a:
        hero_us.i[0x973] = 0x19; hero_us.u[0xa03] = 0; hero_us.i[0x6dc]++;
        hero_play_sound(7, 0);
        hero_us.i[0xf0] = 0; hero_us.u[0x6c] = 0; hero_us.u[0x6d] = 0; hero_us.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 8.0f); goto finish;
    case 0x7d:
        hero_us.i[0x973] = 0x19; hero_us.uh[0xf8] = 10000; hero_us.u[0xa03] = 0;
        hero_play_sound(7, 0);
        hero_us.i[0x45a] = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 8.0f); goto finish;
    case 0x7e:
        hero_us.i[0x973] = 20; hero_us.f[0xd5] = hero_us.f[0xce]; hero_us.uh[0xf8] = 10000;
        hero_us.i[0xa14] = 0; hero_us.u[0xa03] = 0; hero_play_sound(7, 0);
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 8.0f); goto finish;
    case 0x7f:
        hero_us.i[0x973] = 20; hero_us.uh[0xf8] = 10000; hero_us.f[0xd5] = hero_us.f[0xce];
        hero_us.u[0xa03] = 0; hero_us.i[0xa14] = 0;
        *(u128_t *)(hero_us.ptr[0x2fe] + 0x10) = *(u128_t *)(hero_us.b + 0x80);
        func_0039FE80(7, 0, hero_us.ptr[0x2fe]);
        if (!animate) goto finish;
        hero_anim_set(0x11, 0, 8.0f); goto finish;
    case 0x3f:
        hero_us.i[0x973] = 0; hero_us.u[0xa03] = 0;
        if (hero_us.b[0x147c] && hero_us.h[0x1b6] == 0) { hero_change_state_vidcomic_us(0x4e, 1); return 0; }
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 9.0f); goto finish;
    case 0x4b:
        hero_us.i[0x973] = 5; hero_us.u[0xa03] = 0;
        if (hero_us.f[0x5c] > 0.075f) hero_scale_velocity(0.075f / hero_us.f[0x5c]);
        (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x110));
        if (!animate) goto finish;
        hero_anim_set(14, 0, 12.0f); goto finish;
    case 0x4f:
        hero_us.i[0x973] = 0; hero_us.u[0xa03] = 0; qzero(hero_us.b + 0xf0);
        if (!animate) goto finish;
        hero_anim_set(0x20, 2, 4.0f); goto finish;
    case 0x41:
        hero_us.i[0x973] = 2; (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120)); hero_us.f[0x281] = 0.0019444445f; hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 8.0f); goto finish;
    case 0x44:
        hero_us.i[0x973] = 2; hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 8.0f); goto finish;
    case 0x4e:
        hero_us.i[0x973] = 2; (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120)); hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 12.0f); goto finish;
    case 0x42:
        hero_us.i[0x973] = 7; hero_us.u[0xa03] = 0;
        hero_scale_velocity(0.5f);
        (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120)); func_003BF640((f32 *)(hero_us.b + 0xf0), 0.083333336f);
        hit_52 = damage_queue_get(hero_us.ptr[0x970], 1, 0);
        if (hit_52) hero_damage_us((s32)(*(f32 *)(hit_52 + 0x2C)));
        else hero_damage_us(1);
        hero_us.uh[0x107] = 0x2d;
        if (hero_us.i[0xa14] <= 0) { hero_change_state_vidcomic_us(0x43, 1); rumble_start_id(18, 0); return 0; }
        rumble_start_id(18, 0);
        hero_us.uh[0xee] = 0x32;
        if (!animate) goto finish;
        hero_anim_set(6, 3, -3.0f);
        *(f32 *)(hero_us.ptr[0x970] + 0x44) = hero_anim_blend_curves_vidcomic_us[hero_us.i[0x304]][hero_us.i[0x305]++];
        goto finish;
    case 0x40:
        if (hero_us.b[0x147c] && hero_us.h[0x1b6] == 0) { hero_change_state_vidcomic_us(0x4e, 1); return 0; }
        hero_us.i[0x973] = 1; hero_us.u[0xa03] = 0;
        hero_us.f[0x6d] = func_003887A0((hero_us.b + 0x120));
        if (hero_us.i[0x974] == 0x3) hero_us.u[0x6d] = 0;
        if (hero_us.i[0x975] == 0x0) hero_us.f[0x6d] = func_003887A0((hero_us.b + 0x160));
        hero_us.b[0x3ec] = 0; hero_us.b[0x3ef] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x19, 0, 8.0f); goto finish;
    case 0x43:
        hero_us.i[0x973] = 20; (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120)); hero_us.i[0xa14] = 0; hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 2, 4.0f); goto finish;
    case 0x46:
        hero_us.i[0x973] = 3; hero_us.u[0xa03] = 13;
        hero_us.f[0x14b] = 0.0033333334f; hero_us.f[0x14c] = hero_us.f[0x22];
        if (hero_us.i[0x975] == 0x4) { hero_us.f[0x14b] = hero_us.f[0x13c]; hero_us.f[0x14c] = hero_us.f[0x118]; }
        if (!animate) goto finish;
        hero_anim_set(8, 14, 7.0f); goto finish;
    case 0x47:
        hero_us.i[0x973] = 3; hero_us.u[0xa03] = 13;
        if (!animate) goto finish;
        hero_anim_set(10, 0, 6.0f); goto finish;
    case 0x49:
        hero_us.i[0x973] = 3; hero_us.u[0xa03] = 13;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 6.0f); goto finish;
    case 0x4a:
        hero_us.i[0x973] = 3; hero_us.u[0xa03] = 13;
        if (!animate) goto finish;
        hero_anim_set(12, 0, 6.0f); goto finish;
    case 0x9d: {
        s32 a, b, m, n = 2;
        hero_us.i[0x973] = 6; hero_us.u[0xa03] = 0; a = 0x21; b = 0x13; m = 0; hero_us.i[0x6e] = 0;
        if (hero_was_in_state_within(0x9d, 10)) {
            switch (hero_us.h[0x5ee]) {
            case 0: a = 0x22; b = 9; m = 1; break;
            case 1: a = 0x23; b = 5; m = 2; break;
            }
        }
        hero_us.h[0x5ee] = m;
        pad_history_clear(0);
        if (animate) hero_anim_set(a, b, n);
        goto finish; }
    case 0xab:
        hero_us.i[0x973] = 0x24; hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, 9.0f); goto finish;
    case 0xad: {
        s32 count;
        f32 value;
        f32 start;
        hero_us.i[0x973] = 0x1a; hero_us.i[0x1a8] = 0; hero_us.i[0x1ae] = 0;
        start = hero_us.f[0x1a6]; count = hero_us.i[0x1a5]; value = start;
        spline_advance(hero_us.i[0x1a4], pos, &count, &value, hero_us.i[0x1ab], 1.0f);
        vec_sub_ab(dir, pos, hero_us.b + 0x80);
        if (func_00388770(dir) > 0.001f) {
            func_00388830(dir, dir, 1.0f);
            hero_us.f[0x1a9] = func_00388730((hero_us.b + 0x110), dir);
        }
        hero_us.f[0x1a9] = hero_us.f[0x1a9] * 0.7f;
        if (hero_us.f[0x1a9] < 0.0f) hero_us.f[0x1a9] = 0.0f;
        hero_anim_set(0x45, 4, 5.0f); hero_us.f[0x300] = 0.7f;
        goto finish; }
    case 0xa8:
        hero_us.i[0x973] = 3; hero_us.f[0x14b] = 0.015833333f; hero_us.u[0xa03] = 0;
        if (hero_us.i[0x975] == 4) hero_us.f[0x14b] = hero_us.f[0x13c];
        hero_us.h[0xd95] = 10; hero_us.i[0x6cb] = hero_us.h[0xd94];
        if (animate) hero_anim_set(0x34, 8, 4.0f);
        goto finish;
    case 0xa9:
        hero_us.i[0x973] = 3; hero_us.i[0x6cb] = hero_us.h[0xd94]; hero_us.h[0xd95] = 10; hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x33, 0, 5.0f); goto finish;
    case 0xa3:
        hero_us.i[0x973] = 0; hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x10, 0, -4.0f); goto finish;
    case 0x9e:
        hero_us.i[0x973] = 7; hero_us.u[0xa03] = 0;
        hero_scale_velocity(0.0f); rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero_us.ptr[0x970], 1, 0);
        if (hit_45) hero_damage_us((s32)(*(f32 *)(hit_45 + 0x2C)));
        else hero_damage_us(1);
        hero_us.uh[0xee] = 0x64;
        if (!animate) goto finish;
        hero_anim_set(0x27, 2, 5.0f); goto finish;
    case 0x9a:
        hero_us.uh[0x104] = 0x46; hero_us.u[0xa03] = 0; hero_us.i[0x973] = 0;
        if (!animate) goto finish;
        hero_anim_set(vidcomic_armed_sequence(1), 0, 9.0f); goto finish;
    case 0x9b:
        hero_us.i[0x973] = 1; hero_us.u[0xa03] = 0;
        hero_us.f[0x6d] = func_003887A0((hero_us.b + 0x120));
        if (!animate) goto finish;
        hero_us.i[0x6e] = 0;
        animation_16 = vidcomic_armed_sequence(7);
        if (hero_was_in_state_within(0xa2, 7)) hero_anim_set(animation_16, 0, -4.0f);
        else hero_anim_set(animation_16, 0, 5.0f);
        goto finish;
    case 0xa6:
        hero_us.i[0x973] = 0x23; hero_us.u[0xa03] = 0;
        hero_us.f[0x6d] = func_003887A0((hero_us.b + 0x120));
        hero_us.uh[0xd91] = 0; hero_us.uh[0xd90] = 0;
        pad_history_clear(0);
        hero_us.i[0x3e] = 0; hero_us.i[0x4e] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x20, 0, 7.0f); goto finish;
    case 0x9c: case 0xa1:
        hero_us.i[0x973] = 2; hero_us.f[0x280] = 0.015833333f; hero_us.f[0x281] = 0.0019444445f; hero_us.u[0xa03] = 0; hero_us.uh[0xd9f] = 0;
        if (hero_us.i[0x971] == 0xa1) hero_play_sound(0x21, 0);
        (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x2d, 0, 1e+01f); goto finish;
    case 0x9f:
        hero_us.i[0x973] = 20; hero_us.u[0xa03] = 0; hero_scale_velocity(0.0f);
        (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x28, 0, 7.0f); goto finish;
    case 0xa0:
        hero_us.i[0x973] = 20; hero_us.u[0xa03] = 0; hero_scale_velocity(0.0f);
        (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x2d, 0, 7.0f); goto finish;
    case 0x51:
        hero_us.i[0x973] = 0; hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 14.0f); goto finish;
    case 0x59:
        hero_us.i[0x973] = 0; hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x12, 0, 7.0f); hero_queue_sequence(12, 19); goto finish;
    case 0x57:
        hero_us.i[0x973] = 2; (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120)); hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 12.0f); goto finish;
    case 0x58:
        hero_us.i[0x973] = 9; qzero(hero_us.b + 0xf0); hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 7.0f); goto finish;
    case 0x53:
        hero_us.i[0x973] = 2; hero_us.u[0xa03] = 0; hero_us.f[0x280] = 0.0061111115f; hero_us.f[0x281] = 0.0019444445f;
        (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120));
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 7.0f); goto finish;
    case 0x52:
        hero_us.i[0x973] = 1; hero_us.u[0xa03] = 0;
        hero_us.f[0x6d] = func_003887A0((hero_us.b + 0x120));
        if (hero_us.f[0x6d] > 0.083333336f) hero_us.f[0x6d] = 0.083333336f;
        hero_us.b[0x3ec] = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 0, 8.0f); goto finish;
    case 0x56:
        hero_us.i[0x973] = 20; (*(u128_t *)(hero_us.b + 0x160) = *(u128_t *)(hero_us.b + 0x120)); hero_us.u[0xa03] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x14, 0, 12.0f); goto finish;
    case 0x55:
        hero_us.i[0x973] = 7; hero_us.u[0xa03] = 0;
        hero_scale_velocity(0.5f);
        (*(u128_t *)(hero_us.b + 0xf0) = *(u128_t *)(hero_us.b + 0x120)); func_003BF640((f32 *)(hero_us.b + 0xf0), 0.083333336f);
        hit_29 = damage_queue_get(hero_us.ptr[0x970], 1, 0);
        if (hit_29) hero_damage_us((s32)(*(f32 *)(hit_29 + 0x2C)));
        else hero_damage_us(1);
        hero_us.uh[0xee] = 77;
        if (!animate) goto finish;
        hero_anim_set(0x13, 3, -3.0f);
        *(f32 *)(hero_us.ptr[0x970] + 0x44) = hero_anim_blend_curves_vidcomic_us[hero_us.i[0x304]][hero_us.i[0x305]++];
        goto finish;
    case 0x3e:
        hero_us.i[0x973] = 15; hero_us.u[0xa03] = 0;
        if (!hero_us.i[0x178]) {
            if (hero_us.ptr[0x199]) { hero_damage_us((s32)(*(f32 *)(hero_us.ptr[0x199] + 0x2C))); hero_us.ptr[0x199] = 0; }
            else hero_damage_us(1);
        }
        hero_play_sound(20, 0);
        if (hero_us.i[0xa14] < 1) {
            angle_53 = func_00389380(func_00388A28(hero_us.f[0x3c], hero_us.f[0x3d]), 3.1415927f);
            angle_53 = func_00389380(angle_53, rand_range_signed(0.5235988f, 0.61086524f));
            hero_us.f[0x48] = func_00388960(angle_53) * (hero_us.f[0x179] * 0.7f);
            hero_us.f[0x49] = func_00388978(angle_53) * (hero_us.f[0x179] * 0.7f); hero_us.f[0x4a] = 0.075f;
            if (hero_us.i[0x178] > 15 && hero_us.i[0xa14] < 2) hero_us.i[0xa14] = 2;
            hero_us.ptr[0x970][0xA8] = 255; hero_change_state_vidcomic_us(0x16, 1); hero_us.uh[0xfa] = 0x96; hero_us.uh[0xe8] = 0x46;
            return 0;
        }
        hero_us.uh[0xee] = 77; hero_us.f[0x18f] = 0.041666668f;
        if (hero_us.f[0x188] > 0.041666668f) hero_us.f[0x188] = 0.041666668f;
        qzero(hero_us.b + 0xf0); hero_us.u[0x185] = 0; qzero(hero_us.b + 0x110);
        hero_us.f[0x3e] = 0.18333334f; hero_us.f[0x4a] = 0.18333334f;
        if (!animate) goto finish;
        hero_anim_set(0x10, 2, -3.0f); goto finish;
    case 0x1c:
        hero_us.i[0x973] = 9; hero_us.b[0x25ed] = 1; hero_us.u[0xa03] = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f); goto finish;
    case 0x1d:
        hero_us.u[0xa03] = 0x51; hero_us.i[0x973] = 0;
        if (hero_sequence_passthrough(hero_us.ptr[0x970][0x42]) == hero_l30_idle_sequence(0)) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 5.0f); goto finish;
    case 0x1e:
        hero_us.i[0x973] = 9; hero_us.u[0xa03] = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f); goto finish;
    case 0x74:
        hero_us.i[0x973] = 9; hero_us.b[0x25ed] = 1; hero_us.u[0xa03] = 0;
        hero_fire_stop();
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f); goto finish;
    case 0x31:
        hero_us.i[0x973] = 9; hero_us.u[0xa03] = 0; hero_us.b[0x25e8] = 1;
        hero_us.b[0x25ee] = 1; hero_us.b[0x25ed] = 1; clear_moby_transform_history((void *)(hero_us.b + 0x1ce0));
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f); goto finish;
    case 0x7a:
        hero_us.i[0x973] = 9; hero_us.u[0xa03] = 0; hero_us.b[0x25e8] = 1; hero_us.b[0x25ed] = 1; qzero(hero_us.b + 0xf0);
        if (!animate) goto finish;
        hero_anim_set(11, 0, -1.0f); goto finish;
    case 0x37:
        hero_us.i[0x973] = 9; hero_us.b[0x25e8] = 1; hero_us.b[0x25ed] = 1;
        hero_anim_set(0x3f, 2, 8.0f);
        { u8 *a = hero_us.ptr[0x480]; if (moby_is_wrench(a)) func_003BE4F0(a, 11, 2, 13); }
        goto finish;
    case 0x64: case 0x65:
        hero_us.i[0x973] = 24; hero_us.b[0x25ed] = 1;
        clear_moby_transform_history((void *)(hero_us.b + 0x1ce0)); hero_fire_stop();
        if (animate) hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    default:
        goto finish;
    }
finish:
    if (wasGliding && !hero_us.b[0x25e8]) hero_us.i[0x993] = 1;
    if (wasFlag && !hero_us.b[0x25e7]) hero_us.i[0x993] = 1;
    if (hero_us.i[0x975] == 0x1A && hero_us.i[0x973] != hero_us.i[0x975] && hero_us.i[0x98d]) hero_us.i[0x993] = 1;
    if (hero_us.h[0x1b4] == 0 && hero_us.i[0x49e] == 0xD && hero_us.i[0x98d]) hero_us.i[0x994] = 1;
    if ((u32)(hero_us.i[0x973] - 13) > 2 && (hero_us.i[0x971] != 6 || hero_us.i[0x974] != 0x24) &&
        hero_us.i[0x49e] == 0xE && hero_us.i[0x98d]) hero_us.i[0x994] = 1;
    if (hero_us.i[0x973] == 20) { hero_fire_stop(); hero_us.b[0x25ed] = 1; }
    if ((!hero_hand_blocks_firing() || hero_us.i[0x973] == 18) &&
        (hero_us.f[0xd4] < D_L30_001E22C0_004CB6E0.f8 || hero_us.i[0x973] == 0)) D_L30_001E22C0_004CB6E0.i450 = 0;
    if (hero_us.i[0x973] != hero_us.i[0x975]) hero_sounds_stop();
    hero_us.i[0x6e] = 0;
    hero_us.u[0x70] = 0;
    if (hero_us.i[0x973] != hero_us.i[0x975]) hero_us.u[0x6f] = 0;
    hero_us.u[0x71] = 0;
    return 1;
}
/* localdecomp:end func_L30_004CB6E0 */
