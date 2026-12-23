#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

typedef int s128_00341C10 __attribute__((mode(TI)));
typedef union {
    s128_00341C10 q;
    f32 f[4];
} ShieldMatrixRow;
typedef struct {
    u8 a;
    u8 b;
    u8 pad[238];
} WeaponLevelRow;
typedef struct {
    u8 pad0[16];
    u8 pos[20];
    s32 active;
    s32 visible;
    s32 target;
} MiniturretGloveVars;
typedef struct {
    char pad0[0x20];
    unsigned char b32;
} Obj;
typedef struct { u8 pad[0x1A]; s16 x1A; } V_347888;
typedef struct { u8 pad[0x68]; V_347888 *x68; } FluxShotMoby;

typedef struct {
    u8 pad0[0x170];
    f32 f170;
    u8 pad1[0x109C];
    s32 f1210;
    u8 pad2[0x13B0];
    s32 f25C4;
    u8 pad3[0x25];
    u8 b25ED;
    u8 pad4[0x2CE];
    s32 f28BC;
} MiniturretHeroFields;

extern u8 hero_us[];
extern void func_003BDA38(s32 a, s32 b, void *c);
/* localdecomp:start func_L01_00343088 */
extern u8 *hero_pad_us;
extern s32 megaturret_list_count_us[];
extern void lob_velocity(void *out, void *in, s32 a, s32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 throw_landing_find_us(f32 h, void *a, void *b, void *c, void *d, void *e, s32 f, s32 g);
extern s32 func_00388398(void *);
extern void func_0039FE80(s32, s32, void *);
extern s32 ammo_use(s32, s32);
extern s32 ammo_get(s32);
extern void hero_fire_anim_us(s32);
extern void hero_fire_stop(void);
extern void megaturret_turret_spawn_us(void *, void *, void *);
extern void megaturret_marker_draw(u8 *);
extern void func_L01_004026A0_00343928(void (*)(u8 *), u8 *);

/* megaturret_update: steps the megaturret moby: computes a lob trajectory and landing point, fires
 * when the hero presses its button with enough ammo (ammo_use, megaturret_turret_spawn), cycling
 * through reload states, and queues its marker draw. */
void megaturret_update_us(u8 *owner) {
    f32 origin[4];
    f32 target[4];
    u8 *context = *(u8 **)(owner + 0x68);
    s32 allowed;
    u8 *base;
    u8 *base2;

    func_003BDA38((s32)owner, 0, origin);
    lob_velocity(target,origin, 0, 0, 1.5f, 11.0f, 0.25f, 0.0030555557f);
    allowed = 1;
    *(s32 *)(context + 0x24) = throw_landing_find_us(0.0030555557f, origin, target, context, context + 0x10, owner, 0, 0);

    base = hero_us;
    if (*(s32 *)(base +0x25C4) == 29) {
        if (!func_00388398(base +0x28BC))
            allowed = 0;
    } else {
        *(s32 *)(base +0x28BC) = 40;
    }

    switch (owner[0x20]) {
    case 0:
        owner[0x20] = 1;
        *(s32 *)(context + 0x24) = 0;
        /* Fall through. */
    case 1:
        base2 = hero_us;
        if ((*(s32 *)(hero_pad_us + 0x1A4) & *(s32 *)(base2 + 0x1210)) && !base2[0x25ED] && allowed && megaturret_list_count_us[0] < 6) {
            if (ammo_use(-1, 1)) {
                hero_fire_anim_us(-1);
                owner[0x20] = 2;
                *(s32 *)(context + 0x20) = 20;
            } else {
                func_0039FE80(2, 0, owner);
            }
        } else if (!(ammo_get(-1) && megaturret_list_count_us[0] < 7)) {
            u8 *base3 = hero_us;
            if (*(s32 *)(hero_pad_us + 0x1A4) & *(s32 *)(base3 + 0x1210)) {
                func_0039FE80(2, 0, owner);
            }
        }
        break;
    case 2:
        if (func_00388398(context + 0x20)) {
            func_0039FE80(0, 0, owner);
            megaturret_turret_spawn_us(owner, origin, target);
            hero_fire_stop();
            owner[0x20] = 3;
            *(s32 *)(context + 0x20) = 10;
        }
        break;
    case 3:
        if (func_00388398(context + 0x20))
            owner[0x20] = 1;
        break;
    }
    func_L01_004026A0_00343928(megaturret_marker_draw, owner);
}
/* localdecomp:end func_L01_00343088 */
