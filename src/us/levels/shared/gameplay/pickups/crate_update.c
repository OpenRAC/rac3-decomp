#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0033A5C0 */
#include "vu0.h"
typedef unsigned long U64_0033AC78;
extern s32 D_001D545C_0033A5C0;
__asm__(".extern D_001D545C_0033A5C0, 4");
extern s32 D_L01_001DFBC0_0033A5C0;
__asm__(".extern D_L01_001DFBC0_0033A5C0, 16");
extern struct Hero hero_us;
extern s32 held_item_us[];
extern s32 hero_state_type_us[];
extern u8 ball_touched_mobys_us[];
extern void moby_remove_us(void *);
extern void crate_init(void *);
extern s32 level_chunk_is_current_at(void *);
extern f32 vec3_dot_us(void *, void *);
extern void crate_stack_update_us(void *);
extern struct CrateRecord2 *damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void crate_break_us(void *, s32, void *);
extern void crate_drop_us(void *);
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern s32 rand_int_us(s32, s32);
extern void crate_remove(void *, s32);
extern s32 sphere_frustum_classify_us(void *, f32);
extern s32 fast_subtract_rotations_cf(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 GetFirstMobyInGroup(void *, s32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 GetNextMobyInGroup(void *, void *, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void moby_play_sound_us(s32, s32, void *);
extern void moby_set_colour(void *, s32, s32, s32);


/* Update of crates (classes 0x1F4 to 0x200): breaks them on damage or contact, runs the lit fuse
   of 0x1F9, the explosive blast over 21 frames, a cooldown, and the respawn that puts a broken
   crate back on its stack. */
void crate_update_us(struct Moby *m) {
    CrateBlastHit hit;
    CrateBlastHit *ph;
    vu0_q pos;
    struct Moby *other;
    CrateUpdateMemberVars *op;
    struct CrateRecord *p = m->pvar;
    struct CrateRecord2 *h;
    s32 special;
    s32 ok;
    s32 effect;
    f32 f;
    struct Hero *hero;
    struct Hero *hero2;
    struct Hero *hero3;

    if (m->oclass == 0x1FA) {
        moby_remove_us(m);
        return;
    }
    if ((m->mode_flags & 0x80) && D_001D545C_0033A5C0 == 4) return;
    if (!m->state) crate_init(m);
    if (!level_chunk_is_current_at(&m->position)) return;
    h = &p->unk_00[48];
    if (((p->unk_DC & 12) && p->unk_E4 != D_L01_001DFBC0_0033A5C0) || vec3_dot_us(p->unk_C0, p->unk_C0) > 0.0f)
        crate_stack_update_us(m);
    if (!p->unk_D0) h->unk_1E |= 1;
    h = damage_queue_get(m, 0xB030001, 0);
    special = 0;
    if (h && h->unk_24 == 0x2000000) {
        h = 0;
        special = 1;
    }
    switch (m->state) {
    case 1:
        if (moby_state_entered(m)) p->counter2 = 0;
        if (m->oclass == 0x1F9 && ((hero = &hero_us, hero->moby_stood_on == m) || hero->moby_touched == m ||
                                           (hero->ground_moby == m && !hero->air_frames) || hero->ledge_moby == m || special)) {
            hero2 = &hero_us;
            if (hero2->state_type == 15) {
                crate_break_us(m, 1, 0);
                crate_drop_us(m);
                return;
            }
            m->class_byte = 0;
            m->state = 5;
            return;
        }
        if (!h || !(h->unk_2C > 0.0f)) return;
        ok = 1;
        if (m->oclass == 0x1F6 && !(h->unk_24 & 0x20000) &&
            ((struct Moby *)h->unk_20)->oclass != 0x1F9)
            ok = 0;
        if (m->oclass == 0x1F9) {
            m->state = 5;
            if (h->unk_24 & 0x20000) m->class_byte = 1;
            else m->class_byte = (s32)rand_range_us(5.0f, 15.0f);
            p->light = (U64_0033AC78)m->light;
            ok = 0;
        }
        if (ok) {
            if (m->oclass == 0x1F8) {
                if (!h->unk_20 ||
                    (((struct Moby *)h->unk_20)->oclass != 71 && ((struct Moby *)h->unk_20)->oclass != 0) ||
                    held_item_us[0] != 9)
                    break;
                crate_break_us(m, 0, h);
                crate_drop_us(m);
            } else {
                crate_break_us(m, m->oclass == 0x1F9, h);
                crate_drop_us(m);
            }
            ok = 0;
        }
        break;
    case 2:
        if (--m->class_byte == 255) {
            m->hit = 255;
            m->state = 1;
        }
        return;
    case 3:
        if (m->oclass == 0x1F9 && p->counter < 21) {
            ph = &hit;
            hit.f = 2.0f;
            hit.v = *(vu0_q *)&m->matrix[0];
            hit.moby = m;
            hit.zero = 0;
            vec_set_length_us(&pos, &m->matrix[2], 0.5f);
            vec_add_ab(&pos, &pos, &m->position);
            f = (f32)p->counter / 20.0f;
            hit.flags = 0x30001;
            ball_damage_us(&pos, 16, m, ph, f + f);
            hit.flags = 0x30000;
            hero3 = &hero_us;
            effect = ball_damage_us(&pos, 16, hero3->body_moby, 0, f * 3.0f);
            if (effect)
                blast_damage_apply(m, &pos, ball_touched_mobys_us, effect, (s32)hero3->body_moby, 0x10000, 0, 0x30000, -1,
                                  4.0f, 1.0f, 1.0f);
            ++p->counter;
            break;
        }
        if (p->unk_F8) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            if (m->bolts >= 2) m->bolts = 1;
            m->state = 6;
            if (p->unk_F9 != 255) p->unk_F9 = rand_int_us(30, 60);
        } else {
            crate_remove(m, 1);
            return;
        }
        break;
    case 6:
        ++p->counter2;
        if (p->unk_F9 == 255) return;
        hit.v = *(vu0_q *)&m->position;
        ((CrateUpdateHit *)(&hit))->unk_08 += 0.5f;
        ((CrateUpdateHit *)(&hit))->unk_0C = 1.0f;
        if (sphere_frustum_classify_us(&hit, (f32)m->draw_dist) != -1 || !fast_subtract_rotations_cf(&p->unk_F9)) break;
        m->unk_7F = 0;
        if (m->group == 255) {
            moby_set_state(m, 1, -1);
            m->mode_flags &= 0xFFBE;
            m->mode_flags |= m->pclass->mode_flags & 0x1000;
            m->collision = m->pclass->collision;
            return;
        }
        GetFirstMobyInGroup(&other, m->group, 0, 0);
        while (other) {
            if (m != other && !(vec_distance_xy_us(&m->position, &other->position) > 0.1f) && other->state == 1 &&
                !((CrateUpdatePvar *)(op = other->pvar))->unk_D0) {
                m->position = other->position;
                m->position.z += 1.0f;
                op->moby = m;
                p->unk_D4 = other;
                p->unk_D0 = 0;
                m->state = 1;
                m->in_view = 1;
                m->mode_flags &= 0xFFFE;
                m->collision = m->pclass->collision;
                m->mode_flags |= 0x1000;
                break;
            }
            GetNextMobyInGroup(&other, other, 0, 0);
        }
        if (m->state != 1) {
            m->position.z = raycast_down_height_us(&m->position, 0, 0, 0.5f);
            m->state = 1;
            p->unk_D0 = 0;
            p->unk_D4 = 0;
            m->in_view = 1;
            m->mode_flags &= 0xFFFE;
            m->collision = m->pclass->collision;
        }
        break;
    case 5:
        if (!m->class_byte) {
            m->class_byte = 179;
            p->light = (U64_0033AC78)m->light;
        } else if (m->class_byte >= 16 && h) {
            m->class_byte = (s32)rand_range_us(5.0f, 15.0f);
        }
        if (m->class_byte % 60 == 57 || m->class_byte == 13) moby_play_sound_us(1, 32, m);
        if (m->class_byte % 60 >= 41 || m->class_byte < 15) moby_set_colour(m, 200, 64, 64);
        else m->light = p->light;
        if (m->class_byte == 1 || hero_state_type_us[0] == 22) {
            m->light = p->light;
            crate_break_us(m, 1, 0);
            crate_drop_us(m);
        }
        m->hit = 255;
        --m->class_byte;
        return;
    case 4:
        if (fast_subtract_rotations_cf(&m->class_byte)) {
            m->state = 1;
            m->mode_flags &= 0xFFFE;
        }
        break;
    default:
        return;
    }
    m->hit = 255;
}
/* localdecomp:end func_L01_0033A5C0 */
