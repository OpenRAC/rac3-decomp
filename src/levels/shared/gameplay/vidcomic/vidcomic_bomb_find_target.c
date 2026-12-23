#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034EDE0 */
typedef struct { u8 pad[0x10]; u8 x10[0x9A]; s16 xAA; } VidcomicBombTarget;
typedef struct { u8 pad[0x10]; u8 x10[0x10]; } VidcomicBombSeeker;
__asm__(".extern D_L30_001DD5E8, 4");
__asm__(".extern D_L30_001DF2C0, 4");
extern f32 vidcomic_bomb_search_range;
extern s32 frame_counter;
extern VidcomicBombTarget *vidcomic_bomb_noted_targets[4] __attribute__((section(".sdata")));
extern s32 vidcomic_bomb_noted_target_frames[4] __attribute__((section(".sdata")));
extern VidcomicBombTarget *coll_hit_mobys_vidcomic[];
extern f32 vec_distance(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 ball_damage(s32, s32, f32, s32, s32);

/* Finds what the bomb should home on: the nearest visible one of four recently noted targets,
   else the nearest visible class 0x1946 moby in range. Returns 0 when there is none. */
VidcomicBombTarget *vidcomic_bomb_find_target(VidcomicBombSeeker *moby) {
    f32 best_distance = vidcomic_bomb_search_range;
    VidcomicBombTarget *target = 0;
    s32 found = 0;
    s32 i;
    s32 j;
    s32 count;
    VidcomicBombTarget *candidate;

    for (i = 0; i < 4; i++) {
        if (vidcomic_bomb_noted_targets[i] != 0
            && vec_distance(moby->x10, vidcomic_bomb_noted_targets[i]->x10) < best_distance
            && vidcomic_bomb_noted_target_frames[i] >= frame_counter - 10
            && coll_line(moby->x10, vidcomic_bomb_noted_targets[i]->x10, 2, moby, 0) == 0) {
            target = vidcomic_bomb_noted_targets[i];
            found = 1;
            best_distance = vec_distance(moby->x10, target->x10);
        }
    }
    if (found) {
        return target;
    }
    {
        count = ball_damage((s32)moby->x10, 1, vidcomic_bomb_search_range, (s32)moby, 0);
        for (j = 0; j < count; j++) {
            candidate = coll_hit_mobys_vidcomic[j];
            if (candidate != 0 && candidate->xAA == 0x1946
                && vec_distance(moby->x10, candidate->x10) < best_distance
                && coll_line(moby->x10, candidate->x10, 2, moby, 0) == 0) {
                target = candidate;
                best_distance = vec_distance(moby->x10, candidate->x10);
                found = 1;
            }
        }
    }
    return found ? target : 0;
}
/* localdecomp:end func_L30_0034EDE0 */
