#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/hero/hero_pad_button_for.h"
#include "vu0.h"

typedef struct {
    char pad0[0x10];
    u8 count;
} Anim;
typedef struct {
    char pad0[0x48];
    Anim *anims[1];
} Class;
typedef struct {
    char pad0[0x24];
    Class *cls;
    char pad28[0x40 - 0x28];
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 unk43;
    s32 unk44;
    char pad48[0x58 - 0x48];
    s32 unk58;
    s32 unk5C;
} Moby;
typedef struct {
    char data[0x600];
} Buf;
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} hero_t;
typedef struct {
    u8 pad0[0x20];
    u8 b32;
    u8 pad21[0x34 - 0x21];
    u16 h52;
    u8 pad36[0xAA - 0x36];
    s16 h170;
} HeroItemMoby;
typedef struct {
    HeroItemMoby *p[3];
    u8 padC[0x28 - 0xC];
    s32 w40;
    u8 pad2C[0x50 - 0x2C];
} HeroItemSlot;
typedef struct {
    u8 pad0[0xBF8];
    HeroItemMoby *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    HeroItemSlot e[1];
    u8 pad1250[0x12FC - 0x1250];
    HeroItemMoby *p4860;
    u8 pad1300[0x1A24 - 0x1300];
    HeroItemMoby *p6692;
    u8 pad1A28[0x25E4 - 0x1A28];
    u8 b9700;
} HeroItemMobys;
typedef struct {
    u8 pad0[0x44];
    s16 h68;
    u8 pad46[0x1A0 - 0x46];
    HeroItemMoby *arr[1];
} PlayingSceneMobys;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} HeroFacingMatrix;
typedef struct {
    f32 v[4];
} HeroFacingVector;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50D4D8;
typedef struct {
    u8 pad0[64];
    Vec4_50D4D8 m;
    u8 pad50[9636];
    u8 b25F4;
} G_50D4D8;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D530;
typedef struct {
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x25F4 - 0x80];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_00511618;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D870;
typedef struct {
    u8 pad[138];
    u16 h8A;
    u8 pad2[240 - 140];
} WeaponRowAmmo;
typedef struct {
    u8 pad0[0x8A];
    u16 h8A;
    u8 pad8C[0xF0 - 0x8C];
} S_50DA08;
typedef struct {
    u8 arr[0x40];
} S_50DA08a;
typedef struct {
    s32 arr[0x40];
} S_50DA08b;
typedef struct {
    u8 pad0[52];
    s32 x34;
} PlayerXpTotal;

typedef struct {
    u8 pad0[0x78];
    s32 color78;
} TintedMoby;
typedef struct {
    u8 pad0[0x1340];
    TintedMoby *p1340;
    TintedMoby *p1344;
    TintedMoby *p1348;
    u8 pad134C[0x1390 - 0x134C];
    TintedMoby *p1390;
    u8 pad1394[0x2890 - 0x1394];
    f32 f2890;
    f32 f2894;
    f32 f2898;
    f32 f289C;
} HeroItemPulseState;

typedef struct JointLayer {
    u8 pad0;
    u8 initialized;
    u8 pad2[0x1E];
    f32 scale[3];
    u8 pad2C[0x14];
} JointLayer;

/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern hero_t hero;
extern s32 game_mode_current;
extern s32 hero_camera_allowed(void);
extern s32 level_custom_gravity;
extern int hero_state[];

/* localdecomp:start func_L01_00512DF8 */
extern u8 camera_setting[];
extern u8 hero_body_kind[];

/* Maps a default button mask to the one in use: with a non-zero camera setting and Ratchet as
   the hero, R1 becomes R2, L1 becomes L2 and X also accepts L1. */
long hero_pad_button_for(long buttons) {
    if (camera_setting[0] != 0 && hero_body_kind[0] == 0) {
        switch (buttons) {
        case 0x40:
            return 0x44;
        case 4:
            return 1;
        case 8:
            return 2;
        }
    }
    return buttons;
}
/* localdecomp:end func_L01_00512DF8 */

/* localdecomp:start func_L01_00512E68 */
typedef struct {
    u8 pad0[0x20];
    f32 v20[4];
    u8 pad30[0x10];
    Vec4_50D4D8 v40;
    u8 pad50[0x30];
    Vec4 v80;
    u8 pad90[0x100];
    u128_t q190;
    f32 f1A0;
    u8 pad1A4[0x368 - 0x1A4];
    s16 h368;
    u8 pad36A[0x1200 - 0x36A];
    u8 *p1200;
    u8 pad1204[0x1228 - 0x1204];
    s32 w1228;
    u8 pad122C[0x1434 - 0x122C];
    u16 h1434;
    u8 pad1436[0x1480 - 0x1436];
    f32 m1480[0x18];
    Vec4_50D4D8 v14E0;
    f32 v14F0[4];
    u8 pad1500[0x20];
    u128_t q1520;
    u8 pad1530[0x10];
    f32 m1540[0xC];
    Vec4 v1570;
    f32 f1580;
    u8 pad1584[0x15A0 - 0x1584];
    f32 f15A0;
    u8 pad15A4[0x15F8 - 0x15A4];
    f32 f15F8;
    u8 pad15FC[4];
    f32 v1600[4];
    u8 pad1610[0x10];
    u16 h1620;
    u8 pad1622[0x1630 - 0x1622];
    u128_t q1630;
    u8 pad1640[0x1664 - 0x1640];
    f32 f1664;
    s32 w1668;
    u8 pad166C[0x16A8 - 0x166C];
    f32 f16A8;
    s32 w16AC;
    s32 w16B0;
    u8 pad16B4[0x16BC - 0x16B4];
    s32 w16BC;
    u8 pad16C0[0x16CC - 0x16C0];
    f32 f16CC;
    u8 pad16D0[0x25C4 - 0x16D0];
    s32 w25C4;
    u8 pad25C8[4];
    s32 w25CC;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 b25E4;
    u8 b25E5;
} HeroCameraTick;
extern HeroCameraTick hero_00512E68;
extern u8 display_is_50hz_00512E68[];
extern u8 *hero_pad;
typedef struct {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    u8 pad1C[0x380 - 0x1C];
    u128_t q380;
} HeroViewCamera;
extern HeroViewCamera camera_transform;
extern u128_t D_L01_001E2AC0[];
/* Updates the hero's first-person and lock-strafe camera near the end of his tick: handles the
   button that swaps between the two, builds the look frame, moves the camera and eye, and
   decides when the hero camera starts or stops. */
void hero_camera_update(void) {
    extern s32 pad_button_for(s32, s32);
    extern void hero_camera_set(s32);
    extern f32 vec3_dot(void *, void *);
    extern void copy_memory_aligned(void *, void *, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void mat4_identity(void *);
    extern void matrix_transpose_rotation(HeroFacingMatrix *, HeroFacingMatrix *);
    extern void fps_cam_frame_matrix_off(void *);
    extern void fps_cam_frame_matrix_on(void *);
    extern void vec_scale(void *, void *, f32);
    extern void approach_float(void *, f32, f32);
    extern void fps_cam_update(void *, void *, void *, void *, void *, s32, f32);
    extern void hero_eye_update(void);
    extern void vec_rotate_by_matrix(Vec4_50D4D8 *, f32 *, Vec4_50D4D8 *);
    extern void matrix_from_angles_xyz(void *, void *);
    extern void func_L01_005133E8(void);
    HeroFacingMatrix matrix;
    Vec4 target;
    u8 *cam_state;
    u8 *hand_item;
    s32 swap_pressed;
    s32 view_setting;
    hero_00512E68.h1620 &= 0xFFF7;
    if (hero_00512E68.w16B0) {
        swap_pressed = *(s32 *)(hero_pad + 0x1A0) & pad_button_for(4, 0);
        if (swap_pressed && display_is_50hz_00512E68[0xA4] == 1 && (hero_00512E68.w25C4 == 1 || hero_00512E68.w25C4 == 29)) {
            hero_00512E68.h1620 |= 8;
            hero_camera_set(2);
        } else if (!swap_pressed && display_is_50hz_00512E68[0xA4] == 1 &&
                   (hero_00512E68.w16B0 == 2 || (hero_00512E68.w16B0 == 1 && vec3_dot(hero_00512E68.v1600, hero_00512E68.v1600) == 0.0f))) {
            hero_00512E68.w1668 = 0;
            hero_camera_set(1);
            if (hero_00512E68.f1664 < 2.0f) hero_00512E68.f1664 = 2.0f;
        }
        copy_memory_aligned(hero_00512E68.m1480, &hero_00512E68, 0x30);
        *(u128_t *)&hero_00512E68.m1480[8] = D_L01_001E2AC0[0];
        vec_set_length(&hero_00512E68.m1480[8], &hero_00512E68.m1480[8], 1.0f);
        vec3_cross(&hero_00512E68.m1480[4], hero_00512E68.m1480, &hero_00512E68.m1480[8]);
        vec_set_length(&hero_00512E68.m1480[4], &hero_00512E68.m1480[4], 1.0f);
        vec3_cross(hero_00512E68.m1480, &hero_00512E68.m1480[8], &hero_00512E68.m1480[4]);
        vec_set_length(hero_00512E68.m1480, hero_00512E68.m1480, 1.0f);
        mat4_identity(&matrix);
        matrix_transpose_rotation(&matrix, (HeroFacingMatrix *)hero_00512E68.m1480);
        copy_memory_aligned(&hero_00512E68.m1480[12], &matrix, 0x30);
        if ((hero_00512E68.v20[2] > 0.99999f && hero_00512E68.h368 == 0 && !level_custom_gravity) || hero_00512E68.w25C4 == 43 || hero_00512E68.w25C4 == 44)
            fps_cam_frame_matrix_off(hero_00512E68.m1540);
        else
            fps_cam_frame_matrix_on(hero_00512E68.m1540);
        if (hero_00512E68.w25CC == 17) {
            target.q = hero_00512E68.v80.q;
            target.f[2] += 0.1f;
        } else {
            vec_scale(&target, &hero_00512E68.m1480[8], 0.7f);
            vec_add_ba(&target, &target, &hero_00512E68.v80);
        }
        view_setting = display_is_50hz_00512E68[0xA4];
        if (!view_setting && (hero_00512E68.w25C4 == 1 || hero_00512E68.w25C4 == 29)) hero_00512E68.h1620 |= 8;
        if (hero_00512E68.w25CC == 3 || hero_00512E68.w25CC == 20) {
            if (hero_00512E68.f15F8 != -0.7853982f) approach_float(&hero_00512E68.f15F8, -0.7853982f, 0.041887906f);
        } else {
            if (hero_00512E68.f15F8 != -1.0471976f) approach_float(&hero_00512E68.f15F8, -1.0471976f, 0.041887906f);
        }
        cam_state = (u8 *)hero_00512E68.m1540;
        fps_cam_update(cam_state, hero_pad, cam_state - 0x20, cam_state - 0x30, &target, view_setting, 1.0f);
        hero_eye_update();
        if (hero_00512E68.w16B0 && hero_00512E68.w1228 != 9) {
            hero_00512E68.h1434 = 2;
            hero_00512E68.f1A0 = hero_00512E68.f1580;
            hero_00512E68.q190 = hero_00512E68.q1630;
        }
    } else if (!display_is_50hz_00512E68[0xA4]) {
        hero_00512E68.f15A0 = camera_transform.f14;
        hero_00512E68.f1580 = camera_transform.f18;
        hero_00512E68.q1630 = camera_transform.q380;
        copy_memory_aligned(hero_00512E68.m1540, &camera_transform.q380, 0x30);
        vec_set_length(&hero_00512E68.v1570, hero_00512E68.v20, hero_00512E68.f16CC);
        vec_add_ab(&hero_00512E68.v1570, &hero_00512E68.v1570, &hero_00512E68.v80);
        hero_00512E68.q1520 = hero_00512E68.v1570.q;
    }
    if (hero_camera_allowed() || ((hero_00512E68.w25C4 == 1 || hero_00512E68.w25C4 == 29) && hero_00512E68.b25E5)) {
        if (!hero_00512E68.w16B0) {
            hand_item = hero_00512E68.p1200;
            if (hand_item && *(s16 *)(hand_item + 0xAA) != 71) {
                vec_sub_ab(&hero_00512E68.v14E0, hand_item + 0x10, &hero_00512E68.v80);
                vec_rotate_by_matrix(&hero_00512E68.v14E0, (f32 *)&hero_00512E68.v14E0, &hero_00512E68.v40);
                matrix_from_angles_xyz(hero_00512E68.v14F0, hand_item + 0xF0);
            }
            hero_00512E68.w16B0 = display_is_50hz_00512E68[0xA4] ? display_is_50hz_00512E68[0xA4] : 2;
            hero_00512E68.f16A8 = 1.0f;
            hero_00512E68.w16AC = 0;
            hero_00512E68.w16BC = 0;
        }
    } else if (hero_00512E68.w25C4 != 1 && hero_00512E68.w25C4 != 29) hero_00512E68.w16B0 = 0;
    if (!hero_00512E68.b25E4 && hero_00512E68.w16B0 == 2) func_L01_005133E8();
}
/* localdecomp:end func_L01_00512E68 */

/* localdecomp:start func_L01_005133E8 */
typedef struct { Vec4 row[4]; } Mat4Rows;
extern hero_t hero;
extern WeaponRowAmmo weapon_table_l01[];
extern u8 item_weapon_rows[];
extern u8 mirror_mode_active;
__asm__(".extern D_001D5477, 16");
extern f32 hero_fp_gun_bob_speeds[2];
__asm__(".extern D_L01_001DC080, 4");
extern f32 hero_fp_gun_bob_phase[];
extern u8 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
extern u8 camera_transform_005133E8[];
extern u8 coll_hit_point_l01[];
extern u128_t D_L01_001E2A50[];
/* First person only: places the hand item's moby in front of the camera using offsets from its
   weapon row, with a small bob, and pulls it back when a line test finds something in front. */
void func_L01_005133E8(void) {
    extern s32 func_L01_004E9270(s32);
    extern void moby_update_bounds(u8 *);
    extern void mat4_from_mat3(void *, void *);
    extern s32 hero_camera_allowed(void);
    extern void approach_float(f32 *, f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern void vec4_transform(HeroFacingVector *, HeroFacingVector *, HeroFacingMatrix *);
    extern void matrix_from_angles(HeroFacingMatrix *, u8 *);
    extern void matrix_multiply(void *, void *, void *);
    extern void matrix_to_angles(void *, void *);
    extern void matrix_from_angles_xyz(void *, void *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern s32 coll_line(void *, void *, s32, u8 *, s32);
    extern f32 vec_distance(void *, void *);
    extern void approach_eased(f32 *, f32 *, f32, f32, f32, f32);
    extern void copy_matrix_rows3(void *, void *);
    Mat4Rows matrix, rotation;
    Vec4 offset, point, delta;
    u8 *ratchet = (u8 *)&hero;
    u8 *item_moby = *(u8 **)(ratchet + 0x1200);
    u8 *weapon_row;
    u8 *view_offsets;
    u8 *base;
    f32 bob_speed, item_radius, pull_back;
    if (item_moby == 0) return;
    if (*(s16 *)(item_moby + 0xAA) == 0x47) {
        if (ratchet[0x121C] == 0 && item_moby[0x20] == 0) {
            item_moby[0x31] = 0;
            *(u16 *)(item_moby + 0x34) |= 1;
        } else {
            item_moby[0x31] = 1;
            *(u16 *)(item_moby + 0x34) &= ~1;
        }
        return;
    }
    if (func_L01_004E9270(0)) {
        item_moby[0x31] = 0;
        *(u16 *)(item_moby + 0x34) |= 1;
        if (*(void (**)(u8 *))(item_moby + 0x64)) (*(void (**)(u8 *))(item_moby + 0x64))(item_moby);
        moby_update_bounds(item_moby);
        return;
    }
    weapon_row = (u8 *)&weapon_table_l01[item_weapon_rows[*(s32 *)(ratchet + 0x1228)]];
    mat4_from_mat3(&matrix, ratchet + 0x1540);
    view_offsets = weapon_row + 0xA0;
    offset.q = *(u128_t *)view_offsets;
    offset.f[0] += *(f32 *)(ratchet + 0x16B8);
    matrix.row[3].q = *(u128_t *)(ratchet + 0x1570);
    matrix.row[3].f[3] = 1.0f;
    if (mirror_mode_active != 0 && !hero_camera_allowed()) offset.f[1] = -offset.f[1];
    {
        u8 *motion = (u8 *)&hero;
        if (*(f32 *)(motion + 0x174) > 0.02f) {
            bob_speed = hero_fp_gun_bob_speeds[1] * 0.017453292f * 0.020000001f;
        } else {
            bob_speed = hero_fp_gun_bob_speeds[0] * 0.017453292f * 0.020000001f;
        }
    }
    approach_float(hero_fp_gun_bob_phase, bob_speed, 0.010053097f);
    base = (u8 *)hero_fp_gun_bob_phase - 0x16C4;
    *(f32 *)(base + 0x16C0) = angle_add(*(f32 *)(base + 0x16C0), *(f32 *)(base + 0x16C4));
    offset.f[2] += fast_sin(*(f32 *)(base + 0x16C0)) * 0.02f;
    vec4_transform((HeroFacingVector *)(item_moby + 0x10), (HeroFacingVector *)&offset, (HeroFacingMatrix *)&matrix);
    if (!hero_camera_allowed()) {
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(item_moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(base + 0x150)));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(item_moby + 0x10)) : "j"(qr));
        }
    }
    matrix_from_angles((HeroFacingMatrix *)&rotation, view_offsets + 0x10);
    matrix_multiply(item_moby + 0xC0, &matrix, &rotation);
    matrix_to_angles(item_moby + 0xC0, item_moby + 0xF0);
    matrix_from_angles_xyz((u8 *)hero_fp_gun_bob_phase - 0x1C4, item_moby + 0xF0);
    item_moby[0x31] = 1;
    *(u16 *)(item_moby + 0x34) &= ~1;
    moby_update_bounds(item_moby);
    if (((frame_counter ^ 1) & 1) != 0) {
        f32 scale = 0.0009765625f;
        item_radius = *(f32 *)(item_moby + 0xC) * scale;
        vec_scale(point.f, (f32 *)item_moby, scale);
        vec_set_length(delta.f, (f32 *)(item_moby + 0xD0), item_radius * -1.2f);
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&delta));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&point));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&delta) : "j"(qr));
        }
        if (coll_line(camera_transform_005133E8, &delta, 0, *(u8 **)(base + 0x25C0), 0)) {
            pull_back = (*(f32 *)(base + 0x16B8) - item_radius) + vec_distance(coll_hit_point_l01, &point);
            *(f32 *)(base + 0x16BC) = pull_back;
            if (pull_back > 0.0f) *(f32 *)(base + 0x16BC) = 0.0f;
            else if (pull_back < -1.5f) *(f32 *)(base + 0x16BC) = -1.5f;
        } else *(s32 *)(base + 0x16BC) = 0;
    }
    {
    u8 *tail = (u8 *)&hero;
    if (tail[0x25F0]) *(f32 *)(tail + 0x16BC) = -1.5f;
    approach_eased((f32 *)(tail + 0x16B8), (f32 *)(tail + 0x16B4), *(f32 *)(tail + 0x16BC), 0.006f, 0.006f, 0.10000001f);
    copy_matrix_rows3(tail + 0x6C0, &matrix);
    {
        u128_t a = *(u128_t *)&matrix;
        u128_t b = D_L01_001E2A50[0];
        *(u128_t *)(tail + 0x6F0) = a;
        *(u128_t *)(tail + 0x700) = b;
    }
    if (*(void (**)(u8 *))(item_moby + 0x64)) (*(void (**)(u8 *))(item_moby + 0x64))(item_moby);
    }
}
/* localdecomp:end func_L01_005133E8 */

/* localdecomp:start func_L01_00513800 */

extern s16 hero_health_level_table[];
extern PlayerXpTotal player_bolts;

extern s32 challenge_mode_active(void);

/* Walks the hero's XP level table. Writes the XP threshold of the last level reached and of the
   next one, and adds each reached level's health to max_health. */
void hero_xp_levels(s32 *reached_xp_out, s32 *next_xp_out, s32 *max_health) {
    s32 threshold = 0;
    s32 i;

    for (i = 0; i < 191; i++) {
        if ((hero_health_level_table - 1)[i * 2] < 0) {
            break;
        }
        threshold += (hero_health_level_table - 1)[i * 2];
        if ((player_bolts.x34 >> 5) < threshold) {
            break;
        }
        *max_health += hero_health_level_table[i * 2];
        *reached_xp_out = threshold;
        if (challenge_mode_active() == 0 && i >= 90) {
            break;
        }
    }
    *next_xp_out = threshold;
}
/* localdecomp:end func_L01_00513800 */

/* localdecomp:start func_L01_005138F8 */
typedef struct {
    u8 pad0[0x8];
    s32 max_health;                /* 0x08: 0x142668, 10 on a new game */
} PlayerMaxHealth;
typedef struct {
    u8 is_weapon;                  /* 0x00 */
    u8 level;                      /* 0x01: 0-7, V1 ... Omega */
    u8 pad02[0x08 - 0x02];
    s32 slot;                      /* 0x08: 0 hand, 1 feet, 3 back, 4 body */
    u8 pad0C[0x46 - 0x0C];
    s16 next_row;                  /* 0x46 */
    u8 pad48[0x68 - 0x48];
    s32 xp_next;                   /* 0x68: total XP (1/32 points) to leave the level */
    u8 pad6C[0xF0 - 0x6C];
} WeaponLevelRow;
typedef struct {
    u8 pad0[0x360];
    s32 ground_frames;             /* 0x360: 0 in the air */
    u8 pad364[0x1228 - 0x364];
    s32 item_in_hand;                 /* 0x1228 */
    u8 pad122C[0x2850 - 0x122C];
    s32 health;                    /* 0x2850 */
} HeroLevelFields;
extern u8 item_weapon_rows[];
extern s32 frame_counter_005138F8;
extern s32 weapon_level_up_cooldown;
__asm__(".extern D_L01_001DC088, 4");
extern s32 weapon_upgrade_flags[] __attribute__((section(".sdata")));   /* [1]: set around weapon_upgrade_start, as `ride_camera_update` does */
__asm__(".extern D_L01_001DFB40_005138F8, 4");
extern s32 hero_health_level_xp[];
extern u8 health_bonus_flags[];
extern u8 story_flags[];
extern u16 help_slots[];
extern s32 equipped_gun[] __attribute__((section(".sdata")));
extern s32 item_xp[];
extern Vec4 hero_pickup_point;
extern s32 weapon_max_level(s32 item);
extern void weapon_level_up(s32 item, s32 show);
extern void weapon_level_message(s32 item);
extern void weapon_upgrade_start(s32 item, s32 next_row);
extern void message_show(s32 msg, s32 frames, s32 line);
extern void help_queue_add(s32 msg, s32 help);
extern void health_level_up(void);
extern void weapon_upgrade_fx_spawn(void);
extern void func_L01_0047B470(s32 a0);
extern void func_L01_0047B388(s32 frames);
extern void func_L01_004AAD58(s32 a0, s32 a1, s32 a2);
extern void func_L01_0040DFC0(s32 *timer);
extern void func_L01_00443C30(f32 *v, f32 a, f32 b);
extern s32 func_L01_00443948(s32 n);
extern void particle_spawn_drift(Vec4 *pos, f32 *velocity, s32 colour, s32 life, u8 roll, s32 t1, s32 t2,
                              s32 t3, f32 size);

/* xp_level_check: each frame but one in sixteen, the hero's max health (10, plus the flags
   at `health_bonus_flags`, plus the levels his XP reaches), the Nano-pak's refill below a tenth of it,
   and each gun's level-up by XP: in hand and on the ground through weapon_upgrade_start, else
   at once with weapon_level_message. Sixty frames between (level_up_cooldown). */
static __inline__ s32 is_weapon_5138F8(WeaponLevelRow *e) {
    return e->is_weapon != 0;
}

/* The two gun tests of the not-in-hand path are rac2's unlocked(e, i) and owned(i) inlines
   (hero_update_collection_progress, rac2 src/levels/shared/L00_002D3798-g8.c) with early returns;
   special(i), rac2's switch over a few items, has no item here. Their `== 1` tests (bne against the
   loop's hoisted 1) live until reload: with the 1 of `weapon_upgrade_flags`[1] = 1 they give that constant
   retail's $s7, ahead of the 240 ($fp) and of the `weapon_table_l01` base (lui/addiu/mtlo/madd at each
   use). After reload each `return special(i)` arm is the same move $v0,$zero as the shared
   `return 0`, and jump2's cross-jumping removes the arm with its test. As rac2's
   `n >= 2 || (n == 1 && special(i))` the test is gone before allocation; with the `== 1` arm just
   before `return 0`, jump.c's x = a / x = b transforms keep it in the final code. */
static __inline__ s32 special_5138F8(s32 i) {
    return 0;
}
static __inline__ s32 unlocked_5138F8(WeaponLevelRow *e, s32 i) {
    if (is_weapon_5138F8(e)) {
        u8 level = e->level;

        if (level < 2) {
            /* FAKEMATCH: dead arm (special_5138F8 is always 0); its refs give the loop's hoisted 1 retail's register */
            if (level == 1) {
                return special_5138F8(i);
            }
        } else {
            return 1;
        }
    }
    return 0;
}
static __inline__ s32 owned_5138F8(s32 i) {
    if (((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[i]].is_weapon != 0) {
        s32 n = weapon_max_level(i);

        if (n < 2) {
            /* FAKEMATCH: dead arm (special_5138F8 is always 0); its refs give the loop's hoisted 1 retail's register */
            if (n == 1) {
                return special_5138F8(i);
            }
        } else {
            return 1;
        }
    }
    return 0;
}
void xp_level_check(void) {
    s32 max_health;
    s32 i;
    s32 item;
    s32 level_cap;
    s32 k;
    u8 ok;
    Vec4 velocity;
    s32 frame = *(s32 *)&frame_counter;
    s32 *lv;

    if ((frame & 0xF) == 1 && frame != 1) {
        return;
    }
    lv = hero_health_level_xp;
    max_health = 10;
    hero_xp_levels(lv, lv - 1, &max_health);
    for (i = 0; i < 10; i++) {
        if (health_bonus_flags[i] != 0) {
            max_health++;
        }
    }
    if (((PlayerMaxHealth *)&player_bolts)->max_health != max_health) {
        if (frame_counter_005138F8 >= 11 && ((PlayerMaxHealth *)&player_bolts)->max_health < max_health) {
            if (help_slots[0] == 0) {
                help_queue_add(0x7AF, 0);
            }
            health_level_up();
            func_L01_0047B388(300);
            func_L01_004AAD58(6, 0, 0);
            if (max_health == 200) {
                message_show(0x12B2, -1, 0);
            } else {
                message_show(0x6C8, -1, 0);
            }
        }
        ((PlayerMaxHealth *)&player_bolts)->max_health = max_health;
        if (story_flags[0xBB] == 0 && max_health >= 200) {
            message_show(0x12B2, -1, 0);
            story_flags[0xBB] = 1;
        }
    }

    /* the Nano-pak: below a tenth of max health, it refills him from its reserve */
    if (((HeroLevelFields *)&hero)->health <= (s32)((f32)((PlayerMaxHealth *)&player_bolts)->max_health * 0.1f)) {
        if (story_flags[0xD3] != 0) {
            s32 missing;

            if (story_flags[0xD3] >= (missing = ((PlayerMaxHealth *)&player_bolts)->max_health - ((HeroLevelFields *)&hero)->health)) {
                ((HeroLevelFields *)&hero)->health = ((PlayerMaxHealth *)&player_bolts)->max_health;
                story_flags[0xD3] = story_flags[0xD3] - missing;
            } else {
                ((HeroLevelFields *)&hero)->health = ((HeroLevelFields *)&hero)->health + story_flags[0xD3];
                story_flags[0xD3] = 0;
            }
            func_L01_0047B470(0);
            for (k = 39; k >= 0; k--) {
                func_L01_00443C30(velocity.f, 0.020000001f, 0.040000003f);
                particle_spawn_drift(&hero_pickup_point, velocity.f, 0x50804040, 60,
                                  (u8)func_L01_00443948(0xFF), 1, 64, 0, 0.5f);
                particle_spawn_drift(&hero_pickup_point, velocity.f, 0x407F7F7F, 60,
                                  (u8)func_L01_00443948(0xFF), 1, 64, 0, 0.25f);
            }
        }
    }

    /* the wrench's row (item 9) follows max health */
    if ((u32)(((PlayerMaxHealth *)&player_bolts)->max_health - 15) < 25) {
        item_weapon_rows[9] = 0xA4;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts)->max_health - 40) < 20) {
        item_weapon_rows[9] = 0xA5;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts)->max_health - 60) < 20) {
        item_weapon_rows[9] = 0xC6;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts)->max_health - 80) < 25) {
        item_weapon_rows[9] = 0xC7;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts)->max_health - 105) < 35) {
        item_weapon_rows[9] = 0xC8;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts)->max_health - 140) < 40) {
        item_weapon_rows[9] = 0xC9;
    } else if (((PlayerMaxHealth *)&player_bolts)->max_health >= 180) {
        item_weapon_rows[9] = 0xCA;
    }

    func_L01_0040DFC0(&weapon_level_up_cooldown);
    for (item = 0; item < 156; item++) {
        level_cap = weapon_max_level(item);
        if (challenge_mode_active() == 0) {
            if (level_cap >= 5) {
                level_cap = 4;
            }
        }
        if (((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]].is_weapon != 0 && ((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]].level == level_cap) {
            continue;
        }
        if (challenge_mode_active() != 0 && ((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]].level == 7) {
            continue;
        }
        if (weapon_max_level(item) <= 0) {
            continue;
        }
        if (weapon_level_up_cooldown != 0) {
            continue;
        }
        if ((item_xp[item] >> 5) < ((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]].xp_next) {
            continue;
        }
        if (((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]].xp_next <= 0) {
            continue;
        }
        if (item == 9) {
            continue;
        }
        if (((HeroLevelFields *)&hero)->item_in_hand == item) {
            if (((HeroLevelFields *)&hero)->ground_frames == 0) {
                continue;
            }
            if (equipped_gun[((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]].slot] != item) {
                continue;
            }
            if (item != 0x7F && item != 9) {
                weapon_upgrade_flags[1] = 1;
                weapon_upgrade_start(item, ((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]].next_row);
                weapon_level_up_cooldown = 50;
                weapon_upgrade_flags[1] = 0;
            } else {
                weapon_level_up(item, 0);
                weapon_level_message(item);
                weapon_level_up_cooldown = 50;
                weapon_upgrade_fx_spawn();
            }
            continue;
        }
        if (challenge_mode_active() != 0) {
            if (((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]].is_weapon == 0) {
                continue;
            }
            ok = unlocked_5138F8(&((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]], item);
            if (!ok && ((WeaponLevelRow *)weapon_table_l01)[item_weapon_rows[item]].level >= 4) {
                continue;
            }
            ok = owned_5138F8(item);
            if (!ok) {
                continue;
            }
        }
        weapon_level_up(item, 0);
        weapon_level_message(item);
        weapon_level_up_cooldown = 50;
    }
}
/* localdecomp:end func_L01_005138F8 */

/* localdecomp:start func_L01_00513EF0 */
typedef struct {
    u8 pad0[0xA4];
    u8 view_setting; /* 0 follow, 1 lock-strafe, 2 first person */
} CameraSettingOptions;
typedef struct {
    u8 pad0[0x86];
    s16 mode;
} GameCameraMode;
typedef struct {
    u8 pad0[0x238];
    s32 look_block_timer;
    u8 pad23C[0x16B0 - 0x23C];
    s32 camera_mode;
    u8 pad16B4[0x25C4 - 0x16B4];
    s32 state;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state_type;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 character;
    u8 pad25E5[0x2850 - 0x25E5];
    s32 health;
    u8 pad2854[0x28C4 - 0x2854];
    s32 any_state;
} HeroCameraGate;
extern hero_t hero;
extern CameraSettingOptions display_is_50hz;
extern s32 game_mode_current;
extern GameCameraMode *D_L01_001E2A90[];

/* hero_camera_allowed: the camera setting if the hero camera may run now, else 0 */
s32 hero_camera_allowed(void) {
    HeroCameraGate *ratchet;
    s32 state;

    if (display_is_50hz.view_setting == 0) {
        if (((HeroCameraGate *)&hero)->camera_mode == 0) {
            return 0;
        }
    }
    if (((HeroCameraGate *)&hero)->look_block_timer != 0) {
        return 0;
    }
    /* game modes 2 and 6 */
    if (game_mode_current == 2 || game_mode_current == 6) {
        return 0;
    }
    /* a scripted camera */
    if (D_L01_001E2A90[0] != 0 && D_L01_001E2A90[0]->mode == 5) {
        return 0;
    }
    ratchet = (HeroCameraGate *)&hero;
    if (ratchet->character == 5 || ratchet->state_type == 0x14 || ratchet->health == 0) {
        return 0;
    }
    if (ratchet->any_state == 0) {
        state = ratchet->state;
        if (state == 0x74 || state == 0x31 || state == 0x1C || state == 0x91 || state == 0xB0 ||
            state == 0x76) {
            return 0;
        }
    }
    return display_is_50hz.view_setting;
}
/* localdecomp:end func_L01_00513EF0 */
