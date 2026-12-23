#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00335950 (src/levels/shared/L01_003326A8.c) */
extern s32 *map_path_table_veldin_us[];
extern void walker_set_path(void *, void *, s32, s32);
extern s32 *map_path_table_veldin_us[];
extern void walker_set_path(void *, void *, s32, s32);

/* localdecomp:start func_L01_00335328 */
extern s32 *map_path_table_veldin_us[];
s32 order_update_patrol(u8 *a, u8 *b, u8 *c, u8 *d, s32 t0, u8 *cfg, u8 *vt) {
    extern s32 walker_follow_path_by_index(u8 *, s32);
    extern void walker_set_path(void *, void *, s32, s32);
    s32 old;
    if (*(s32 *)(cfg+0x6c) != -1 && b[0x5e] == 0) {
        old=*(s16 *)(d+0x258);
        if (walker_follow_path_by_index(c,*(s32 *)(cfg+0x6c))) {
            if (cfg[0x13]==3 || cfg[0x13]==4) {
                s32 *path=map_path_table_veldin_us[*(s32 *)(cfg+0x6c)];
                if (*(s16 *)(d+0x25a)==0) {
                    walker_set_path(c,path,path[0]-1,0);
                } else {
                    walker_set_path(c,path,0,0);
                }
            } else {
                b[0x5e]=1;
                a[0xbc]=1;
            }
            if (cfg[0x13]==4) a[0xbc]=1;
        } else if (cfg[0x13]==2 || cfg[0x13]==4) {
            if (*(s16 *)(d+0x258)!=old) a[0xbc]=1;
        }
    }
    if (cfg[0x97]==0) {
        (*(void (**)(u8 *,s32,s32))(vt+0x24))(c,0,10);
    } else {
        (*(void (**)(u8 *,s32,s32))(vt+0x20))(c,0,10);
    }
    return 0;
}
/* localdecomp:end func_L01_00335328 */
