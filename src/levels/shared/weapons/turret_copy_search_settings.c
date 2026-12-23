#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} TurretHandlerIface;
typedef struct {
    s32 a;
    f32 first_radius;
    s32 c;
    f32 second_radius;
} TurretSearchSettings;

typedef struct {
    u8 pad0[0x19E0];
    u8 *f19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    s32 f25C0;
} TurretHeroView;
typedef struct {
    u8 pad0[0x140];
    s32 f140;
    u8 pad144[0x160 - 0x144];
    u8 f160[0x1C8 - 0x160];
    f32 f1C8;
    u8 pad1CC[0x1E0 - 0x1CC];
    u8 f1E0[0x240 - 0x1E0];
    f32 f240;
    u8 pad244[0x274 - 0x244];
    f32 f274;
    f32 f278;
} TurretAimVars;

/* declared by functions of L12_003D2E60.c, which this file was cut from */
extern void moby_anim_cut(void *a0, s32 a1, s32 a2);

/* localdecomp:start func_L12_003D3B00 */

extern void moby_anim_cut(void *a0, s32 a1, s32 a2);

/* Copies the two target search settings from the source moby's pvars into this moby's (positive
   radii only) and restarts animation 0. */
void turret_copy_search_settings(u8 *moby, u8 *source)
{
    TurretSearchSettings *settings = *(TurretSearchSettings **)(source + 104);
    u8 *pvars = *(u8 **)(moby + 104);

    *(s32 *)(pvars + 608) = settings->a;
    if (0.0f < settings->first_radius) {
        *(f32 *)(pvars + 612) = settings->first_radius;
    }
    *(s32 *)(pvars + 616) = settings->c;
    if (0.0f < settings->second_radius) {
        *(f32 *)(pvars + 620) = settings->second_radius;
    }
    moby_anim_cut(moby, 0, 0);
}
/* localdecomp:end func_L12_003D3B00 */
