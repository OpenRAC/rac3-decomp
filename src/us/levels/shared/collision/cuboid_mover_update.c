#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/collision_types.h"
#include "structs/cuboid.h"

/* NTSC-U version of `cuboid_mover_update`: door timings use 60 Hz frames. */
/* localdecomp:start func_L05_003DB938 */
typedef struct CuboidMoverVarsUs {
    u8 unk_00[0x30];
    vu0_v4 unk_30;
    u8 unk_40[0x2C];
    s32 w6c;
    vu0_v4 from_position;
    vu0_v4 from_angles;
    s32 cuboid;
    f32 unk_94;
    f32 progress;
    s16 moby_class;
    u8 b9e;
    u8 b9f;
    s32 wa0;
    s8 a4;
    s8 a5;
    s8 a6;
    s8 a7;
    u8 ba8;
    u8 ba9;
    u8 paA[2];
    s32 wac;
    s32 wb0;
    s32 wb4;
    s32 wb8;
} CuboidMoverVarsUs;

extern s32 level_current_us;
extern struct Moby *moby_array_base_daxx_us;
extern u8 *cuboids_us;
extern u8 *D_L05_001DFD00_003DB938[] __attribute__((section(".sdata")));
extern u8 progress_flags_us[];
extern struct Hero hero_us;
extern u8 D_001A4BE0_003DB938[];
extern u8 hero_position_us[];
extern u8 hero_platform_movement[];
extern CuboidMoverSoundSlot D_001A30B0_003DB938[];

extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 point_in_shape_group(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut_us(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void progress_flag_set(s32);
extern void moby_change_class(void *, s32);
extern void moby_lerp_to_cuboid(void *, void *, void *, s32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern f32 fast_cos_us(f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_record_motion_us(void *, void *, void *, void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x35C];
    /* 0x35C */ struct Moby *unk_35C;
} CuboidMoverUpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ vu0_q unk_70;
} CuboidMoverUpdateDataEntry;



/* Update for a moby that travels between its placed position and a destination cuboid. It waits
   at the start until triggered (from outside, by a trigger zone or by the hero standing on it; a
   required moby, if any, must be triggered too), eases across, waits, and returns unless it is
   one-way. The hero standing on it as it returns is pushed along its +0xD0 axis. */
void cuboid_mover_update_us(struct Moby *o) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    CuboidMoverVarsUs *p;
    s32 s0;
    s32 s1;
    s32 a1;
    s32 a0;
    f32 f;
    u8 *A;
    u16 h;
    CuboidMoverSoundSlot *e;

    h = o->state_time;
    a = o->position;
    p = o->pvar;
    b = o->rotation;
    if (!(0xFFFE < h)) {
        o->state_time = h + 1;
    }
    switch (o->state) {
    case 0:
        if (p->cuboid == -1 && p->a4 == p->cuboid && p->ba9 == 0) {
            o->mode_flags |= 2;
            moby_set_state(o, 6, -1);
            return;
        }
        if (p->wb8 != 0) {
            if (progress_flags_us[o->mission + level_current_us * 16] & 0x80) {
                p->wb4 = -1;
            }
        }
        p->w6c |= 1;
        p->progress = 0.0f;
        p->from_position = o->position;
        p->from_angles = o->rotation;
        moby_change_class(o, p->moby_class);
        if (o->mission != 0xFF && (progress_flags_us[o->mission + level_current_us * 16] & 0x80) && p->wb8 == 0) {
            if (p->cuboid != -1) {
                *(vu0_q *)&o->position = *(vu0_q *)&((Cuboid *)cuboids_us)[p->cuboid].position;
                *(vu0_q *)&o->rotation = ((CuboidMoverUpdateDataEntry *)D_L05_001DFD00_003DB938[0])[p->cuboid].unk_70;
            }
            o->mode_flags |= 2;
            if (p->a6 != -1) {
                moby_anim_cut_us(o, p->a6, 0);
            }
            moby_set_state(o, 5, -1);
        } else {
            if (p->a4 != -1) {
                moby_anim_cut_us(o, p->a4, 0);
            }
            moby_set_state(o, 1, -1);
        }
        break;
    case 1:
        s1 = 1;
        if (o->anim_flags & 2) {
            if (p->a4 == -1) {
                *(s32 *)&o->anim_speed = 0;
            } else if (o->cur_seq != p->a4) {
                moby_anim_blend_us(o, p->a4, 0, 5);
            } else {
                *(s32 *)&o->anim_speed = 0;
            }
        }
        if (p->a4 != -1) {
            if (o->prev_seq != p->a4) {
                s1 = 0;
            }
        }
        if (p->wb4 != -1) {
            if (moby_is_triggered((u8 *)moby_array_base_daxx_us + (p->wb4 << 8)) == 0) {
                s1 = 0;
            }
        }
        if (p->wa0 != -1) {
            if (point_in_shape_group(hero_position_us, p->wa0) != 0) {
                moby_set_triggered(o, 1);
            }
        }
        if (p->ba9 != 0) {
            if (hero_us.ground_moby == o && hero_us.ground_frames != 0 && hero_us.air_frames == 0) {
                moby_set_triggered(o, 1);
            }
        }
        if (s1 != 0 && moby_is_triggered(o) != 0) {
            if (p->b9e != 0) {
                progress_flag_set(o->mission);
            }
            if (p->a5 != -1 && o->cur_seq != p->a5) {
                moby_anim_blend_us(o, p->a5, 0, 5);
            }
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(o) != 0) {
            if (o->oclass == 0x166D || o->oclass == 0x166A || o->oclass == 0x1CB6 || o->oclass == 0x1D72 || o->oclass == 0x1D3D || o->oclass == 0x1618) {
                a0 = p->wac;
                if (a0 == -1 || *(struct Moby **)&(e = &D_001A30B0_003DB938[a0])->b[0xDC] != o || e->b[0xD0] == 0) {
                    p->wac = moby_play_sound_us(0, 4, o);
                }
            }
        }
        p->progress = p->progress + 1.0f / p->unk_94;
        if (1.0f < p->progress) {
            p->progress = 1.0f;
        }
        moby_lerp_to_cuboid(o, &p->from_position, &p->from_angles, p->cuboid, (1.0f - fast_cos_us(p->progress * 3.14159274f)) * 0.5f);
        if (o->anim_flags & 2) {
            if (p->a6 == -1) {
                *(s32 *)&o->anim_speed = 0;
            } else if (o->cur_seq != p->a6) {
                moby_anim_blend_us(o, p->a6, 0, 5);
            } else {
                *(s32 *)&o->anim_speed = 0;
            }
        }
        if (1.0f <= p->progress) {
            a1 = p->wac;
            if (a1 != -1) {
                CuboidMoverSoundSlot *e = &D_001A30B0_003DB938[a1];
                if (*(struct Moby **)&e->b[0xDC] == o && e->b[0xD0] != 0) {
                    sound_stop_us(a1);
                }
            }
            p->wac = -1;
            p->progress = 1.0f;
            if (p->b9f != 0) {
                o->collision = 0;
            }
            if (p->ba8 != 0) {
                moby_set_state(o, 5, -1);
            } else {
                moby_set_state(o, 3, -1);
            }
        }
        break;
    case 3:
        s0 = 1;
        if (o->anim_flags & 2) {
            if (p->a6 == -1) {
                *(s32 *)&o->anim_speed = 0;
            } else if (o->cur_seq != p->a6) {
                moby_anim_blend_us(o, p->a6, 0, 5);
            } else {
                *(s32 *)&o->anim_speed = 0;
            }
        }
        if (p->a6 != -1) {
            if (o->prev_seq != p->a6) {
                s0 = 0;
            }
        }
        if (p->wa0 != -1) {
            if (point_in_shape_group(hero_position_us, p->wa0) == 0) {
                moby_set_triggered(o, 0);
            }
        }
        if (p->wb0 != -1) {
            if (p->wb0 < o->state_time) {
                moby_set_triggered(o, 0);
            } else {
                moby_set_triggered(o, 1);
            }
        }
        if (s0 != 0 && moby_is_triggered(o) == 0) {
            if (p->b9e != 0) {
                progress_flag_set(o->mission);
            }
            if (p->a7 != -1 && o->cur_seq != p->a7) {
                moby_anim_blend_us(o, p->a7, 0, 5);
            }
            moby_set_state(o, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(o) != 0) {
            if (o->oclass == 0x166D || o->oclass == 0x166A || o->oclass == 0x1CB6 || o->oclass == 0x1D72 || o->oclass == 0x1D3D || o->oclass == 0x1618) {
                a0 = p->wac;
                if (a0 == -1 || *(struct Moby **)&(e = &D_001A30B0_003DB938[a0])->b[0xDC] != o || e->b[0xD0] == 0) {
                    p->wac = moby_play_sound_us(0, 4, o);
                }
            }
        }
        p->progress = p->progress - 1.0f / p->unk_94;
        if (p->progress < 0.0f) {
            p->progress = 0.0f;
        }
        moby_lerp_to_cuboid(o, &p->from_position, &p->from_angles, p->cuboid, (1.0f - fast_cos_us(p->progress * 3.14159274f)) * 0.5f);
        if (o->anim_flags & 2) {
            if (p->a4 == -1) {
                *(s32 *)&o->anim_speed = 0;
            } else if (o->cur_seq != p->a4) {
                moby_anim_blend_us(o, p->a4, 0, 5);
            } else {
                *(s32 *)&o->anim_speed = 0;
            }
        }
        A = (u8 *)&D_001A4BE0_003DB938;
        if (((CuboidMoverUpdateData *)A)->unk_35C == o) {
            vec_sub_ab(&c, A + 0x80, &o->position);
            f = vec3_dot_us(&c, &o->matrix[1]);
            f = f < 0.0f ? p->progress - 1.0f : 1.0f - p->progress;
            vec_scale_us(&c, &o->matrix[1], f);
            vec_add_ba(hero_platform_movement, hero_platform_movement, &c);
        }
        if (p->progress <= 0.0f) {
            a1 = p->wac;
            if (a1 != -1) {
                CuboidMoverSoundSlot *e = &D_001A30B0_003DB938[a1];
                if (*(struct Moby **)&e->b[0xDC] == o && e->b[0xD0] != 0) {
                    sound_stop_us(a1);
                }
            }
            p->wac = -1;
            p->progress = 0.0f;
            if (p->b9f != 0) {
                o->collision = o->pclass->collision;
            }
            if (p->ba8 != 0) {
                moby_set_state(o, 5, -1);
            } else {
                moby_set_state(o, 1, -1);
            }
        }
        break;
    case 5:
        o->mode_flags |= 2;
        break;
    }
    if (o->state < 5) {
        vec_sub_ba(&c, &o->position, &a);
        moby_record_motion_us(&p->unk_30, &c, &b, &o->rotation);
    }
}
/* localdecomp:end func_L05_003DB938 */
