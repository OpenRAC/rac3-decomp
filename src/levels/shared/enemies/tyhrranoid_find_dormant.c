#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L13_003AF7F0 */
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x89];
    s16 hAA;
    u8 padAC[0x54];
} TyhrranoidGroupMember;
extern s16 *moby_groups[];
extern s32 moby_group_last_index;
__asm__(".extern D_L13_001DF5D8, 16");
extern TyhrranoidGroupMember *moby_array;
__asm__(".extern D_L13_001DF59C, 16");
/* Returns the first class 0x1B39 moby in group g that is in the dormant state 0x25, or 0 if
   there is none. */
TyhrranoidGroupMember *tyhrranoid_find_dormant(s32 group) {
    s16 *member = moby_groups[group];

    while ((group & 0xFF) != 0xFF && group <= moby_group_last_index && member != 0 && (member[-1] >= 0 || member == moby_groups[group])) {
        TyhrranoidGroupMember *moby = &moby_array[*member & 0x7FFF];
        if (moby == 0) break;
        if (moby->hAA == 0x1B39 && moby->b20 == 0x25) {
            return moby;
        }
        member++;
    }
    return 0;
}
/* localdecomp:end func_L13_003AF7F0 */

/* localdecomp:start func_L13_003AF8C0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_003AF8C0;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } TyhrranoidClassView;
typedef struct DormantTyhrranoidMoby {
    char p0[0x23];
    u8 b23;
    TyhrranoidClassView *f24;
    char p28[4];
    f32 f2c;
    char p30[4];
    u16 f34;
    char p36[0x32];
    struct DormantTyhrranoidVars *f68;
    char p6c[0x2c];
    s32 f98;
} DormantTyhrranoidMoby;
typedef struct { char p0[0x10]; W4_003AF8C0 f10; char p1[0xa0]; W4_003AF8C0 fC0; char p2[0x20]; W4_003AF8C0 fF0; } R_003AF8C0;
typedef struct DormantTyhrranoidVars {
    char p0[0x200];
    f32 f200;
    char p1[0x3D8 - 0x204];
    s32 f3D8;
    f32 f3DC;
} DormantTyhrranoidVars;

extern f32 tyhrranoid_appear_forward_speed;
__asm__(".extern D_L13_001DE6F0, 4");
extern f32 tyhrranoid_appear_start_scale;
__asm__(".extern D_L13_001DE6F4, 4");
extern f32 tyhrranoid_appear_start_alpha;
__asm__(".extern D_L13_001DE6FC, 4");
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_scale(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);

/* Brings a dormant Tyhrranoid in at the given position and yaw: restores collision, starts it
   small and transparent with a forward velocity, and enters the appearing state 0x26. */
void tyhrranoid_appear(DormantTyhrranoidMoby *moby, W4_003AF8C0 *position, f32 yaw, s32 value) {
    W4_003AF8C0 rotation;
    DormantTyhrranoidVars *pvars;

    qzero(&rotation);
    pvars = (DormantTyhrranoidVars *)moby->f68;
    rotation.z = yaw;
    ((R_003AF8C0 *)moby)->f10 = *position;
    ((R_003AF8C0 *)moby)->fF0 = rotation;
    mat3_from_euler_vu0((char *)moby + 0xC0, &rotation);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->f3DC = tyhrranoid_appear_start_scale;
    moby->f2c = moby->f24->f24 * pvars->f3DC;
    pvars->f3D8 = value;
    vec_scale((char *)pvars + 0x1F0, (char *)moby + 0xC0, tyhrranoid_appear_forward_speed * 0.020000001f);
    pvars->f200 = tyhrranoid_appear_forward_speed * 0.020000001f;
    moby->b23 = (s32)(tyhrranoid_appear_start_alpha * 0.020000001f * 127.0f);
    moby->f34 |= 0x2800;
    moby_set_state(moby, 0x26, 0);
}
/* localdecomp:end func_L13_003AF8C0 */
