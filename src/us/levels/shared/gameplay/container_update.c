#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"
/* localdecomp:start func_L03_0034AB00 */
extern s32 level_chunk_is_current_at(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void moby_class_bangles(void *, u16 *, s32 *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 enemy_take_hit_from_pvars(void *, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
void container_release_contents(void *arg0);
extern void moby_remove_us(void *);
long vec3_nearly_equal(f32 *a, f32 *b);
extern f32 rand_range_us(f32, f32);
extern u8 moby_class_slot_table_us[];
extern struct ContainerCollLineResult container_coll_line_result_us;
extern struct GameCameraPosition game_camera_position_us;

/* Updates a breakable container that stands on the ground or on a moby below it. When its hit
   points (pvars +0x30) run out it throws debris, releases its contents and is removed; if its
   support goes away it falls to the ground. */
void container_update_us(struct Moby *m) {
    vu0_v4 bottom, top;
    u16 result;
    s32 result2;
    struct ContainerVars *v;
    s32 i;
    s32 j;
    s32 *ids;
    vu0_v4 *pb;
    u16 old;
    f32 height;

    if (!level_chunk_is_current_at(&m->position)) {
        return;
    }
    v = m->pvar;
    switch (m->state) {
    case 0:
        m->mode_flags |= 0x100;
        v->unk_152 = 0;
        for (i = 0; i < 2; i++) {
            if ((&v->first_class)[i] != -1) (v->unk_152)++;
        }
        ids = &v->first_class;
        for (j = 0; j < 2; j++) {
            if (moby_class_slot_table_us[ids[j]] == 255) {
                v->unk_152 = 0;
            }
        }
        m->position.z = raycast_down_height_us(&m->position, 0, 0, 0.5f);
        moby_class_bangles(m, &result, &result2);
        bottom = m->position;
        top = m->position;
        top.z += 0.5f;
        bottom.z -= 1.0f;
        m->bangles = result;
        pb = &bottom;
        if (coll_line_us(&top, pb, 0, m, 0)) {
            if (container_coll_line_result_us.hit) {
                struct Moby *other;
                v->unk_152 = 0;
                other = (struct Moby *)container_coll_line_result_us.hit;
                v->unk_15C = other;
                m->rotation = other->position;
            }
        }
        v->unk_152 |= 0x80;
        if (v->damage.health <= 0.0f) {
            v->damage.health = 30.0f;
        }
        if (v->damage.max_health <= 0) {
            v->damage.health = 30.0f;
        }
        moby_set_state(m, 1, -1);
    case 1:
        old = m->bangles;
        if (enemy_take_hit_from_pvars(m, 0, 0, 0)) {
            v->damage.hit_delay = v->unk_150;
        }
        if (old != m->bangles && !m->class_byte) {
            moby_play_sound_us(0, 0, m);
            m->class_byte = 20;
        }
        if (m->class_byte) {
            m->class_byte--;
        }
        if (v->damage.health <= 0.0f) {
            vu0_v4 *p = &bottom;
            *(vu0_q *)p = *(vu0_q *)&m->matrix[2];
            vec_set_length_us(p, p, 0.0333333351f);
            crate_debris_spawn_us(m, 65535, p, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
            moby_play_sound_us(0, 0, m);
            container_release_contents(m);
            moby_remove_us(m);
            return;
        }
        if (v->unk_15C) {
            struct Moby *other = v->unk_15C;
            if (other->state == 254 || ((u8 *)v->unk_15C)[0x20] == 253) {
                v->unk_15C = 0;
                v->unk_152 &= 0xFF7F;
            }
        }
        if ((v->unk_15C == 0 || vec3_nearly_equal((f32 *)((u8 *)v->unk_15C + 0x10), &m->rotation.x)) && (v->unk_152 & 0x80)) return;
        v->unk_152 &= 0xFF7F;
        height = raycast_down_height_us(&m->position, 0, 0, 0.5f);
        if (height < m->position.z) {
            m->position.z -= 0.0816666707f;
            if (m->position.z < height) {
                game_camera_position_us.unk_20 = rand_range_us(0.0f, 0.25f);
                game_camera_position_us.unk_28 = 20;
                game_camera_position_us.unk_2C = 0;
                m->position.z = height;
                v->unk_152 |= 0x80;
            }
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L03_0034AB00 */
