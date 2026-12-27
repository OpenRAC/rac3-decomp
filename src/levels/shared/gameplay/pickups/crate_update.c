#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0033AC58 */
__asm__(".extern D_L01_001DCFB8, 4");
extern s32 crate_interface_data;
/* Interface table getter: for kind 1 writes 28 to size_out and returns `crate_interface_data`, else
   returns 0. Probably the crate class's. */
s32 *crate_interface_get(s32 class_id, s32 kind, s32 *size_out) {
    if (kind == 1) {
        *size_out = 28;
        return &crate_interface_data;
    }
    return 0;
}
/* localdecomp:end func_L01_0033AC58 */

/* localdecomp:start func_L01_0033AC78 */
#include "vu0.h"
typedef unsigned long U64_0033AC78;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
extern struct Hero hero;
extern s32 held_item[];
extern s32 hero_state_type[];
extern u8 ball_touched_mobys[];
extern void moby_remove(void *);
extern void crate_init(void *);
extern s32 level_chunk_is_current_at(void *);
extern f32 vec3_dot(void *, void *);
extern void crate_stack_update(void *);
extern struct CrateRecord2 *damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void crate_break(void *, s32, void *);
extern void crate_drop(void *);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern s32 rand_int(s32, s32);
extern void crate_remove(void *, s32);
extern s32 sphere_frustum_classify(void *, f32);
extern s32 fast_subtract_rotations_cf(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 GetFirstMobyInGroup(void *, s32, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern s32 GetNextMobyInGroup(void *, void *, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_set_colour(void *, s32, s32, s32);


/* Update of crates (classes 0x1F4 to 0x200): breaks them on damage or contact, runs the lit fuse
   of 0x1F9, the explosive blast over 18 frames, a cooldown, and the respawn that puts a broken
   crate back on its stack. */
void crate_update(struct Moby *moby) {
    CrateBlastHit hit;
    CrateBlastHit *ph;
    vu0_q center;
    struct Moby *member;
    CrateUpdateMemberVars *member_vars;
    struct CrateVars *vars = moby->pvar;
    struct CrateRecord2 *h;
    s32 other_hit;
    s32 breaks;
    s32 touched;
    f32 f;
    struct Hero *ratchet;
    struct Hero *hero2;
    struct Hero *hero3;

    if (moby->oclass == 0x1FA) {
        moby_remove(moby);
        return;
    }
    if ((moby->mode_flags & 0x80) && D_001D545C_sda == 4) return;
    if (!moby->state) crate_init(moby);
    if (!level_chunk_is_current_at(&moby->position)) return;
    h = &vars->unk_00[48];
    if (((vars->unk_DC & 12) && vars->unk_E4 != frame_counter) || vec3_dot(&vars->unk_C0, &vars->unk_C0) > 0.0f)
        crate_stack_update(moby);
    if (!vars->moby) h->unk_1E |= 1;
    h = damage_queue_get(moby, 0xB030001, 0);
    other_hit = 0;
    if (h && h->unk_24 == 0x2000000) {
        h = 0;
        other_hit = 1;
    }
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby)) vars->counter2 = 0;
        if (moby->oclass == 0x1F9 && ((ratchet = &hero, ratchet->moby_stood_on == moby) || ratchet->moby_touched == moby ||
                                           (ratchet->ground_moby == moby && !ratchet->air_frames) || ratchet->ledge_moby == moby || other_hit)) {
            hero2 = &hero;
            if (hero2->state_type == 15) {
                crate_break(moby, 1, 0);
                crate_drop(moby);
                return;
            }
            moby->class_byte = 0;
            moby->state = 5;
            return;
        }
        if (!h || !(h->unk_2C > 0.0f)) return;
        breaks = 1;
        if (moby->oclass == 0x1F6 && !(h->unk_24 & 0x20000) &&
            ((struct Moby *)h->unk_20)->oclass != 0x1F9)
            breaks = 0;
        if (moby->oclass == 0x1F9) {
            moby->state = 5;
            if (h->unk_24 & 0x20000) moby->class_byte = 1;
            else moby->class_byte = (s32)((rand_range(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
            vars->light = (U64_0033AC78)moby->light;
            breaks = 0;
        }
        if (breaks) {
            if (moby->oclass == 0x1F8) {
                if (!h->unk_20 ||
                    (((struct Moby *)h->unk_20)->oclass != 71 && ((struct Moby *)h->unk_20)->oclass != 0) ||
                    held_item[0] != 9)
                    break;
                crate_break(moby, 0, h);
                crate_drop(moby);
            } else {
                crate_break(moby, moby->oclass == 0x1F9, h);
                crate_drop(moby);
            }
            breaks = 0;
        }
        break;
    case 2:
        if (--moby->class_byte == 255) {
            moby->hit = 255;
            moby->state = 1;
        }
        return;
    /* Explosive blast: a growing ball of damage. */
    case 3:
        if (moby->oclass == 0x1F9 && vars->counter < 18) {
            ph = &hit;
            hit.f = 2.0f;
            hit.v = *(vu0_q *)&moby->matrix[0];
            hit.moby = moby;
            hit.zero = 0;
            vec_set_length(&center, &moby->matrix[2], 0.5f);
            vec_add_ab(&center, &center, &moby->position);
            f = (f32)vars->counter / 17.0f;
            hit.flags = 0x30001;
            ball_damage(&center, 16, moby, ph, f + f);
            hit.flags = 0x30000;
            hero3 = &hero;
            touched = ball_damage(&center, 16, hero3->body_moby, 0, f * 3.0f);
            if (touched)
                blast_damage_apply(moby, &center, ball_touched_mobys, touched, (s32)hero3->body_moby, 0x10000, 0, 0x30000, -1,
                                  4.0f, 1.0f, 1.0f);
            ++vars->counter;
            break;
        }
        if (vars->unk_F8) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            if (moby->bolts >= 2) moby->bolts = 1;
            moby->state = 6;
            if (vars->unk_F9 != 255) vars->unk_F9 = rand_int(30, 60);
        } else {
            crate_remove(moby, 1);
            return;
        }
        break;
    /* Waiting to respawn. */
    case 6:
        ++vars->counter2;
        if (vars->unk_F9 == 255) return;
        hit.v = *(vu0_q *)&moby->position;
        ((CrateUpdateHit *)(&hit))->unk_08 += 0.5f;
        ((CrateUpdateHit *)(&hit))->unk_0C = 1.0f;
        if (sphere_frustum_classify(&hit, (f32)moby->draw_dist) != -1 || !fast_subtract_rotations_cf(&vars->unk_F9)) break;
        moby->unk_7F = 0;
        if (moby->group == 255) {
            moby_set_state(moby, 1, -1);
            moby->mode_flags &= 0xFFBE;
            moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
            moby->collision = moby->pclass->collision;
            return;
        }
        GetFirstMobyInGroup(&member, moby->group, 0, 0);
        while (member) {
            if (moby != member && !(vec_distance_xy(&moby->position, &member->position) > 0.1f) && member->state == 1 &&
                !((CrateUpdatePvar *)(member_vars = member->pvar))->unk_D0) {
                moby->position = member->position;
                moby->position.z += 1.0f;
                member_vars->moby = moby;
                vars->member = member;
                vars->moby = 0;
                moby->state = 1;
                moby->in_view = 1;
                moby->mode_flags &= 0xFFFE;
                moby->collision = moby->pclass->collision;
                moby->mode_flags |= 0x1000;
                break;
            }
            GetNextMobyInGroup(&member, member, 0, 0);
        }
        if (moby->state != 1) {
            moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
            moby->state = 1;
            vars->moby = 0;
            vars->member = 0;
            moby->in_view = 1;
            moby->mode_flags &= 0xFFFE;
            moby->collision = moby->pclass->collision;
        }
        break;
    /* Fuse lit: blink faster near the end, then break. */
    case 5:
        if (!moby->class_byte) {
            moby->class_byte = 149;
            vars->light = (U64_0033AC78)moby->light;
        } else if (moby->class_byte >= 13 && h) {
            moby->class_byte = (s32)((rand_range(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
        }
        if (moby->class_byte % 50 == 47 || moby->class_byte == 11) moby_play_sound(1, 32, moby);
        if (moby->class_byte % 50 >= 34 || moby->class_byte < 12) moby_set_colour(moby, 200, 64, 64);
        else moby->light = vars->light;
        if (moby->class_byte == 1 || hero_state_type[0] == 22) {
            moby->light = vars->light;
            crate_break(moby, 1, 0);
            crate_drop(moby);
        }
        moby->hit = 255;
        --moby->class_byte;
        return;
    case 4:
        if (fast_subtract_rotations_cf(&moby->class_byte)) {
            moby->state = 1;
            moby->mode_flags &= 0xFFFE;
        }
        break;
    default:
        return;
    }
    moby->hit = 255;
}
/* localdecomp:end func_L01_0033AC78 */
