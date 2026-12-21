#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_read_reaction_sequence();
/* --- end of declarations from other files --- */

/* localdecomp:start mp_read_reaction_sequence */
typedef struct { u8 pad[0x48]; void *sequences[1]; } ReactionModel;
/* mp_read_reaction_sequence: Read the named sequence on a moby's model. Write its per-frame
   speeds, accelerations, limits and nonzero start frame. Leave the outputs alone if the
   sequence lacks reaction data. */
void mp_read_reaction_sequence(void *moby, s32 sequence, f32 *horizontalSpeed, f32 *verticalSpeed, f32 *horizontalAccel, f32 *verticalAccel, f32 *firstLimit, f32 *secondLimit, f32 *extraAccel, u8 *startFrame) {
    u8 frame;
    void *reaction;
    ReactionModel *model;

    model = *(ReactionModel **)((u8 *)moby + 0x24);
    reaction = (*(void **)((u8 *)model->sequences[sequence] + 0x14));
    if (reaction != 0) {
        *horizontalSpeed = (*(f32 *)((u8 *)reaction + 8)) * 0.020000001f;
        *verticalSpeed = (*(f32 *)((u8 *)reaction + 0xC)) * 0.020000001f;
        *horizontalAccel = (*(f32 *)((u8 *)reaction + 0x10)) * 0.00040000001f;
        *verticalAccel = (*(f32 *)((u8 *)reaction + 0x14)) * 0.00040000001f;
        *extraAccel = (*(f32 *)((u8 *)reaction + 4)) * 0.00040000001f;
        *firstLimit = (*(f32 *)((u8 *)reaction + 0x18));
        *secondLimit = (*(f32 *)((u8 *)reaction + 0x1C));
        frame = (*(u8 *)((u8 *)reaction + 1));
        if (frame != 0) {
            *startFrame = frame;
        }
    }
}
/* localdecomp:end mp_read_reaction_sequence */
