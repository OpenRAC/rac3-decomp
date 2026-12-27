#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 pad[0x3E];
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 f4c;
} T50;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 fc;
} T10;
typedef struct {
    /* 0x00 */ s32 pad[7];
    /* 0x1C */ s32 f1c;
} T20;

/* localdecomp:start func_L39_005FF5E8 */
extern T50 D_L39_002C28C0[64];
extern T10 D_L39_002C3CC0[32];
extern T20 gravity_slots_mp[128];
extern s32 D_L39_002C42D0[65];
extern s32 D_L39_002C3EC0[];
extern u8 *display_moby;
extern s32 D_L39_0024CB80;
extern s32 D_L39_0024CB84;
__asm__(".extern D_L39_0024CB84, 4");
extern struct Moby *display_moby_spawn(void *, s32);
extern void collect_class135_f_objects(void);
/* Clears the pools of the projectile effects, spawns their helper moby hidden from update and
   collects the class 0x135F mobys. */
void projectile_fx_init_mp(void) {
    f32 v[4];
    s32 i;
    struct Moby *moby;
    s32 m;
    T50 *p;
    for (i = 0; i < 64; i++) {
        T50 *e = &D_L39_002C28C0[i];
        e->unk_01 = 0;
        e->unk_40 = 0;
    }
    for (i = 31; i >= 0; i--) D_L39_002C3CC0[i].unk_04 = 0;
    for (i = 127; i >= 0; i--) gravity_slots_mp[i].f1c = 0;
    m = -1;
    for (i = 63; i >= 0; i--) D_L39_002C42D0[i] = m;
    *(vu0_q *)v = 0;
    D_L39_002C42D0[64] = 0;
    D_L39_002C3EC0[0x100] = 0;
    v[0] = 5.0f;
    v[1] = 5.0f;
    v[2] = 5.0f;
    v[3] = 1.0f;
    moby = display_moby_spawn(v, 0);
    display_moby = moby;
    moby->collision = 0;
    *(u16 *)&moby->mode_flags |= 2;
    D_L39_0024CB80 = 0;
    D_L39_0024CB84 = 0;
    collect_class135_f_objects();
}
/* localdecomp:end func_L39_005FF5E8 */
