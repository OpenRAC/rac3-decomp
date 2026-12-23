#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/ui/death_list_update.h"

typedef struct {
    u8 *obj;
    s32 color;
    s32 kind;
    f32 fade;
    u8 pad10[16];
} DeathEntry;
typedef struct {
    f32 v[4][4];
    u8 pad40[0x10];
    f32 w[4][2];
    unsigned long d70;
    u8 pad78[8];
    unsigned long d80;
} RibbonQuad;
typedef struct {
    u8 pad0[56];
    s32 banked_xp;
    s32 banked_bolts;
} PlayerRewardBanks;
typedef struct {
    u8 pad[8];
    s32 x8;
} PlayerMaxHealthView;
typedef struct { u8 pad[20]; s32 id; u8 pad2[8]; } E_31ABE0;
typedef int u128_t __attribute__((mode(TI)));

typedef struct { u8 pad[0x1C]; s32 owner; u8 pad20[0x10]; } E_L01_00272540_00318408;
typedef struct { u8 pad[0x44]; s32 active; u8 pad48[8]; } E_L01_00272780_00318408;
typedef struct { u8 pad0[0x25C0]; s32 body_moby; u8 pad25C4[0x2850 - 0x25C4]; s32 health; } HeroHealthView;

/* localdecomp:start func_L01_00314158 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_00314158;
typedef struct { s32 first, second; } DeathColorPair; /* two colours (0x00BBGGRR) */
extern DeathEntry death_list[];
extern s32 death_list_count;
extern f32 death_list_fade_rate;
__asm__(".extern D_L01_001DC778, 4");
extern DeathColorPair death_colors_kind_7;
__asm__(".extern D_L01_001DC750, 8");
extern DeathColorPair death_colors_kind_1;
__asm__(".extern D_L01_001DC758, 8");
extern DeathColorPair death_colors_kind_0;
__asm__(".extern D_L01_001DC760, 8");
extern DeathColorPair death_colors_kind_2;
__asm__(".extern D_L01_001DC768, 8");
extern DeathColorPair death_colors_kind_6;
__asm__(".extern D_L01_001DC770, 8");
extern void approach_float(f32 *, f32, f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void death_sparks_spawn(u8 *, DeathColorPair *, s32, f32, s32);
extern u8 **moby_linked_moby_ref(u8 *);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void death_flames_spawn(u8 *, DeathColorPair *, f32);
extern void func_L01_00315350(u8 *);
extern void freeze_puffs_spawn(u8 *);
extern void death_entry_apply_fade(s32, s32);
extern void moby_remove(u8 *);
/* the effect on obj is over: hand obj back to the effect's callback (restoring its colour and
   flag 2) or destroy it, then move the last entry into slot i */
static __inline__ void finish_00314158(s32 i, u8 *obj) {
    if (*(void (**)(u8 *))death_list[i].pad10 != 0) {
        s32 c = death_list[i].color;
        moby_set_colour(obj, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF);
        obj[0x23] = 0x80;
        *(u16 *)(obj + 0x34) &= ~2;
        (*(void (**)(u8 *))death_list[i].pad10)(obj);
    } else {
        moby_remove(obj);
    }
    {
        s32 n = death_list_count;
        death_list_count = n - 1;
        death_list[i] = *(death_list + n - 1);
    }
}

/* Updates every entry of the death list: counts its value down from 1, tints and draws the dying
   moby according to the entry's kind (0-7) each frame, and once the value reaches 0 passes the
   moby to the entry's callback or removes it. */
void death_list_update(void) {
    s32 i;
    u8 *obj;
    f32 *fade;
    DeathColorPair *colors;
    V_00314158 bounds;
    u8 **linked_moby;

    for (i = 0; i < death_list_count; i++) {
        switch (death_list[i].kind) {
        case 0: case 1: case 2: case 6: case 7:
            obj = death_list[i].obj;
            if (death_list[i].fade != 0.0f) {
                colors = 0;
                approach_float(&death_list[i].fade, 0.0f, death_list_fade_rate * 0.020000001f /* 0x3CA3D70B */);
                bounds = *(V_00314158 *)(obj + 0x10);
                bounds.w = 5.0f;
                switch (death_list[i].kind) {
                case 0: colors = &death_colors_kind_0; break;
                case 1: colors = &death_colors_kind_1; break;
                case 2: colors = &death_colors_kind_2; break;
                case 6: colors = &death_colors_kind_6; break;
                case 7: colors = &death_colors_kind_7; break;
                }
                if (sphere_in_view(&bounds, 0, 96.0f) >= 0) {
                    death_sparks_spawn(obj, colors, 0, death_list[i].fade, death_list[i].kind);
                    linked_moby = moby_linked_moby_ref(obj);
                    if (linked_moby != 0 && *linked_moby != 0) {
                        death_sparks_spawn(*linked_moby, colors, 0, death_list[i].fade, death_list[i].kind);
                    }
                }
                death_entry_apply_fade(i, colors[1].first);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 3:
            obj = death_list[i].obj;
            fade = &death_list[i].fade;
            if (*fade != 0.0f) {
                approach_float(fade, 0.0f, death_list_fade_rate * 0.020000001f);
                death_flames_spawn(obj, &death_colors_kind_1, *fade);
                death_entry_apply_fade(i, death_colors_kind_1.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 4:
            obj = death_list[i].obj;
            fade = &death_list[i].fade;
            if (*fade != 0.0f) {
                approach_float(fade, 0.0f, death_list_fade_rate * 0.020000001f);
                if (0.9f <= *fade) {
                    ((void (*)(u8 *, DeathColorPair *, f32))func_L01_00315350)(obj, &death_colors_kind_1, *fade);
                    linked_moby = moby_linked_moby_ref(obj);
                    if (linked_moby != 0 && *linked_moby != 0) {
                        ((void (*)(u8 *, DeathColorPair *, f32))func_L01_00315350)(*linked_moby, &death_colors_kind_1, *fade);
                    }
                }
                death_entry_apply_fade(i, death_colors_kind_1.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        case 5:
            obj = death_list[i].obj;
            fade = &death_list[i].fade;
            if (*fade != 0.0f) {
                approach_float(fade, 0.0f, death_list_fade_rate * 0.020000001f);
                if (0.9f <= *fade) {
                    ((void (*)(u8 *, DeathColorPair *, f32))freeze_puffs_spawn)(obj, &death_colors_kind_1, *fade);
                    linked_moby = moby_linked_moby_ref(obj);
                    if (linked_moby != 0 && *linked_moby != 0) {
                        ((void (*)(u8 *, DeathColorPair *, f32))freeze_puffs_spawn)(*linked_moby, &death_colors_kind_1, *fade);
                    }
                }
                death_entry_apply_fade(i, death_colors_kind_1.second);
                break;
            }
            finish_00314158(i, obj);
            break;
        }
    }
}
/* localdecomp:end func_L01_00314158 */

/* localdecomp:start func_L01_00314620 */
#include "vu0.h"
typedef struct { vu0_v4 a, b; } CollisionShapeEntry;
typedef struct { u8 pad0[0x19]; u8 b19; } DeathShapeInfo;
typedef struct { vu0_v4 pos; u8 pad10[0x450]; } Cam_00314620;
extern u8 zero_vector[8];
extern u8 particle_type_textures[];
extern Cam_00314620 camera_transform[];
extern s32 current_view_index;
extern f32 D_L01_001DC780;
__asm__(".extern D_L01_001DC780, 4");
/* Spawns two-layer sparks over a dying moby in the two given colors: on its collision spheres
   and capsules when it has any, else on up to 16 points of its surface thrown towards the
   camera's side. Kind 7 also randomizes the outer spark's blend byte. `t` is not used. */
void death_sparks_spawn(u8 *obj, DeathColorPair *colors, s32 joint_mask, f32 t, s32 kind) {
    extern s32 func_003C2B88(void *, s32);
    extern void rand_direction(void *, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 rand_below(s32);
    extern DeathShapeInfo *moby_reaction_vars(void *);
    extern s32 moby_random_volume_points(void *, s32, void *, s32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 d;
    vu0_v4 points[16];
    DeathShapeInfo *r;
    s32 shape_count;
    s32 point_count;
    s32 k;
    s32 n;
    s32 mask;
    u8 *g;

    shape_count = func_003C2B88(obj, 0);
    if (shape_count != 0) {
        /* The collision shapes, written to scratchpad: two quadwords each, the second with w = 0
           for a sphere (radius in the first one's w), else the capsule's other end. */
        CollisionShapeEntry *shape = (CollisionShapeEntry *)0x70000000;

        for (k = 0; k < shape_count; k++, shape++) {
            g = particle_type_textures;
            if (shape->b.w == 0.0f) {
                u8 *particle;
                f32 size;

                *(vu0_q *)&a = *(vu0_q *)&shape->a;
                a.w = 1.0f;
                rand_direction(&b, 0.0f, shape->a.w);
                vec_add_ab(&a, &a, &b);
                n = rand_range_signed(2.0f, 5.0f);
                size = rand_range(0.7f, 1.0f) * shape->a.w;
                particle_spawn_sprite(&a, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, colors->first, n, 0x7F, 0x7F, size * 210000.0f,
                                  0.01f * 210000.0f, -0.0012f, 1);
                n *= -2;
                particle = particle_spawn_sprite(&a, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, colors->second, n, 0x30, 0x30, size * 6.0f * 210000.0f,
                                  0.02f * 210000.0f, -0.0012f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(g + 0xD4);
                    if (kind == 7) particle[3] = rand_below(5) ? 0x44 : 0x48;
                }
            } else {
                u8 *particle;
                f32 size;

                *(vu0_q *)&a = *(vu0_q *)&shape->a;
                *(vu0_q *)&b = *(vu0_q *)&shape->b;
                a.w = 1.0f;
                b.w = 1.0f;
                vec3_lerp(&d, &a, &b, rand_range(0.0f, 1.0f));
                d.x += rand_range(-shape->a.w * 0.4f, shape->a.w * 0.4f);
                d.y += rand_range(-shape->a.w * 0.4f, shape->a.w * 0.4f);
                d.z += rand_range(-shape->a.w * 0.4f, shape->a.w * 0.4f);
                n = rand_range_signed(2.0f, 5.0f);
                size = rand_range(0.7f, 1.0f) * shape->a.w;
                particle_spawn_sprite(&d, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, colors->first, n, 0x7F, 0x7F, size * 210000.0f,
                                  0.01f * 210000.0f, -0.0012f, 1);
                n *= -2;
                particle = particle_spawn_sprite(&d, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, colors->second, n, 0x30, 0x30, size * 6.0f * 210000.0f,
                                  0.02f * 210000.0f, -0.0012f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(g + 0xD4);
                    if (kind == 7) particle[3] = rand_below(5) ? 0x44 : 0x48;
                }
            }
        }
        return;
    }
    r = moby_reaction_vars(obj);
    mask = joint_mask;
    if (r != 0 && mask == 0) mask = r->b19;
    point_count = moby_random_volume_points(obj, 0x10, points, mask, D_L01_001DC780);
    {
        f32 ang;
        f32 speed;
        f32 dir;
        s32 j;
        u8 *g2;

        ang = fast_atan2(camera_transform[current_view_index].pos.x - ((vu0_v4 *)(obj + 0x10))->x,
                            camera_transform[current_view_index].pos.y - ((vu0_v4 *)(obj + 0x10))->y);
        for (j = 0; j < point_count; j++) {
            f32 size;
            u8 *particle;
            n = rand_range_signed(2.0f, 5.0f);
            size = rand_range(0.6f, 1.0f) * 0.1f;
            speed = rand_range(9.0f, 12.0f);
            dir = angle_add(ang, rand_range_signed(0.0f, 1.3962634f));
            speed *= 0.020000001f;
            a.x = fast_cos(dir) * speed;
            a.y = fast_sin(dir) * speed;
            a.z = 0.0f;
            a.z = rand_range(0.0f, 12.0f) * 0.020000001f;
            particle_spawn_sprite(&points[j], zero_vector, (rand_int(30, 50) * 5 + 2) / 6, colors->first, n, 0x7F, 0x7F, size * 210000.0f,
                                  0.01f * 210000.0f, 0.0012f, 1);
            g2 = particle_type_textures;
            n *= -2;
            particle = particle_spawn_sprite(&points[j], zero_vector, (rand_int(30, 50) * 5 + 2) / 6, colors->second, n, 0x30, 0x30, (size *= 6.0f) * 210000.0f,
                                  0.02f * 210000.0f, 0.0012f, 0);
            if (particle != 0) {
                particle[2] = **(u8 **)(g2 + 0xD4);
            }
        }
    }
}
/* localdecomp:end func_L01_00314620 */

/* localdecomp:start func_L01_00314C90 */
#include "vu0.h"
typedef struct { vu0_v4 a, b; } Scratch_00314C90;
typedef struct {
    u8 pad0[0x19];
    u8 b19;
} R_00314C90;
extern u8 zero_vector[8];
extern u8 particle_type_textures[];
extern s32 current_view_index;
extern Cam_00314620 camera_transform[];
extern f32 D_L01_001DC780;
__asm__(".extern D_L01_001DC780, 4");
extern s32 death_flames_smoke_texture_type;
__asm__(".extern D_L01_001DC78C, 4");
extern s32 death_flames_smoke_color;
__asm__(".extern D_L01_001DC788, 4");

/* Spawns flames on a dying moby, on its collision shapes or surface points: orange and red
   sparks, with dark smoke particles on capsules. Does nothing when the moby has no record at
   pvars+0x10; `colors` and `t` are not used. */
void death_flames_spawn(u8 *obj, DeathColorPair *colors, f32 t) {
    extern R_00314C90 *moby_reaction_vars(void *);
    extern s32 func_003C2B88(void *, s32);
    extern void rand_direction(void *, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 moby_random_volume_points(void *, s32, void *, s32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 points[16];
    R_00314C90 *r;
    s32 shape_count;
    s32 point_count;
    s32 k;
    s32 n;
    u8 *g;

    r = moby_reaction_vars(obj);
    if (r == 0) {
        return;
    }
    shape_count = func_003C2B88(obj, 0);
    if (shape_count != 0) {
        Scratch_00314C90 *shape = (Scratch_00314C90 *)0x70000000;

        for (k = 0; k < shape_count; k++, shape++) {
            f32 size;

            g = particle_type_textures;
            if (shape->b.w == 0.0f) {
                u8 *particle;

                *(vu0_q *)&a = *(vu0_q *)&shape->a;
                a.w = 1.0f;
                rand_direction(&b, 0.0f, shape->a.w);
                vec_add_ab(&a, &a, &b);
                n = rand_range_signed(2.0f, 5.0f);
                size = rand_range(0.7f, 1.0f) * shape->a.w;
                particle_spawn_sprite(&a, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, 0x407FFF, n, 0x7F,
                                  0x7F, size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                n *= -2;
                particle = particle_spawn_sprite(&a, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, 0x20FF, n, 0x30,
                                      0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(g + 0x198);
                }
            } else {
                u8 *particle;

                *(vu0_q *)&a = *(vu0_q *)&shape->a;
                *(vu0_q *)&b = *(vu0_q *)&shape->b;
                a.w = 1.0f;
                b.w = 1.0f;
                vec3_lerp(&c, &a, &b, rand_range(0.0f, 1.0f));
                c.x += rand_range(-shape->a.w * 0.4f, shape->a.w * 0.4f);
                c.y += rand_range(-shape->a.w * 0.4f, shape->a.w * 0.4f);
                c.z += rand_range(-shape->a.w * 0.4f, shape->a.w * 0.4f);
                n = rand_range_signed(2.0f, 5.0f);
                size = rand_range(0.7f, 1.0f) * shape->a.w;
                particle = particle_spawn_sprite(&c, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, 0, n, 0x4F,
                                      0x4F, size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                n *= -2;
                if (particle != 0) {
                    particle[2] = **(u8 **)(g + death_flames_smoke_texture_type * 4);
                    particle[3] = 0x44;
                }
                particle = particle_spawn_sprite(&c, zero_vector, (rand_int(10, 15) * 5 + 2) / 6, death_flames_smoke_color, n, 0x20,
                                      0x10, size * 4.0f * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(g + 0xD4);
                }
            }
        }
        return;
    }
    point_count = moby_random_volume_points(obj, 0x10, points, r->b19, D_L01_001DC780);
    {
        f32 ang;
        f32 speed;
        f32 dir;
        s32 j;
        u8 *g2;

        ang = fast_atan2(camera_transform[current_view_index].pos.x - ((vu0_v4 *)(obj + 0x10))->x,
                            camera_transform[current_view_index].pos.y - ((vu0_v4 *)(obj + 0x10))->y);
        for (j = 0; j < point_count; j++) {
            f32 size;
            u8 *particle;
            n = rand_range_signed(2.0f, 5.0f);
            size = rand_range(0.6f, 1.0f) * 0.1f;
            speed = rand_range(9.0f, 12.0f);
            dir = angle_add(ang, rand_range_signed(0.0f, 1.3962634f));
            speed *= 0.020000001f;
            a.x = fast_cos(dir) * speed;
            a.y = fast_sin(dir) * speed;
            a.z = 0.0f;
            a.z = rand_range(0.0f, 12.0f) * 0.020000001f;
            particle_spawn_sprite(&points[j], zero_vector, (rand_int(30, 50) * 5 + 2) / 6, 0x407FFF, n, 0x7F,
                              0x7F, size * 210000.0f, 0.01f * 210000.0f, 0.0012f, 1);
            g2 = particle_type_textures;
            n *= -2;
            particle = particle_spawn_sprite(&points[j], zero_vector, (rand_int(30, 50) * 5 + 2) / 6, 0x20FF, n, 0x30,
                                  0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, 0.0012f, 0);
            if (particle != 0) {
                particle[2] = **(u8 **)(g2 + 0xD4);
            }
        }
    }
}
/* localdecomp:end func_L01_00314C90 */

/* localdecomp:start func_L01_00315350 */
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } ShapeQuadWord;
extern u8 zero_vector[] __attribute__((section(".sdata")));
/* Spawns, five times over, one particle (texture list `zero_vector`, value 125) at a random
   point of each of the moby's collision spheres and capsules, lit by the light level at the
   moby. */
void func_L01_00315350(u8 *moby) {
    extern f32 raycast_down_height_front(u8 *, s32, s32, f32);
    extern s32 func_003C2B88(u8 *, s32);
    extern void rand_direction(f32 *, f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
    extern void particle_spawn_debris(f32 *, u8 *, s32, u8, f32, f32);
    ShapeQuadWord a, b, c;
    f32 light = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
    s32 shape_count = func_003C2B88(moby, 0);
    s32 pass, index;
    f32 size;
    ShapeQuadWord *scratch;
    for (pass = 0; pass < 5; pass++) {
        if (shape_count != 0) {
            scratch = (ShapeQuadWord *)0x70000000; /* EE scratchpad results. */
            for (index = 0; index < shape_count; index++, scratch += 2) {
                if (scratch[1].f[3] == 0.0f) {
                    a.q = scratch[0].q;
                    a.f[3] = 1.0f;
                    rand_direction(b.f, 0.0f, scratch[0].f[3]);
                    vec_add_ab(&a, &a, &b);
                    size = rand_range(0.7f, 1.0f) * scratch[0].f[3];
                    particle_spawn_debris(a.f, zero_vector, 125, (u8)rand_below(2), size, light);
                } else {
                    a.q = scratch[0].q;
                    b.q = scratch[1].q;
                    a.f[3] = 1.0f;
                    b.f[3] = 1.0f;
                    vec3_lerp(c.f, a.f, b.f, rand_range(0.0f, 1.0f));
                    c.f[0] += rand_range(-scratch[0].f[3] * 0.4f, scratch[0].f[3] * 0.4f);
                    c.f[1] += rand_range(-scratch[0].f[3] * 0.4f, scratch[0].f[3] * 0.4f);
                    c.f[2] += rand_range(-scratch[0].f[3] * 0.4f, scratch[0].f[3] * 0.4f);
                    size = rand_range(0.7f, 1.0f) * scratch[0].f[3];
                    particle_spawn_debris(c.f, zero_vector, 125, (u8)rand_below(2), size, light);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00315350 */

/* localdecomp:start func_L01_003155A8 */
#include "vu0.h"
typedef struct { vu0_v4 a,b; } Scratch_003155A8;
extern u8 zero_vector[] __attribute__((section(".sdata")));
/* Spawns cold puffs on a frozen moby: five times over, one puff at a random point of each of its
   collision spheres and capsules. */
void freeze_puffs_spawn(u8 *moby) {
    extern f32 raycast_down_height_front(void *, s32, s32, f32);
    extern s32 func_003C2B88(void *, s32);
    extern void rand_direction(void *, f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern void particle_spawn_tinted_debris(void *, void *, s32, u8, f32, f32);
    vu0_v4 a,b,c;
    f32 light=raycast_down_height_front(moby+0x10,0,0,0.5f);
    s32 shape_count=func_003C2B88(moby,0);
    s32 pass,index;
    Scratch_003155A8 *shape;
    for(pass=0;pass<5;pass++) {
        if(shape_count) {
            shape=(Scratch_003155A8 *)0x70000000;
            for(index=0;index<shape_count;index++,shape++) {
                f32 size;
                if(shape->b.w==0.0f) {
                    *(vu0_q *)&a=*(vu0_q *)&shape->a;
                    a.w=1.0f;
                    rand_direction(&b,0.0f,shape->a.w);
                    vec_add_ab(&a,&a,&b);
                    size=rand_range(0.7f,1.0f)*shape->a.w;
                    particle_spawn_tinted_debris(&a,zero_vector,125,(u8)rand_below(2),size,light);
                } else {
                    *(vu0_q *)&a=*(vu0_q *)&shape->a;
                    *(vu0_q *)&b=*(vu0_q *)&shape->b;
                    a.w=1.0f;
                    b.w=1.0f;
                    vec3_lerp(&c,&a,&b,rand_range(0.0f,1.0f));
                    c.x+=rand_range(-shape->a.w*0.4f,shape->a.w*0.4f);
                    c.y+=rand_range(-shape->a.w*0.4f,shape->a.w*0.4f);
                    c.z+=rand_range(-shape->a.w*0.4f,shape->a.w*0.4f);
                    size=rand_range(0.7f,1.0f)*shape->a.w;
                    particle_spawn_tinted_debris(&c,zero_vector,125,(u8)rand_below(2),size,light);
                }
            }
        }
    }
}
/* localdecomp:end func_L01_003155A8 */

/* localdecomp:start func_L01_00315800 */

extern DeathEntry death_list[];
extern u8 **moby_linked_moby_ref(u8 *);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);

/* Applies death-list entry i's fade to its moby and to the moby linked to it: opacity 96 x
   value, and a color blended from the entry's original color (at value 1) to `target_color` (at
   0). */
void death_entry_apply_fade(s32 i, s32 target_color) {
    s32 opacity;
    u8 **linked_moby;
    s32 color;
    s32 green;
    s32 blue;

    opacity = (s32)(death_list[i].fade * 96.0f);
    death_list[i].obj[35] = opacity;
    linked_moby = moby_linked_moby_ref(death_list[i].obj);
    if (linked_moby != 0 && *linked_moby != 0) {
        (*linked_moby)[35] = opacity;
    }
    color = colour_lerp(target_color, death_list[i].color, death_list[i].fade);
    blue = (color >> 16) & 0xFF;
    green = (color >> 8) & 0xFF;
    moby_set_colour(death_list[i].obj, color & 0xFF, green, blue);
}
/* localdecomp:end func_L01_00315800 */

/* localdecomp:start func_L01_003158D0 */
extern DeathEntry death_list[];
extern s32 death_list_count;
extern void zero_qwords(void *, s32);

/* Empties the death list: clears its 64 entries and zeroes the count. */
void death_list_clear(void) {
    zero_qwords(((u8 *)&death_list), 2048);
    death_list_count = 0;
}
/* localdecomp:end func_L01_003158D0 */

/* localdecomp:start func_L01_00315900 */
extern u8 *death_list_updater;
extern s32 death_list_count;
extern u8 *moby_spawn(s32, s32);
extern void moby_remove(u8 *);
extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);

/* Puts a dying moby on the death list with the given kind of death, turning off its collision
   and saving its color. Spawns the list's updater moby (class 0xC41) if it is gone; with the 64
   slots full, hands the moby to `on_done` or removes it at once. */
void death_list_add(u8 *moby, s32 kind, void (*on_done)(u8 *)) {
    u8 *updater = death_list_updater;
    s32 red;
    s32 green;
    s32 blue;
    s32 n;
    s32 count;

    if (updater == 0 || *(s16 *)(updater + 0xAA) != 0xC41 || updater[0x20] == 0xFE || updater[0x20] == 0xFD) {
        u8 *spawned = moby_spawn(0xC41, 0x80);
        death_list_updater = spawned;
        if (spawned != 0) {
            spawned[0x30] = 0xFF;
        } else {
            moby_remove(moby);
        }
    }
    count = death_list_count;
    *(u16 *)(moby + 0x34) |= 2;
    *(s32 *)(moby + 0x98) = 0;
    *(s32 *)(moby + 0x48) = 0;
    *(s32 *)(moby + 0x44) = 0;
    if (count < 0x40) {
        get_moby_color(moby, &red, &green, &blue);
        n = death_list_count;
        death_list[n].obj = moby;
        death_list[n].color =(blue << 16) | (green << 8) | red;
        death_list[n].kind = kind;
        death_list[n].fade = 1.0f;
        *(void (**)(u8 *))death_list[n].pad10 = on_done;
        death_list_count = n + 1;
    } else if (on_done != 0) {
        on_done(moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_00315900 */

/* localdecomp:start func_L01_00315A60 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_315A60;
typedef int s128_315A60 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x4C];
    f32 f4C;
    u8 pad50[0xF0 - 0x50];
} Tbl_315A60;
typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[0x4C - 2];
    f32 f4C;
    u8 pad50[0xF0 - 0x50];
} PlasmaCoilWeaponRow;
typedef struct {
    f32 f0;
    s32 w4, w8, wC;
    f32 f10;
    f32 f14;
    u8 pad18[0x20 - 0x18];
    u8 pad20[0x14];
    f32 f34;
    u8 pad38[4];
    f32 f3C;
} PlasmaCoilVars;
typedef struct {
    u8 pad0[0x6F0];
    u8 a6F0[0xBD8 - 0x6F0];
    s32 wBD8;
    u8 padBDC[0x1210 - 0xBDC];
    s32 w1210;
    u8 pad1214[0x1220 - 0x1214];
    s32 w1220;
    u8 pad1224[0x1430 - 0x1224];
    s32 w1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 w16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 w16D4;
    s32 w16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *p25C0;
    s32 w25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 b25ED;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 h2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 w28BC;
} PlasmaCoilHero;
typedef struct {
    u8 pad0[0x1A0];
    s32 w1A0;
    s32 w1A4;
} PlasmaCoilPad;
typedef struct {
    f32 angle0[3], speed0[3], scale0[3];
    f32 angle1[3], speed1[3], scale1[3];
    f32 padding[2];
    s128_315A60 output0, output1;
    u8 tail[16];
} PlasmaArcOscillator;
extern u8 plasma_coil_weapon_row[];
extern u8 item_flags[];
extern PlasmaCoilWeaponRow weapon_table_l01_00315A60[];
extern PlasmaCoilHero hero_00315A60;
extern PlasmaCoilPad *hero_pad;
typedef struct { s32 mode; u8 pad[0x18]; f32 time; } PlasmaBeamControl;
extern PlasmaBeamControl plasma_coil_beam_control __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1750, 32");
extern vu0_v4 camera_position;
extern V_315A60 camera_forward;
extern u8 *ball_touched_mobys[];
extern PlasmaArcOscillator plasma_coil_arc_oscillators[4];
extern s32 D_L01_001DC798;
__asm__(".extern D_L01_001DC798, 4");
extern f32 plasma_coil_charge_rate;
__asm__(".extern D_L01_001DC79C, 4");
extern f32 plasma_coil_discharge_rate;
__asm__(".extern D_L01_001DC7A0, 4");
extern f32 plasma_coil_idle_charge;
__asm__(".extern D_L01_001DC7A4, 4");
extern f32 plasma_coil_warmup_rate;
__asm__(".extern D_L01_001DC7A8, 4");
extern f32 plasma_coil_fire_charge;
__asm__(".extern D_L01_001DC7AC, 4");
extern s32 plasma_coil_charge_state;
__asm__(".extern D_L01_001DC7B0, 4");
extern void *plasma_coil_last_shot;
__asm__(".extern D_L01_001DC7B4, 4");
extern s32 D_L01_001DC7B8;
__asm__(".extern D_L01_001DC7B8, 4");
extern void moby_anim_blend(void *, s32, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern s32 entity_slot_data(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern void coil_balls_reset(void);
extern void hero_change_state(s32, s32);
extern s32 timer_tick(void *);
extern s32 crosshair_colour(f32, f32);
extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void aim_at_target(u8 *, void *, void *, f32);
extern u8 *gun_target_from_hero(void *, s32, f32, f32, f32, f32, f32);
extern s32 ammo_get(s32);
extern f32 vec_distance(void *, void *);
extern f32 *moby_damage_record(u8 *);
extern void gravity_direction(void *, void *, s32);
extern void vec_scale(f32 *, f32 *, f32);
extern void vec_set_length(f32 *, f32 *, f32);
extern s32 timer_tick_seconds(void *);
extern s32 coil_balls_at_limit(void);
extern s32 ammo_use(s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void moby_gravity_up(void *, void *, s32);
extern void *coil_ball_spawn(void *, s32, void *, void *);
extern void draw_callback_add(void (*)(u8 *), u8 *);
extern void plasma_coil_gun_draw(u8 *);
extern f32 angle_sub(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);


/* rac3's charged beam weapon update: rac2's PAL charged_l00_beam_weapon_update_pal
 * (rac2 src/pal/levels/shared/L00_003A44FC-eye.c) with rac3's hero target pick, the target
 * marker and the moby scan for the beam's aim. */
void plasma_coil_update(u8 *obj) {
    V_315A60 velocity, origin, aim, tmp, pos;
    u8 query[16];
    PlasmaCoilWeaponRow *weapon;
    f32 speed;
    PlasmaCoilVars *state;
    u8 *target;

    weapon = &weapon_table_l01_00315A60[plasma_coil_weapon_row[0]];
    speed = weapon->f4C * 0.020000001f;
    state = *(PlasmaCoilVars **)(obj + 0x68);
    if (weapon->b1 >= 2) {
        item_flags[0x10] |= 0x20;
    }
    switch (obj[0x20]) {
    case 0: {
        s32 i, handle;
        if (obj[0x43] != 0 || (obj[0x60] & 2) != 0) {
            moby_anim_blend(obj, 1, 0, 0);
        }
        joint_layer_hook(obj, 0, (u8 *)state + 0x20);
        state->wC = -1;
        state->f0 = 0.36666667f;
        state->f10 = 0;
        state->f14 = 0;
        obj[0x20] = 1;
        plasma_coil_beam_control.time = -1.0f;
        plasma_coil_charge_state = 0;
        D_L01_001DC798 = 0;
        handle = AcquireEntitySlot(obj, 0, query);
        state->w4 = handle;
        state->w8 = entity_slot_data(*(s16 *)(obj + 0xAA), handle);
        for (i = 0; i < 4; i++) {
            PlasmaArcOscillator *osc = &plasma_coil_arc_oscillators[i];
            osc->angle0[0] = 0.0f; osc->angle0[1] = 0.0f; osc->angle0[2] = 0.0f;
            osc->speed0[0] = rand_range_signed(0.05f, 0.3f);
            osc->speed0[1] = rand_range_signed(0.05f, 0.3f);
            osc->speed0[2] = rand_range_signed(0.05f, 0.3f);
            osc->scale0[0] = rand_range(0.25f, 0.75f);
            osc->scale0[1] = rand_range(0.25f, 0.75f);
            osc->scale0[2] = rand_range(0.25f, 0.75f);
            osc->angle1[0] = 0.0f; osc->angle1[1] = 0.0f; osc->angle1[2] = 0.0f;
            osc->speed1[0] = rand_range_signed(0.05f, 0.3f);
            osc->speed1[1] = rand_range_signed(0.05f, 0.3f);
            osc->speed1[2] = rand_range_signed(0.05f, 0.3f);
            osc->scale1[0] = rand_range(0.25f, 0.75f);
            osc->scale1[1] = rand_range(0.25f, 0.75f);
            osc->scale1[2] = rand_range(0.25f, 0.75f);
            qzero(&plasma_coil_arc_oscillators[i].output0);
            qzero(&plasma_coil_arc_oscillators[i].output1);
        }
        coil_balls_reset();
        return;
    }
    case 1: {
        s32 ready;
        plasma_coil_beam_control.time = -1.0f;
        if (hero_00315A60.w1430 != 0) {
            hero_00315A60.wBD8 = hero_00315A60.w1430;
        }
        if (D_L01_001DC798 == 0) {
            D_L01_001DC798 = 1;
        }
        if (hero_00315A60.w25C4 == 1) {
            hero_change_state(0x1D, 1);
        }
        ready = 1;
        if (hero_00315A60.w25C4 == 0x1D || hero_00315A60.w16B0 != 0) {
            if (timer_tick(&hero_00315A60.w28BC) == 0) {
                ready = 0;
            }
            reticle_marker_add(0, obj, crosshair_colour(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            hero_00315A60.w16D4 = 0;
            hero_00315A60.w16D8 = 0;
            hero_00315A60.w28BC = 0x21;
        }
        moby_point_position(obj, 0, &origin);
        if (hero_00315A60.wBD8 != 0) {
            aim_at_target((u8 *)hero_00315A60.wBD8, &origin, &velocity, speed);
            target = (u8 *)hero_00315A60.wBD8;
        } else {
            target = gun_target_from_hero(hero_00315A60.a6F0, 0, 0.17453292f, 0.17453292f, 20.0f, 0.7853982f, 0.7853982f);
        }
        if (state->f0 == 0.0f && target != 0 && ammo_get(-1) != 0) {
            f32 *damage_record;
            u8 *target_pos = target + 0x10;
            f32 distance;
            aim = *(V_315A60 *)target_pos;
            damage_record = moby_damage_record(target);
            if (damage_record != 0) {
                gravity_direction(target_pos, &tmp, 1);
                vec_scale(&tmp.x, &tmp.x, damage_record[4]);
                vec_add_ab(&aim, &tmp, target_pos);
            }
            distance = vec_distance(&camera_position, &aim);
            reticle_marker_add(0, obj, (s32)0xFF0FFF0F, &aim, 0x26, -1, 4,
                              fabs_asm(0.9f - distance / 150.0f * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (timer_tick_seconds(state) != 0 && hero_00315A60.b25ED == 0 && (hero_pad->w1A0 & hero_00315A60.w1210) != 0
            && ready != 0 && coil_balls_at_limit() == 0 && hero_00315A60.w1220 > 18) {
            if (ammo_use(-1, 1) != 0) {
                plasma_coil_beam_control.mode = 1;
                moby_play_sound(2, 0, obj);
                switch (plasma_coil_charge_state) {
                case 0:
                    plasma_coil_charge_state = 1;
                    state->f10 = plasma_coil_idle_charge;
                    state->f0 = 0.5f;
                    break;
                case 2:
                    plasma_coil_charge_state = 1;
                    state->f0 = 0.5f;
                    break;
                }
            } else if ((hero_pad->w1A4 & hero_00315A60.w1210) != 0 || plasma_coil_beam_control.mode == 1) {
                moby_play_sound(7, 0, obj);
                plasma_coil_beam_control.mode = 0;
            }
        }
        switch (plasma_coil_charge_state) {
        case 0: {
            f32 level = state->f10;
            f32 minimum = plasma_coil_idle_charge;
            if (level < minimum) {
                f32 raised = level + plasma_coil_warmup_rate;
                state->f10 = raised;
                if (raised > minimum) {
                    state->f10 = minimum;
                }
            }
            break;
        }
        case 1: {
            f32 level = state->f10 + plasma_coil_charge_rate;
            f32 limit = plasma_coil_fire_charge;
            state->f10 = level;
            if (level > limit) {
                s32 i, hit_count;
                moby_point_position(obj, 0, &aim);
                if (hero_00315A60.h2874 == 1) {
                    vec_set_length(&velocity.x, (f32 *)(obj + 0xD0), -speed);
                } else if (hero_00315A60.w16B0 == 1) {
                    vec_set_length(&velocity.x, &camera_forward.x, speed);
                } else {
                    vec_set_length(&velocity.x, (f32 *)hero_00315A60.a6F0, speed);
                }
                hit_count = ball_damage(&aim, 0, obj, 0, 1.0f);
                for (i = 0; i < hit_count; i++) {
                    u8 *candidate_moby = ball_touched_mobys[i];
                    f32 *damage_record = moby_damage_record(candidate_moby);
                    if (candidate_moby == hero_00315A60.p25C0) {
                        continue;
                    }
                    if ((*(u16 *)(candidate_moby + 0x34) & 0x1000) == 0) {
                        continue;
                    }
                    if (*(s16 *)(candidate_moby + 0xAA) == 0xC87 || *(s16 *)(candidate_moby + 0xAA) == 0xECC) {
                        continue;
                    }
                    pos = *(V_315A60 *)(candidate_moby + 0x10);
                    if (damage_record != 0) {
                        moby_gravity_up(candidate_moby, &tmp, 1);
                        vec_scale(&tmp.x, &tmp.x, damage_record[4]);
                        vec_add_ab(&pos, &tmp, &pos);
                    }
                    vec_sub_ab(&velocity, &pos, &aim);
                    vec_set_length(&velocity.x, &velocity.x, speed);
                    break;
                }
                if (target != 0) {
                    f32 *damage_record;
                    u8 *target_pos = target + 0x10;
                    tmp = *(V_315A60 *)target_pos;
                    damage_record = moby_damage_record(target);
                    if (damage_record != 0) {
                        gravity_direction(target_pos, &pos, 1);
                        vec_scale(&pos.x, &pos.x, damage_record[4]);
                        vec_add_ba(&tmp, &pos, target_pos);
                    }
                    vec_sub_ab(&velocity, &tmp, &aim);
                    vec_set_length(&velocity.x, &velocity.x, speed);
                }
                plasma_coil_last_shot = coil_ball_spawn(obj, state->w4, &aim, &velocity);
                if (plasma_coil_last_shot != 0) {
                    *(u8 **)((u8 *)plasma_coil_last_shot + 0xB8) = obj;
                }
                D_L01_001DC7B8 = 0x2A;
                plasma_coil_charge_state = 2;
            }
            break;
        }
        case 2: {
            f32 level = state->f10 - plasma_coil_discharge_rate;
            f32 minimum = plasma_coil_idle_charge;
            state->f10 = level;
            if (level <= minimum) {
                state->f10 = minimum;
                plasma_coil_charge_state = 0;
            }
        }
        }
        if (obj[0x31] != 0) {
            draw_callback_add(plasma_coil_gun_draw, obj);
        }
        state->f14 = angle_sub(state->f14, state->f10 * 0.37699115f);
        state->f34 = fast_sin(state->f14 * 0.5f);
        state->f3C = fast_cos(state->f14 * 0.5f);
    }
    }
}
/* localdecomp:end func_L01_00315A60 */

/* localdecomp:start func_L01_003163D0 */
extern vu0_v4 plasma_coil_glow_offsets[];
extern vu0_v4 plasma_coil_arc_center __attribute__((section(".sdata")));
extern f32 plasma_coil_glow_angle_a;
__asm__(".extern D_L01_001DC7BC, 4");
extern f32 plasma_coil_glow_angle_b;
__asm__(".extern D_L01_001DC7C0, 4");
extern f32 plasma_coil_idle_charge;
__asm__(".extern D_L01_001DC7A4, 4");
typedef struct {
    u8 pad0[0x10];
    f32 charge;
} Vars_003163D0;
extern void packet_set_gs_register(s32, unsigned long);
extern void vec_spring(void *, void *, s32 *, f32, f32, f32);
extern s32 func_0013D3E0(void);
extern f32 angle_add(f32, f32);
extern void moby_pose_chain(u8 *, s32, s32 *, void *);
void wobble_oscillators_update(s32 a0, f32 *e, s32 n);
void plasma_coil_arc_draw(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void plasma_coil_arc_plane_normal(u8 *object, vu0_v4 *center, f32 *out, f32 scale);
void plasma_coil_glow(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void moby_joint_offset_position(u8 *obj, s32 a1, f32 *out, void *offs);
void plasma_coil_sparkles(vu0_v4 *position, s32 count, f32 scale);

/* Draws the Plasma Coil gun's effects each frame it is out: glows at five points of the gun,
   arcs from them to a central point and out from it, occasional sparkles. Glow size and arc
   reach grow with the weapon's charge. */
void plasma_coil_gun_draw(u8 *obj) {
    extern void vec4_transform(void *, void *, void *);
    extern void vec3_cross(void *, void *, void *);
    Vars_003163D0 *vars;
    vu0_v4 nodes[5];
    vu0_v4 offsets[5];
    vu0_v4 joint_matrix[4];
    vu0_v4 plane_normal, direction, arc_end, mount;
    s32 joint;
    s32 a124;
    s32 i;

    packet_set_gs_register(0x47, 0x53001);
    vars = *(Vars_003163D0 **)(obj + 0x68);
    wobble_oscillators_update((s32)obj, (f32 *)plasma_coil_arc_oscillators, 4);
    joint = 0;
    moby_pose_chain(obj, 1, &joint, &joint_matrix[0]);
    joint_matrix[3].w = 1.0f;
    joint_matrix[3].x = 0.0f;
    joint_matrix[3].y = 0.0f;
    joint_matrix[3].z = 0.0f;
    plasma_coil_glow_offsets[1].x = -fast_cos(plasma_coil_glow_angle_b) * 0.01510000042617321f;
    plasma_coil_glow_offsets[1].z = fast_cos(plasma_coil_glow_angle_a) * 0.01489999983459711f;
    plasma_coil_glow_offsets[1].y = -(fast_sin(plasma_coil_glow_angle_a) * 0.014999999664723873f + 0.4000000059604645f);
    plasma_coil_glow_angle_a = angle_add(plasma_coil_glow_angle_a, 0.5026548504829407f);
    plasma_coil_glow_angle_b = angle_add(plasma_coil_glow_angle_b, 0.4956735074520111f);
    for (i = 0; i < 5; i++) {
        vec4_transform(&offsets[i], &plasma_coil_glow_offsets[i], &joint_matrix[0]);
    }
    moby_joint_offset_position(obj, 0, (f32 *)&nodes[0], &offsets[0]);
    plasma_coil_glow((s32)obj, (s32)&nodes[0], 0x7F7F2020, 0x40, 0.10999999940395355f);
    plasma_coil_glow((s32)obj, (s32)&nodes[0], 0x7FFF4040, 0x78, 0.05000000074505806f);
    moby_joint_offset_position(obj, 0, (f32 *)&nodes[1], &offsets[1]);
    if (plasma_coil_arc_center.w == -1.0f) {
        plasma_coil_arc_center = nodes[1];
        plasma_coil_arc_center.w = 0.0f;
    } else {
        a124 = 0;
        vec_spring(&plasma_coil_arc_center, &nodes[1], &a124, 0.30000001192092896f, 0.24000000953674316f, 0.6000000238418579f);
    }
    plasma_coil_glow((s32)obj, (s32)&plasma_coil_arc_center, 0x7F00397F, 0x40, vars->charge * 2.0f * 0.08249999582767487f);
    plasma_coil_glow((s32)obj, (s32)&plasma_coil_arc_center, 0x7F0072FF, 0x78, vars->charge * 2.0f * 0.03750000149011612f);
    moby_joint_offset_position(obj, 1, (f32 *)&nodes[2], &offsets[2]);
    plasma_coil_glow((s32)obj, (s32)&nodes[2], 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&nodes[2], 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_joint_offset_position(obj, 2, (f32 *)&nodes[3], &offsets[3]);
    plasma_coil_glow((s32)obj, (s32)&nodes[3], 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&nodes[3], 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_joint_offset_position(obj, 3, (f32 *)&nodes[4], &offsets[4]);
    plasma_coil_glow((s32)obj, (s32)&nodes[4], 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&nodes[4], 0x7FFF4040, 0x78, 0.02500000037252903f);
    plasma_coil_arc_draw((s32)obj, &nodes[0], &plasma_coil_arc_center, (u8 *)&plasma_coil_arc_oscillators[0]);
    plasma_coil_arc_plane_normal(obj, &plasma_coil_arc_center, (f32 *)&plane_normal, vars->charge * 0.3499999940395355f);

    vec_sub_ba(&direction, &plasma_coil_arc_center, &nodes[2]);
    vec_set_length((f32 *)&direction, (f32 *)&direction, 1.0f);
    vec3_cross(&direction, &direction, &plane_normal);
    vec_set_length((f32 *)&direction, (f32 *)&direction, 1.0f);
    vec3_cross(&direction, &direction, &plane_normal);
    vec_set_length((f32 *)&direction, (f32 *)&direction, vars->charge * 0.44999998807907104f);
    vec_add_ab(&arc_end, &direction, &plasma_coil_arc_center);
    plasma_coil_arc_draw((s32)obj, &nodes[2], &arc_end, (u8 *)&plasma_coil_arc_oscillators[1]);
    plasma_coil_glow((s32)obj, (s32)&arc_end, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&arc_end, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0 && vars->charge > plasma_coil_idle_charge) {
        plasma_coil_sparkles(&arc_end, 1, 0.0f);
    }

    vec_sub_ba(&direction, &plasma_coil_arc_center, &nodes[3]);
    vec_set_length((f32 *)&direction, (f32 *)&direction, 1.0f);
    vec3_cross(&direction, &direction, &plane_normal);
    vec_set_length((f32 *)&direction, (f32 *)&direction, 1.0f);
    vec3_cross(&direction, &direction, &plane_normal);
    vec_set_length((f32 *)&direction, (f32 *)&direction, vars->charge * 0.44999998807907104f);
    vec_add_ab(&arc_end, &direction, &plasma_coil_arc_center);
    plasma_coil_arc_draw((s32)obj, &nodes[3], &arc_end, (u8 *)&plasma_coil_arc_oscillators[2]);
    plasma_coil_glow((s32)obj, (s32)&arc_end, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&arc_end, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0 && vars->charge > plasma_coil_idle_charge) {
        plasma_coil_sparkles(&arc_end, 1, 0.0f);
    }

    vec_sub_ba(&direction, &plasma_coil_arc_center, &nodes[4]);
    vec_set_length((f32 *)&direction, (f32 *)&direction, 1.0f);
    vec3_cross(&direction, &direction, &plane_normal);
    vec_set_length((f32 *)&direction, (f32 *)&direction, 1.0f);
    vec3_cross(&direction, &direction, &plane_normal);
    vec_set_length((f32 *)&direction, (f32 *)&direction, vars->charge * 0.44999998807907104f);
    vec_add_ab(&arc_end, &direction, &plasma_coil_arc_center);
    plasma_coil_arc_draw((s32)obj, &nodes[4], &arc_end, (u8 *)&plasma_coil_arc_oscillators[3]);
    plasma_coil_glow((s32)obj, (s32)&arc_end, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&arc_end, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0 && vars->charge > plasma_coil_idle_charge) {
        plasma_coil_sparkles(&arc_end, 1, 0.0f);
    }

    moby_point_position(obj, 1, &mount);
    plasma_coil_arc_draw((s32)obj, &mount, &nodes[2], (u8 *)&plasma_coil_arc_oscillators[3]);
    plasma_coil_glow((s32)obj, (s32)&mount, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&mount, 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_point_position(obj, 2, &mount);
    plasma_coil_arc_draw((s32)obj, &mount, &nodes[3], (u8 *)&plasma_coil_arc_oscillators[2]);
    plasma_coil_glow((s32)obj, (s32)&mount, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&mount, 0x7FFF4040, 0x78, 0.02500000037252903f);
    moby_point_position(obj, 3, &mount);
    plasma_coil_arc_draw((s32)obj, &mount, &nodes[4], (u8 *)&plasma_coil_arc_oscillators[1]);
    plasma_coil_glow((s32)obj, (s32)&mount, 0x7F7F2020, 0x40, 0.054999999701976776f);
    plasma_coil_glow((s32)obj, (s32)&mount, 0x7FFF4040, 0x78, 0.02500000037252903f);
    if (func_0013D3E0() % 11 == 0) {
        plasma_coil_sparkles(&nodes[1 + func_0013D3E0() % 4], 1, 0.0010000000474974513f);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L01_003163D0 */

/* localdecomp:start func_L01_00316DA0 */
#include "vu0.h"
extern void vec_scale(f32 *, f32 *, f32);

/* Linear interpolation of vectors: out = a1 at t 0, a2 at t 1. */
void vec_lerp(vu0_v4 *out, vu0_v4 *start, vu0_v4 *end, f32 t) {
    vu0_v4 delta;

    if (t == 0.0f) {
        *(vu0_q *)out = *(vu0_q *)start;
    } else if (t == 1.0f) {
        *(vu0_q *)out = *(vu0_q *)end;
    } else {
        vec_sub_ba(&delta, end, start);
        vec_scale((f32 *)&delta, (f32 *)&delta, t);
        vec_add_ab(out, start, &delta);
    }
}
/* localdecomp:end func_L01_00316DA0 */

/* localdecomp:start func_L01_00316E38 */
#include "vu0.h"
/* A point at t on a cubic curve from p (t 0) to q (t 1), shaped by the neighboring points r
   (before p) and s (after q). The w of the result is 0 except at the exact ends. */
void vec_cubic_through(vu0_v4 *out, vu0_v4 *p, vu0_v4 *q, vu0_v4 *r, vu0_v4 *s, f32 t) {
    f32 t2,t3,a,b,c;
    if(t==0.0f) { *(vu0_q *)out=*(vu0_q *)p; return; }
    if(t==1.0f) { *(vu0_q *)out=*(vu0_q *)q; return; }
    t2=t*t;
    t3=t2*t;
    a=(s->x-q->x)-(r->x-p->x);
    b=(r->x-p->x)-a;
    c=q->x-r->x;
    out->x=a*t3+b*t2+c*t+p->x;
    a=(s->y-q->y)-(r->y-p->y);
    b=(r->y-p->y)-a;
    c=q->y-r->y;
    out->y=a*t3+b*t2+c*t+p->y;
    a=(s->z-q->z)-(r->z-p->z);
    b=(r->z-p->z)-a;
    c=q->z-r->z;
    out->z=a*t3+b*t2+c*t+p->z;
    out->w=0.0f;
}
/* localdecomp:end func_L01_00316E38 */

/* localdecomp:start func_L01_00316F50 */
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Advances n oscillator records (0x80 bytes each): steps their two sets of three angles by their
   rates and computes each set's offset vector (cos, sin, -sin, each times its scale). a0 is not
   used. */
void wobble_oscillators_update(s32 a0, f32 *records, s32 count)
{
    s32 i;
    f32 *record;

    for (i = 0; i < count; i++) {
        record = &records[i * 32];
        record[0] = angle_add(record[0], record[3]);
        record[1] = angle_add(record[1], record[4]);
        record[2] = angle_add(record[2], record[5]);
        record[9] = angle_add(record[9], record[12]);
        record[10] = angle_add(record[10], record[13]);
        record[11] = angle_add(record[11], record[14]);
        record[20] = fast_cos(record[0]) * record[6];
        record[21] = fast_sin(record[1]) * record[7];
        record[22] = -fast_sin(record[2]) * record[8];
        record[24] = fast_cos(record[9]) * record[15];
        record[25] = fast_sin(record[10]) * record[16];
        record[26] = -fast_sin(record[11]) * record[17];
    }
}
/* localdecomp:end func_L01_00316F50 */

/* localdecomp:start func_L01_00317070 */
#include "vu0.h"
/* Builds a wavering arc from start to end: ten points on a cubic curve (shaped by controls+0x50
   and controls+0x60, each relative to its end), each jittered by 0.04 u, drawn as an 11-point
   ribbon at opacity 0x80. */
void plasma_coil_arc_draw(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls) {
    extern void vec_lerp_00317070(void *, void *, void *, f32);
    extern void vec_cubic_through_00317070(f32 *, f32 *, f32 *, f32 *, f32 *, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void plasma_coil_arc_00317070(s32, s32, void *, s32);
    vu0_v4 points[11];
    vu0_v4 control0, control1, jitter;
    s32 i;
    f32 t;
    for (i = 0; i < 10; i++) {
        t = (f32)i / 9.0f;
        vec_lerp_00317070(&points[i], start, end, t);
        *(vu0_q *)&control0 = *(vu0_q *)(controls + 0x50);
        *(vu0_q *)&control1 = *(vu0_q *)(controls + 0x60);
        vec_add_ba(&control0, &control0, start);
        vec_add_ba(&control1, &control1, end);
        vec_cubic_through_00317070((f32 *)&points[i], (f32 *)start, (f32 *)end, (f32 *)&control0, (f32 *)&control1, t);
        jitter.w = 0.0f;
        jitter.x = rand_range(-1.0f, 1.0f);
        jitter.y = rand_range(-1.0f, 1.0f);
        jitter.z = rand_range(-1.0f, 1.0f);
        vec_set_length((f32 *)&jitter, (f32 *)&jitter, 0.04f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    plasma_coil_arc_00317070(owner, 0x80, points, 11);
}
/* localdecomp:end func_L01_00317070 */

LINKER_REMNANT("asm/levels", func_L01_00317230);

/* localdecomp:start func_L01_00317238 */
#include "vu0.h"
/* Writes to `out` the unit normal of the plane through `center` and two points `scale` away from
   it, on the object's local y-z circle. */
void plasma_coil_arc_plane_normal(u8 *object, vu0_v4 *center, f32 *out, f32 scale) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec_set_length(f32 *, f32 *, f32);
    /* Retail reserves 0xD0 bytes for this scratch buffer, using its first two vectors. */
    vu0_v4 ring[13];
    vu0_v4 edge_a, edge_b;
    vu0_v4 *point = ring;
    s32 i;
    f32 angle = 0.0f;
    for (i = 1; i >= 0; i--) {
        angle = angle_add(angle, 0.5711987018585205f);
        point->w = 0.0f;
        point->y = fast_cos(angle) * scale;
        point->x = 0.0f;
        point->z = -fast_sin(angle) * scale;
        vec_rotate_by_matrix(point, point, object + 0xC0);
        vec_add_ab(point, point, center);
        point++;
    }
    vec_sub_ba(&edge_a, &ring[0], center);
    vec_sub_ba(&edge_b, &ring[1], center);
    vec3_cross(out, (f32 *)&edge_a, (f32 *)&edge_b);
    vec_set_length(out, out, 1.0f);
}
/* localdecomp:end func_L01_00317238 */

/* localdecomp:start func_L01_00317370 */
/* Sets point i-1 by continuing the line through the two before it: 2 x p[i-2] - p[i-3]. */
void points_extrapolate_last(vu0_v4 *points, s32 count) {
    vu0_v4 step;

    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_00317370 */

/* localdecomp:start func_L01_003173B0 */
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void fx_billboard(s32, s32, s32, s32, f32, f32, f32);

/* Draws one glow of texture 44 at `position`, with a random alpha from n/2 to n in the color's
   top byte and a random size around `scale`. */
void plasma_coil_glow(s32 unused, s32 position, u32 color, s32 max_alpha, f32 scale) {
    f32 size;
    color |= rand_int(max_alpha >> 1, max_alpha) << 24;
    size = rand_range(scale * 0.75f, scale);
    size = size + size;
    fx_billboard(position, 44, color, 1, size, 0.08f, rand_angle());
}
/* localdecomp:end func_L01_003173B0 */

/* localdecomp:start func_L01_00317440 */
extern vu0_v4 camera_position;
/* Draws a camera-facing ribbon along the points in two layers (a narrow core of texture 43 and a
   wider glow of texture 14, scrolling), at the given opacity. The last point is extrapolated
   first; `unused` is not used. */
void plasma_coil_arc(s32 unused, s32 opacity, f32 (*points)[4], s32 count) {
    extern long fx_tex0(s32);
    extern void points_extrapolate_last_00317440(f32 (*)[4], s32);
    extern void ribbon_l01_quad_init_00317440(f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec4_transform(f32 *, f32 *, f32 *);
    extern void fx_quad_draw();
    f32 core_quad[36] __attribute__((aligned(16)));
    f32 glow_quad[36] __attribute__((aligned(16)));
    f32 segment[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 core_offset[4] __attribute__((aligned(16)));
    f32 glow_offset[4] __attribute__((aligned(16)));
    s32 i;
    s32 edge_color = 0x7FFF0000;
    unsigned long texture;
    f32 scroll_start, scroll_end;
    f32 scroll_step;
    texture = fx_tex0(43);
    *(unsigned long *)(core_quad + 28) = 0;
    *(unsigned long *)(core_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(core_quad + 34) = ((unsigned long)(u32)opacity << 32) | 104;
    *(s32 *)(core_quad + 17) = 0x7F7F7F7F;
    *(s32 *)(core_quad + 16) = 0x7F7F7F7F;
    *(unsigned long *)(core_quad + 30) = texture;
    texture = fx_tex0(14);
    *(unsigned long *)(glow_quad + 28) = 0;
    *(unsigned long *)(glow_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(glow_quad + 34) = ((unsigned long)(u32)(opacity / 3) << 32) | 104;
    *(unsigned long *)(glow_quad + 30) = texture;
    *(vu0_q *)core_offset = 0;
    *(vu0_q *)glow_offset = 0;
    core_offset[2] = 0.0125f;
    glow_offset[2] = 0.053125f;
    *(s32 *)(core_quad + 17) = edge_color;
    *(s32 *)(glow_quad + 16) = edge_color;
    core_offset[3] = 1.0f; glow_offset[3] = 1.0f;
    points_extrapolate_last_00317440(points, count);
    ribbon_l01_quad_init_00317440(core_quad);
    ribbon_l01_quad_init_00317440(glow_quad);
    core_quad[20]=0.0f; core_quad[21]=0.0f; core_quad[22]=0.0f; core_quad[23]=1.0f;
    core_quad[24]=1.0f; core_quad[25]=0.0f; core_quad[26]=1.0f; core_quad[27]=1.0f;
    glow_quad[20]=0.0f; glow_quad[21]=0.0f; glow_quad[22]=0.0f; glow_quad[23]=1.0f;
    glow_quad[24]=0.33f; glow_quad[25]=0.0f; glow_quad[26]=0.33f; glow_quad[27]=1.0f;
    vec_sub_ba(segment, points[1], points[0]);
    vec_set_length(segment, segment, 1.0f);
    vec_sub_ab(to_camera, (f32 *)&camera_position, points[0]);
    vec3_cross(side, to_camera, segment);
    vec_set_length(side, side, 1.0f);
    vec3_cross(to_camera, segment, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core_quad = *(vu0_q *)core_offset;
    vec_scale(core_quad + 4, core_quad, -1.0f);
    vec4_transform(core_quad, core_quad, segment);
    vec4_transform(core_quad + 4, core_quad + 4, segment);
    *(vu0_q *)glow_quad = *(vu0_q *)glow_offset;
    vec_scale(glow_quad + 4, glow_quad, -1.0f);
    vec4_transform(glow_quad, glow_quad, segment);
    vec4_transform(glow_quad + 4, glow_quad + 4, segment);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)(core_quad + 8) = *(vu0_q *)core_offset;
        vec_scale(core_quad + 12, core_quad + 8, -1.0f);
        *(vu0_q *)(glow_quad + 8) = *(vu0_q *)glow_offset;
        vec_scale(glow_quad + 12, glow_quad + 8, -1.0f);
        vec_sub_ab(segment, points[i + 1], points[i]);
        vec_set_length(segment, segment, 1.0f);
        vec_sub_ab(to_camera, (f32 *)&camera_position, points[i]);
        vec3_cross(side, to_camera, segment);
        vec_set_length(side, side, 1.0f);
        vec3_cross(to_camera, segment, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        vec4_transform(core_quad + 8, core_quad + 8, segment);
        vec4_transform(core_quad + 12, core_quad + 12, segment);
        vec4_transform(glow_quad + 8, glow_quad + 8, segment);
        scroll_step = 0.33f;
        vec4_transform(glow_quad + 12, glow_quad + 12, segment);
        *(s32 *)(core_quad + 19) = 0x7F7F7F7F;
        *(s32 *)(core_quad + 18) = 0x7F7F7F7F;
        *(s32 *)(glow_quad + 19) = edge_color;
        *(s32 *)(glow_quad + 18) = edge_color;
        fx_quad_draw(core_quad, 0, 0);
        fx_quad_draw(glow_quad, 0, 0);
        scroll_start = i * scroll_step;
        scroll_end = scroll_start + scroll_step;
        if (scroll_start >= 1.0f) { scroll_start -= 1.0f; scroll_end -= 1.0f; }
        glow_quad[20] = scroll_start; glow_quad[24] = scroll_end; glow_quad[22] = scroll_start; glow_quad[26] = scroll_end;
        *(vu0_q *)core_quad = *(vu0_q *)(core_quad + 8);
        *(vu0_q *)(core_quad + 4) = *(vu0_q *)(core_quad + 12);
        *(vu0_q *)glow_quad = *(vu0_q *)(glow_quad + 8);
        *(vu0_q *)(glow_quad + 4) = *(vu0_q *)(glow_quad + 12);
    }
}
/* localdecomp:end func_L01_00317440 */

/* localdecomp:start func_L01_003178B8 */

/* Sets up a ribbon quad packet: corner positions, texture coordinates from (0,0) to (1,1) and
   the default GS register values. */
void ribbon_l01_quad_init(RibbonQuad *quad) {
    quad->d80 = 0xFF9000000260;
    quad->d70 = 0;
    quad->w[0][0] = 0;
    quad->w[1][0] = 0;
    quad->w[2][0] = 1.0f;
    quad->w[3][0] = 1.0f;
    quad->w[0][1] = 0;
    quad->w[1][1] = 1.0f;
    quad->w[2][1] = 0;
    quad->w[3][1] = 1.0f;
    quad->v[0][2] = -2.0f;
    quad->v[1][2] = 2.0f;
    quad->v[2][2] = -2.0f;
    quad->v[3][2] = 2.0f;
    quad->v[0][1] = -2.0f;
    quad->v[1][1] = -2.0f;
    quad->v[2][1] = 2.0f;
    quad->v[3][1] = 2.0f;
    quad->v[0][0] = 0;
    quad->v[1][0] = 0;
    quad->v[2][0] = 0;
    quad->v[3][0] = 0;
    quad->v[0][3] = 1.0f;
    quad->v[1][3] = 1.0f;
    quad->v[2][3] = 1.0f;
    quad->v[3][3] = 1.0f;
}
/* localdecomp:end func_L01_003178B8 */

/* localdecomp:start func_L01_00317948 */
typedef struct {
    u8 pad0[0x30];
    vu0_v4 v30;
} JointPoseResult;

extern void moby_pose_chain(u8 *, s32, s32 *, void *);
extern void vec_scale(f32 *, f32 *, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Writes to `out` a world point on the moby: joint a1's position (scaled with the moby) plus
   `offset`, turned by the moby's rotation and moved to its position. */
void moby_joint_offset_position(u8 *obj, s32 joint, f32 *out, void *offset) {
    JointPoseResult joint_matrix;
    s32 joint_index = joint;
    f32 scale = *(f32 *)(obj + 0x2C) * 0.0009765625f;

    moby_pose_chain(obj, 1, &joint_index, &joint_matrix);
    vec_scale(out, &joint_matrix.v30.x, scale);
    vec_add_ba(out, out, offset);
    vec_rotate_by_matrix(out, out, obj + 0xC0);
    vec_add_ba(out, out, obj + 0x10);
}
/* localdecomp:end func_L01_00317948 */

/* localdecomp:start func_L01_003179F0 */
#include "vu0.h"
extern vu0_v4 camera_position;
extern vu0_v4 hero_gravity_center;
extern s32 level_custom_gravity;
extern f32 plasma_sparkle_speed_min,plasma_sparkle_speed_max,plasma_sparkle_rise_min,plasma_sparkle_rise_max,plasma_sparkle_size_min,plasma_sparkle_size_max;
__asm__(".extern D_L01_001DC7C4, 4");
__asm__(".extern D_L01_001DC7C8, 4");
__asm__(".extern D_L01_001DC7CC, 4");
__asm__(".extern D_L01_001DC7D0, 4");
__asm__(".extern D_L01_001DC7D4, 4");
__asm__(".extern D_L01_001DC7D8, 4");
/* Spawns `count` pairs of sparkles at `position`, thrown within 60 degrees of the direction to
   the camera (kept level with the ground, or around the level's center axis where gravity is
   curved). */
void plasma_coil_sparkles(vu0_v4 *position, s32 count, f32 scale) {
    extern void vec_set_length(f32 *,f32 *,f32);
    extern f32 vec3_dot(void *,void *);
    extern void vec_scale(f32 *,f32 *,f32);
    extern f32 rand_range(f32,f32);
    extern s32 rand_below(s32);
    extern void vec_rotate_axis(void *,void *,void *,f32);
    extern u8 *particle_spawn_sparkle(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    vu0_v4 velocity, direction, axis, temp;
    f32 size, angle, brightness;
    s32 sign;
    s32 i;
    u8 *particle;
    vec_sub_ab(&direction,&camera_position,position);
    if (!level_custom_gravity) {
        direction.z=0;
        axis.x=0;
        axis.y=0;
        axis.z=1;
        axis.w=1;
    } else {
        vec_sub_ab(&temp,position,&hero_gravity_center);
        vec_set_length((f32 *)&axis,(f32 *)&temp,1.0f);
        vec_scale((f32 *)&temp,(f32 *)&axis,vec3_dot(&axis,&direction));
        vec_sub_ab(&direction,&direction,&temp);
    }
    for (i=0;i<count;i++) {
        size=rand_range(plasma_sparkle_size_min,plasma_sparkle_size_max);
        sign=rand_below(2);
        if (!sign) sign--;
        angle=rand_range(-1.0471976f,1.0471976f);
        vec_rotate_axis(&velocity,&direction,&axis,angle);
        vec_set_length((f32 *)&velocity,(f32 *)&velocity,rand_range(plasma_sparkle_speed_min,plasma_sparkle_speed_max)*0.020000001415610313f);
        velocity.z=rand_range(plasma_sparkle_rise_min,plasma_sparkle_rise_max)*0.020000001415610313f;
        /* This clears the velocity worked out just above, so the sparkles start at rest. */
        qzero(&velocity);
        brightness=scale*1.44f;
        particle=particle_spawn_sparkle(position,50,size*0.1f,size,0x7F7F2020,0,sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
        particle=particle_spawn_sparkle(position,50,size*0.07f,size*0.7f,0x7FFF4040,1,-sign,&velocity,brightness,1);
        if(particle) particle[9]=116;
    }
}
/* localdecomp:end func_L01_003179F0 */

/* localdecomp:start func_L01_00317C48 */

extern u8 hero_position[];
extern s32 level_current;
extern u8 progress_flags[];
extern s32 cuboid_reward_xp[][3];
extern s32 cuboid_reward_bolts[][3];
extern PlayerRewardBanks player_bolts;
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 nanotech_amount_pick(s32);

/* Moby update that pays a one-time reward once the hero is in cuboid pvars[1]: adds the XP and
   bolts for its group (+0xB0) and slot (+0xB1) and records it in the level's progress flags. */
void func_L01_00317C48(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 104);
    u8 *flags;
    s32 amount_index;
    s32 shift;
    u8 old_flags;

    if (moby[32] == 0) {
        moby[48] = 255;
        moby[32]++;
    }
    if (point_in_cuboid(hero_position, pvars[1], 0) == 0) {
        return;
    }
    hero_position[9591] = moby[176];
    if (pvars[2] != 0) {
        return;
    }
    if ((progress_flags[moby[176] + level_current * 16] >> (moby[177] * 2)) & 3) {
        return;
    }
    pvars[2] = 1;
    amount_index = nanotech_amount_pick(moby[176]);
    flags = &progress_flags[(moby[176] & 15) + level_current * 16];
    shift = (moby[177] & 3) * 2;
    old_flags = *flags;
    if ((old_flags >> shift) & 3) {
        return;
    }
    *flags = (old_flags & ~(3 << shift)) | (amount_index << shift);
    player_bolts.banked_xp += cuboid_reward_xp[moby[176] & 15][moby[177] & 3];
    player_bolts.banked_bolts += cuboid_reward_bolts[moby[176] & 15][moby[177] & 3];
}
/* localdecomp:end func_L01_00317C48 */

/* localdecomp:start func_L01_00317DF0 */
#include "vu0.h"
typedef struct {
    vu0_q vector;
    u8 pad10[8];
    u8 type, mode;
    u16 class_id;
    s32 pad1C, flags;
    u8 pad24[12];
} LevelUpHit;
typedef struct { s32 f0, f4; f32 alpha; s32 fC; vu0_q pos; } LevelUpLight;
extern HeroHealthView hero;
extern u8 hero_pickup_point[];
extern f32 D_L01_00274130[][2];
extern vu0_q coll_hit_point_l01[];
extern u8 *ball_touched_mobys[];
extern s32 level_up_effect;
extern u8 D_001A4EA0[];
extern LevelUpLight light_slots[];
extern vu0_v4 camera_position;
extern f32 rand_angle(void);
extern f32 float_squared(f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void level_up_arc_spawn(void *, void *, s32);
extern s32 timer_tick(void *);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void vec_set_length(f32 *, f32 *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void level_up_points_scatter(void);
extern void level_up_spiral_spawn(s32);
extern void level_up_falling_sparks(u8 *);
extern void moby_remove(u8 *);
extern void light_remove(s32);
extern f32 fast_cos(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void level_up_spirals_update(u8 *);
extern void level_up_sparks_update(u8 *);
extern void level_up_arcs_update(void *);
extern void level_up_effect_draw(u8 *);
extern void draw_callback_add_00317DF0(void (*)(u8 *), u8 *);

/* Update of the burst shown when maximum health goes up (class 0xCE7), centered on the hero:
   crackling arcs, then rising spirals and a flash, then falling sparks until all are gone, when
   it removes itself and its two shells. For a milestone increase it also damages the mobys
   within 10 u. */
void level_up_effect_update(u8 *obj)
{
    vu0_v4 point;
    LevelUpHit hit;
    u8 *pvars = *(u8 **)(obj + 0x68);
    f32 pulse;
    s32 i, j, hit_count;
    LevelUpLight *light;

    *(vu0_q *)(obj + 0x10) = *(vu0_q *)((u8 *)hero.body_moby + 0x10);
    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
        *(s32 *)(pvars + 4) = 50;
        *(s32 *)(pvars + 20) = 0;
        for (i = 0; i < 137; i++) {
            D_L01_00274130[i][0] = rand_angle();
            D_L01_00274130[i][1] = rand_angle();
        }
    case 1:
        obj[0x20] = 2;
    case 2:
        *(f32 *)(pvars + 20) = float_squared(1.0f - (f32)*(s32 *)(pvars + 4) / 50.0f) * 15.0f;
        if (*(s32 *)(pvars + 4) % 3 == 0 && *(s32 *)(pvars + 24) == 0) {
            f32 a = rand_angle();
            f32 b = rand_angle();
            dir_from_angles(&point, *(f32 *)(pvars + 20), a, b);
            vec_add_ab(&point, &point, hero_pickup_point);
            if (coll_line(hero_pickup_point, &point, 0, *(void **)(hero_pickup_point + 0x24E0), 0))
                *(vu0_q *)&point = coll_hit_point_l01[0];
            level_up_arc_spawn(obj, &point, 8);
        }
        if (*(s32 *)(pvars + 4) < 8 && (*(s32 *)(pvars + 4) & 7) == 0)
            level_up_spiral_spawn((s32)obj);
        if (timer_tick(pvars + 4)) {
            *(s32 *)(pvars + 4) = 100;
            obj[0x20] = 3;
            if (*(s32 *)(pvars + 24) == 0) {
                /* The blast: every damageable moby in range except the hero's body and a few
                   classes takes a hit. */
                hit_count = ball_damage(hero_pickup_point, 0, obj, 0, 10.0f);
                for (j = 0; j < hit_count; j++) {
                    u8 *moby = ball_touched_mobys[j];
                    if ((*(unsigned long *)(moby + 0x30) & 0x500000000000UL) &&
                        moby != (u8 *)hero.body_moby &&
                        *(s16 *)(moby + 0xAA) != 0xCE7 &&
                        *(s16 *)(moby + 0xAA) != 0x107E &&
                        *(s16 *)(moby + 0xAA) != 0x1A17 &&
                        *(s16 *)(moby + 0xAA) != 0xBB8) {
                        vec_sub_ba(&point, moby + 0x10, (u8 *)&hero + 0xE0);
                        vec_set_length((f32 *)&point, (f32 *)&point, 1.0f);
                        vec_set_length((f32 *)&hit, (f32 *)&hit, 1.0f);
                        damage_info_fill(&hit, obj, 0x1030000, 30.0f, &point);
                        hit.vector = *(vu0_q *)&point;
                        hit.flags = 1;
                        ((f32 *)&hit.vector)[3] = 5627.9248046875f;
                        hit.type = 5;
                        hit.mode = 3;
                        hit.class_id = *(u16 *)(ball_touched_mobys[j] + 0xAA);
                        damage_queue(ball_touched_mobys[j], &hit);
                    }
                }
            }
            ((void (*)(u8 *))level_up_points_scatter)(obj);
        }
        break;
    case 3:
        if ((*(s32 *)(pvars + 4) & 7) == 0)
            level_up_spiral_spawn((s32)obj);
        timer_tick(pvars + 4);
        level_up_falling_sparks(obj);
        if (*(s32 *)(pvars + 4) == 33)
            obj[0x20] = 4;
        break;
    case 4:
        if (timer_tick(pvars + 4) && *(s32 *)pvars == 0) {
            if (*(u8 **)(pvars + 8))
                moby_remove(*(u8 **)(pvars + 8));
            if (*(u8 **)(pvars + 12))
                moby_remove(*(u8 **)(pvars + 12));
            if (*(s32 *)(pvars + 16) != -1)
                light_remove(*(s32 *)(pvars + 16));
            level_up_effect = 0;
            moby_remove(obj);
            return;
        }
        break;
    }
    pulse = (fast_cos((1.0f - (f32)*(s32 *)(pvars + 4) / 100.0f) * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f;
    if (*(u8 **)(pvars + 8)) {
        u8 *moby = *(u8 **)(pvars + 8);
        **(s32 **)(moby + 0x68) = (s32)(pulse * 32.0f);
        *(f32 *)(*(u8 **)(pvars + 8) + 0xF8) = angle_add(*(f32 *)(*(u8 **)(pvars + 8) + 0xF8), 0.062831856f);
        moby = *(u8 **)(pvars + 8);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        *(f32 *)(*(u8 **)(pvars + 8) + 0xC0) *= 0.5f;
        *(f32 *)(*(u8 **)(pvars + 8) + 0xD4) *= 0.5f;
        *(f32 *)(*(u8 **)(pvars + 8) + 0xE8) = pulse * 1.5f;
        *(vu0_q *)(*(u8 **)(pvars + 8) + 0x10) = *(vu0_q *)((u8 *)hero.body_moby + 0x10);
    }
    if (*(u8 **)(pvars + 12)) {
        u8 *moby = *(u8 **)(pvars + 12);
        **(s32 **)(moby + 0x68) = (s32)(pulse * 32.0f);
        *(f32 *)(*(u8 **)(pvars + 12) + 0xF8) = angle_sub(*(f32 *)(*(u8 **)(pvars + 12) + 0xF8), 0.062831856f);
        moby = *(u8 **)(pvars + 12);
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        *(f32 *)(*(u8 **)(pvars + 12) + 0xE8) = pulse;
        *(vu0_q *)(*(u8 **)(pvars + 12) + 0x10) = *(vu0_q *)((u8 *)hero.body_moby + 0x10);
    }
    if (*(s32 *)(pvars + 16) != -1) {
        light = &light_slots[*(s32 *)(pvars + 16)];
        vec_set_length((f32 *)&point, (f32 *)D_001A4EA0, 0.5f);
        vec_add_ba(&light->pos, *(u8 **)(D_001A4EA0 + 0x2300) + 0x10, &point);
        vec_sub_ab(&point, &camera_position, &light->pos);
        vec_set_length((f32 *)&point, (f32 *)&point, 0.15f);
        vec_add_ab(&light->pos, &light->pos, &point);
        ((f32 *)&light->pos)[3] = 5.0f;
        light->alpha = pulse;
        light->fC = 0;
    }
    level_up_spirals_update(obj);
    level_up_sparks_update(obj);
    level_up_arcs_update(obj);
    draw_callback_add_00317DF0(level_up_effect_draw, obj);
}
/* localdecomp:end func_L01_00317DF0 */

/* localdecomp:start func_L01_00318408 */
__asm__(".extern D_L01_001DC7DC, 4");

extern HeroHealthView hero;
extern s32 level_up_effect;
extern E_L01_00272540_00318408 level_up_spirals[];
extern E_L01_00272780_00318408 level_up_sparks[];
extern s32 health_level_is_milestone(void);
extern u8 *moby_spawn(s32, s32);
extern s32 light_add_floats(s32, f32, f32, f32, f32, f32);

/* Run when maximum health increases: restores all health on a milestone value, else about a
   third of it, and starts the level-up burst (class 0xCE7, with its two shells and a light)
   unless one is already playing. */
void health_level_up(void) {
    u8 *effect;
    u8 *pvars;
    s32 minor;
    s32 new_max;
    s32 t;
    s32 i;

    minor = 0;
    if (health_level_is_milestone() == 0) {
        s32 old_max = ((PlayerMaxHealthView *)&player_bolts)->x8;
        new_max = old_max + 1;
        minor = 1;
        hero.health += (s32)((f32)new_max * 0.33333334f);
        if (new_max < hero.health)
            hero.health = new_max;
    } else {
        hero.health = ((PlayerMaxHealthView *)&player_bolts)->x8 + 1;
    }
    if (level_up_effect)
        return;
    effect = moby_spawn(0xCE7, 0x80);
    if (!effect)
        return;
    pvars = *(u8 **)(effect + 0x68);
    effect[0x30] = 0xFF;
    *(u16 *)(effect + 0x32) = 0xFF;
    *(s32 *)(pvars + 0x18) = minor;
    effect[0x20] = 0;
    for (i = 11; i >= 0; i--)
        level_up_spirals[i].owner = 0;
    for (i = 63; i >= 0; i--)
        level_up_sparks[i].active = 0;
    *(s32 *)(pvars + 0x10) = light_add_floats(hero.body_moby + 0x10, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    *(u8 **)(pvars + 8) = moby_spawn(0xCEB, 0x80);
    *(u8 **)(pvars + 12) = moby_spawn(0xCEC, 0x80);
    if (*(u8 **)(pvars + 8)) {
        **(s32 **)(*(u8 **)(pvars + 8) + 0x68) = 0;
        (*(u8 **)(pvars + 8))[0x30] = 0xFF;
        *(s16 *)(*(u8 **)(pvars + 8) + 0x32) = 0xFF;
    }
    if (*(u8 **)(pvars + 12)) {
        **(s32 **)(*(u8 **)(pvars + 12) + 0x68) = 0;
        (*(u8 **)(pvars + 12))[0x30] = 0xFF;
        *(s16 *)(*(u8 **)(pvars + 12) + 0x32) = 0xFF;
    }
    level_up_effect = (s32)effect;
}
/* localdecomp:end func_L01_00318408 */

/* localdecomp:start func_L01_003185E8 */
extern s32 level_up_effect;

/* Forgets the current level-up burst, so the next increase can start a new one. */
void level_up_effect_reset(void) { level_up_effect = 0; }
/* localdecomp:end func_L01_003185E8 */

/* localdecomp:start func_L01_003185F0 */
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern vu0_v4 level_up_falling_points[];
extern u8 hero_pickup_point[];

/* Scatters 25 points over a dome above the hero, up to 7 u out, for the level-up burst's falling
   sparks. */
void level_up_points_scatter(void) {
    s32 i;
    f32 distance;
    f32 yaw;
    f32 pitch;
    vu0_v4 *point = level_up_falling_points;

    for (i = 24; i >= 0; i--) {
        distance = rand_range(0.01f, 7.0f);
        yaw = rand_angle();
        pitch = rand_range(0.0f, 3.1415927f);
        dir_from_angles(point, distance, yaw, pitch);
        vec_add_ab(point, point, hero_pickup_point);
        point++;
    }
}
/* localdecomp:end func_L01_003185F0 */

/* localdecomp:start func_L01_003186A8 */
extern f32 level_up_spark_core_size, level_up_spark_glow_size;
__asm__(".extern D_L01_001DC7E0, 4");
__asm__(".extern D_L01_001DC7E4, 4");
/* Spawns a two-layer sparkle of random alpha at each of the 25 scattered points and lets the
   point sink against the level's up; blue for a milestone increase, orange for a minor one. */
void level_up_falling_sparks(u8 *object) {
    extern s32 rand_int(s32, s32);
    extern u8 *particle_spawn_sparkle_003186A8(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
    extern void gravity_up_003186A8(s32, void *);
    extern void vec_set_length(f32 *, f32 *, f32);
    vu0_v4 zero;
    vu0_v4 fall;
    s32 color1 = 0x7F2020;
    s32 color2 = 0xFF4040;
    vu0_v4 *point;
    s32 i;
    s32 next;
    s32 alpha;
    u8 *particle;
    qzero(&zero);
    if (*(s32 *)(*(u8 **)(object+0x68)+0x18)) {
        color1=0x204060;
        color2=0x4080FF;
    }
    for (i = 0; i < 25; i++) {
        point=&level_up_falling_points[i];
        alpha=rand_int(0,111)<<24;

        particle=particle_spawn_sparkle_003186A8(point,10,color1|alpha,0,1,&zero,0,level_up_spark_core_size*0.5f,level_up_spark_core_size,0.0f);
        if(particle) particle[9]=116;
        particle=particle_spawn_sparkle_003186A8(point,10,color2|alpha,1,1,&zero,0,level_up_spark_glow_size*0.5f,level_up_spark_glow_size,0.0f);
        if(particle) particle[9]=116;
        gravity_up_003186A8(hero.body_moby+16,&fall);
        vec_set_length((f32 *)&fall,(f32 *)&fall,-0.004f);
        vec_add_ba(point,point,&fall);
    }
}
/* localdecomp:end func_L01_003186A8 */

/* localdecomp:start func_L01_00318818 */
extern PlayerRewardBanks player_bolts;

extern s32 health_level_milestones[];

/* Returns 1 if the current maximum health is one of the 19 milestone values in `health_level_milestones`
   (an ascending list), else 0. */
s32 health_level_is_milestone(void) {
    PlayerMaxHealthView *player = &(*(PlayerMaxHealthView *)&player_bolts);
    s32 *milestone;
    s32 found = 0;
    s32 i = 0;

    for (milestone = health_level_milestones; i < 19; i++, milestone++) {
        if (player->x8 < *milestone) break;
        if (player->x8 == *milestone) {
            found = 1;
            break;
        }
    }
    return found;
}
/* localdecomp:end func_L01_00318818 */

/* localdecomp:start func_L01_00318878 */
#include "vu0.h"
extern HeroHealthView hero;
extern E_L01_00272540_00318408 level_up_spirals[];
/* Takes a free slot of the 12 rising spirals for the burst `owner`, giving it a random turn rate
   and an offset 0.3-0.4 u to the side of the hero. */
void level_up_spiral_spawn(s32 owner) {
    extern f32 rand_angle(void);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern void gravity_up(void *, void *);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec_set_length(f32 *, f32 *, f32);
    vu0_v4 offset, position, end;
    E_L01_00272540_00318408 *slot;
    slot = level_up_spirals;
    do {
        if (slot->owner == 0) {
            slot->owner = owner;
            *(f32 *)((u8 *)slot + 0x10) = rand_angle();
            *(f32 *)((u8 *)slot + 0x14) = rand_range_signed(1200.0f, 1400.0f) * 0.017453292f * 0.020000001415610313f;
            *(s32 *)((u8 *)slot + 0x18) = 31;
            *(f32 *)((u8 *)slot + 0x20) = rand_range(0.3f, 0.4f);
            gravity_up((void *)(hero.body_moby + 0x10), &offset);
            *(vu0_q *)&position = *(vu0_q *)(hero.body_moby + 0x10);
            vec_add_ab(&end, &position, &offset);
            vec3_cross((f32 *)&position, (f32 *)&position, (f32 *)&end);
            vec_set_length((f32 *)slot, (f32 *)&position, *(f32 *)((u8 *)slot + 0x20));
            break;
        }
        slot++;
    } while ((s32)slot < (s32)(level_up_spirals + 12));
}
/* localdecomp:end func_L01_00318878 */

/* localdecomp:start func_L01_003189B0 */
typedef struct {
    f32 pos[4];
    f32 phase, rate;
    s32 timer, active;
    u8 pad[16];
} LevelUpSpiral;
/* Advances the burst's spirals: turns each offset around the hero's up, leaves a spark there
   fading over 37 frames, raises it, and frees it when its timer ends. */
void level_up_spirals_update(u8 *effect) {
    extern void gravity_up(s32, f32 *);
    extern void vec_rotate_axis(f32 *, f32 *, f32 *, f32);
    extern void level_up_spark_spawn(s32, f32 *, s32);
    extern f32 angle_add(f32, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern s32 timer_tick(void *);
    f32 up[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    LevelUpSpiral *spiral;
    s32 i;
    for (i = 0; i < 12; i++) {
        spiral = (LevelUpSpiral *)&level_up_spirals[i];
        if (spiral->active == (s32)effect) {
            f32 fade;
            gravity_up(hero.body_moby + 0x10, up);
            fade = (f32)spiral->timer / 37.0f;
            vec_rotate_axis(point, spiral->pos, up, spiral->phase);
            level_up_spark_spawn((s32)effect, point, (s32)(fade * 128.0f));
            spiral->phase = angle_add(spiral->phase, spiral->rate);
            vec_set_length(up, up, 0.04f);
            vec_add_ba(spiral->pos, spiral->pos, up);
            if (timer_tick(&spiral->timer)) spiral->active = 0;
        }
    }
}
/* localdecomp:end func_L01_003189B0 */

/* localdecomp:start func_L01_00318AF8 */
#include "vu0.h"
typedef struct {
    vu0_q pos;
    vu0_q vel;
    f32 size, glow_size, roll_step, roll;
    s32 base_alpha;
    s32 pad34;
    s32 color;
    s32 time, duration;
    s32 owner;
    u8 pad48[8];
} LevelUpSpark;
extern E_L01_00272780_00318408 level_up_sparks[];
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);

/* Takes a free slot of the 64 burst sparks: sets its position relative to the hero, starting
   opacity `alpha`, random sizes, roll and life, and a color by whether the increase is minor,
   and counts it in pvars[0]. */
void level_up_spark_spawn(u8 *effect, vu0_q *position, s32 alpha)
{
    s32 *pvars = *(s32 **)(effect + 0x68);
    s32 i;

    for (i = 0; i < 64; i++) {
        if (((LevelUpSpark *)level_up_sparks)[i].owner == 0) {
            LevelUpSpark *spark = &((LevelUpSpark *)level_up_sparks)[i];
            spark->owner = (s32)effect;
            spark->base_alpha = alpha;
            spark->pos = *position;
            qzero(&spark->vel);
            if (pvars[6] != 0)
                spark->color = 0x204060;
            else
                spark->color = 0x800000;
            spark->size = rand_range(0.1f, 0.3f);
            spark->glow_size = rand_range(0.4f, 0.5f);
            spark->duration = spark->time = (rand_int(25, 40) * 5 + 2) / 6;
            spark->roll = rand_angle();
            spark->roll_step = rand_range_signed(180.0f, 360.0f) * 0.017453292f * 0.020000001415610313f;
            pvars[0]++;
            return;
        }
    }
}
/* localdecomp:end func_L01_00318AF8 */

/* localdecomp:start func_L01_00318C30 */
typedef struct {
    vu0_v4 position, velocity;
    u8 pad20[8];
    f32 step, angle;
    s32 base_alpha, alpha, unused, life, full_life;
    u8 *owner;
    u8 pad48[8];
} Particle_00318C30;
/* Ages the burst's sparks: fades each with its remaining life, spins and moves it, pushes it
   down against the level's up, and frees it once faded, lowering the live count in pvars[0]. */
void level_up_sparks_update(u8 *effect)
{
    extern f32 angle_add(f32, f32);
    extern void gravity_up(void *, void *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern s32 timer_tick(void *);
    Particle_00318C30 *spark;
    s32 *pvars = *(s32 **)(effect + 0x68);
    vu0_v4 fall;
    s32 i;
    for (i = 0; i < 64; i++) {
        spark = (Particle_00318C30 *)&level_up_sparks[i];
        if (spark->owner == effect) {
            spark->alpha = (s32)((f32)spark->base_alpha * ((f32)spark->life / (f32)spark->full_life));
            spark->angle = angle_add(spark->angle, spark->step);
            vec_add_ba(&spark->position, &spark->position, &spark->velocity);
            gravity_up((u8 *)hero.body_moby + 0x10, &fall);
            vec_scale((f32 *)&fall, (f32 *)&fall, -0.0009f);
            vec_add_ba(&spark->velocity, &spark->velocity, &fall);
            if (timer_tick(&spark->life)) {
                if (spark->alpha > 0) {
                    spark->alpha--;
                } else {
                    spark->owner = 0;
                    pvars[0]--;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00318C30 */

/* localdecomp:start func_L01_00318D80 */
/* Draws each of the burst's sparks around the hero as two camera-facing billboards of texture
   49: a white one and a colored one at half the opacity. */
void level_up_sparks_draw(u8 *effect) {
    extern void billboard_draw_00318D80(void *, f32, s32, s32, s32, s32, f32, f32);
    vu0_v4 position;
    E_L01_00272780_00318408 *spark;
    s32 i;
    for (i = 0; i < 64; i++) {
        spark = &level_up_sparks[i];
        if (spark->active == (s32)effect) {
            vec_add_ab(&position, spark, (u8 *)hero.body_moby + 0x10);
            billboard_draw_00318D80(&position, *(f32 *)((u8 *)spark + 0x20), 0x7F7F7F, *(s32 *)((u8 *)spark + 0x34), 0x31, 2, *(f32 *)((u8 *)spark + 0x2C), 0.001f);
            billboard_draw_00318D80(&position, *(f32 *)((u8 *)spark + 0x24), *(s32 *)((u8 *)spark + 0x38), *(s32 *)((u8 *)spark + 0x34) >> 1, 0x31, 2, *(f32 *)((u8 *)spark + 0x2C), 0.001f);
        }
    }
}
/* localdecomp:end func_L01_00318D80 */

/* localdecomp:start func_L01_00318E68 */
extern unsigned long D_L01_001E1770;
typedef struct { u8 pad[0x150]; s16 height, width; } ScreenSizeView;
extern ScreenSizeView screen_state;
extern long fx_tex0(s32);
extern f32 float_squared(f32);
extern f32 quad_ease_out(f32);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern void level_up_arcs_draw(void *);
extern void level_up_sparks_draw(u8 *);

/* Draw callback of the level-up burst. For a milestone increase it fades in a white screen flash
   and draws the arcs while charging, then fades the flash out; in all cases it draws the sparks. */
void level_up_effect_draw(u8 *effect) {
    u8 *pvars = *(u8 **)(effect + 0x68);
    /* 0 marks a milestone increase. */
    if (*(s32 *)(pvars + 0x18) == 0) {
        D_L01_001E1770 = fx_tex0(-1);
        if (effect[0x20] == 2) {
            f32 fade = float_squared(1.0f - (f32)*(s32 *)(pvars + 4) / 50.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            fx_screen_rect(0, screen_state.width, 0, screen_state.height, color);
            level_up_arcs_draw(effect);
        } else if (*(s32 *)(pvars + 4) >= 88) {
            f32 fade = quad_ease_out((f32)(*(s32 *)(pvars + 4) - 87) / 12.0f);
            s32 color = fade * 128.0f;
            color = (color << 24) | 0xFFFFFF;
            fx_screen_rect(0, screen_state.width, 0, screen_state.height, color);
        }
    }
    level_up_sparks_draw(effect);
}
/* localdecomp:end func_L01_00318E68 */

/* localdecomp:start func_L01_00318FB8 */
/* Sets up a textured quad packet: a unit square's corners, texture coordinates and the default
   GS register values. */
void billboard_quad_init(u8 *quad)
{
    *(unsigned long *)(quad + 128) = 0xFF9000000260;
    *(unsigned long *)(quad + 112) = 0;
    *(f32 *)(quad + 80) = 0.0f;
    *(f32 *)(quad + 84) = 0.0f;
    *(f32 *)(quad + 88) = 1.0f;
    *(f32 *)(quad + 92) = 0.0f;
    *(f32 *)(quad + 96) = 0.0f;
    *(f32 *)(quad + 100) = 1.0f;
    *(f32 *)(quad + 104) = 1.0f;
    *(f32 *)(quad + 108) = 1.0f;
    *(f32 *)(quad + 8) = -1.0f;
    *(f32 *)(quad + 24) = 1.0f;
    *(f32 *)(quad + 40) = -1.0f;
    *(f32 *)(quad + 56) = 1.0f;
    *(f32 *)(quad + 4) = -1.0f;
    *(f32 *)(quad + 36) = 1.0f;
    *(f32 *)(quad + 52) = 1.0f;
    *(f32 *)(quad + 0) = 0.0f;
    *(f32 *)(quad + 16) = 0.0f;
    *(f32 *)(quad + 32) = 0.0f;
    *(f32 *)(quad + 48) = 0.0f;
    *(f32 *)(quad + 12) = 1.0f;
    *(f32 *)(quad + 28) = 1.0f;
    *(f32 *)(quad + 20) = -1.0f;
    *(f32 *)(quad + 44) = 1.0f;
    *(f32 *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_00318FB8 */

/* localdecomp:start func_L01_00319040 */
extern void vec_scale(f32 *, f32 *, f32);
/* Scales the four corner positions of a quad by s. */
void quad_scale_corners(f32 *corners, f32 scale) {
    vec_scale(corners, corners, scale);
    vec_scale(corners + 4, corners + 4, scale);
    vec_scale(corners + 8, corners + 8, scale);
    vec_scale(corners + 12, corners + 12, scale);
}
/* localdecomp:end func_L01_00319040 */

/* localdecomp:start func_L01_003190A8 */
#include "vu0.h"
typedef struct {
    f32 m[16];
    s32 c[4];
    u8 pad50[0x70 - 0x50];
    long q70;
    long q78;
    long q80;
    long q88;
} BillboardQuad;
typedef struct {
    u8 pad0[0x140];
    f32 v[3];
} G_003190A8;
extern G_003190A8 game_camera;
extern void quad_scale_corners_003190A8(f32 *, f32);
extern void billboard_quad_init_003190A8(BillboardQuad *);
extern long fx_tex0(s32);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(f32 *, f32 *, f32);
extern void matrix_from_angles(f32 *, f32 *);
extern void fx_quad_draw(BillboardQuad *, f32 *, s32);
/* Draws a camera-facing square at `pos`: a1 is its color and a2 its alpha, a3 the effect
   texture, a4 the blend mode, f1 its size, f2 its roll and f3 how far it is pulled toward the
   camera. */
void billboard_draw(f32 *pos, s32 rgb, s32 alpha, s32 texture, s32 blend, f32 size, f32 roll, f32 pull) {
    BillboardQuad quad;
    f32 matrix[16];
    f32 angles[4];
    f32 to_camera[4];
    s32 color;
    f32 ground_distance;
    billboard_quad_init_003190A8(&quad);
    quad.q78 = fx_tex0(texture);
    color = rgb + (alpha << 24);
    quad.q88 = ((long)blend << 2) | 0x8000000040UL;
    quad.q80 = 0xFF9000000260UL;
    quad.c[3] = color;
    quad.c[2] = color;
    quad.c[1] = color;
    quad.c[0] = color;
    quad.q70 = 0;
    angles[3] = 0.0f;
    angles[2] = fast_atan2(game_camera.v[0] - pos[0], game_camera.v[1] - pos[1]);
    ground_distance = vec_distance_xy(pos, game_camera.v);
    angles[1] = -fast_atan2(ground_distance, game_camera.v[2] - pos[2]);
    angles[0] = roll;
    matrix_from_angles(matrix, angles);
    vec_sub_ba(to_camera, game_camera.v, pos);
    vec_set_length(to_camera, to_camera, pull);
    matrix[12] = pos[0] + to_camera[0];
    matrix[13] = pos[1] + to_camera[1];
    matrix[14] = pos[2] + to_camera[2];
    matrix[15] = 1.0f;
    quad_scale_corners_003190A8((f32 *)&quad, size);
    fx_quad_draw(&quad, matrix, 0);
}
/* localdecomp:end func_L01_003190A8 */

/* localdecomp:start func_L01_00319258 */
#include "vu0.h"
typedef struct {
    u128_t q0, q10, q20, q30, q40;
    f32 f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84, f88, f8C, f90, f94;
    s32 s98, s9C, sA0, sA4, sA8;
    u8 padAC[4];
} P_00319258;
extern P_00319258 level_up_arcs_00319258[];
extern u128_t D_L01_001A4CC0;
extern f32 rand_range(f32 a, f32 b);
extern f32 rand_range_signed(f32 a, f32 b);
/* Takes a free slot of the burst's six arcs for `owner`, running from the hero's center to the
   point bb, lasting c frames, with random wobble angles, rates and sizes. */
void level_up_arc_spawn(void *owner, void *end, s32 duration) {
    s32 i;
    P_00319258 *arcs = level_up_arcs_00319258;
    u128_t *hero_center = &D_L01_001A4CC0;
    u128_t *end_point = end;
    for (i = 0; i < 6; i++) {
        P_00319258 *arc = &arcs[i];
        if (arc->s9C == 0) {
            arc->s9C = (s32)owner;
            arc->q20 = *hero_center;
            arc->q40 = *end_point;
            arc->f50 = rand_range(-3.14159274101f, 3.14159274101f);
            arc->f54 = rand_range(-3.14159274101f, 3.14159274101f);
            arc->f58 = rand_range(-3.14159274101f, 3.14159274101f);
            arc->f74 = rand_range(-3.14159274101f, 3.14159274101f);
            arc->f78 = rand_range(-3.14159274101f, 3.14159274101f);
            arc->f7C = rand_range(-3.14159274101f, 3.14159274101f);
            arc->f5C = rand_range_signed(0.001f, 0.005f);
            arc->f60 = rand_range_signed(0.001f, 0.005f);
            arc->f64 = rand_range_signed(0.001f, 0.005f);
            arc->f80 = rand_range_signed(0.001f, 0.005f);
            arc->f84 = rand_range_signed(0.001f, 0.005f);
            arc->f88 = rand_range_signed(0.001f, 0.005f);
            arc->f68 = rand_range(3.25f, 4.75f);
            arc->f6C = rand_range(3.25f, 4.75f);
            arc->f70 = rand_range(3.25f, 4.75f);
            arc->f8C = rand_range(3.25f, 4.75f);
            arc->f90 = rand_range(3.25f, 4.75f);
            arc->f94 = rand_range(3.25f, 4.75f);
            arc->sA0 = duration;
            arc->s98 = 17;
            qzero(&arc->q0);
            arc->sA4 = duration;
            qzero(&arc->q10);
            arc->sA8 = 0;
            break;
        }
    }
}
/* localdecomp:end func_L01_00319258 */

/* localdecomp:start func_L01_00319480 */
#include "vu0.h"
typedef struct {
    vu0_v4 first, second, origin, current, end;
    f32 phase[3], rate[3], scale[3];
    f32 phase2[3], rate2[3], scale2[3];
    s32 delay;
    void *owner;
    s32 timer, duration, finished, pad;
} LevelUpArc;
extern u8 level_up_arcs[0x420];
static __inline__ LevelUpArc *entry_00319480(u32 base, s32 index) {
    return (LevelUpArc *)(index * sizeof(LevelUpArc) + base);
}
/* Updates the owner's arcs: keeps them attached to the hero, wobbles their two curve handles
   (twice as fast while traveling), moves the head from start to end over the duration, then
   waits out the delay and frees the slot. */
void level_up_arcs_update(void *owner) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 timer_tick(void *);
    s32 i;
    LevelUpArc *arc;
    vu0_v4 span;
    for (i = 0; i < 6; i++) {
        arc = entry_00319480((u32)level_up_arcs, i);
        if (arc->owner != owner) continue;
        vec_sub_ba(&span, &arc->end, &arc->origin);
        *(vu0_q *)&arc->origin = *(vu0_q *)hero_pickup_point;
        vec_add_ba(&arc->end, &arc->origin, &span);
        if (arc->timer) {
            arc->phase[0] = angle_add(arc->phase[0], arc->rate[0] * 100.0f);
            arc->phase[1] = angle_add(arc->phase[1], arc->rate[1] * 100.0f);
            arc->phase[2] = angle_add(arc->phase[2], arc->rate[2] * 100.0f);
            arc->phase2[0] = angle_add(arc->phase2[0], arc->rate2[0] * 100.0f);
            arc->phase2[1] = angle_add(arc->phase2[1], arc->rate2[1] * 100.0f);
            arc->phase2[2] = angle_add(arc->phase2[2], arc->rate2[2] * 100.0f);
        } else {
            arc->phase[0] = angle_add(arc->phase[0], arc->rate[0] * 50.0f);
            arc->phase[1] = angle_add(arc->phase[1], arc->rate[1] * 50.0f);
            arc->phase[2] = angle_add(arc->phase[2], arc->rate[2] * 50.0f);
            arc->phase2[0] = angle_add(arc->phase2[0], arc->rate2[0] * 50.0f);
            arc->phase2[1] = angle_add(arc->phase2[1], arc->rate2[1] * 50.0f);
            arc->phase2[2] = angle_add(arc->phase2[2], arc->rate2[2] * 50.0f);
        }
        arc->first.x = fast_cos(arc->phase[0]) * arc->scale[0];
        arc->first.y = fast_sin(arc->phase[1]) * arc->scale[1];
        arc->first.z = -fast_sin(arc->phase[2]) * arc->scale[2];
        arc->second.x = fast_cos(arc->phase2[0]) * arc->scale2[0];
        arc->second.y = fast_sin(arc->phase2[1]) * arc->scale2[1];
        arc->second.z = -fast_sin(arc->phase2[2]) * arc->scale2[2];
        vec3_lerp(&arc->current, &arc->origin, &arc->end, 1.0f - (f32)arc->timer / (f32)arc->duration);
        if (timer_tick(&arc->timer)) {
            if (!arc->finished) arc->finished = 1;
            if (timer_tick(&arc->delay)) arc->owner = 0;
        }
    }
}
/* localdecomp:end func_L01_00319480 */

/* localdecomp:start func_L01_00319718 */
extern void level_up_arc_draw(void *, LevelUpArc *);
static __inline__ LevelUpArc *entry_00319718(u32 base, s32 index) { return (LevelUpArc *)(index * sizeof(LevelUpArc) + base); }
/* Draws the owner's arcs, adding a three-billboard flare at the head of those whose travel time
   is over. */
void level_up_arcs_draw(void *owner) {
    s32 i;
    for (i = 0; i < 6; i++) {
        LevelUpArc *arc = entry_00319718((u32)level_up_arcs, i);
        if (arc->owner == owner) {
            level_up_arc_draw(owner, arc);
            if (arc->timer == 0) {
                fx_billboard((s32)&arc->current, 0x31, 0x3F7F0000, 1, rand_range(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                fx_billboard((s32)&arc->current, 0x31, 0x5F7F7F7F, 1, rand_range(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                fx_billboard((s32)&arc->current, 0xB, 0x103F0000, 1, rand_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_00319718 */

/* localdecomp:start func_L01_00319880 */
typedef struct {
    f32 pos[4], second[4], origin[4], attached[4];
    f32 angle[3], velocity[3], scale[3];
    f32 angle2[3], velocity2[3], scale2[3];
    s32 timer, kind;
    u8 *owner;
    s32 remaining, duration, finished;
} Effect_00319880;
#include "vu0.h"
/* Draws one arc: 12 points on a cubic curve from its start to its head with its two handle
   offsets, jittered by 0.075 u, as a ribbon with a randomly flickering opacity (lower once the
   delay is under 8). */
void level_up_arc_draw(void *owner_ptr, LevelUpArc *arc_ptr) {
    u8 *owner = (u8 *)owner_ptr;
    void *in = arc_ptr;
    extern void vec_cubic(void *, void *, void *, void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern s32 rand_int(s32, s32);
    extern void level_up_arc_ribbon_00319880(void *, s32, void *, s32);
    Effect_00319880 *input = (Effect_00319880 *)in;
    vu0_q points[13];
    vu0_v4 first_handle, second_handle, jitter;
    vu0_q *out = points;
    s32 i;
    for (i = 0; i < 12; i++, out++) {
        /* both ends go into VU0 registers first; the "j" class has only vf1 and vf2, so the second
           is spilled to the stack around the first sum (retail's sqc2/lqc2 at sp+0x1C0) */
        vu0_q qo, qe, qa, qb;
        __asm__("lqc2 %0, %1" : "=j"(qo) : "m"(*(vu0_v4 *)input->origin));
        __asm__("lqc2 %0, %1" : "=j"(qe) : "m"(*(vu0_v4 *)input->attached));
        *(vu0_q *)&first_handle = *(vu0_q *)input->pos;
        *(vu0_q *)&second_handle = *(vu0_q *)input->second;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&first_handle));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qo));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&first_handle) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&second_handle));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qe));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&second_handle) : "j"(qb));
        vec_cubic(out, input->origin, input->attached, &first_handle, &second_handle, (f32)i / 11.0f);
        jitter.w = 0.0f;
        jitter.x = rand_range(-1.0f, 1.0f);
        jitter.y = rand_range(-1.0f, 1.0f);
        jitter.z = rand_range(-1.0f, 1.0f);
        vec_set_length((f32 *)&jitter, (f32 *)&jitter, 0.075f);
        vec_add_ab(out, out, &jitter);
    }
    if (*(s32 *)((u8 *)input + 0x98) >= 8) level_up_arc_ribbon_00319880(owner, rand_int(64, 128), points, 13);
    else level_up_arc_ribbon_00319880(owner, rand_int(0, 64), points, 13);
}
/* localdecomp:end func_L01_00319880 */

/* localdecomp:start func_L01_00319A48 */
/* Sets point i-1 by continuing the line through the two before it: 2 x base[i-2] - base[i-3]. */
void level_up_arc_extrapolate_point(vu0_v4 *points, s32 count) {
    vu0_v4 step;
    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_00319A48 */

/* localdecomp:start func_L01_00319A88 */
#include "vu0.h"
/* Draws a camera-facing ribbon along the points in two layers of texture 43 (a narrow core and a
   wider glow, scrolling) at the given opacity, after extrapolating the last point. `unused` is
   not used. */
void level_up_arc_ribbon(s32 unused, s32 opacity, f32 (*points)[4], s32 count) {
    extern long fx_tex0(s32);
    extern void level_up_arc_extrapolate_point_00319A88(f32 (*)[4], s32);
    extern void billboard_quad_init_00319A88(f32 *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(f32 *, f32 *, f32 *);
    extern void vec4_transform(f32 *, f32 *, f32 *);
    f32 core_quad[36] __attribute__((aligned(16)));
    f32 glow_quad[36] __attribute__((aligned(16)));
    f32 segment[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 core_offset[4] __attribute__((aligned(16)));
    f32 glow_offset[4] __attribute__((aligned(16)));
    s32 i;
    s32 edge_color = 0x80FF0000;
    unsigned long texture;
    f32 scroll_start, scroll_end;
    f32 scroll_step;
    texture = fx_tex0(43);
    *(unsigned long *)(core_quad + 28) = 0;
    *(unsigned long *)(core_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(core_quad + 34) = ((unsigned long)(u32)opacity << 32) | 104;
    *(s32 *)(core_quad + 17) = 0x7FFFFFFF;
    *(s32 *)(core_quad + 16) = 0x7FFFFFFF;
    *(unsigned long *)(core_quad + 30) = texture;
    texture = fx_tex0(43);
    *(unsigned long *)(glow_quad + 28) = 0;
    *(unsigned long *)(glow_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(glow_quad + 34) = ((unsigned long)(u32)(opacity / 3) << 32) | 104;
    *(unsigned long *)(glow_quad + 30) = texture;
    *(vu0_q *)core_offset = 0;
    *(vu0_q *)glow_offset = 0;
    core_offset[2] = 0.04f;
    glow_offset[2] = 0.16f;
    *(s32 *)(core_quad + 17) = edge_color;
    *(s32 *)(glow_quad + 16) = edge_color;
    core_offset[3] = 1.0f; glow_offset[3] = 1.0f;
    level_up_arc_extrapolate_point_00319A88(points, count);
    billboard_quad_init_00319A88(core_quad);
    billboard_quad_init_00319A88(glow_quad);
    core_quad[20]=0.0f; core_quad[21]=0.0f; core_quad[22]=0.0f; core_quad[23]=1.0f;
    core_quad[24]=1.0f; core_quad[25]=0.0f; core_quad[26]=1.0f; core_quad[27]=1.0f;
    glow_quad[20]=0.0f; glow_quad[21]=0.0f; glow_quad[22]=0.0f; glow_quad[23]=1.0f;
    glow_quad[24]=0.33f; glow_quad[25]=0.0f; glow_quad[26]=0.33f; glow_quad[27]=1.0f;
    vec_sub_ba(segment, points[1], points[0]);
    vec_set_length(segment, segment, 1.0f);
    vec_sub_ab(to_camera, (f32 *)&camera_position, points[0]);
    vec3_cross(side, to_camera, segment);
    vec_set_length(side, side, 1.0f);
    vec3_cross(to_camera, segment, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core_quad = *(vu0_q *)core_offset;
    vec_scale(core_quad + 4, core_quad, -1.0f);
    vec4_transform(core_quad, core_quad, segment);
    vec4_transform(core_quad + 4, core_quad + 4, segment);
    *(vu0_q *)glow_quad = *(vu0_q *)glow_offset;
    vec_scale(glow_quad + 4, glow_quad, -1.0f);
    vec4_transform(glow_quad, glow_quad, segment);
    vec4_transform(glow_quad + 4, glow_quad + 4, segment);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)(core_quad + 8) = *(vu0_q *)core_offset;
        vec_scale(core_quad + 12, core_quad + 8, -1.0f);
        *(vu0_q *)(glow_quad + 8) = *(vu0_q *)glow_offset;
        vec_scale(glow_quad + 12, glow_quad + 8, -1.0f);
        vec_sub_ab(segment, points[i + 1], points[i]);
        vec_set_length(segment, segment, 1.0f);
        vec_sub_ab(to_camera, (f32 *)&camera_position, points[i]);
        vec3_cross(side, to_camera, segment);
        vec_set_length(side, side, 1.0f);
        vec3_cross(to_camera, segment, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        vec4_transform(core_quad + 8, core_quad + 8, segment);
        vec4_transform(core_quad + 12, core_quad + 12, segment);
        vec4_transform(glow_quad + 8, glow_quad + 8, segment);
        scroll_step = 0.33f;
        vec4_transform(glow_quad + 12, glow_quad + 12, segment);
        *(s32 *)(core_quad + 19) = 0x7F7F7F7F;
        *(s32 *)(core_quad + 18) = 0x7F7F7F7F;
        *(s32 *)(glow_quad + 19) = edge_color;
        *(s32 *)(glow_quad + 18) = edge_color;
        fx_quad_draw((BillboardQuad *)core_quad, 0, 0);
        fx_quad_draw((BillboardQuad *)glow_quad, 0, 0);
        scroll_start = i * scroll_step;
        scroll_end = scroll_start + scroll_step;
        if (scroll_start >= 1.0f) { scroll_start -= 1.0f; scroll_end -= 1.0f; }
        glow_quad[20] = scroll_start; glow_quad[24] = scroll_end; glow_quad[22] = scroll_start; glow_quad[26] = scroll_end;
        *(vu0_q *)core_quad = *(vu0_q *)(core_quad + 8);
        *(vu0_q *)(core_quad + 4) = *(vu0_q *)(core_quad + 12);
        *(vu0_q *)glow_quad = *(vu0_q *)(glow_quad + 8);
        *(vu0_q *)(glow_quad + 4) = *(vu0_q *)(glow_quad + 12);
    }
}
/* localdecomp:end func_L01_00319A88 */

/* localdecomp:start func_L01_00319F00 */
#include "vu0.h"
extern s32 level_current;
extern s32 game_mode_current;
__asm__(".extern D_L01_001D6694, 4");
extern f32 frame_load;
__asm__(".extern D_L01_001DFB50, 4");
extern f32 frame_load_ratio_l01;
extern s32 tie_group_count;
extern s16 **tie_groups_00319F00;
__asm__(".extern D_L01_001D6764_00319F00, 4");
extern s16 **tie_groups;
typedef struct { u8 bytes[0x20]; } PulseTieBounds;
typedef struct { u8 bytes[0x30]; vu0_v4 position; } PulseTieInstance;
extern PulseTieBounds *tie_bounds_00319F00;
extern PulseTieInstance *tie_instances_00319F00;
__asm__(".extern D_L01_001E0EDC_00319F00, 4");
extern vu0_v4 camera_position;
extern void scenery_glows_draw(u8 *self);

/* Update of a scenery color controller for the instance group in pvars[0]: mode 1 pulses all
   instances between two colors, mode 2 runs that pulse as a wave along a direction, mode 3 only
   draws glows at them. Can be limited to when the camera is inside a cuboid. */
void scenery_color_pulse_update(u8 *obj) {
    extern s32 level_chunk_is_current_at(void *);
    extern void moby_remove(u8 *);
    extern f32 angle_wrap_front(f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void draw_callback_add(void (*)(u8 *), u8 *);
    extern s32 point_in_cuboid(void *, s32, s32);
    extern void tie_set_colour(void *, s32, s32, s32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern f32 vec3_dot(f32 *, f32 *);
    u8 *pvars = *(u8 **)(obj + 0x68);
    vu0_v4 direction;

    if (level_current == 7 && !level_chunk_is_current_at(obj + 0x10)) return;
    if (*(s32 *)(pvars + 0x80)) return;
    if (*(s32 *)(pvars + 0x84) && game_mode_current) return;
    if (obj[0x20] && (frame_load > 0.98f || frame_load_ratio_l01 > 0.98f)) return;
    switch (obj[0x20]) {
    case 0:
        if (*(s32 *)pvars >= tie_group_count || !tie_groups_00319F00[*(s32 *)pvars] || *(s32 *)pvars == -1) {
            moby_remove(obj);
            return;
        }
        *(f32 *)(pvars + 8) = angle_wrap_front(*(f32 *)(pvars + 8) * 0.017453292f);
        *(f32 *)(pvars + 4) = *(f32 *)(pvars + 4) * 0.017453292f * 0.020000001f;
        *(s32 *)(pvars + 0x14) = (pvars[0x22] << 16) | (pvars[0x21] << 8) | pvars[0x20];
        *(s32 *)(pvars + 0x18) = (pvars[0x25] << 16) | (pvars[0x24] << 8) | pvars[0x23];
        if (*(s32 *)(pvars + 0x68)) obj[0x30] = pvars[0x68];
        else obj[0x30] = 255;
        if (*(s32 *)(pvars + 0x1C)) {
            if (*(f32 *)(pvars + 0x7C) == 0.0f) obj[0x20] = 1;
            else obj[0x20] = 2;
            return;
        }
        *(s32 *)(pvars + 0x30) = (pvars[0x29] << 24) | (pvars[0x28] << 16) | (pvars[0x27] << 8) | pvars[0x26];
        *(s32 *)(pvars + 0x34) = (pvars[0x2D] << 24) | (pvars[0x2C] << 16) | (pvars[0x2B] << 8) | pvars[0x2A];
        if (*(f32 *)(pvars + 0x40) == 0.0f && *(f32 *)(pvars + 0x44) == 0.0f && *(f32 *)(pvars + 0x48) == 0.0f) {
            *(s32 *)(pvars + 0x6C) = 1;
        }
        draw_callback_add(scenery_glows_draw, obj);
        obj[0x20] = 3;
        return;
    case 1: {
        s16 *entry;
        s32 old, red, green, blue;
        PulseTieBounds *instance;
        f32 phase;
        if (*(s32 *)(pvars + 0x64) != -1 && !point_in_cuboid(&camera_position, *(s32 *)(pvars + 0x64), 0)) break;
        phase = angle_add(*(f32 *)(pvars + 0xC), *(f32 *)(pvars + 4));
        *(f32 *)(pvars + 0xC) = phase;
        old = *(s32 *)(pvars + 0x10);
        if (*(f32 *)(pvars + 8) != 0.0f) {
            s32 selected = *(s32 *)(pvars + 0x14);
            if (phase > *(f32 *)(pvars + 8)) selected = *(s32 *)(pvars + 0x18);
            *(s32 *)(pvars + 0x10) = colour_lerp(old, selected, 0.120000005f);
        } else {
            *(s32 *)(pvars + 0x10) = colour_lerp(*(s32 *)(pvars + 0x14), *(s32 *)(pvars + 0x18), fast_sin(phase) * 0.5f + 0.5f);
        }
        if (*(s32 *)(pvars + 0x10) != old) {
            red = *(s32 *)(pvars + 0x10) & 255;
            green = (*(s32 *)(pvars + 0x10) >> 8) & 255;
            blue = (*(s32 *)(pvars + 0x10) >> 16) & 255;
            for (entry = tie_groups[*(s32 *)pvars]; entry; entry++) {
                if (entry[-1] < 0 && entry != tie_groups[*(s32 *)pvars]) break;
                instance = &tie_bounds_00319F00[*entry & 0x7FFF];
                if (!instance) break;
                tie_set_colour(instance, red, green, blue);
            }
        }
        return;
    }
    case 2: {
        s16 *entry;
        PulseTieBounds *instance;
        PulseTieInstance *matrix;
        u16 index;
        f32 angle, blend;
        if (*(s32 *)(pvars + 0x64) != -1 && !point_in_cuboid(&camera_position, *(s32 *)(pvars + 0x64), 0)) break;
        *(vu0_q *)&direction = *(vu0_q *)(pvars + 0x70);
        vec_set_length(&direction.x, &direction.x, 1.0f / direction.w);
        angle = angle_add(*(f32 *)(pvars + 0xC), *(f32 *)(pvars + 4));
        {
            s32 group = *(s32 *)pvars;
            s16 **groups = tie_groups;
            *(f32 *)(pvars + 0xC) = angle;
            entry = groups[group];
        }
        /* Entries are instance indices; a negative entry marks the last one of a group. */
        for (;;) {
            goto test_item;
        next_item:
            index = *entry;
            matrix = &tie_instances_00319F00[index & 0x7FFF];
            if (!matrix) return;
            angle = angle_wrap_front(*(f32 *)(pvars + 0xC) - vec3_dot(&matrix->position.x, &direction.x) * 6.2831855f);
            if (*(f32 *)(pvars + 8) != 0.0f) {
                blend = angle - *(f32 *)(pvars + 8) + 1.0f;
                if (angle > 2.1415927f) blend = 3.1415927f - angle;
                if (blend > 1.0f) blend = 1.0f;
                else if (blend < 0.0f) blend = 0.0f;
                *(s32 *)(pvars + 0x10) = colour_lerp(*(s32 *)(pvars + 0x18), *(s32 *)(pvars + 0x14), blend);
            } else {
                *(s32 *)(pvars + 0x10) = colour_lerp(*(s32 *)(pvars + 0x14), *(s32 *)(pvars + 0x18), fast_sin(angle) * 0.5f + 0.5f);
            }
            tie_set_colour(instance, pvars[0x10], pvars[0x11], pvars[0x12]);
            entry++;
        test_item:
            if (!entry) return;
            if (entry[-1] < 0 && entry != tie_groups[*(s32 *)pvars]) return;
            index = *entry;
            instance = &tie_bounds_00319F00[index & 0x7FFF];
            if (!instance) return;
            goto next_item;
        }
    }
    case 3:
        if (*(s32 *)(pvars + 0x64) != -1 && !point_in_cuboid(&camera_position, *(s32 *)(pvars + 0x64), 0)) break;
        draw_callback_add(scenery_glows_draw, obj);
        return;
    }
}
/* localdecomp:end func_L01_00319F00 */

/* localdecomp:start func_L01_0031A518 */
/* Appends a position and color to the glow lists unless they already hold 70. */
void glow_list_add(u128_t *position, s32 *color, u128_t *positions, s32 *colors, s32 *count) {
    if (*count < 70) {
        positions[*count] = *position;
        colors[*count] = *color;
        (*count)++;
    }
}
/* localdecomp:end func_L01_0031A518 */

/* localdecomp:start func_L01_0031A560 */
#include "vu0.h"
extern s16 **tie_groups;
extern u8 *tie_instances;
typedef struct { u128_t sphere; u128_t other; } Bound_0031A560;
extern Bound_0031A560 *tie_bounds;
extern vu0_v4 camera_position;
__asm__(".extern D_L01_001D6764, 16");
__asm__(".extern D_L01_001E0EDC, 16");
__asm__(".extern D_L01_001E0ED4, 4");
/* Draw callback: collects a glow for each visible instance of the group in pvars[0], offset in
   the instance's frame, and draws them. Unless the glow is omnidirectional, its color and
   presence depend on how directly it faces the camera. */
void scenery_glows_draw(u8 *controller) {
    extern void glow_list_add_0031A560(u128_t *, s32 *, u128_t *, s32 *, s32 *);
    extern s32 sphere_frustum_classify(void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern f32 vec3_dot(void *, void *);
    extern s32 func_L01_00447470_0031A560(s32, s32, f32);
    extern void fx_billboards_draw(s32, void *, void *, f32, f32);
    u128_t positions[70];
    s32 colors[70];
    vu0_v4 sphere, position, offset, temp, direction, temp2;
    s32 count;
    s32 color;
    u8 *pvars = *(u8 **)(controller + 0x68);
    s16 *entry;
    u8 *matrix;
    s32 index;
    s32 first;
    f32 facing;
    first = *(s32 *)pvars;
    count = 0;
    entry = tie_groups[first];
    while (entry && (entry[-1] >= 0 || entry == tie_groups[*(s32 *)pvars])) {
        index = *(u16 *)entry & 0x7FFF;
        matrix = tie_instances + index * 64;
        if (!matrix) break;
        *(u128_t *)&sphere = *(u128_t *)((s32)tie_bounds + (index << 5));
        sphere.w += *(f32 *)(pvars + 0x4C);
        if (sphere_frustum_classify(&sphere, *(f32 *)(pvars + 0x60)) >= 0) {
            *(u128_t *)&position = *(u128_t *)(matrix + 0x30);
            *(u128_t *)&temp = 0;
            temp.x = *(f32 *)(pvars + 0x50);
            temp.y = *(f32 *)(pvars + 0x54);
            temp.z = *(f32 *)(pvars + 0x58);
            *(u128_t *)&offset = *(u128_t *)&temp;
            vec_rotate_by_matrix(&offset, &offset, matrix);
            vec_add_ab(&position, &position, &offset);
            if (*(s32 *)(pvars + 0x6C)) {
                glow_list_add_0031A560((u128_t *)&position, (s32 *)(pvars + 0x30), positions, colors, &count);
            } else {
                vec_sub_ba(&temp, &camera_position, &position);
                vec_set_length((f32 *)&temp, (f32 *)&temp, 1.0f);
                *(u128_t *)&temp2 = 0;
                temp2.x = *(f32 *)(pvars + 0x40);
                temp2.y = *(f32 *)(pvars + 0x44);
                temp2.z = *(f32 *)(pvars + 0x48);
                *(u128_t *)&direction = *(u128_t *)&temp2;
                vec_rotate_by_matrix(&direction, &direction, matrix);
                vec_set_length((f32 *)&direction, (f32 *)&direction, 1.0f);
                facing = vec3_dot(&temp, &direction);
                if (*(f32 *)(pvars + 0x3C) < facing) {
                    facing = facing * 0.5f + 0.5f;
                    if (*(s32 *)(pvars + 0x38)) facing *= facing;
                    color = func_L01_00447470_0031A560(*(s32 *)(pvars + 0x34), *(s32 *)(pvars + 0x30), facing);
                    glow_list_add_0031A560((u128_t *)&position, &color, positions, colors, &count);
                }
            }
        }
        entry++;
    }
    fx_billboards_draw(count, positions, colors, *(f32 *)(pvars + 0x4C), *(f32 *)(pvars + 0x5C));
}
/* localdecomp:end func_L01_0031A560 */

/* localdecomp:start func_L01_0031A7D8 */
extern u8 level_up_shell_outer_draw_0031A7D8[];
extern void draw_callback_add_0031A7D8(void *a0, u8 *a1);
/* Moby update: on the first frame sets the diagonal of its matrix to 1, then queues its shell's
   draw callback each frame. */
void level_up_shell_outer_update(u8 *moby) {
    if (moby[32] == 0) {
        moby[32] = 1;
        *(f32 *)(moby + 192) = 1.0f;
        *(f32 *)(moby + 212) = 1.0f;
        *(f32 *)(moby + 232) = 1.0f;
    }
    draw_callback_add_0031A7D8(level_up_shell_outer_draw_0031A7D8, moby);
}
/* localdecomp:end func_L01_0031A7D8 */

/* localdecomp:start func_L01_0031A820 */
#include "vu0.h"
typedef struct {
    vu0_v4 vert[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long zero, texture, prim, flags;
} ShellQuadPacket;
extern vu0_v4 level_up_shell_outer_centers[];
typedef struct { s16 a, b; } ShellCorner;
extern ShellCorner level_up_shell_outer_quads[][4];
extern vu0_v4 camera_position;
extern vu0_v4 level_up_shell_outer_normals[];
extern vu0_v4 level_up_shell_outer_vertices[];
extern f32 level_up_shell_outer_u[][2];
extern f32 level_up_shell_outer_v[][2];
/* Draw callback: draws a fixed mesh of 50 textured quads (effect texture 5) in the moby's frame,
   in blue with opacity pvars[0] and transparent along one edge. Probably one of the level-up
   burst's shells. */
void level_up_shell_outer_draw(u8 *moby) {
    extern long fx_tex0(s32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec3_dot_0031A820(void *, void *);
    extern void fx_quad_draw(BillboardQuad *, f32 *, s32);
    ShellQuadPacket packet;
    vu0_v4 matrix[4];
    vu0_v4 to_vertex, position;
    vu0_v4 *m;
    s32 i,j;
    s32 *pvars=*(s32 **)(moby+0x68);
    packet.texture=fx_tex0(5);
    packet.prim=0xFF9000000260;
    packet.flags=0x8000000048;
    *(vu0_q *)&matrix[0]=*(vu0_q *)(moby+0xC0);
    *(vu0_q *)&matrix[1]=*(vu0_q *)(moby+0xD0);
    *(vu0_q *)&matrix[2]=*(vu0_q *)(moby+0xE0);
    matrix[3].x=*(f32 *)(moby+0x10);
    matrix[3].y=*(f32 *)(moby+0x14);
    matrix[3].z=*(f32 *)(moby+0x18);
    packet.zero=0;
    matrix[3].w=1.0f;
    packet.color[0]=packet.color[1]=packet.color[2]=packet.color[3]=(*pvars<<24)|0xFF0000;
    m=matrix;
    for(i=0;i<50;i++) {
        vec_scale((f32 *)&position,(f32 *)&level_up_shell_outer_centers[i],1.0f);
        vec4_transform(&position,&position,matrix);
        vec_sub_ab(&to_vertex,&position,&camera_position);
        vec_set_length((f32 *)&to_vertex,(f32 *)&to_vertex,1.0f);
        vec_rotate_by_matrix(&position,&level_up_shell_outer_normals[i],m);
        vec3_dot_0031A820(&to_vertex,&position);
        for(j=0;j<4;j++) {
            s32 a=level_up_shell_outer_quads[i][j].a;
            s32 b=level_up_shell_outer_quads[i][j].b;
            vu0_v4 *v=&level_up_shell_outer_vertices[a];
            vec_scale((f32 *)&packet.vert[j],(f32 *)v,1.0f);
            packet.uv[j][0]=level_up_shell_outer_u[b][0];
            packet.uv[j][1]=level_up_shell_outer_v[b][0];
            if(v->z==-0.002112f) packet.color[j]=0xFF0000;
        }
        fx_quad_draw((BillboardQuad *)&packet,(f32 *)matrix,0);
    }
}
/* localdecomp:end func_L01_0031A820 */

/* localdecomp:start func_L01_0031AAA8 */
extern u8 level_up_shell_inner_draw_0031AAA8[];
extern void draw_callback_add_0031AAA8(void *a0, u8 *a1);
/* Moby update: on the first frame sets the diagonal of its matrix to 1, then queues its shell's
   draw callback each frame. */
void level_up_shell_inner_update(u8 *moby) {
    if (moby[32] == 0) {
        moby[32] = 1;
        *(f32 *)(moby + 192) = 1.0f;
        *(f32 *)(moby + 212) = 1.0f;
        *(f32 *)(moby + 232) = 1.0f;
    }
    draw_callback_add_0031AAA8(level_up_shell_inner_draw_0031AAA8, moby);
}
/* localdecomp:end func_L01_0031AAA8 */

/* localdecomp:start func_L01_0031AAF0 */
#include "vu0.h"
typedef struct {
    vu0_v4 vert[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long zero, texture, prim, flags;
} Packet_0031AAF0;
extern vu0_v4 level_up_shell_inner_centers[];
typedef struct { s16 a, b; } Index_0031AAF0;
extern Index_0031AAF0 level_up_shell_inner_quads[][4];
extern vu0_v4 camera_position;
extern vu0_v4 level_up_shell_inner_normals[];
extern vu0_v4 level_up_shell_inner_vertices[];
extern f32 level_up_shell_inner_u[][2];
extern f32 level_up_shell_inner_v[][2];
/* Draw callback: draws a second fixed mesh of 50 textured quads (effect texture 5) in the moby's
   frame, in blue with opacity pvars[0] and transparent along one edge. Probably the other of the
   level-up burst's shells. */
void level_up_shell_inner_draw(u8 *moby) {
    extern long fx_tex0(s32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec3_dot_0031AAF0(void *, void *);
    extern void fx_quad_draw(BillboardQuad *, f32 *, s32);
    Packet_0031AAF0 packet;
    vu0_v4 matrix[4];
    vu0_v4 to_vertex, position;
    vu0_v4 *m;
    s32 i,j;
    s32 *pvars=*(s32 **)(moby+0x68);
    packet.texture=fx_tex0(5);
    packet.prim=0xFF9000000260;
    packet.flags=0x8000000048;
    *(vu0_q *)&matrix[0]=*(vu0_q *)(moby+0xC0);
    *(vu0_q *)&matrix[1]=*(vu0_q *)(moby+0xD0);
    *(vu0_q *)&matrix[2]=*(vu0_q *)(moby+0xE0);
    matrix[3].x=*(f32 *)(moby+0x10);
    matrix[3].y=*(f32 *)(moby+0x14);
    matrix[3].z=*(f32 *)(moby+0x18);
    packet.zero=0;
    matrix[3].w=1.0f;
    packet.color[0]=packet.color[1]=packet.color[2]=packet.color[3]=(*pvars<<24)|0xFF0000;
    m=matrix;
    for(i=0;i<50;i++) {
        vec_scale((f32 *)&position,(f32 *)&level_up_shell_inner_centers[i],1.0f);
        vec4_transform(&position,&position,matrix);
        vec_sub_ab(&to_vertex,&position,&camera_position);
        vec_set_length((f32 *)&to_vertex,(f32 *)&to_vertex,1.0f);
        vec_rotate_by_matrix(&position,&level_up_shell_inner_normals[i],m);
        vec3_dot_0031AAF0(&to_vertex,&position);
        for(j=0;j<4;j++) {
            s32 a=level_up_shell_inner_quads[i][j].a;
            s32 b=level_up_shell_inner_quads[i][j].b;
            vu0_v4 *v=&level_up_shell_inner_vertices[a];
            vec_scale((f32 *)&packet.vert[j],(f32 *)v,1.0f);
            packet.uv[j][0]=level_up_shell_inner_u[b][0];
            packet.uv[j][1]=level_up_shell_inner_v[b][0];
            if(v->z==0.0014319999609142542f) packet.color[j]=0xFF0000;
        }
        fx_quad_draw((BillboardQuad *)&packet,(f32 *)matrix,0);
    }
}
/* localdecomp:end func_L01_0031AAF0 */

/* localdecomp:start func_L01_0031AD78 */
typedef struct {
    f32 pos[4]; u8 pad10[8]; u8 kind, flag; u16 target; s32 pad1C; s32 active; u8 pad24[12];
} __attribute__((aligned(16))) Damage_0031AD78;
typedef struct { s32 timer; s32 original_color; s32 acid_color; f32 phase; f32 damage_per_frame; u8 *target; u8 *source; s32 delay; } AcidSlot;
extern HeroHealthView hero;
extern E_31ABE0 acid_mod_slots[];
extern f32 angle_add(f32, f32);
extern f32 *moby_damage_record(u8 *);
extern void vec_scale(f32 *, f32 *, f32);
extern void vec_set_length(f32 *, f32 *, f32);
extern s32 timer_tick(void *);
extern void acid_mod_restore_color_0031AD78(u8 *);
extern f32 fast_cos(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void draw_callback_add_0031AD78(void *, u8 *);
extern u8 acid_mod_fx_0031AD78[];
/* Ticks the acid mod's 30 slots: takes health off each target, kills it with a damage hit when
   health runs out, tints it pulsing green, and frees the slot when the time ends or the target
   is gone. Then queues the drip effect. */
void acid_mod_tick(u8 *manager) {
    f32 direction[4] __attribute__((aligned(16)));
    Damage_0031AD78 damage;
    s32 i;
    AcidSlot *slot;
    u8 *target;
    f32 *health;
    s32 done, color;
    *(u128_t *)(manager + 0x10) = *(u128_t *)&hero;
    for (i = 0; i < 30; i++) {
        if (!acid_mod_slots[i].id) continue;
        slot = (AcidSlot *)&acid_mod_slots[i];
        done = 1;
        slot->phase = angle_add(slot->phase, 0.25132742524147034f);
        target = slot->target;
        if (*(s8 *)(target + 0x20) < 0) done = 1; else done = 0;
        if (*(s32 *)(target + 0x98) == 0) done = 1;
        health = moby_damage_record(target);
        if (health) {
            *health -= slot->damage_per_frame;
            if (*health <= 0.0f) {
                vec_scale(direction, (f32 *)(slot->target + 0xC0), -1.0f);
                vec_set_length(damage.pos, damage.pos, 0.002f);
                {
                    u8 *source_moby = slot->source;
                    *(u8 **)(manager + 0xB8) = source_moby;
                    damage_info_fill(damage.pos, source_moby, 0x1010000, 0.001f, direction);
                }
                *(u128_t *)damage.pos = *(u128_t *)direction;
                damage.pos[3] = 5627.9248046875f;
                damage.kind = 5;
                damage.active = 1;
                damage.flag = 1;
                damage.target = *(u16 *)(slot->target + 0xAA);
                damage_queue(slot->target, &damage);
                done = 1;
            }
        } else done = 1;
        if (timer_tick(slot)) done = 1;
        if (done) {
            acid_mod_restore_color_0031AD78((u8 *)slot);
            slot->target = 0;
        } else if (slot->delay == 0) {
            color = colour_lerp(slot->original_color, slot->acid_color, (fast_cos(slot->phase) + 1.0f) * 0.5f);
            moby_set_colour(slot->target, color & 255, (color >> 8) & 255, (color >> 16) & 255);
        } else {
            slot->delay--;
        }
    }
    draw_callback_add_0031AD78(acid_mod_fx_0031AD78, manager);
}
/* localdecomp:end func_L01_0031AD78 */

/* localdecomp:start func_L01_0031AFB8 */
extern void moby_set_colour(u8 *, s32, s32, s32);

/* Gives an acid slot's target its original color back, including the copy in the record at
   pvars+0x10. */
void acid_mod_restore_color(u8 *slot) {
    u8 *target;
    u8 *color_record;

    moby_set_colour(*(u8 **)(slot + 20), slot[4], slot[5], slot[6]);
    target = *(u8 **)(slot + 20);
    if (*(u16 *)(target + 52) & 0x20) {
        color_record = *(u8 **)(*(u8 **)(target + 104) + 16);
        if (color_record != 0 && *(s16 *)color_record != 0) {
            color_record[4] = slot[4];
            color_record[5] = *(s32 *)(slot + 4) >> 8;
            color_record[6] = *(s32 *)(slot + 4) >> 16;
        }
    }
}
/* localdecomp:end func_L01_0031AFB8 */

/* localdecomp:start func_L01_0031B038 */
extern E_31ABE0 acid_mod_slots[];
/* Returns the index of the acid slot holding this target, or -1. */
s32 acid_mod_find_slot(s32 target) {
    s32 found = -1;
    s32 i;
    for (i = 0; i < 30; i++) {
        if (acid_mod_slots[i].id == target) {
            found = i;
            break;
        }
    }
    return found;
}
/* localdecomp:end func_L01_0031B038 */

/* localdecomp:start func_L01_0031B090 */
typedef struct { u8 active, level; u8 pad2[0x46]; s16 base_item; u8 pad4A[0xA6]; } Weapon_0031B090;
typedef struct { s32 timer, color, amount, zero; f32 damage_per_frame; u8 *owner; s32 source, active; } AcidSlotRecord;
typedef struct { f32 per_second; s32 seconds; u8 pad8[8]; } AcidRow_0031B090;
extern Weapon_0031B090 weapon_table_l01[];
extern u8 item_flags[];
extern u8 item_weapon_rows[];
extern AcidRow_0031B090 acid_mod_tables_0031B090[][204];
extern f32 *moby_damage_record(u8 *);
extern s32 acid_mod_find_slot(s32);
extern E_31ABE0 acid_mod_slots[];
extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);

/* the item (through the `item_weapon_rows` map) is owned and at level 2 */
static __inline__ u8 isV2_0031B090(s32 n) {
    if (weapon_table_l01[item_weapon_rows[n]].active) {
        if (weapon_table_l01[item_weapon_rows[n]].level == 2) return 1;
        return 0;
    }
    return 0;
}
/* the item (through the `item_weapon_rows` map) is owned and at level 3; the u8 flag gives retail's andi */
static __inline__ u8 isV3_0031B090(s32 n) {
    u8 v3;
    return v3 = weapon_table_l01[item_weapon_rows[n]].active && weapon_table_l01[item_weapon_rows[n]].level == 3;
}
/* Tries to put acid on a hit target: only if the weapon's base item has the acid mod (flag bit
   3), the target is a live enemy with health and is not already affected. Returns 0 when a slot
   was taken, 1 otherwise; damage and duration come from the stronger table at weapon level 2 or
   3. */
s32 func_L01_0031B090(u8 *target, s32 weapon, s32 source) {
    s32 result = 1;
    s32 strong;
    s32 base_item = ((Weapon_0031B090 *)(weapon * 240 + (u8 *)weapon_table_l01))->base_item;
    unsigned long unlock_flags;
    f32 *health;
    s32 i;
    s32 r, g, b;
    AcidSlotRecord *slot;
    if (base_item == 0) base_item = weapon;
    unlock_flags = item_flags[base_item];
    if (((unlock_flags >> 3) & 1) == 0) return 1;
    strong = 0;
    if (isV2_0031B090(base_item) || isV3_0031B090(base_item)) strong = 1;
    if ((*(u8 **)(target + 0x24))[0x46] != 5) return 1;
    if ((*(u16 *)(target + 0x34) & 0x1000) == 0) return 1;
    if (*(s8 *)(target + 0x20) < 0) return 1;
    if (*(s32 *)(target + 0x98) == 0) return 1;
    health = moby_damage_record(target);
    if (health == 0) return 1;
    if (*health <= 0.0f) return 1;
    if (acid_mod_find_slot((s32)target) != -1) return 1;
    for (i = 0; i < 30; i++) {
        if (acid_mod_slots[i].id == 0) {
            u8 *q;
            s32 has_color = 0;
            slot = (AcidSlotRecord *)&acid_mod_slots[i];
            slot->owner = target;
            slot->timer = acid_mod_tables_0031B090[strong][weapon].seconds * 50;
            slot->damage_per_frame = acid_mod_tables_0031B090[strong][weapon].per_second * 0.01666667f;
            if (*(u16 *)(target + 0x34) & 0x20) {
                q = *(u8 **)(*(u8 **)(target + 0x68) + 0x10);
                if (q != 0 && *(s16 *)q != 0) {
                    r = q[4]; g = q[5]; b = q[6];
                    has_color = 1;
                }
            }
            if (!has_color) get_moby_color(slot->owner, &r, &g, &b);
            slot->color = (b << 16) + (g << 8) + r;
            slot->amount = 0x8000;
            slot->source = source;
            slot->zero = 0;
            slot->active = 1;
            result = 0;
            break;
        }
    }
    return result;
}
/* localdecomp:end func_L01_0031B090 */

/* localdecomp:start func_L01_0031B358 */
__asm__(".extern D_L01_001DC7F8, 4");
extern s32 acid_mod_manager;
extern u8 *moby_spawn(s32, s32);

/* Spawns the acid mod's manager moby (class 0xD04), remembers it and returns it (0 if none is
   free). */
u8 *acid_mod_manager_spawn(void)
{
    u8 *moby = moby_spawn(0xD04, 0x80);

    if (moby != 0) {
        s32 v = 0xFF;

        acid_mod_manager = (s32)moby;
        moby[0x20] = 1;
        *(u16 *)(moby + 0x32) = v;
        moby[0x30] = v;
    }
    return moby;
}
/* localdecomp:end func_L01_0031B358 */

/* localdecomp:start func_L01_0031B3A0 */
typedef struct {
    f32 per_second; /* damage a second */
    s32 seconds;    /* how long it lasts */
    u8 pad8[8];
} AcidModRow;

__asm__(".extern D_L01_001DC7F8, 4");
__asm__(".extern D_L01_001DC800, 8");
__asm__(".extern D_L01_001DC810, 8");
__asm__(".extern D_L01_001DC818, 8");
extern s32 acid_mod_manager;
extern u8 D_L01_001DC800[8];
extern u8 D_L01_001DC810[8];
extern u8 D_L01_001DC818[8];
extern E_31ABE0 acid_mod_slots[];
/* the per-item tables: bank 0, then bank 1 (the gun at V3 or V4) */
extern AcidModRow acid_mod_tables[][204];
extern u8 *D_L01_001E1778;
extern u8 *D_L01_001E177C;
extern u8 *D_L01_001E1780;
extern s16 D_L01_001E1784;
extern s32 D_L01_001E1788;
extern f32 D_L01_001E178C;
extern u8 *acid_mod_manager_spawn(void);

/* acid_mod_tables_init: at the level start, empties the acid slots and fills the acid mod's
   per-item tables (damage per second, seconds) in two banks; only the Plasma Coil (0x10,
   0xA0), Lava Gun (0x11, 0xA1) and Bouncer (0x13, 0xA6) have numbers. */
void acid_mod_tables_init(void)
{
    s32 i;

    /* the 30 slots: none has a target */
    for (i = 0; i < 30; i++) {
        acid_mod_slots[i].id = 0;
    }
    acid_mod_manager = 0;
    /* its moby (class 0xD04), which `acid_mod_manager` keeps; called with a 0 it ignores */
    ((u8 *(*)(s32))acid_mod_manager_spawn)(0);
    /* the acid's look (0x1E1778-0x1E178C): three tables, a count of 3, 30 (the slot count
       the loop leaves in i) and 0.96 */
    D_L01_001E1784 = 3;
    D_L01_001E1788 = i;
    D_L01_001E178C = 0.96f;
    D_L01_001E1778 = D_L01_001DC800;
    D_L01_001E177C = D_L01_001DC810;
    D_L01_001E1780 = D_L01_001DC818;
    for (i = 0; i < 204; i++) {
        acid_mod_tables[0][i].per_second = 0;
        acid_mod_tables[0][i].seconds = 0;
        acid_mod_tables[1][i].per_second = 0;
        acid_mod_tables[1][i].seconds = 0;
    }
    /* bank 0: the Lava Gun (0x11, 0xA1), Bouncer (0x13, 0xA6) and Plasma Coil (0x10, 0xA0),
       each 2 a second for 4 s */
    acid_mod_tables[0][0x11].per_second = 2.0f;
    acid_mod_tables[0][0x11].seconds = 4;
    acid_mod_tables[0][0xA1].per_second = 2.0f;
    acid_mod_tables[0][0xA1].seconds = 4;
    acid_mod_tables[0][0x13].per_second = 2.0f;
    acid_mod_tables[0][0x13].seconds = 4;
    acid_mod_tables[0][0xA6].per_second = 2.0f;
    acid_mod_tables[0][0xA6].seconds = 4;
    acid_mod_tables[0][0x10].per_second = 2.0f;
    acid_mod_tables[0][0x10].seconds = 4;
    acid_mod_tables[0][0xA0].per_second = 2.0f;
    acid_mod_tables[0][0xA0].seconds = 4;
    /* bank 1: the Lava Gun and Bouncer 3 a second for 6 s, the Plasma Coil 5 for 4 s */
    acid_mod_tables[1][0x11].per_second = 3.0f;
    acid_mod_tables[1][0x11].seconds = 6;
    acid_mod_tables[1][0xA1].per_second = 3.0f;
    acid_mod_tables[1][0xA1].seconds = 6;
    acid_mod_tables[1][0x13].per_second = 3.0f;
    acid_mod_tables[1][0x13].seconds = 6;
    acid_mod_tables[1][0xA6].per_second = 3.0f;
    acid_mod_tables[1][0xA6].seconds = 6;
    acid_mod_tables[1][0x10].per_second = 5.0f;
    acid_mod_tables[1][0x10].seconds = 4;
    acid_mod_tables[1][0xA0].per_second = 5.0f;
    acid_mod_tables[1][0xA0].seconds = 4;
}
/* localdecomp:end func_L01_0031B3A0 */

/* localdecomp:start func_L01_0031B4F8 */
/* localdecomp:start func_L01_0031B4F8 */
#include "vu0.h"
typedef struct { u8 c[8]; } AcidDripColors;
extern u8 acid_drip_colors[];
extern void func_L01_004511C0(void *, void *, s32);
extern void func_L01_0040E3C0(void *, void *, f32);
extern f32 func_L01_004439C0(f32, f32);
extern f32 func_L01_00443A78(void);
extern void func_L01_00443E10(void *, f32, f32, f32);
extern s32 func_L01_00443978(s32, s32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern int func_13D3E0(void);
typedef struct { u8 pad[20]; f32 *owner; u8 pad2[8]; } Acid_0031B4F8;
extern E_31ABE0 acid_mod_slots[];

/* Draw callback of the acid mod: for each active slot, three times spawns a rising drip particle
   at a random point around its target. */
void acid_mod_fx(void) {
    s32 i;
    for (i = 0; i < 30; i++) {
        if (acid_mod_slots[i].id != 0) {
            Acid_0031B4F8 *slot = (Acid_0031B4F8 *)&acid_mod_slots[i];
            vu0_v4 pos;
            vu0_v4 point;
            vu0_v4 velocity;
            s32 j;
            f32 *o;
            func_L01_004511C0((u8 *)slot->owner + 0x10, &pos, 1);
            func_L01_0040E3C0(&pos, &pos, slot->owner[3] * 0.00097649999f * 0.8f);
            o = slot->owner;
            pos.x += o[0] * 0.00097649999f;
            pos.y += o[1] * 0.00097649999f;
            pos.z += o[2] * 0.00097649999f;
            for (j = 0; j < 3; j++) {
                f32 s, a, b;
                s32 n;
                u8 *particle;
                AcidDripColors colors;
                qzero(&velocity);
                velocity.z = func_L01_004439C0(0.0200000014f, 0.030000001f);
                s = slot->owner[3] * 0.00097649999f * func_L01_004439C0(0.5f, 0.75f);
                a = func_L01_00443A78();
                b = func_L01_00443A78();
                func_L01_00443E10(&point, s, a, b);
                o = slot->owner;
                point.x += o[0] * 0.00097649999f;
                point.y += o[1] * 0.00097649999f;
                point.z += o[2] * 0.00097649999f;
                n = func_L01_00443978(1, 5);
                particle = particle_spawn_smoke(&point, 0.0f, 1.0f, 1.01f, func_L01_004439C0(0.25f, 1.0f) * 210000.0f, n, &velocity, 0x802040, 1);
                colors = *(AcidDripColors *)acid_drip_colors;
                if (particle != 0) {
                    u8 *q = particle + 0x20;
                    s32 k = func_13D3E0() % 2;
                    u8 c = colors.c[k * 4];
                    *(s16 *)(particle + 0xA) = 0x1D;
                    particle[3] = c;
                    particle[9] = 0x44;
                    *(f32 *)(q + 0x1C) = 4.0f;
                    *(s32 *)(q + 4) = 3;
                    q[0xA] = func_L01_00443978(0x40, 0x80);
                    q[0xB] = particle[0xA];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0031B4F8 */
/* localdecomp:end func_L01_0031B4F8 */

/* localdecomp:start func_L01_0031B810 */
#include "vu0.h"
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *coll_hit_moby[];
typedef struct { u8 pad0[0x18]; u8 *object; u8 pad1C[4]; vu0_v4 position; } Hit_0031B810;
extern Hit_0031B810 coll_result;
/* Update of a straight-flying projectile: it moves along its direction from a start point for 50
   frames, then keeps going with the start point advancing until 180 frames, leaving embers and a
   beam trail. On hitting anything other than its shooter it explodes once and is removed. */
void straight_shot_update(u8 *moby) {
    extern f32 rand_angle(void);
    extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void straight_shot_trail_callback(u8 *);
    extern void draw_callback_add_0031B810(void (*)(u8 *), u8 *);
    extern s32 moby_is_triggered(void *);
    extern void straight_shot_explode(void *, s32);
    extern void moby_set_triggered(void *, s32);
    extern void moby_remove(u8 *);
    vu0_v4 previous_position, velocity;
    u8 hit_info[0x30];
    vu0_v4 trail_end, acceleration;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 damage = *(f32 *)(pvars + 0x3C);
    vu0_v4 *point;
    s32 did_hit;
    s32 roll;
    u8 *shooter;
    *(f32 *)(pvars + 0x38) += 1.0f;
    /* pvars: +0 start, +0x10 position, +0x20 direction, +0x34 distance, +0x38 age in frames,
       +0x3C damage, +0x44 speed. */
    if (*(f32 *)(pvars + 0x38) > 2.0f) previous_position = *(vu0_v4 *)(pvars + 0x10);
    else previous_position = *(vu0_v4 *)pvars;
    roll = (s32)rand_angle();
    particle_spawn_ember(pvars + 0x10, zero_vector, 3, 96, 0x406080, roll, 168000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (*(f32 *)(pvars + 0x38) < 50.0f) {
        *(f32 *)(pvars + 0x34) += *(f32 *)(pvars + 0x44);
        vec_set_length((f32 *)(pvars + 0x10), (f32 *)(pvars + 0x20), *(f32 *)(pvars + 0x34));
        vec_set_length((f32 *)&velocity, (f32 *)(pvars + 0x20), 0.08000000566244125f);
        damage_info_fill(hit_info, moby, 0x10001, damage, &velocity);
        *(u16 *)(hit_info + 0x1A) = *(u16 *)(moby + 0xAA);
        vec_add_ba(pvars + 0x10, pvars, pvars + 0x10);
        vec_set_length((f32 *)&trail_end, (f32 *)(pvars + 0x20), -*(f32 *)(pvars + 0x44));
        vec_add_ab(&trail_end, &trail_end, pvars + 0x10);
        shooter = *(u8 **)(moby + 0xB8);
        moby_list_coll_on();
        did_hit = coll_line(pvars + 0x10, &previous_position, 16, shooter, hit_info);
        if (did_hit) {
            u8 *contact = coll_hit_moby[0];
            if (contact && *(s16 *)(contact + 0xAA) == 0x186D && contact[0x20] != 2 && contact[0x20] != 5) contact[0x20] = 4;
        }
        moby_list_coll_off();
        if (did_hit) {
            Hit_0031B810 *collision = &coll_result;
            if (collision->object == *(void **)(moby + 0xB8)) goto first_continue;
            {
                point = &collision->position;
                *(vu0_q *)(pvars + 0x10) = *(vu0_q *)point;
                if (!moby_is_triggered(moby)) {
                    straight_shot_explode(point, 20);
                    moby_set_triggered(moby, 1);
                }
                moby_remove(moby);
                return;
            }
        }
    first_continue:
        draw_callback_add_0031B810(straight_shot_trail_callback, moby);
    } else if (*(f32 *)(pvars + 0x38) >= 50.0f && *(f32 *)(pvars + 0x38) < 180.0f) {
        if (*(f32 *)(pvars + 0x44) < vec_distance_xy(pvars, pvars + 0x10)) {
            *(f32 *)(pvars + 0x34) += *(f32 *)(pvars + 0x44);
            vec_set_length((f32 *)(pvars + 0x10), (f32 *)(pvars + 0x20), *(f32 *)(pvars + 0x34));
            vec_set_length((f32 *)&velocity, (f32 *)(pvars + 0x20), 0.08000000566244125f);
            damage_info_fill(hit_info, moby, 0x10001, damage, &velocity);
            *(u16 *)(hit_info + 0x1A) = *(u16 *)(moby + 0xAA);
            vec_add_ba(pvars + 0x10, pvars, pvars + 0x10);
            vec_set_length((f32 *)&trail_end, (f32 *)(pvars + 0x20), -*(f32 *)(pvars + 0x44));
            vec_add_ab(&trail_end, &trail_end, pvars + 0x10);
            moby_list_coll_on();
            did_hit = coll_line(pvars + 0x10, &previous_position, 16, moby, hit_info);
            if (did_hit) {
                u8 *contact = coll_hit_moby[0];
                if (contact && *(s16 *)(contact + 0xAA) == 0x186D && contact[0x20] != 2 && contact[0x20] != 5) contact[0x20] = 4;
            }
            moby_list_coll_off();
            {
                u8 *other;
                if (did_hit) {
                    Hit_0031B810 *collision = &coll_result;
                    other = collision->object;
                    if (other != *(u8 **)(moby + 0xB8) && (other == 0 || *(s16 *)(other + 0xAA) != 0x1625)) {
                        point = &collision->position;
                        *(vu0_q *)(pvars + 0x10) = *(vu0_q *)point;
                        {
                            if (!moby_is_triggered(moby)) {
                                straight_shot_explode(point, 20);
                                moby_set_triggered(moby, 1);
                            }
                            moby_remove(moby);
                            return;
                        }
                    }
                }
            }
            vec_set_length((f32 *)&acceleration, (f32 *)(pvars + 0x20), *(f32 *)(pvars + 0x44));
            vec_add_ab(pvars, pvars, &acceleration);
            draw_callback_add_0031B810(straight_shot_trail_callback, moby);
        }
    } else {
        straight_shot_explode(pvars + 0x10, 20);
        moby_remove(moby);
    }
    return;
}
/* localdecomp:end func_L01_0031B810 */

LINKER_REMNANT("asm/levels", func_L01_0031BC68);

/* localdecomp:start func_L01_0031BC78 */

extern void straight_shot_trail_draw(u8 *, u128_t *);

/* Draw callback: passes the first quadword of the moby's pvars to the trail drawer. */
void straight_shot_trail_callback(u8 *moby) {
    u128_t start;
    start = **(u128_t **)(moby + 104);
    straight_shot_trail_draw(moby, &start);
}
/* localdecomp:end func_L01_0031BC78 */

/* localdecomp:start func_L01_0031BCA0 */
#include "vu0.h"
typedef struct {
    vu0_v4 vertices[4];
    u32 colours[4];
    f32 uv[4][2];
    unsigned long zero;
    unsigned long texture;
    unsigned long clamp;
    unsigned long primitive;
} ShotTrailQuad;
extern vu0_v4 camera_position;
extern s32 straight_shot_trail_alpha;
extern u32 straight_shot_trail_color;
extern const f32 billboardUV_0031BCA0[4][2] __asm__("D_L01_001DC838") __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DC828, 4");
__asm__(".extern D_L01_001DC830, 4");
/* Draw two textured camera-facing strips along the effect axis. */
void straight_shot_trail_draw(u8 *moby, u128_t *position) {
    extern void vec_set_length(f32 *, f32 *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern f32 rand_range_signed(f32, f32);
    extern long fx_tex0(s32);
    extern void fx_quad_draw(BillboardQuad *, f32 *, s32);
    vu0_v4 localPosition;
    ShotTrailQuad quad;
    vu0_v4 end_side, start_side, direction, start, end;
    vu0_v4 vertex, offsetVertex;

    u8 *pvars;
    s32 i;
    s32 j;
    /* The renderer copies the supplied quadword to its stack on entry. */
    *(u128_t *)&localPosition = *position;
    pvars = *(u8 **)(moby + 0x68);
    start = *(vu0_v4 *)(pvars + 0x10);
    vec_set_length((f32 *)&end, (f32 *)(pvars + 0x20), -8.0f);
    vec_add_ab(&end, &end, &start);
    vec_sub_ba(&direction, &end, &start);
    vec_sub_ab(&end_side, &end, &camera_position);
    vec_sub_ab(&start_side, &start, &camera_position);
    vec3_cross(&end_side, &end_side, &direction);
    vec_set_length((f32 *)&end_side, (f32 *)&end_side, rand_range_signed(0.1f, 0.2f) + 0.5f);
    vec3_cross(&start_side, &start_side, &direction);
    vec_set_length((f32 *)&start_side, (f32 *)&start_side, rand_range_signed(0.1f, 0.2f) + 0.5f);
    quad.texture = fx_tex0(62);
    quad.clamp = 0xFF9000000260;
    quad.primitive = ((unsigned long)straight_shot_trail_alpha << 32) | 0x48;
    quad.zero = 0;
    quad.colours[0] = quad.colours[1] = quad.colours[2] = quad.colours[3] = straight_shot_trail_color;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = billboardUV_0031BCA0[i][0];
        quad.uv[i][1] = billboardUV_0031BCA0[i][1];
    }
    /* The VU result passes through a stack vertex before the packet store. */
    vec_sub_ba(&offsetVertex, &end, &end_side);
    vertex = offsetVertex;
    quad.vertices[0] = vertex;
    vec_add_ba(&offsetVertex, &end, &end_side);
    vertex = offsetVertex;
    quad.vertices[1] = vertex;
    vec_sub_ba(&offsetVertex, &start, &start_side);
    vertex = offsetVertex;
    quad.vertices[2] = vertex;
    vec_add_ba(&offsetVertex, &start, &start_side);
    vertex = offsetVertex;
    quad.vertices[3] = vertex;
    fx_quad_draw((BillboardQuad *)&quad, 0, 0);
    vec_sub_ba(&direction, &end, &start);

    vec_sub_ba(&end_side, &end, &camera_position);
    vec_sub_ab(&start_side, &start, &camera_position);
    vec3_cross(&end_side, &end_side, &direction);
    vec_set_length((f32 *)&end_side, (f32 *)&end_side, rand_range_signed(0.05f, 0.15f) + 0.25f);
    vec3_cross(&start_side, &start_side, &direction);
    vec_set_length((f32 *)&start_side, (f32 *)&start_side, rand_range_signed(0.05f, 0.15f) + 0.25f);
    quad.texture = fx_tex0(63);
    quad.clamp = 0xFF9000000260;
    quad.primitive = ((unsigned long)straight_shot_trail_alpha << 32) | 0x48;
    quad.zero = 0;
    quad.colours[0] = quad.colours[1] = quad.colours[2] = quad.colours[3] = 0x60DDDDDD;
    for (j = 0; j < 4; j++) {
        quad.uv[j][0] = billboardUV_0031BCA0[j][0];
        quad.uv[j][1] = billboardUV_0031BCA0[j][1];
    }
    vec_sub_ba(&offsetVertex, &end, &end_side);
    vertex = offsetVertex;
    quad.vertices[0] = vertex;
    vec_add_ba(&offsetVertex, &end, &end_side);
    vertex = offsetVertex;
    quad.vertices[1] = vertex;
    vec_sub_ba(&offsetVertex, &start, &start_side);
    vertex = offsetVertex;
    quad.vertices[2] = vertex;
    vec_add_ab(&offsetVertex, &start, &start_side);
    vertex = offsetVertex;
    quad.vertices[3] = vertex;
    fx_quad_draw((BillboardQuad *)&quad, 0, 0);
}
/* localdecomp:end func_L01_0031BCA0 */

/* localdecomp:start func_L01_0031C100 */
/* Spawns a preset explosion at the point (explosion_spawn with fixed sizes and colors). arg1 is
   not used. */
void straight_shot_explode(void *position, s32 arg1) {
    extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32,
        f32, f32, f32, f32,
        s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    explosion_spawn(position, 0, 5, 5, 5, 5, 10, 0,
        0.3f, 0.0f, 0.0f, 0.0f,
        0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7,
        0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L01_0031C100 */
