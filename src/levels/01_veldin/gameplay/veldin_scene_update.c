#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "vu0.h"

/* localdecomp:start func_L01_004241F0 */
typedef int u128_t_4241F0 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x30];
    s32 mode;
    s32 timer;
    u8 pad38[0xC];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u8 *mobys[3];
} PlayingScene;
typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
} SceneCameraShake;
extern PlayingScene playing_scene;
extern SceneCameraShake camera_transform;
extern u8 *ship_part_mobys_l01[];
extern s32 level_current;
__asm__(".extern D_001D6AE0_sda, 4");
extern f32 D_001D6AE0_sda;
extern f32 veldin_pulse_phase_class_1977;
extern f32 veldin_pulse_phase_class_1766;
extern u8 zero_vector[8];
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(u8 *, s32);
extern void draw_ship_glass(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(u8 *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void scene_smoke_puff_update(void);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void matrix_from_angles(void *, void *);
extern void vec_scale(void *, void *, f32);
extern u8 *galactic_ranger_shot_spawn(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 class_sound_play(s32, s32, void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_fire_ranger_shot(void *);
extern void scene_spawn_incoming(void *, void *);
extern void func_L01_00423DF0(void);
extern void scene_explosion_spawn(void *, f32, f32, f32);

/* Per-frame update of the playing scene: fixes up its mobys by class (flags, color pulses, draw
   callbacks), then on level 1 runs timed effects for scene modes 0, 1 and 5: shots, explosions
   with camera shake, smoke and incoming objects. */
void veldin_scene_update(void) {
    s32 i;
    u8 *moby;
    s32 class_id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene.count; i++) {
        moby = playing_scene.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; ship_part_mobys_l01[j] != 0; j++) {
                if (ship_part_mobys_l01[j][0x63] != 0) {
                    ship_part_mobys_l01[j][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby == 0) {
            continue;
        }
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                moby_colour_pulse(moby, (f32 *)(*(u8 **)(moby + 0x68) + 0xC), 0x80AAAAD2, 0x80396464, 0.07330383f);
            }
        } else if (class_id == 0x1DEE || class_id == 0x19BC) {
            moby_colour_pulse(moby, &D_001D6AE0_sda, 0x80505080, 0x80404038, 0.038397245f);
        } else if (class_id == 0x1977) {
            moby_colour_pulse(moby, &veldin_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (class_id == 0x1766) {
            moby_colour_pulse(moby, &veldin_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    /* Frame numbers in the tables are scaled by 5/6 before comparing with the scene timer,
       probably converting 60 Hz counts to PAL's 50 Hz. */
    if (level_current == 1) {
        switch (playing_scene.mode) {
        case 0: {
            vu0_v4 shot_origin = {402.0f, 177.0f, 90.0f};
            vu0_v4 shot_angles = {0.0f, 0.0f, 2.4434609f};
            s32 blast_frames[3] = {580, 610, 630};
            vu0_v4 blast_position = {388.0f, 189.0f, 90.0f};
            vu0_v4 basis[4];
            vu0_v4 shot_from;
            vu0_v4 shot_axis;

            /* the inner block keeps the loop below out of the declaring block: a loop in the same block as
             * the address-taken locals pins their stack slots, and retail shares them with case 5's arrays */
            {
                s32 k;
                u8 *effect;

                if (rand_int(0, 20) == 0) {
                    shot_from = shot_origin;
                    shot_angles.y += rand_range(-0.1f, 0.1f);
                    shot_angles.z += rand_range(-0.1f, 0.1f);
                    matrix_from_angles(basis, &shot_angles);
                    shot_from.z -= rand_range(0.0f, 5.0f);
                    shot_axis = basis[0];
                    effect = galactic_ranger_shot_spawn(0, &shot_from, &shot_axis, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.65f);
                    if (effect != 0) {
                        class_sound_play(0, 0, effect, 0x1F7C);
                    }
                }
                for (k = 0; k < 3; k++) {
                    if (playing_scene.timer == (blast_frames[k] * 5 + 2) / 6) {
                        camera_transform.f40 = rand_range(0.1f, 0.2f);
                        camera_transform.f48 = 17;
                        camera_transform.f2C = 0;
                        effect = (u8 *)explosion_spawn(&blast_position, 1, 25, 20, 20, 20, 45, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                                                      1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF,
                                                      0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                        if (effect != 0) {
                            class_sound_play(0, 0, effect, 0x1F7B);
                        }
                    }
                }
            }
            break;
        }
        case 1:
            scene_smoke_puff_update();
            break;
        case 5: {
            s32 moby2_shot_frames[12] = {1100, 1110, 1120, 1145, 1170, 1220, 1230, 1240, 1260, 1270, 1280, 1435};
            s32 moby1_shot_frames[10] = {1100, 1110, 1170, 1200, 1210, 1220, 1290, 1315, 1325, 1335};
            vu0_v4 point;
            s32 k;

            for (k = 0; k < 12; k++) {
                if ((moby2_shot_frames[k] * 5 + 2) / 6 == playing_scene.timer) {
                    moby_fire_ranger_shot(playing_scene.mobys[2]);
                }
            }
            for (k = 0; k < 10; k++) {
                if ((moby1_shot_frames[k] * 5 + 2) / 6 == playing_scene.timer) {
                    moby_fire_ranger_shot(playing_scene.mobys[1]);
                }
            }
            if (playing_scene.timer == 0x4B8) {
                u8 *h = playing_scene.mobys[1];

                vec_add_ab(&point, h + 0x10, h + 0x10);
                vec_scale(&point, &point, 0.5f);
                point.z += 0.1f;
                camera_transform.f40 = rand_range(0.1f, 0.2f);
                camera_transform.f48 = 17;
                camera_transform.f2C = 0;
                explosion_spawn(&point, 1, 25, 20, 20, 20, 45, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
            if ((moby2_shot_frames[0] * 5 + 2) / 6 < playing_scene.timer && playing_scene.timer < (moby2_shot_frames[11] * 5 + 2) / 6) {
                if (rand_below(3) == 0) {
                    if (rand_below(2) == 0) {
                        scene_spawn_incoming(playing_scene.mobys[2], zero_vector);
                    } else {
                        scene_spawn_incoming(playing_scene.mobys[1], zero_vector);
                    }
                }
            }
            func_L01_00423DF0();
            if (rand_below(5) == 0) {
                *(u128_t_4241F0 *)&point = 0;
                point.y = -10.0f;
                scene_spawn_incoming(playing_scene.mobys[0], &point);
            }
            if (playing_scene.timer % 100 == 0) {
                if (rand_below(2) == 0) {
                    *(u128_t_4241F0 *)&point = 0;
                    point.x = 14.0f;
                    point.z = -0.8f;
                    scene_explosion_spawn(&point, 5.0f, 0.1f, 1.0f);
                }
            }
            break;
        }
        }
    }
}
/* localdecomp:end func_L01_004241F0 */
