#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L19_003ADEF0 */
typedef struct { u8 pad[0x3C0]; s32 a[2]; } SoldierVoicePvars;
typedef struct { u8 pad24[0x24]; s32 x24; u8 pad28[0x44]; s32 x6C; u8 pad70[0x24]; s32 x94; } SoundStreamState;
extern SoundStreamState sound_stream_state_us;
extern s32 soldier_pain_line_frame_us;
extern s32 soldier_combat_line_frame_us;
extern s32 soldier_pain_line_index_us;
extern s32 soldier_combat_line_index_us;
__asm__(".extern D_L19_001E1970, 16");
extern s32 soldier_combat_line_order_us;
extern s32 frame_counter_thran_us;
extern s32 D_L19_001DED64;
extern s32 func_0037E1D8(s32);
extern void func_0039DAE0(s32, u8 *);

void soldier_voice_line_us(u8 *obj, s32 mode) {
    u8 *p = *(u8 **)(obj + 0x68);
    s32 sel;

    if (sound_stream_state_us.x6C != 0)
        return;
    if (sound_stream_state_us.x24 != -1)
        return;
    if (sound_stream_state_us.x94 != 0)
        return;
    sel = -1;
    if (mode == 0 && func_0037E1D8(2) == 0 && soldier_pain_line_frame_us + 1200 < frame_counter_thran_us) {
        sel = ((SoldierVoicePvars *)p)->a[soldier_pain_line_index_us];
        soldier_pain_line_index_us = soldier_pain_line_index_us + 1;
        if (soldier_pain_line_index_us >= 2)
            soldier_pain_line_index_us = 0;
        soldier_pain_line_frame_us = frame_counter_thran_us;
    } else if (mode == 1) {
    } else if (mode == 2) {
        if (func_0037E1D8(2) == 0 && soldier_combat_line_frame_us + 600 < frame_counter_thran_us) {
            sel = (&soldier_combat_line_order_us)[soldier_combat_line_index_us++];
            if (soldier_combat_line_index_us >= 5)
                soldier_combat_line_index_us = 0;
            soldier_combat_line_frame_us = frame_counter_thran_us;
        }
    }
    if (sel != -1) {
        func_0039DAE0(sel + 2000, obj);
        D_L19_001DED64 = 1;
    }
}
/* localdecomp:end func_L19_003ADEF0 */
