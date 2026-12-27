#include "common.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/shared_movie_records.h"
#include "structs/movie_types.h"

/* localdecomp:start func_L14_0040B7B8 */
typedef struct {
    u8 pad0[0x30];
    s32 unk_30;
    s32 unk_34;
} State;
typedef struct {
    u8 pad0[0x38];
    s32 lo;
    s32 hi;
} Rec;

extern AnnihilationNationSceneScreenSelectBase D_L14_002E85A0;
extern State D_L14_001E6480_0040B7B8;
extern Rec D_L14_002E8710;
extern Rec D_L14_002E8650;
extern Rec D_L14_002E85F0;
extern Rec D_L14_002E86B0;
extern s32 level_current_us;
extern u8 D_L14_001D6AB0;
extern f32 D_L14_001D6B44;
extern u8 D_L14_001D6AA5;
extern u8 D_L14_001D6B70;
__asm__(".extern D_L14_001D6AB0, 4");
__asm__(".extern D_L14_001D6B44, 4");
__asm__(".extern D_L14_001D6AA5, 1");
__asm__(".extern D_L14_001D6B70, 4");
extern void cutscene_screen_setup_us(void *, void *, s32, s32, s32, s32, s32);

/* Selects a record from several tables by a level value (only when level id is 0xE and its state is
 * 1) and passes it to `cutscene_screen_setup_us`; also sets a few globals. */
void koros_scene_table_select_us(void) {
    Rec *rec = 0;
    struct Picture *extra = 0;

    D_L14_001D6B44 = 1.0f;
    D_L14_002E85A0.unk_20 = &D_L14_001D6AB0;
    D_L14_002E85A0.unk_30 = 1;
    D_L14_001D6AA5 = 0;
    if (level_current_us == 0xE && D_L14_001E6480_0040B7B8.unk_30 == 1) {
        if (D_L14_001E6480_0040B7B8.unk_34 >= D_L14_002E8710.lo && D_L14_001E6480_0040B7B8.unk_34 <= D_L14_002E8710.hi) {
            extra = &D_L14_001D6B70;
            rec = &D_L14_002E8710;
        } else if (D_L14_001E6480_0040B7B8.unk_34 < D_L14_002E8650.lo) {
            rec = &D_L14_002E85F0;
        } else if (D_L14_001E6480_0040B7B8.unk_34 < D_L14_002E86B0.lo) {
            rec = &D_L14_002E8650;
        } else {
            rec = &D_L14_002E86B0;
        }
    }
    if (rec != 0) {
        cutscene_screen_setup_us(rec, extra, 0, 0, 0, 1, 0);
    }
}
/* localdecomp:end func_L14_0040B7B8 */
