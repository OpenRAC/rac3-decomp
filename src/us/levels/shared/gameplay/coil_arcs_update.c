#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0030A670 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
typedef int q128_003090E0 __attribute__((mode(TI)));
typedef struct {
    union {
        q128_003090E0 q;
        f32 f[4];
    } v;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
} Query_003090E0;
#include "vu0.h"
typedef struct {
    u8 pad0[140];
    s32 a;
    u8 pad1[16];
} StormArcOwnerView;
extern StormArcOwnerView storm_arcs_us[30];
#include "vu0.h"
extern StormArcOwnerView storm_arcs_us[30];

/* localdecomp:start func_L01_0030A3D0 */
typedef struct {
    vu0_v4 first, second, start, end;
    f32 phase[3], rate[3], scale[3];
    f32 phase2[3], rate2[3], scale2[3];
    s32 delay; u8 *owner, *target;
    s32 timer, duration, done;
} StormArc;
typedef struct { u8 pad[0x70]; f32 damage; u8 tail[0x7C]; } StormArcWeaponRow;
typedef struct { u8 pad[0x10]; u8 weapon; } StormWeaponSelection;
extern StormArcOwnerView storm_arcs_us[30];
extern StormArcWeaponRow weapon_table_l01_us[];
extern StormWeaponSelection item_weapon_rows_us;
void coil_arcs_update_us(u8 *object) {
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern u8 *func_0037E0B8(void *);
    extern void moby_gravity_up(u8 *, f32 *, s32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern s32 func_00388398(void *);
    extern void func_00388830(void *, void *, f32);
    extern void damage_info_fill(void *, u8 *, s32, f32, void *);
    extern void damage_queue(u8 *, void *);
    extern void func_L01_0031AC38(u8 *, s32, s32);
    extern s32 func_0039FE80(s32, s32, void *);
    extern void coil_arc_sparks_us(void *, void *, s32, s32);
    vu0_v4 delta;
    Query_003090E0 packet;
    u8 *state = *(u8 **)(object + 0x68);
    s32 i;
    StormArc *e;
    u8 *info;
    for (i = 0; i < 30; i++) {
        e = (StormArc *)(i * sizeof(StormArc) + (u32)storm_arcs_us);
        if (e->owner != object) continue;
        *(vu0_q *)&e->start = *(vu0_q *)(object + 0x10);
        if (e->timer) {
            e->phase[0] = func_00389380(e->phase[0], e->rate[0] * 100.0f);
            e->phase[1] = func_00389380(e->phase[1], e->rate[1] * 100.0f);
            e->phase[2] = func_00389380(e->phase[2], e->rate[2] * 100.0f);
            e->phase2[0] = func_00389380(e->phase2[0], e->rate2[0] * 100.0f);
            e->phase2[1] = func_00389380(e->phase2[1], e->rate2[1] * 100.0f);
            e->phase2[2] = func_00389380(e->phase2[2], e->rate2[2] * 100.0f);
        } else {
            e->phase[0] = func_00389380(e->phase[0], e->rate[0]);
            e->phase[1] = func_00389380(e->phase[1], e->rate[1]);
            e->phase[2] = func_00389380(e->phase[2], e->rate[2]);
            e->phase2[0] = func_00389380(e->phase2[0], e->rate2[0]);
            e->phase2[1] = func_00389380(e->phase2[1], e->rate2[1]);
            e->phase2[2] = func_00389380(e->phase2[2], e->rate2[2]);
        }
        e->first.x = func_00388960(e->phase[0]) * e->scale[0];
        e->first.y = func_00388978(e->phase[1]) * e->scale[1];
        e->first.z = -func_00388978(e->phase[2]) * e->scale[2];
        e->second.x = func_00388960(e->phase2[0]) * e->scale2[0];
        e->second.y = func_00388978(e->phase2[1]) * e->scale2[1];
        e->second.z = -func_00388978(e->phase2[2]) * e->scale2[2];
        if (e->target) {
            info = func_0037E0B8(e->target);
            if (info != 0) {
                moby_gravity_up(e->target, (f32 *)&delta, 1);
                func_003886E8((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                vec_add_ab(&e->end, &delta, e->target + 0x10);
            } else {
                *(vu0_q *)&e->end = *(vu0_q *)(e->target + 0x10);
            }
            func_003886C0(&e->end, &e->start, &e->end, 1.0f - (f32)e->timer / (f32)e->duration);
        }
        if (func_00388398(&e->timer)) {
            if (*(s32 *)(e->target + 0x98) && !e->done) {
                vec_sub_ab(&delta, &e->end, &e->start);
                func_00388830(&delta, &delta, 0.0333333351f);
                damage_info_fill(&packet, object, 0x410000, ((StormArcWeaponRow *)(item_weapon_rows_us.weapon * sizeof(StormArcWeaponRow) + (u32)weapon_table_l01_us))->damage, &delta);
                packet.b18 = 1;
                packet.b19 = 3;
                packet.h1A = *(u16 *)(object + 0xAA);
                damage_queue(e->target, &packet);
                func_L01_0031AC38(e->target, 160, *(s32 *)(object + 0xB8));
                func_0039FE80(1, 0, object);
                func_00388830(&delta, &delta, -1.0f);
                coil_arc_sparks_us(&e->end, &delta, 9, 0xFF0000);
                e->done = 1;
            }
            if (func_00388398(&e->delay)) {
                e->owner = 0;
                (*(s32 *)(state + 0x54))--;
            }
        }
    }
}
/* localdecomp:end func_L01_0030A3D0 */
