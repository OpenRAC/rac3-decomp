#include "common.h"

/* localdecomp:start func_L39_00656DB0 */
typedef struct {
    u8 p0[0xA0];
    u8 position[0x1A14 - 0xA0];
    u8 is_local;
    u8 p1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 p24CA[0x2548 - 0x24CA];
    s32 team;
} O_00656DB0;
typedef struct {
    u8 p0[0x200];
    s32 w200;
    s32 w204;
    s32 w208;
} S_00656DB0;
extern O_00656DB0 *D_L39_0024CE20[2];
__asm__(".extern D_L39_0024CE20, 16");
extern S_00656DB0 D_L39_00352940;
extern f32 func_L01_0040E548(void *, void *);

/* Run when a multiplayer hero crouches, against every other player. For opponents it bumps one
   counter when the other one is the local player in slot 0 and within 2.25 units, else another
   when this hero is that player and within 1.5 units; a third counts the second case with a
   teammate within 2.5 units. Probably statistics for crouching next to opponents. */
void func_L39_00656DB0(O_00656DB0 *hero) {
    s32 i;
    s32 teammates_near = 0;
    s32 near_opponent = 0;
    for (i = 0; i < 8; i++) {
        O_00656DB0 *other = D_L39_0024CE20[i];
        f32 dist_sq;
        if (other == 0) {
            continue;
        }
        if (other != hero) {
            dist_sq = func_L01_0040E548(&hero->position[0], &other->position[0]);
            if (D_L39_0024CE20[i]->team != hero->team) {
                if (other->is_local != 0 && other->b24C9 == 0 && dist_sq < 5.0625f) {
                    D_L39_00352940.w204++;
                } else if (hero->is_local != 0 && hero->b24C9 == 0 && dist_sq < 2.25f) {
                    D_L39_00352940.w200++;
                    near_opponent = 1;
                }
            } else if (dist_sq < 6.25f) {
                teammates_near++;
            }
        }
    }
    if (near_opponent != 0 && teammates_near > 0) {
        D_L39_00352940.w208++;
    }
}
/* localdecomp:end func_L39_00656DB0 */
