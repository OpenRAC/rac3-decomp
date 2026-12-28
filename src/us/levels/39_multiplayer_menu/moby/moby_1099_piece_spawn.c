#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/multiplayer_menu.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L39_00537208 */
extern struct Moby *moby_spawn_us(s32, s32);
extern float rand_range_mp_us(float, float);
extern void moby_update_bounds_us(struct Moby *);
extern f32 D_001DF610_sda;
__asm__(".extern D_001DF610_sda, 4");
extern s32 frame_count_mp_us;

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2544];
    /* 0x2544 */ u16 unk_2544;
} Moby1099PieceSpawnData;


/* Spawns a moby of class 0x1099, sets its colour, scale, position and random spin fields from the
 * arguments and a source record, updates its bounds, and returns it (or 0). */
struct Moby *moby_1099_piece_spawn_us(s32 a0, Moby1099PieceSpawnData *a1, u8 *a2, u8 *a3, s32 a4, s32 a5) {
    struct Moby *obj = moby_spawn_us(0x1099, 0x80);
    struct ClassL39_00537208Vars *state;
    f32 second;
    s32 d;
    if (obj != 0) {
        state = obj->pvar;
        obj->update_dist = 0xFF;
        obj->draw_dist = 0x7F;
        *(s32 *)&obj->parent = a0;
        obj->scale = obj->scale * 0.5f;
        obj->in_view = 1;
        obj->state = 0;
        state->unk_36 = 0;
        if (a4 != 0) {
            obj->scale = obj->pclass->scale * D_001DF610_sda;
            *(vu0_q *)&state->unk_00 = *(vu0_q *)a3;
            state->unk_51 = 1;
            state->unk_74 = a5;
        }
        state->unk_7C = a1->unk_2544;
        *(s32 *)&obj->guber = *(s32 *)a1;
        obj->glow_color = 0;
        obj->mode_flags |= 0x10;
        *(vu0_q *)&obj->position = *(vu0_q *)a2;
        state->unk_38 = rand_range_mp_us(DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        second = rand_range_mp_us(DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        d = frame_count_mp_us;
        state->second = second;
        state->unk_6C = state->unk_70 = state->unk_60 = state->unk_64 = 0.0f;
        state->unk_5C = d;
        state->unk_68 = -1;
        obj->collision = 0;
        moby_update_bounds_us(obj);
    }
    return obj;
}
/* localdecomp:end func_L39_00537208 */
