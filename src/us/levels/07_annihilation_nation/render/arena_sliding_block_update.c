#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "vu0.h"

/* localdecomp:start func_U_L07_003A7110 */
extern f32 hero_position_y[];
extern u8 sound_slots_base_us[];
extern s32 func_U_003B9310(u8 *, s32);
extern s32 func_U_00453488(struct Moby *);
extern void func_U_00442528(void *, s32, s32);
extern s32 func_U_0040C3D0(void *);
extern s32 func_U_004A60E0(s32, s32, void *);
extern void func_U_004A5D68(s32);
extern f32 func_U_004458D0(f32, f32, f32);
extern f32 func_U_00442700(f32, f32, f32);
extern void func_U_0040C7A0(f32 *, void *, f32);
extern void func_U_0044A2D0(void *, void *, void *, void *);

/* Each frame's movement is passed to `moby_record_motion`, probably to carry whatever rides on
   it. */
void arena_sliding_block_update_us(struct Moby *obj) {
    struct ArenaSlidingBlockVars *s = obj->pvar;
    u8 *c = s->controller;
    f32 q[4] __attribute__((aligned(16)));
    f32 tmp[4] __attribute__((aligned(16)));
    s32 h;
    s32 id;
    struct SoundSlot *e;
    f32 r;

    if (c == 0) {
        return;
    }
    if (func_U_003B9310(c, obj->group) == 0) {
        return;
    }
    h = s->pattern;
    *(vu0_q *)q = *(vu0_q *)&obj->position;
    switch (obj->state) {
    case 0:
        obj->update_dist = 0xFF;
        s->unk_6C |= 0x10;
        func_U_00442528(obj, 1, -1);
        break;
    case 1:
        if (func_U_00453488(obj) != 0) {
            struct ArenaSlidingBlockTiming *row = (u8 *)s + h * 2;
            u16 t = row->frames;
            s->frames = t;
            if ((s16)t == -1) {
                func_U_00442528(obj, 6, -1);
                break;
            }
        }
        if (func_U_0040C3D0(&s->frames) != 0) {
            func_U_00442528(obj, 3, -1);
        }
        break;
    case 2:
        if (func_U_00453488(obj) != 0) {
            struct ArenaSlidingBlockTiming *row = (u8 *)s + h * 2;
            s->frames = row->frames22;
        }
        if (func_U_0040C3D0(&s->frames) != 0 && hero_position_y[0] < obj->position.y + 1.0f) {
            func_U_00442528(obj, 3, -1);
        }
        break;
    case 3:
        if (func_U_00453488(obj) != 0) {
            struct ArenaSlidingBlockTiming *row = (u8 *)s + h * 2;
            u16 t = row->unk_80;
            id = s->release_id;
            s->frames = t;
            s->unk_C0 = 1.0f / (f32)(s16)t;
            if (id == -1 ||
                (e = (struct SoundSlot *)((id << 7) + sound_slots_base_us),
                 e->owner != obj || e->state == 0)) {
                s->release_id = func_U_004A60E0(0, 4, obj);
            }
        }
        if (func_U_0040C3D0(&s->frames) != 0) {
            s32 release_id = s->release_id;
            if (release_id != -1) {
                struct SoundSlot *entry = (struct SoundSlot *)((release_id << 7) + (s32)sound_slots_base_us);
                if (entry->owner == obj && entry->state != 0) {
                    func_U_004A5D68(release_id);
                }
            }
            s->release_id = -1;
            func_U_00442528(obj, 4, -1);
        }
        r = func_U_004458D0(-8.5f, 0.0f, (f32)(s16)s->frames * s->unk_C0);
        goto apply_offset;
    case 4:
        if (func_U_00453488(obj) != 0) {
            struct ArenaSlidingBlockTiming *row = (u8 *)s + h * 2;
            s->frames = (u16)row->frames2;
        }
        if (func_U_0040C3D0(&s->frames) != 0) {
            func_U_00442528(obj, 5, -1);
        }
        break;
    case 5:
        if (func_U_00453488(obj) != 0) {
            struct ArenaSlidingBlockTiming *row = (u8 *)s + h * 2;
            u16 t = (u16)row->unk_90;
            id = s->release_id;
            s->frames = t;
            s->unk_C0 = 1.0f / (f32)(s16)t;
            if (id == -1 ||
                (e = (struct SoundSlot *)((id << 7) + (s32)sound_slots_base_us),
                 e->owner != obj || e->state == 0)) {
                s->release_id = func_U_004A60E0(1, 4, obj);
            }
        }
        if (func_U_0040C3D0(&s->frames) != 0) {
            s32 release_id = s->release_id;
            if (release_id != -1) {
                struct SoundSlot *entry = (struct SoundSlot *)((release_id << 7) + (s32)sound_slots_base_us);
                if (entry->owner == obj && entry->state != 0) {
                    func_U_004A5D68(release_id);
                }
            }
            s->release_id = -1;
            func_U_00442528(obj, 2, -1);
        }
        r = func_U_00442700(0.0f, -8.5f, (f32)(s16)s->frames * s->unk_C0);
apply_offset:
        func_U_0040C7A0(tmp, &obj->matrix[1], r);
        vec_add_ab(&obj->position, &s->unk_D0, tmp);
        break;
    }
    vec_sub_ba(q, &obj->position, q);
    func_U_0044A2D0(s->unk_30, q, &obj->rotation, &obj->rotation);
}
/* localdecomp:end func_U_L07_003A7110 */
