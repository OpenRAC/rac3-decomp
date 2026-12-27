#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L36_0031D768 */
#include "vu0.h"
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, struct Moby *, s32);
extern s32 timer_tick(u8 *);
extern void vidcomic_bomb_explode(struct Moby *);
extern u8 coll_result[];
/* Moves the bomb by its velocity and applies gravity. It explodes when its path hits a moby or
   solid surface, or when its timer runs out. */
void vidcomic_bomb_fly(struct Moby *moby) {
    struct VidcomicBombFlyVars *velocity = moby->pvar;
    vu0_v4 old_pos;
    vu0_v4 gravity;
    u8 *pos;
    struct CollResult *hit;
    if (velocity != 0) {
        pos = &moby->position;
        {
            vu0_q qp, qd, qs;
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)pos));
            old_pos = *(vu0_v4 *)pos;
            __asm__("vmr32.xyzw %0, $vf0" : "=j"(qd));
            __asm__("lqc2 %0, %1" : "=j"(qs) : "m"(velocity->unk_00));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qs) : "j"(qs), "j"(qp));
            __asm__("sqc2 %1, %0" : "=m"(gravity) : "j"(qd));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)pos) : "j"(qs));
        }
        vec_scale(&gravity, &gravity, 0.0044f);
        vec_sub_ab(velocity, velocity, &gravity);
        if (coll_line(&old_pos, pos, 0x10, moby, 0) != 0) {
            hit = coll_result;
            if (hit->moby != 0 || hit->surface > 0) {
                *(vu0_q *)pos = *(vu0_q *)&hit->pos;
                moby->position.z = moby->position.z + 1.0f;
                vidcomic_bomb_explode(moby);
            }
        } else if (timer_tick(velocity->unk_18) != 0) {
            vidcomic_bomb_explode(moby);
        }
    }
}
/* localdecomp:end func_L36_0031D768 */

/* localdecomp:start func_L36_0031D878 */
__asm__(".extern D_L36_001DC7C8, 4");
__asm__(".extern D_L36_001DC7CC, 4");
__asm__(".extern D_L36_001DC7D0, 4");
__asm__(".extern D_L36_001DC7D4, 4");
__asm__(".extern D_L36_001DC7D8, 4");
__asm__(".extern D_L36_001DC7DC, 4");
__asm__(".extern D_L36_001DC7E0, 2");
__asm__(".extern D_L36_001DC7E4, 2");
__asm__(".extern D_L36_001DC7E8, 2");
__asm__(".extern D_L36_001DC7EC, 2");
__asm__(".extern D_L36_001DC7F0, 2");
__asm__(".extern D_L36_001DC7C0, 4");
__asm__(".extern D_L36_001DC7BC, 4");
__asm__(".extern D_L36_001DC7B8, 4");
extern f32 vidcomic_bomb_explosion_scale;
extern s32 D_L36_001DC7CC;
extern s32 D_L36_001DC7D0;
extern s32 D_L36_001DC7D4;
extern s32 D_L36_001DC7D8;
extern s32 D_L36_001DC7DC;
extern s16 D_L36_001DC7E0;
extern s16 D_L36_001DC7E4;
extern s16 D_L36_001DC7E8;
extern s16 D_L36_001DC7EC;
extern s16 D_L36_001DC7F0;
extern f32 vidcomic_bomb_push_strength;
extern f32 vidcomic_bomb_damage;
extern f32 vidcomic_bomb_damage_radius;
extern u8 hero_position[];
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, struct Moby *, s32, f32, void *);
extern s32 ball_damage(u8 *, s32, struct Moby *, void *, f32);
extern void moby_remove(struct Moby *);
extern s32 explosion_spawn(f32, f32, f32, f32, u8 *, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Explodes the bomb: spawns the explosion, damages what is around it with a push toward the
   hero's side, and removes the moby. */
void vidcomic_bomb_explode(struct Moby *moby) {
    u8 hit_record[0x30];
    vu0_v4 push;
    explosion_spawn(vidcomic_bomb_explosion_scale, 0.0f, 0.0f, 0.0f, 
                      &moby->position, D_L36_001DC7CC, D_L36_001DC7D0, D_L36_001DC7D4, D_L36_001DC7D8, D_L36_001DC7DC, D_L36_001DC7E0, D_L36_001DC7E4,
                      D_L36_001DC7E8, D_L36_001DC7EC, D_L36_001DC7F0, 0, 1, 0, 0, 0,
                      0x804020, 0x806040, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F804020, 0x28802020, 0x602010, 0);
    vec_sub_ab(&push, hero_position, &moby->position);
    vec_set_length(&push, &push, vidcomic_bomb_push_strength);
    damage_info_fill(hit_record, moby, 0x10001, vidcomic_bomb_damage, &push);
    ball_damage(&moby->position, 0x10001, moby, hit_record, vidcomic_bomb_damage_radius);
    moby_remove(moby);
}
/* localdecomp:end func_L36_0031D878 */
