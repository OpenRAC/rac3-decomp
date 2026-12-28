#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "structs/globals_movie.h"

/*
 * NTSC-U version of `moby_glows_update_mp`. Constants changed from PAL to NTSC-U: 0.0733038 ->
 * 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538.
 */
/* localdecomp:start func_L39_0059CC68 */


extern struct ScenePlayerMp D_L39_0025CFC0_0059CC68;
extern f32 D_001D7500_sda;
__asm__(".extern D_001D7500_sda, 4");
extern f32 D_L39_00242D94_0059CC68;
extern f32 D_L39_00242D98_0059CC68;
extern void func_L01_003E8B20_0059CC68(void);
extern void func_L01_0044EB38_0059CC68(void *, void *, s32, s32, f32);
extern void func_L01_00402498_0059CC68(void *, void *);
extern void func_L01_00421438_0059CC68(void);

/* Adds per-frame glow effects to the mobys in the list `scene_player_mp`, choosing the color and
   pulse rate by class; class 0xE29 instead gets mode bit 0x800. */
void moby_glows_update_mp_us(void) {
    s32 i;
    struct Moby *o;
    s32 t;

    func_L01_003E8B20_0059CC68();
    for (i = 0; i < D_L39_0025CFC0_0059CC68.count; i++) {
        o = D_L39_0025CFC0_0059CC68.arr_1A0[i];
        if (o != 0) {
            if (o->oclass == 0xE29) {
                o->mode_flags |= 0x800;
            }
            t = o->oclass;
            if (t == 0xFA0) {
                if (o->pvar != 0) {
                    func_L01_0044EB38_0059CC68(o, o->pvar + 0xC, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
                }
            } else if (t == 0x1DEE || t == 0x19BC) {
                func_L01_0044EB38_0059CC68(o, &D_001D7500_sda, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (t == 0x1977) {
                func_L01_0044EB38_0059CC68(o, &D_L39_00242D94_0059CC68, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (t == 0x1766) {
                func_L01_0044EB38_0059CC68(o, &D_L39_00242D98_0059CC68, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
                func_L01_00402498_0059CC68(func_L01_00421438_0059CC68, o);
            }
        }
    }
}
/* localdecomp:end func_L39_0059CC68 */
