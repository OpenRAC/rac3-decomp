#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_003C91E8 */
typedef struct M_3C91E8 M_3C91E8;
typedef struct {
    /* 0x00 */ u8 pad0[0x36];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ u8 pad38[0x94 - 0x38];
    /* 0x94 */ u8 unk_94;
    /* 0x95 */ u8 unk_95[0x3B];
    /* 0xD0 */ u8 unk_D0[0x400];
    /* 0x4D0 */ u8 unk_4D0[0x80];
    /* 0x550 */ M_3C91E8 *child;
} V_3C91E8;
struct M_3C91E8 {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 state;
    u8 pad21[0x10];
    u8 in_view;
    u8 pad32[6];
    unsigned long light;
    u8 pad40[0x68 - 0x40];
    V_3C91E8 *own;
    u8 pad6C[3];
    u8 shadow_range;
    u8 pad70[0xA8 - 0x70];
    u8 hit;
    u8 padA9[0xB8 - 0xA9];
    M_3C91E8 *parent;
};
extern u8 camera_transform_us[];
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Per-frame update for a moby with a child: while active it takes hits via `enemy_take_hit_us`
 * (probably enemy_take_hit), drives the child's joints, and removes either moby when it comes
 * within 24 units of the hero global, then calls joint_layer_drive. */
void galactic_ranger_take_damage_us(M_3C91E8 *o) {
    V_3C91E8 *v;
    V_3C91E8 *own;

    if (o->state != 0) {
        M_3C91E8 *l = o->parent->parent;
        own = 0;
        v = o->own;
        if (l != 0) {
            own = l->own;
        }
        if (own == 0 || own->unk_94 == 0) {
            if (enemy_take_hit_us(o, v->unk_D0, 0, 1, 0) != 0) {
                v->unk_36 = 0x5A;
            }
        } else {
            o->hit = 0xFF;
        }
        if (v->child != 0) {
            v->child->light = o->light;
            moby_attach_to_joint(o, v->child, 0, 0);
            if (v->child->in_view != 0) {
                if (vec_distance_squared(camera_transform_us, v->child->pos) < 576.0f) {
                    moby_ground_probe(v->child);
                    v->child->shadow_range = 0x16;
                }
            }
        }
        if (o->in_view != 0) {
            if (vec_distance_squared(camera_transform_us, o->pos) < 576.0f) {
                moby_ground_probe(o);
                o->shadow_range = 0x16;
            }
        }
        joint_layer_drive(o, v->unk_4D0, 0, 0.03f, 0.3f);
    }
}
/* localdecomp:end func_L01_003C91E8 */
