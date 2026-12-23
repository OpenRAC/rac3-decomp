#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L05_003DDDE0. Door timings use 60 Hz frames. */
/* localdecomp:start func_L05_003DB938 */
typedef struct CuboidMoverVarsUs {
    u8 p0[0x30];
    vu0_v4 v30;
    u8 p40[0x2C];
    s32 w6c;
    vu0_v4 v70;
    vu0_v4 v80;
    s32 w90;
    f32 f94;
    f32 f98;
    s16 h9c;
    u8 b9e;
    u8 b9f;
    s32 wa0;
    s8 a4;
    s8 a5;
    s8 a6;
    s8 a7;
    u8 ba8;
    u8 ba9;
    u8 paA[2];
    s32 wac;
    s32 wb0;
    s32 wb4;
    s32 wb8;
} CuboidMoverVarsUs;
typedef struct CuboidMoverMobyUs {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[3];
    struct CuboidMoverMobyUs *p24;
    u8 p28[0xC];
    u16 flags;
    u8 p36[0xC];
    u8 b42;
    u8 b43;
    u8 p44[4];
    s32 w48;
    u8 p4c[0x14];
    u8 b60;
    u8 p61[7];
    CuboidMoverVarsUs *p68;
    u8 p6c[0x2A];
    u16 h96;
    s32 w98;
    u8 p9c[0xE];
    s16 id;
    u8 pac[4];
    u8 bb0;
    u8 pb1[0x1F];
    vu0_v4 vd0;
    u8 pe0[0x10];
    vu0_v4 vf0;
} CuboidMoverMobyUs;
typedef struct CuboidMoverHeroUs {
    u8 p0[0x35C];
    CuboidMoverMobyUs *w35c;
    s32 w360;
    u8 p364[10];
    s16 h36e;
} CuboidMoverHeroUs;

extern s32 level_current_us;
extern CuboidMoverMobyUs *moby_array_base_daxx_us;
extern u8 *cuboids_us;
extern u8 *D_L05_001DFD00_003DB938[] __attribute__((section(".sdata")));
extern u8 progress_flags_us[];
extern CuboidMoverHeroUs hero_us;
extern u8 D_001A4BE0_003DB938[];
extern u8 hero_position_us[];
extern u8 hero_platform_movement[];
typedef struct { u8 b[0x80]; } CuboidMoverSoundSlotUs;
extern CuboidMoverSoundSlotUs D_001A30B0_003DB938[];

extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(void *, s32);
extern s32 point_in_shape_group(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE418(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void progress_flag_set(s32);
extern void moby_change_class(void *, s32);
extern void moby_lerp_to_cuboid(void *, void *, void *, s32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern f32 func_00388960(f32);
extern f32 func_00388730(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_003BF838(void *, void *, void *, void *);

void cuboid_mover_update_us(CuboidMoverMobyUs *o) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    CuboidMoverVarsUs *p;
    s32 s0;
    s32 s1;
    s32 a1;
    s32 a0;
    f32 f;
    u8 *A;
    u16 h;
    CuboidMoverSoundSlotUs *e;

    h = o->h96;
    *(vu0_q *)&a = *(vu0_q *)&o->pos;
    p = o->p68;
    *(vu0_q *)&b = *(vu0_q *)&o->vf0;
    if (!(0xFFFE < h)) {
        o->h96 = h + 1;
    }
    switch (o->b20) {
    case 0:
        if (p->w90 == -1 && p->a4 == p->w90 && p->ba9 == 0) {
            o->flags |= 2;
            moby_set_state(o, 6, -1);
            return;
        }
        if (p->wb8 != 0) {
            if (progress_flags_us[o->bb0 + level_current_us * 16] & 0x80) {
                p->wb4 = -1;
            }
        }
        p->w6c |= 1;
        p->f98 = 0.0f;
        *(vu0_q *)&p->v70 = *(vu0_q *)&o->pos;
        *(vu0_q *)&p->v80 = *(vu0_q *)&o->vf0;
        moby_change_class(o, p->h9c);
        if (o->bb0 != 0xFF && (progress_flags_us[o->bb0 + level_current_us * 16] & 0x80) && p->wb8 == 0) {
            if (p->w90 != -1) {
                *(vu0_q *)&o->pos = *(vu0_q *)(cuboids_us + 0x30 + (p->w90 << 7));
                *(vu0_q *)&o->vf0 = *(vu0_q *)(D_L05_001DFD00_003DB938[0] + 0x70 + (p->w90 << 7));
            }
            o->flags |= 2;
            if (p->a6 != -1) {
                func_003BE418(o, p->a6, 0);
            }
            moby_set_state(o, 5, -1);
        } else {
            if (p->a4 != -1) {
                func_003BE418(o, p->a4, 0);
            }
            moby_set_state(o, 1, -1);
        }
        break;
    case 1:
        s1 = 1;
        if (o->b60 & 2) {
            if (p->a4 == -1) {
                o->w48 = 0;
            } else if (o->b43 != p->a4) {
                func_003BE4F0(o, p->a4, 0, 5);
            } else {
                o->w48 = 0;
            }
        }
        if (p->a4 != -1) {
            if (o->b42 != p->a4) {
                s1 = 0;
            }
        }
        if (p->wb4 != -1) {
            if (moby_is_triggered((u8 *)moby_array_base_daxx_us + (p->wb4 << 8)) == 0) {
                s1 = 0;
            }
        }
        if (p->wa0 != -1) {
            if (point_in_shape_group(hero_position_us, p->wa0) != 0) {
                moby_set_triggered(o, 1);
            }
        }
        if (p->ba9 != 0) {
            if (hero_us.w35c == o && hero_us.w360 != 0 && hero_us.h36e == 0) {
                moby_set_triggered(o, 1);
            }
        }
        if (s1 != 0 && moby_is_triggered(o) != 0) {
            if (p->b9e != 0) {
                progress_flag_set(o->bb0);
            }
            if (p->a5 != -1 && o->b43 != p->a5) {
                func_003BE4F0(o, p->a5, 0, 5);
            }
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(o) != 0) {
            if (o->id == 0x166D || o->id == 0x166A || o->id == 0x1CB6 || o->id == 0x1D72 || o->id == 0x1D3D || o->id == 0x1618) {
                a0 = p->wac;
                if (a0 == -1 || *(CuboidMoverMobyUs **)&(e = &D_001A30B0_003DB938[a0])->b[0xDC] != o || e->b[0xD0] == 0) {
                    p->wac = func_0039FE80(0, 4, o);
                }
            }
        }
        p->f98 = p->f98 + 1.0f / p->f94;
        if (1.0f < p->f98) {
            p->f98 = 1.0f;
        }
        moby_lerp_to_cuboid(o, &p->v70, &p->v80, p->w90, (1.0f - func_00388960(p->f98 * 3.14159274f)) * 0.5f);
        if (o->b60 & 2) {
            if (p->a6 == -1) {
                o->w48 = 0;
            } else if (o->b43 != p->a6) {
                func_003BE4F0(o, p->a6, 0, 5);
            } else {
                o->w48 = 0;
            }
        }
        if (1.0f <= p->f98) {
            a1 = p->wac;
            if (a1 != -1) {
                CuboidMoverSoundSlotUs *e = &D_001A30B0_003DB938[a1];
                if (*(CuboidMoverMobyUs **)&e->b[0xDC] == o && e->b[0xD0] != 0) {
                    func_0039FB08(a1);
                }
            }
            p->wac = -1;
            p->f98 = 1.0f;
            if (p->b9f != 0) {
                o->w98 = 0;
            }
            if (p->ba8 != 0) {
                moby_set_state(o, 5, -1);
            } else {
                moby_set_state(o, 3, -1);
            }
        }
        break;
    case 3:
        s0 = 1;
        if (o->b60 & 2) {
            if (p->a6 == -1) {
                o->w48 = 0;
            } else if (o->b43 != p->a6) {
                func_003BE4F0(o, p->a6, 0, 5);
            } else {
                o->w48 = 0;
            }
        }
        if (p->a6 != -1) {
            if (o->b42 != p->a6) {
                s0 = 0;
            }
        }
        if (p->wa0 != -1) {
            if (point_in_shape_group(hero_position_us, p->wa0) == 0) {
                moby_set_triggered(o, 0);
            }
        }
        if (p->wb0 != -1) {
            if (p->wb0 < o->h96) {
                moby_set_triggered(o, 0);
            } else {
                moby_set_triggered(o, 1);
            }
        }
        if (s0 != 0 && moby_is_triggered(o) == 0) {
            if (p->b9e != 0) {
                progress_flag_set(o->bb0);
            }
            if (p->a7 != -1 && o->b43 != p->a7) {
                func_003BE4F0(o, p->a7, 0, 5);
            }
            moby_set_state(o, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(o) != 0) {
            if (o->id == 0x166D || o->id == 0x166A || o->id == 0x1CB6 || o->id == 0x1D72 || o->id == 0x1D3D || o->id == 0x1618) {
                a0 = p->wac;
                if (a0 == -1 || *(CuboidMoverMobyUs **)&(e = &D_001A30B0_003DB938[a0])->b[0xDC] != o || e->b[0xD0] == 0) {
                    p->wac = func_0039FE80(0, 4, o);
                }
            }
        }
        p->f98 = p->f98 - 1.0f / p->f94;
        if (p->f98 < 0.0f) {
            p->f98 = 0.0f;
        }
        moby_lerp_to_cuboid(o, &p->v70, &p->v80, p->w90, (1.0f - func_00388960(p->f98 * 3.14159274f)) * 0.5f);
        if (o->b60 & 2) {
            if (p->a4 == -1) {
                o->w48 = 0;
            } else if (o->b43 != p->a4) {
                func_003BE4F0(o, p->a4, 0, 5);
            } else {
                o->w48 = 0;
            }
        }
        A = (u8 *)&D_001A4BE0_003DB938;
        if (*(CuboidMoverMobyUs **)(A + 0x35C) == o) {
            vec_sub_ab(&c, A + 0x80, &o->pos);
            f = func_00388730(&c, &o->vd0);
            f = f < 0.0f ? p->f98 - 1.0f : 1.0f - p->f98;
            func_003886E8(&c, &o->vd0, f);
            vec_add_ba(hero_platform_movement, hero_platform_movement, &c);
        }
        if (p->f98 <= 0.0f) {
            a1 = p->wac;
            if (a1 != -1) {
                CuboidMoverSoundSlotUs *e = &D_001A30B0_003DB938[a1];
                if (*(CuboidMoverMobyUs **)&e->b[0xDC] == o && e->b[0xD0] != 0) {
                    func_0039FB08(a1);
                }
            }
            p->wac = -1;
            p->f98 = 0.0f;
            if (p->b9f != 0) {
                o->w98 = *(s32 *)((u8 *)o->p24 + 0x10);
            }
            if (p->ba8 != 0) {
                moby_set_state(o, 5, -1);
            } else {
                moby_set_state(o, 1, -1);
            }
        }
        break;
    case 5:
        o->flags |= 2;
        break;
    }
    if (o->b20 < 5) {
        vec_sub_ba(&c, &o->pos, &a);
        func_003BF838(&p->v30, &c, &b, &o->vf0);
    }
}
/* localdecomp:end func_L05_003DB938 */
