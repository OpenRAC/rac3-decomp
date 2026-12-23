#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"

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
typedef int Q_0033AC78 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x28C];
    u8 *p28c;
    u8 *p290;
    u8 p294[0x35C - 0x294];
    u8 *p35c;
    u8 p360[0x36E - 0x360];
    s16 s36e;
    u8 p370[0x538 - 0x370];
    u8 *p538;
    u8 p53c[0x25C0 - 0x53C];
    u8 *p25c0;
    u8 p25c4[8];
    s32 i25cc;
} CrateUpdateHero;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
extern CrateUpdateHero hero;
extern s32 held_item[];
extern s32 hero_state_type[];
extern u8 ball_touched_mobys[];
extern void moby_remove(void *);
extern void crate_init(void *);
extern s32 level_chunk_is_current_at(void *);
extern f32 vec3_dot(void *, void *);
extern void func_L01_0033CBC0(void *);
extern u8 *damage_queue_get(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void func_L01_0033C520(void *, s32, void *);
extern void crate_drop(void *);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern void blast_damage_apply(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
extern s32 rand_int(s32, s32);
extern void func_L01_0033D188(void *, s32);
extern s32 sphere_frustum_classify(void *, f32);
extern s32 fast_subtract_rotations_cf(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 GetFirstMobyInGroup(void *, s32, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern s32 GetNextMobyInGroup(void *, void *, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_set_colour(void *, s32, s32, s32);

typedef struct { Q_0033AC78 v; u8 *m; s32 flags; s32 unused; f32 f; s32 zero; } CrateBlastHit;

/* Update of crates (classes 0x1F4 to 0x200): breaks them on damage or contact, runs the lit fuse
   of 0x1F9, the explosive blast over 18 frames, a cooldown, and the respawn that puts a broken
   crate back on its stack. */
void crate_update(u8 *moby) {
    CrateBlastHit hit;
    CrateBlastHit *ph;
    Q_0033AC78 center;
    u8 *member;
    u8 *member_vars;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *h;
    s32 other_hit;
    s32 breaks;
    s32 touched;
    f32 f;
    CrateUpdateHero *ratchet;
    CrateUpdateHero *hero2;
    CrateUpdateHero *hero3;

    if (*(s16 *)(moby + 0xAA) == 0x1FA) {
        moby_remove(moby);
        return;
    }
    if ((*(u16 *)(moby + 0x34) & 0x80) && D_001D545C_sda == 4) return;
    if (!moby[0x20]) crate_init(moby);
    if (!level_chunk_is_current_at(moby + 0x10)) return;
    h = vars + 0x30;
    if (((*(s32 *)(vars + 0xDC) & 12) && *(s32 *)(vars + 0xE4) != frame_counter) || vec3_dot(vars + 0xC0, vars + 0xC0) > 0.0f)
        func_L01_0033CBC0(moby);
    if (!*(u8 **)(vars + 0xD0)) *(u16 *)(h + 0x1E) |= 1;
    h = damage_queue_get(moby, 0xB030001, 0);
    other_hit = 0;
    if (h && *(s32 *)(h + 0x24) == 0x2000000) {
        h = 0;
        other_hit = 1;
    }
    switch (moby[0x20]) {
    case 1:
        if (moby_state_entered(moby)) *(s32 *)(vars + 0x130) = 0;
        if (*(s16 *)(moby + 0xAA) == 0x1F9 && ((ratchet = &hero, ratchet->p290 == moby) || ratchet->p28c == moby ||
                                           (ratchet->p35c == moby && !ratchet->s36e) || ratchet->p538 == moby || other_hit)) {
            hero2 = &hero;
            if (hero2->i25cc == 15) {
                func_L01_0033C520(moby, 1, 0);
                crate_drop(moby);
                return;
            }
            moby[0xBC] = 0;
            moby[0x20] = 5;
            return;
        }
        if (!h || !(*(f32 *)(h + 0x2C) > 0.0f)) return;
        breaks = 1;
        if (*(s16 *)(moby + 0xAA) == 0x1F6 && !(*(s32 *)(h + 0x24) & 0x20000) &&
            *(s16 *)(*(u8 **)(h + 0x20) + 0xAA) != 0x1F9)
            breaks = 0;
        if (*(s16 *)(moby + 0xAA) == 0x1F9) {
            moby[0x20] = 5;
            if (*(s32 *)(h + 0x24) & 0x20000) moby[0xBC] = 1;
            else moby[0xBC] = (s32)((rand_range(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
            *(U64_0033AC78 *)(vars + 0xE8) = *(U64_0033AC78 *)(moby + 0x38);
            breaks = 0;
        }
        if (breaks) {
            if (*(s16 *)(moby + 0xAA) == 0x1F8) {
                if (!*(u8 **)(h + 0x20) ||
                    (*(s16 *)(*(u8 **)(h + 0x20) + 0xAA) != 71 && *(s16 *)(*(u8 **)(h + 0x20) + 0xAA) != 0) ||
                    held_item[0] != 9)
                    break;
                func_L01_0033C520(moby, 0, h);
                crate_drop(moby);
            } else {
                func_L01_0033C520(moby, *(s16 *)(moby + 0xAA) == 0x1F9, h);
                crate_drop(moby);
            }
            breaks = 0;
        }
        break;
    case 2:
        if (--moby[0xBC] == 255) {
            moby[0xA8] = 255;
            moby[0x20] = 1;
        }
        return;
    /* Explosive blast: a growing ball of damage. */
    case 3:
        if (*(s16 *)(moby + 0xAA) == 0x1F9 && vars[0xFA] < 18) {
            ph = &hit;
            hit.f = 2.0f;
            hit.v = *(Q_0033AC78 *)(moby + 0xC0);
            hit.m = moby;
            hit.zero = 0;
            vec_set_length(&center, moby + 0xE0, 0.5f);
            vec_add_ab(&center, &center, moby + 0x10);
            f = (f32)vars[0xFA] / 17.0f;
            hit.flags = 0x30001;
            ball_damage(&center, 16, moby, ph, f + f);
            hit.flags = 0x30000;
            hero3 = &hero;
            touched = ball_damage(&center, 16, hero3->p25c0, 0, f * 3.0f);
            if (touched)
                blast_damage_apply(moby, &center, ball_touched_mobys, touched, (s32)hero3->p25c0, 0x10000, 0, 0x30000, -1,
                                  4.0f, 1.0f, 1.0f);
            ++vars[0xFA];
            break;
        }
        if (vars[0xF8]) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            if (*(s16 *)(moby + 0xB4) >= 2) *(s16 *)(moby + 0xB4) = 1;
            moby[0x20] = 6;
            if (vars[0xF9] != 255) vars[0xF9] = rand_int(30, 60);
        } else {
            func_L01_0033D188(moby, 1);
            return;
        }
        break;
    /* Waiting to respawn. */
    case 6:
        ++*(s32 *)(vars + 0x130);
        if (vars[0xF9] == 255) return;
        hit.v = *(Q_0033AC78 *)(moby + 0x10);
        *(f32 *)((u8 *)&hit + 8) += 0.5f;
        *(f32 *)((u8 *)&hit + 12) = 1.0f;
        if (sphere_frustum_classify(&hit, (f32)*(s16 *)(moby + 0x32)) != -1 || !fast_subtract_rotations_cf(vars + 0xF9)) break;
        moby[0x7F] = 0;
        if (moby[0x21] == 255) {
            moby_set_state(moby, 1, -1);
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            return;
        }
        GetFirstMobyInGroup(&member, moby[0x21], 0, 0);
        while (member) {
            if (moby != member && !(vec_distance_xy(moby + 0x10, member + 0x10) > 0.1f) && member[0x20] == 1 &&
                !*(u8 **)((member_vars = *(u8 **)(member + 0x68)) + 0xD0)) {
                *(Q_0033AC78 *)(moby + 0x10) = *(Q_0033AC78 *)(member + 0x10);
                *(f32 *)(moby + 0x18) += 1.0f;
                *(u8 **)(member_vars + 0xD0) = moby;
                *(u8 **)(vars + 0xD4) = member;
                *(u8 **)(vars + 0xD0) = 0;
                moby[0x20] = 1;
                moby[0x31] = 1;
                *(u16 *)(moby + 0x34) &= 0xFFFE;
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
                *(u16 *)(moby + 0x34) |= 0x1000;
                break;
            }
            GetNextMobyInGroup(&member, member, 0, 0);
        }
        if (moby[0x20] != 1) {
            *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
            moby[0x20] = 1;
            *(s32 *)(vars + 0xD0) = 0;
            *(s32 *)(vars + 0xD4) = 0;
            moby[0x31] = 1;
            *(u16 *)(moby + 0x34) &= 0xFFFE;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        break;
    /* Fuse lit: blink faster near the end, then break. */
    case 5:
        if (!moby[0xBC]) {
            moby[0xBC] = 149;
            *(U64_0033AC78 *)(vars + 0xE8) = *(U64_0033AC78 *)(moby + 0x38);
        } else if (moby[0xBC] >= 13 && h) {
            moby[0xBC] = (s32)((rand_range(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
        }
        if (moby[0xBC] % 50 == 47 || moby[0xBC] == 11) moby_play_sound(1, 32, moby);
        if (moby[0xBC] % 50 >= 34 || moby[0xBC] < 12) moby_set_colour(moby, 200, 64, 64);
        else *(U64_0033AC78 *)(moby + 0x38) = *(U64_0033AC78 *)(vars + 0xE8);
        if (moby[0xBC] == 1 || hero_state_type[0] == 22) {
            *(U64_0033AC78 *)(moby + 0x38) = *(U64_0033AC78 *)(vars + 0xE8);
            func_L01_0033C520(moby, 1, 0);
            crate_drop(moby);
        }
        moby[0xA8] = 255;
        --moby[0xBC];
        return;
    case 4:
        if (fast_subtract_rotations_cf(moby + 0xBC)) {
            moby[0x20] = 1;
            *(u16 *)(moby + 0x34) &= 0xFFFE;
        }
        break;
    default:
        return;
    }
    moby[0xA8] = 255;
}
/* localdecomp:end func_L01_0033AC78 */
