#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"

/*
 * NTSC-U version of `mine_flatten_velocity` in src/levels/shared/weapons/mine_aim_marker_draw.c.
 * Constants changed from PAL to NTSC-U: 0.020944 -> 0.0174533; 0.0628319 -> 0.0523599.
 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(struct Moby *);
extern f32 rand_range_mp_us(f32, f32);
extern s32 frame_count_mp_us;

/* localdecomp:start func_L39_0053B370 */
#include "vu0.h"


extern s16 player_mine_lists_mp_us[][64];
extern u8 *mp_moby_instances_us;
extern s32 D_L39_0024AEC0_0053B370[] __attribute__((section(".sdata")));
extern s32 D_001D5BCC_sda_0053B370;
extern s32 D_L39_0024AEB8_0053B370;
__asm__(".extern D_001D5BCC_sda_0053B370, 4");
__asm__(".extern D_L39_0024AEB8_0053B370, 4");
extern f32 vec_distance_squared(void *, void *);
extern s32 rand_below_mp_us(s32);


/* from `mine_spawn_lobbed` (same spawn sequence) */
struct Moby *mine_spawn_held_us(s32 a0, struct MineSpawnHeldRecord *a1, vu0_q *a2) {
    struct Moby *p;
    struct MineVars *q;
    struct MineSpawnHeldVictim *best;
    s32 count;
    s32 n;
    s32 row;
    s32 i;
    struct MineSpawnHeldOther *m;
    s32 idx;

    p = moby_spawn_us(0x1099, 0x80);
    if (p != 0) {
        q = p->pvar;
        if (D_001D5BCC_sda_0053B370 == 0x30) {
            D_L39_0024AEB8_0053B370 = 0x20;
        }
        p->update_dist = 0xFF;
        p->draw_dist = 0x40;
        p->scale *= 0.5f;
        p->in_view = 1;
        *(s32 *)&p->parent = a0;
        p->state = 0;
        q->unk_36 = 0;
        qzero(q);
        q->start_tick = 0;
        q->unk_51 = 0;
        q->player_index = a1->unk_2544;
        *(s32 *)&p->guber = a1->collector_uid;
        idx = a1->team;
        p->mode_flags |= 0x10;
        p->glow_color = D_L39_0024AEC0_0053B370[idx];
        *(vu0_q *)&p->position = *a2;
        q->unk_38 = rand_range_mp_us(DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        {
            s32 d;
            f32 t = rand_range_mp_us(DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
            f32 z = 0.0f;
            d = frame_count_mp_us;
            q->unk_64 = z;
            q->unk_3C = t;
            q->unk_60 = z;
            q->unk_70 = z;
            q->unk_6C = z;
            q->unk_5C = d;
            q->unk_68 = -1;
        }
        p->collision = 0;
        if (a1 != 0) {
            if ((a1->unk_1A08 & 0xFFFF0000) != 0 || a1->look_cam_mode == 2 || a1->unk_2488 != 0) {
                p->mode_flags |= 0x41;
            }
        }
        if (a1->is_local != 0) {
            best = 0;
            count = 0;
            n = rand_below_mp_us(10);
            for (row = 0; row < 8; row++) {
                for (i = 1; i <= player_mine_lists_mp_us[row][0]; i++) {
                    m = mp_moby_instances_us + player_mine_lists_mp_us[row][i] * 256;
                    if (m != 0 && m->unk_20 != 0xFE && m->unk_20 != 0xFD && m->unk_BC == 0
                        && ((MineSpawnHeldOtherUnk68 *)m->unk_68)->unk_5C != -1 && m != p
                        && (*(unsigned long *)&m->unk_20 & 0x16) == 6) {
                        if (vec_distance_squared(&m->unk_10, &p->position) < 900.0f) {
                            if (count == n) {
                                best = m;
                            }
                            count++;
                        }
                    }
                }
            }
            if (count > 10 && best != 0) {
                ((MineSpawnHeldVictimUnk68 *)best->unk_68)->unk_5C = -2;
                best->unk_30 = 0xFF;
            }
        }
        moby_update_bounds_us(p);
    }
    return p;
}
/* localdecomp:end func_L39_0053B370 */
