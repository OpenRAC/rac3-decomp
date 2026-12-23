#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "names/variants/levels/23_holostar_studios_clank/movie/cutscene_screen_init_holostar.h"
typedef struct { u8 p0[0x20]; void *f20; u8 p24[0xC]; s32 f30; } HolostarScreenConfig;

/* localdecomp:start func_L23_00406898 */
extern f32 cutscene_screen_u_scale;
extern u8 cutscene_screen_quad_buffer;
extern u8 cutscene_screen_noise_full;
extern HolostarScreenConfig cutscene_screen_config_holostar;
extern u8 cutscene_screen_data_holostar[];
extern s32 D_L23_001E5DB0[];
extern u32 level_current;
__asm__(".extern D_001D545C_00406898, 16");
extern void cutscene_screen_setup(void *, s32, s32, s32, s32, s32, s32);
/* Sets up cutscene globals; in level 23, when the word at D_L23_001E5DB0 is 0, it also calls
   `cutscene_screen_setup` on the data at `cutscene_screen_data_holostar`. */
void cutscene_screen_init_holostar(void) {
    u8 *data;
    cutscene_screen_u_scale = 1.0f;
    cutscene_screen_config_holostar.f20 = &cutscene_screen_quad_buffer;
    cutscene_screen_config_holostar.f30 = 1;
    data = 0;
    cutscene_screen_noise_full = 0;
    if (level_current == 23 && D_L23_001E5DB0[0] == 0) {
        data = cutscene_screen_data_holostar;
    }
    if (data != 0) cutscene_screen_setup(data, 0, 0, 0, 0, 1, 0);
}
/* localdecomp:end func_L23_00406898 */
