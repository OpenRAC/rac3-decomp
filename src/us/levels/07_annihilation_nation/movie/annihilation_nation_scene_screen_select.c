#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/shared_movie_records.h"
#include "structs/movie_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_004218C0 */
typedef struct {
    u8 pad0[0x30];
    u32 state;
    s32 unk_34;
} State;
typedef struct {
    u8 pad0[0x40];
    s32 unk_40;
} RecE;

extern AnnihilationNationSceneScreenSelectBase D_L07_002E8560;
extern State D_L07_001E6200;
extern RecE D_L07_002E85B0;
extern RecE D_L07_002E8620;
extern RecE D_L07_002E8680;
extern RecE D_L07_002E86E0;
extern RecE D_L07_002E88A0;
extern s32 level_current_us;
extern u8 annihilation_cutscene_screen_quad_buffer;
extern f32 annihilation_cutscene_screen_u_scale;
extern u8 annihilation_cutscene_screen_noise_full;
extern u8 annihilation_screen_picture_b;
extern u8 annihilation_screen_picture_a;
extern s32 annihilation_screen_picture_c;
extern s32 D_L07_001D6B74;
extern struct Moby *D_L07_001DF41C_004218C0;
extern struct Moby *annihilation_moby_end_us;
__asm__(".extern D_L07_001D6AB0, 4");
__asm__(".extern D_L07_001D6B44, 4");
__asm__(".extern D_L07_001D6AA5, 1");
__asm__(".extern D_L07_001D6B88, 4");
__asm__(".extern D_L07_001D6B70, 4");
__asm__(".extern D_L07_001D6BA0, 4");
extern void cutscene_screen_setup_us(void *, void *, s32, s32, s32, s32, s32);
extern void cutscene_screen_setup_corners_us(void *, void *, s32, s32);

/* Selects a record to show from a table by the global state and mode (f30, f34), sets a pointer and
 * flags in a global base, then calls `cutscene_screen_setup_us` or `cutscene_screen_setup_corners_us` on it, or loops over
 * matching objects in mode 4. */
void annihilation_nation_scene_screen_select_us(void) {
    RecE *rec = 0;
    struct Picture *extra = 0;
    struct CutsceneScreenSetupRecord *rec2 = 0;
    struct Moby *o;
    s32 n;

    annihilation_cutscene_screen_u_scale = 1.0f;
    D_L07_002E8560.unk_20 = &annihilation_cutscene_screen_quad_buffer;
    D_L07_002E8560.unk_30 = 1;
    annihilation_cutscene_screen_noise_full = 0;
    if (level_current_us == 7) {
        switch (D_L07_001E6200.state) {
        case 0:
            rec2 = &D_L07_002E85B0;
            extra = (D_L07_001E6200.unk_34 <= D_L07_001D6B74) ? &annihilation_screen_picture_a : &annihilation_screen_picture_b;
            break;
        case 1:
            rec = &D_L07_002E8620;
            break;
        case 2:
            rec = &D_L07_002E8680;
            break;
        case 3:
            if (D_L07_001E6200.unk_34 >= annihilation_screen_picture_c) {
                extra = &annihilation_screen_picture_c;
                rec2 = &D_L07_002E85B0;
            }
            break;
        case 4:
            o = D_L07_001DF41C_004218C0;
            D_L07_002E8560.unk_20 = &D_L07_002E86E0;
            rec = &D_L07_002E88A0;
            n = 0;
            for (; o < annihilation_moby_end_us; o = (struct Moby *)((u8 *)o + 0x100)) {
                if (o != 0 && o->oclass == rec->unk_40) {
                    cutscene_screen_setup_us(rec, 0, 0, 0, (s32)o, 7, n);
                    n++;
                }
            }
            rec = 0;
            break;
        }
    }
    if (rec != 0) {
        cutscene_screen_setup_us(rec, extra, 0, 0, 0, 1, 0);
    } else if (rec2 != 0) {
        cutscene_screen_setup_corners_us(rec2, extra, 0, 0);
    }
}
/* localdecomp:end func_L07_004218C0 */
