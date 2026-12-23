#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/movie/movie_display_start_mp.h"

/* localdecomp:start func_L39_00608FE0 */
__asm__(".extern D_001D5C90_sda, 4");
extern int mp_sce_gs_sync_v(int);
extern int video_mode_flag_mp;
extern volatile s32 movie_display_on_mp;
__asm__(".extern D_L39_0024CC28, 16");
extern volatile s32 movie_blank_count_mp;
__asm__(".extern D_L39_0024CC2C, 16");

/* Waits while the vertical sync routine returns value (unless D_001D5C90 is set), then turns
   movie frame display on and zeroes the blank counter. */
void movie_display_start_mp(int field)
{
    while (mp_sce_gs_sync_v(0) == field && video_mode_flag_mp == 0) {}
    movie_display_on_mp = 1;
    movie_blank_count_mp = 0;
}
/* localdecomp:end func_L39_00608FE0 */
