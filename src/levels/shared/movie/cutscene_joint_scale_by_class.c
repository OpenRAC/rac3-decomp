#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L01_00423AB8 */
typedef struct {
    s16 class_id;
    s16 point;
    f32 scale;
} JointScaleEntry;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad2[30];
    f32 scale;
    f32 scale2;
    f32 scale3;
    u8 pad2C[20];
} CutsceneJointLayer;

extern u8 cutscene_joint_scale_enabled;
extern CutscenePlayback playing_scene;
extern CutsceneJointLayer cutscene_joint_layers[];
extern void mem_set(void *buf, s32 c, s32 n);
extern void joint_layer_hook(struct Moby *m, s32 arg, CutsceneJointLayer *e);

/* With `cutscene_joint_scale_enabled` set, scales joints of the playing scene's mobys by class from a small table.
   The table is zeroed just before use, so as written nothing matches. */
void cutscene_joint_scale_by_class(void) {
    JointScaleEntry entries[2];
    struct Moby *moby;
    CutsceneJointLayer *layer;
    s32 i;
    s32 j;
    s32 layer_index;
    f32 scale;

    if (cutscene_joint_scale_enabled == 0) {
        return;
    }
    mem_set(entries, 0, 8);
    for (i = 0; i < playing_scene.actor_count; i++) {
        moby = playing_scene.actors[i];
        if (moby->first_joint_layer == 0) {
            for (j = 0; entries[j].class_id != 0; j++) {
                if (moby->oclass != entries[j].class_id) {
                    continue;
                }
                scale = entries[j].scale;
                for (layer_index = 0; layer_index < 7; layer_index++) {
                    if (cutscene_joint_layers[layer_index].unk_01 == 0) {
                        break;
                    }
                }
                if (layer_index < 7) {
                    layer = &cutscene_joint_layers[layer_index];
                    joint_layer_hook(moby, entries[j].point, layer);
                    layer->scale = scale;
                    layer->scale2 = scale;
                    layer->scale3 = scale;
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00423AB8 */

/* localdecomp:start func_L01_00423C48 */
extern vu0_v4 camera_position[];
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 class_sound_play(s32, s32, void *, s32);

/* Spawns a small explosion with its sound in front of the camera: offset is given in camera
   space, plus a random jitter whose z is scaled by b, and c scales the size. */
void scene_explosion_spawn(vu0_v4 *offset, f32 jitter, f32 z_scale, f32 size) {
    vu0_v4 world_offset;
    vu0_v4 position;
    vu0_v4 x;
    vu0_q q;
    s32 effect;

    world_offset = *offset;
    qzero(&position);
    vec_rotate_by_matrix(&world_offset, &world_offset, &camera_position[2]);
    vec_jitter(&position, jitter);
    z_scale = z_scale * position.z;
    /* x = D[0]: lqc2 into a VU0 register, stored by the compiler (a plain sqc2) */
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(camera_position[0]));
    *(vu0_q *)&x = q;
    position.z = z_scale;
    /* w += v; w = x + w: one VU0 sequence */
    __asm__(
        "lqc2 $vf2, %1\n\t"
        "lqc2 $vf1, %0\n\t"
        "vadd.xyz $vf1, $vf1, $vf2\n\t"
        "sqc2 $vf1, %0\n\t"
        "lqc2 $vf1, %0\n\t"
        "lqc2 $vf2, %2\n\t"
        "vadd.xyz $vf1, $vf2, $vf1\n\t"
        "sqc2 $vf1, %0"
        : "+m"(position) : "m"(world_offset), "m"(x) : "memory");
    effect = explosion_spawn((u8 *)&position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, size * rand_range(0.2f, 0.4f), 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    if (effect != 0) {
        class_sound_play(0, 0, (void *)effect, 0x1F7B);
    }
}
/* localdecomp:end func_L01_00423C48 */

/* localdecomp:start func_L01_00423DF0 */
extern s32 playing_scene_frame[];
extern void rand_seed_set(s32);

/* Calls `rand_seed_set`(100) when the playing scene is on frame 1. */
void cutscene_seed_random_on_frame_1(void) {
    if (playing_scene_frame[0] == 1) {
        rand_seed_set(100);
    }
}
/* localdecomp:end func_L01_00423DF0 */
