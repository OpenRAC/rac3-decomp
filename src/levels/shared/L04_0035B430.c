#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_0035B430 */
extern s32 func_L01_00367080(void *, void *, void *, void *);
extern void func_L01_00367260(void *, s32, s32, void *, void *, s32);
extern void func_L04_00379CC0(u8 *a0, void *out);
extern void func_0038CF68(void *, void *, f32);
__asm__(".extern D_L04_001DD518, 8");
extern s32 D_L04_001DD518[2];
extern s32 D_L04_001DD538[2];

/* Reports the beams that hit the gadget's sphere: clips the first beam, and the redirected one
   when there is a relay, and registers each with its hit point and style. With a target moby it
   also re-aims the redirect direction at it. */
void func_L04_0035B430(void *moby, u8 *pvars) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 entry;
    vu0_v4 exit;
    s32 sides;

    *(vu0_q *)&start = *(vu0_q *)(pvars + 0x50);
    if (*(s32 *)(pvars + 0xA0) == 1) {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x90);
    } else {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x60);
    }
    sides = func_L01_00367080(&start, &end, &entry, &exit);
    if (sides == 0 && *(s32 *)(pvars + 0x110) == 5) {
        *(vu0_q *)&entry = *(vu0_q *)(pvars + 0x60);
        sides = 1;
    }
    if (sides != 0 && sides != 2) {
        func_L01_00367260(moby, 0, D_L04_001DD518[sides], &start, &entry, -1);
        *(s32 *)pvars = 1;
    }
    if (*(s32 *)(pvars + 4) != 0) {
        *(vu0_q *)&start = *(vu0_q *)(pvars + 0xB0);
        if (*(s32 *)(pvars + 0x100) == 1) {
            *(vu0_q *)&end = *(vu0_q *)(pvars + 0xF0);
        } else {
            *(vu0_q *)&end = *(vu0_q *)(pvars + 0xC0);
        }
        sides = func_L01_00367080(&start, &end, &entry, &exit);
        if (sides != 0 && sides != 2) {
            func_L01_00367260(moby, 2, D_L04_001DD538[sides], &start, &entry, -1);
            *(s32 *)pvars = 1;
        }
        if (*(s32 *)(pvars + 8) != 0) {
            func_L04_00379CC0(*(u8 **)(pvars + 8), &end);
            vec_sub_ab(pvars + 0x150, &end, &start);
            func_0038CF68(pvars + 0x150, pvars + 0x150, 1.0f);
        }
    }
}
/* localdecomp:end func_L04_0035B430 */

/* localdecomp:start func_L04_0035B5D8 */
extern s32 func_L04_00377118(void *, void *);
extern s32 func_L04_00377760(void *);
extern void func_L01_0040EE50(void *, void *);
extern s32 func_L01_00367080(void *, void *, void *, void *);
extern f32 func_L01_00446630(void *, void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L04_00455C40(void *, void *, void *, void *, f32 *);
typedef union { u8 b[0x2600]; void *ptr[0x980]; } Hero_35B5D8;
extern u8 D_001A4BE0[];
extern s32 D_001D545C;

/* Works out in out the point where the beam meets the gadget to be redirected: clips the beam to
   the gadget's sphere and intersects it with the gadget's facing in the hero's frame. Without a
   sphere hit it is the closest point of the beam to the gadget; level 11 uses the entry point. */
void func_L04_0035B5D8(void *moby, u8 *pvars, vu0_v4 *out) {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 gadget_pos;
    vu0_v4 gadget_dir;
    vu0_v4 entry;
    vu0_v4 exit;
    vu0_v4 along;
    vu0_v4 plane_a;
    vu0_v4 plane_b;
    vu0_v4 hero_axes[3];
    vu0_v4 raw_entry;
    f32 t;
    s32 r;

    *(vu0_q *)&start = *(vu0_q *)(pvars + 0x50);
    if (*(s32 *)(pvars + 0xA0) == 1) {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x90);
    } else {
        *(vu0_q *)&end = *(vu0_q *)(pvars + 0x60);
    }
    func_L04_00377118(&gadget_pos, &gadget_dir);
    func_L04_00377760(&gadget_dir);
    func_L01_0040EE50(hero_axes, (u8 *)((Hero_35B5D8 *)D_001A4BE0)->ptr[0x25C0 / 4] + 0xC0);
    r = func_L01_00367080(&start, &end, &entry, &exit);
    *(vu0_q *)&raw_entry = *(vu0_q *)&entry;
    if (r == 0) {
        func_L01_00446630(out, &start, &end, &gadget_pos);
        return;
    }
    if ((r ^ 1) & 1) {
        *(vu0_q *)&entry = *(vu0_q *)&start;
    }
    if (!(r & 2)) {
        *(vu0_q *)&exit = *(vu0_q *)&end;
    }
    func_0038D000(&entry, &entry, hero_axes);
    func_0038D000(&exit, &exit, hero_axes);
    func_0038D000(&gadget_pos, &gadget_pos, hero_axes);
    func_0038D000(&gadget_dir, &gadget_dir, hero_axes);
    func_0038CE20(&plane_a, &gadget_dir, -5.0f);
    vec_add_ab(&plane_a, &plane_a, &gadget_pos);
    func_0038CE20(&plane_b, &gadget_dir, 5.0f);
    vec_add_ab(&plane_b, &plane_b, &gadget_pos);
    if (func_L04_00455C40(&entry, &exit, &plane_a, &plane_b, &t) != 0) {
        vec_sub_ab(&along, &exit, &entry);
        func_0038CE20(out, &along, t);
        vec_add_ab(out, out, &entry);
    } else if (t <= 0.0f) {
        *(vu0_q *)out = *(vu0_q *)&entry;
    } else {
        *(vu0_q *)out = *(vu0_q *)&exit;
    }
    func_0038D000(out, out, (u8 *)((Hero_35B5D8 *)D_001A4BE0)->ptr[0x25C0 / 4] + 0xC0);
    if (D_001D545C == 0xB) {
        *(vu0_q *)out = *(vu0_q *)&raw_entry;
    }
}
/* localdecomp:end func_L04_0035B5D8 */

/* localdecomp:start func_L04_0035B838 */
extern s32 func_L04_00377698(void *);
extern f32 func_0038CF00(void *, void *);
extern u8 D_001425C0[];

/* Returns 1 when the gadget is redirecting this emitter's beam (or force is set) and the relay
   is more than 1.2 units from the redirect point, or there is no relay. */
s32 func_L04_0035B838(void *moby, u8 *pvars, s32 force) {
    vu0_v4 point;
    f32 distance;

    if (!((*(s32 *)(D_001A4BE0 + 0x25C4) == 1 || D_001425C0[0x1434] != 0) && func_L04_00377698(moby) != 0)) {
        if (force == 0) {
            return 0;
        }
    }
    if (*(u8 **)(pvars + 4) != 0) {
        func_L04_0035B5D8(moby, pvars, &point);
        distance = func_0038CF00(*(u8 **)(pvars + 4) + 0x10, &point);
    } else {
        distance = 2.4f;
    }
    return 1.2f < distance;
}
/* localdecomp:end func_L04_0035B838 */

/* localdecomp:start func_L04_0035B908 */
typedef int u128_35A960 __attribute__((mode(TI)));

typedef struct {
    u128_35A960 a;
    u128_35A960 b;
    s32 active;
} S_35A960;

extern s32 func_L04_004BB4F8(u128_35A960 *, u128_35A960 *, f32);
extern u32 func_L04_004BB268(void);
extern s32 func_L04_004BB348(u32, s32, s32, s32);
extern void func_L04_004BB288(u32, f32);
extern void func_L04_004BB2E0(u32, u128_35A960 *, u128_35A960 *);
extern void func_L04_004BB3A8(u32);

/* Keeps the looping positional sound of one beam (its two halves p and q) along its visible
   length: creates it when the line comes within 24 units of the camera, moves it, and frees it
   when too far or both halves are off. */
void func_L04_0035B908(s32 moby, S_35A960 *beam, S_35A960 *beam_after, u32 *handle) {
    u128_35A960 ends[2];
    u32 new_handle;

    if (beam->active == 1 || beam_after->active == 1) {
        if (beam->active == 1) {
            ends[0] = beam->a;
            if (beam_after->active == 1) {
                ends[1] = beam_after->b;
            } else {
                ends[1] = beam->b;
            }
        } else {
            ends[0] = beam_after->a;
            ends[1] = beam_after->b;
        }
        if (*handle == 0xFFFFFFFF) {
            if (func_L04_004BB4F8(&ends[0], &ends[1], 24.0f) == 0) {
                new_handle = func_L04_004BB268();
                *handle = new_handle;
                func_L04_004BB348(new_handle, 0, moby, 6455);
                func_L04_004BB288(*handle, 24.0f);
                func_L04_004BB2E0(*handle, &ends[0], &ends[1]);
            }
        } else if (func_L04_004BB4F8(&ends[0], &ends[1], 24.0f) == 0) {
            func_L04_004BB2E0(*handle, &ends[0], &ends[1]);
        } else {
            func_L04_004BB3A8(*handle);
            *handle = 0xFFFFFFFF;
        }
    } else if (*handle != 0xFFFFFFFF) {
        func_L04_004BB3A8(*handle);
        *handle = 0xFFFFFFFF;
    }
}
/* localdecomp:end func_L04_0035B908 */

/* localdecomp:start func_L04_0035BA58 */
extern s32 func_L01_00456250(void *);
extern s32 func_0038CAD0(void *);
extern s32 func_L04_003796E0(u8 *);
extern void func_L01_0038B988_0035BA58(void *);
extern void func_L04_003796C8(u8 *);
extern void func_L04_0035A4F8(void *, void *);
extern u8 *D_L04_001DFD9C;
extern s32 D_L04_001DF940;

typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; } P_35BA58;
typedef struct { u8 b[0x30]; } Q_35BA58;
typedef struct {
    s32 w0;
    u8 *w4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 pad20[3];
    s32 w2C;
    u8 pad30[0x20];
    Q_35BA58 q[4];
    P_35BA58 p[4];
} S_35BA58;

/* Updates whether the emitter is on from its up to two switch mobys and returns it. A change
   waits 30 frames; turning off also drops the relay moby and fades all four beams. With the
   latch flag set the switches are forgotten after the first change. */
s32 func_L04_0035BA58(void *moby, S_35BA58 *pvars) {
    s32 all_triggered;
    s32 i;
    s32 switch_a;
    s32 none;
    P_35BA58 *hit;
    Q_35BA58 *beam;
    none = -1;
    switch_a = pvars->wC;
    if (switch_a == none && pvars->w10 == none) {
        return pvars->w18;
    }
    all_triggered = 1;
    if (switch_a != none && func_L01_00456250(D_L04_001DFD9C + (switch_a << 8)) == 0) {
        all_triggered = 0;
    }
    if (pvars->w10 != none && func_L01_00456250(D_L04_001DFD9C + (pvars->w10 << 8)) == 0) {
        all_triggered = 0;
    }
    if (all_triggered == pvars->w14) {
        if (pvars->w18 != 0) {
            if (pvars->w2C == 0) {
                pvars->w2C = 30;
            }
            if (func_0038CAD0(&pvars->w2C) != 0) {
                if (pvars->w4 != 0) {
                    if (func_L04_003796E0(pvars->w4) != 0) {
                        func_L01_0038B988_0035BA58(pvars->w4);
                        pvars->w4 = 0;
                    } else {
                        func_L04_003796C8(pvars->w4);
                    }
                }
                beam = pvars->q;
                hit = pvars->p;
                for (i = 0; i < 4; i++, beam++, hit++) {
                    if (hit->w4 < D_L04_001DF940) {
                        func_L04_0035A4F8(beam, hit);
                    }
                }
                pvars->w18 = 0;
            }
        } else {
            pvars->w2C = 0;
            if (pvars->w4 != 0 && func_L04_003796E0(pvars->w4) != 0) {
                func_L01_0038B988_0035BA58(pvars->w4);
                pvars->w4 = 0;
            }
        }
    } else if (pvars->w18 == 0) {
        if (pvars->w2C == 0) {
            pvars->w2C = 30;
        }
        if (func_0038CAD0(&pvars->w2C) != 0) {
            pvars->w18 = 1;
        }
    } else {
        pvars->w2C = 0;
    }
    if (pvars->w1C != 0 && pvars->w18 != pvars->w14) {
        pvars->wC = -1;
        pvars->w10 = -1;
    }
    return pvars->w18;
}
/* localdecomp:end func_L04_0035BA58 */

/* localdecomp:start func_L04_0035BC10 */
extern void func_L01_00367260(void *, s32, s32, void *, void *, s32);
extern void func_L01_00367430(void *, f32);
extern void func_L04_0037A5B8(void *, void *, s32);
extern s32 func_L04_003796E0(u8 *);
extern void func_L01_0038B988_0035BC10(void *);
extern void func_0038D308(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_0040BE10(void *, void *);
extern void func_L04_0035A6E0(void *, void *, s32, s32);
extern u8 *func_L04_003776D8(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L04_00377720(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L04_00379CC0(u8 *a0, void *out);
extern s32 func_L04_0035A5B8(void *, void *, void *);
extern void func_L04_003796C8(u8 *);
extern u8 *func_L04_00379410(void *);
extern void func_L04_003776F8(void *, void *);
extern void func_L04_0035A4F8(void *, void *);
extern void func_L04_0035B430(void *, u8 *);
extern void func_L04_0035C1B8(u8 *, u8 *);
extern s32 D_001D545C;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern u8 D_001BBC40[];
extern u8 D_001BBB18[];
extern u8 *D_L04_001DFE80;
extern s32 D_L04_001DF940;
extern f32 D_L04_001DD50C;

/* Per-frame work of a laser emitter: clears last frame's effect on the gadget and target, traces
   the main beam, lets the gadget redirect it into a receiver (class 0x1860), traces the
   redirected beam from the relay, then updates sounds, gadget hits and draw distance. */
void func_L04_0035BC10(u8 *moby, u8 *pvars) {
    vu0_v4 relay_pos;
    vu0_v4 aim_point;
    vu0_v4 aim_dir;
    u8 *beam;
    u8 *receiver;
    u8 *hits;
    u8 *first_hits;
    u8 *other;
    s32 redirect;
    s32 chk;
    s32 i;
    f32 f;
    u8 *p2;

    if (*(s32 *)pvars != 0) {
        func_L01_00367260(moby, -1, 0, moby + 0x10, moby + 0x10, -1);
        func_L01_00367430(moby, 0.0f);
        *(s32 *)pvars = 0;
    }
    if (*(u8 **)(pvars + 8) != 0) {
        func_L04_0037A5B8(*(u8 **)(pvars + 8), moby, 0);
        *(s32 *)(pvars + 8) = 0;
    }
    if (func_L04_0035BA58(moby, (S_35BA58 *)pvars) == 0) {
        func_L04_0035B908((s32)moby, (S_35A960 *)(pvars + 0x50), (S_35A960 *)(pvars + 0x80), (u32 *)(pvars + 0x40));
        func_L04_0035B908((s32)moby, (S_35A960 *)(pvars + 0xB0), (S_35A960 *)(pvars + 0xE0), (u32 *)(pvars + 0x44));
        return;
    }
    if (*(u8 **)(pvars + 4) != 0 && func_L04_003796E0(*(u8 **)(pvars + 4)) != 0) {
        func_L01_0038B988_0035BC10(*(u8 **)(pvars + 4));
        *(s32 *)(pvars + 4) = 0;
    }
    i = -1;
    if (*(s32 *)(pvars + 0x4C) == i) {
        func_0038D308(moby + 0xC0, moby + 0xF0);
    }
    beam = pvars + 0x50;
    first_hits = pvars + 0x110;
    if (*(s32 *)(pvars + 0x20) == i) {
        func_0038CE20(beam, moby + 0xC0, 0.33f);
    } else if (*(s32 *)(pvars + 0x20) != 0) {
        func_0038CE20(beam, moby + 0xC0, 0.23f);
    } else {
        func_0038CE20(beam, moby + 0xC0, 0.33f);
    }
    vec_add_ab(beam, beam, moby + 0x10);
    p2 = beam + 0x10;
    f = D_001D545C == 0xB ? 80.0f : 40.0f;
    func_0038CE20(p2, moby + 0xC0, f);
    vec_add_ba(p2, p2, moby + 0x10);
    func_L01_0040BE10(moby + 0x10, p2);
    func_L04_0035A6E0(moby, pvars, 0, 0);
    if (func_L04_0035B838(moby, pvars, 0) != 0) {
        redirect = 0;
        receiver = func_L04_003776D8(moby);
        if (receiver != 0 && *(s16 *)(receiver + 0xAA) == 0x1860 && receiver != *(u8 **)(pvars + 8)) {
            if (*(s32 *)(*(u8 **)(receiver + 0x68) + 4) != -1) {
                redirect = 1;
            } else {
                other = *(u8 **)(*(u8 **)(receiver + 0xB8) + 0x68);
                if (func_L01_0040E548(other + 0x2C0, D_L04_001DFE80 + (*(s32 *)(other + 0x13C) << 7) + 0x30) < 0.25f) {
                    redirect = 1;
                }
            }
        }
        chk = redirect != 0;
        if (redirect != 0) {
            func_L04_0035B5D8(moby, pvars, &relay_pos);
            func_L04_00377720(&aim_point);
            vec_sub_ab(&aim_dir, &aim_point, &relay_pos);
            func_0038CF68(&aim_dir, &aim_dir, 1.0f);
            if (receiver != 0) {
                func_L04_00379CC0(receiver, &aim_point);
                vec_sub_ab(&aim_dir, &aim_point, &relay_pos);
                func_0038CF68(&aim_dir, &aim_dir, 1.0f);
            }
            if (chk) {
                if (func_L04_0035A5B8(&relay_pos, &aim_point, &aim_point) == 0) {
                    redirect = 0;
                }
            }
            if (redirect != 0) {
                if (*(u8 **)(pvars + 4) != 0) {
                    func_L04_003796C8(*(u8 **)(pvars + 4));
                }
                *(u8 **)(pvars + 4) = func_L04_00379410(&relay_pos);
                *(vu0_q *)(pvars + 0x150) = *(vu0_q *)&aim_dir;
                if (receiver != 0 && *(s32 *)(*(u8 **)(receiver + 0x68) + 4) == -1) {
                    *(u8 **)(pvars + 0x30) = receiver;
                }
                *(s32 *)(pvars + 0x110) = 4;
                func_L04_003776F8(moby, &relay_pos);
                if (*(u8 **)(pvars + 8) != 0) {
                    func_L04_0037A5B8(*(u8 **)(pvars + 8), moby, 0);
                    *(s32 *)(pvars + 8) = 0;
                }
            }
        }
    }
    if (*(u8 **)(pvars + 4) != 0) {
        beam = pvars + 0xB0;
        if (*(s32 *)(pvars + 0x110) != 4 && *(s32 *)(pvars + 0x120) != 4) {
            if (*(s32 *)(pvars + 0x1C) == 0
               || ((moby[0xB0] == 0xFF || (D_001BBC40[moby[0xB0] + (D_001D545C_sda << 4)] & 0x80) == 0)
                   && (*(s32 *)(pvars + 0x34) == -1 || D_001BBB18[*(s32 *)(pvars + 0x34) + (D_001D545C_sda << 3)] == 0))) {
                func_L04_003796C8(*(u8 **)(pvars + 4));
            }
        } else {
            *(vu0_q *)beam = *(vu0_q *)(*(u8 **)(pvars + 4) + 0x10);
            func_0038CE20(beam + 0x10, pvars + 0x150, D_001D545C == 0xB ? 80.0f : 40.0f);
            vec_add_ab(beam + 0x10, beam + 0x10, beam);
            func_L01_0040BE10(beam, beam + 0x10);
            func_L04_0035A6E0(moby, pvars, 2, 0);
        }
    }
    beam = pvars + 0x50;
    hits = first_hits;
    for (i = 0; i < 4; i++, beam += 0x30, hits += 0x10) {
        if (*(s32 *)(hits + 4) < D_L04_001DF940) {
            func_L04_0035A4F8(beam, hits);
        }
    }
    func_L04_0035B908((s32)moby, (S_35A960 *)(pvars + 0x50), (S_35A960 *)(pvars + 0x80), (u32 *)(pvars + 0x40));
    func_L04_0035B908((s32)moby, (S_35A960 *)(pvars + 0xB0), (S_35A960 *)(pvars + 0xE0), (u32 *)(pvars + 0x44));
    if (*(u8 **)(pvars + 4) != 0) {
        other = *(u8 **)(pvars + 4);
        if (*(s32 *)(pvars + 0xA0) == 1) {
            *(f32 *)(other + 0x2C) = *(f32 *)(*(u8 **)(other + 0x24) + 0x24) * 1.5f * D_L04_001DD50C;
        } else {
            *(f32 *)(other + 0x2C) = *(f32 *)(*(u8 **)(other + 0x24) + 0x24) * 1.5f;
        }
    }
    func_L04_0035B430(moby, pvars);
    func_L04_0035C1B8(moby, pvars);
}
/* localdecomp:end func_L04_0035BC10 */

/* localdecomp:start func_L04_0035C1B8 */
#include "vu0.h"
extern f32 func_L01_0040E548(void *, void *);
__asm__(".extern D_L04_001DD4E8, 4");
__asm__(".extern D_L04_001DD4EC, 4");
__asm__(".extern D_L04_001DD4F0, 4");
__asm__(".extern D_L04_001DD4F4, 4");
extern f32 D_L04_001DD4E8;
extern s32 D_L04_001DD4EC;
extern f32 D_L04_001DD4F0;
extern s32 D_L04_001DD4F4;

/* Sets the emitter's update distance (+0x30) and draw distance (+0x32) from the farthest end of
   its live beams, each capped by a tunable. */
void func_L04_0035C1B8(u8 *moby, u8 *pvars) {
    f32 farthest;
    f32 d;
    s32 i;
    u8 *beam;

    farthest = 0.0f;
    beam = pvars + 0x50;
    for (i = 3; i >= 0; i--) {
        if (*(s32 *)(beam + 0x20) != 0) {
            d = func_L01_0040E548(moby + 0x10, beam + 0x10);
            if (farthest < d) {
                farthest = d;
            }
        }
        beam += 0x30;
    }
    if (farthest > 0.0f) {
        s32 v1;
        s32 v2;

        farthest = sqrt_asm(farthest) + 0.99f;
        v1 = (s32)(farthest + D_L04_001DD4E8);
        if (v1 > D_L04_001DD4EC) {
            v1 = D_L04_001DD4EC;
        }
        moby[0x30] = v1;
        v2 = (s32)(farthest + D_L04_001DD4F0);
        if (v2 > D_L04_001DD4F4) {
            v2 = D_L04_001DD4F4;
        }
        *(s16 *)(moby + 0x32) = v2;
    } else {
        moby[0x30] = D_L04_001DD4EC;
        *(s16 *)(moby + 0x32) = 0;
    }
}
/* localdecomp:end func_L04_0035C1B8 */

/* localdecomp:start func_L04_0035C2B0 */
#include "vu0.h"
extern s32 func_0038DC20(void *, f32);
extern f32 func_L01_0040E548_0035C2B0(void *, void *);
extern u8 D_L04_001E2840_0035C2B0[];
__asm__(".extern D_L04_001DD4F0_0035C2B0, 4");
extern f32 D_L04_001DD4F0_0035C2B0;

/* Writes 1 to a1 when the sphere of radius w at a0 is in view and within draw distance of the
   camera, else 0; a2 gets the fade, 0 up close rising to 1 over the last 4 units. */
void func_L04_0035C2B0(void *point, void *visible, void *fade, f32 radius) {
    vu0_v4 sphere;
    f32 dist_sq;
    f32 fade_start;

    sphere = *(vu0_v4 *)point;
    sphere.w = radius;
    if (func_0038DC20(&sphere, D_L04_001DD4F0_0035C2B0) == -1) {
        *(s32 *)visible = 0;
        *(f32 *)fade = 1.0f;
        return;
    }
    dist_sq = func_L01_0040E548_0035C2B0(D_L04_001E2840_0035C2B0, point);
    if (D_L04_001DD4F0_0035C2B0 * D_L04_001DD4F0_0035C2B0 < dist_sq) {
        *(s32 *)visible = 0;
        *(f32 *)fade = 1.0f;
        return;
    }
    *(s32 *)visible = 1;
    fade_start = D_L04_001DD4F0_0035C2B0 - 4.0f;
    if (fade_start * fade_start < dist_sq) {
        dist_sq = sqrt_asm(dist_sq) - fade_start;
        *(f32 *)fade = dist_sq * 0.25f;
    } else {
        *(f32 *)fade = 0.0f;
    }
}
/* localdecomp:end func_L04_0035C2B0 */

/* localdecomp:start func_L04_0035C398 */
typedef struct { s32 a; f32 b; s32 c; f32 d; } R_35C398;
typedef struct { u8 pad0[4]; s32 f4; u8 pad8[0x98]; s32 fA0; } O_35C398;
__asm__(".extern D_L04_001DD508, 8");
extern f32 D_L04_001DD508[2];
extern void func_L04_0035C2B0(void *, void *, void *, f32);
extern void func_003A9440(s32, unsigned long);
extern s32 func_0038DBD8(f32, s32, s32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);

/* Draws the glow billboards at the ends of beam n (0 to 3), faded by distance: red for beams 0
   and 1, blue for 2 and 3. Which ends get one depends on the beam and whether there is a relay. */
void func_L04_0035C398(O_35C398 *pvars, s32 n) {
    R_35C398 vis;
    u8 *beam = (u8 *)pvars + (n * 0x30 + 0x50);
    f32 size = D_L04_001DD508[n] * 0.225f;
    s32 color;

    func_L04_0035C2B0(beam, &vis.a, &vis.b, size);
    func_L04_0035C2B0(beam + 0x10, &vis.c, &vis.d, size);
    func_003A9440(0x47, 0x53001);
    if (n == 0) {
        if (pvars->fA0 == 1 || pvars->f4 == 0) {
            if (vis.c != 0) {
                color = func_0038DBD8(vis.d, 0xFF3020FF, 0xFF000000);
                func_003D9508(beam + 0x10, 0x39, color, 1, size + size, size, func_00382538());
                color = func_0038DBD8(vis.d, 0x4F3020FF, 0xFF000000);
                func_003D9508(beam + 0x10, 0x39, color, 1, size * 2.5f, size, func_00382538());
                color = func_0038DBD8(vis.d, 0x606040FF, 0xFF000000);
                func_003D9508(beam + 0x10, 0x31, color, 1, size * 3.0f, size, func_00382538());
            }
        }
    }
    if (n == 1) {
        if (vis.a != 0) {
            color = func_0038DBD8(vis.b, 0xFF3020FF, 0xFF000000);
            func_003D9508(beam, 0x39, color, 1, size + size, size, func_00382538());
            color = func_0038DBD8(vis.b, 0x4F3020FF, 0xFF000000);
            func_003D9508(beam, 0x39, color, 1, size * 2.5f, size, func_00382538());
            color = func_0038DBD8(vis.b, 0x606040FF, 0xFF000000);
            func_003D9508(beam, 0x31, color, 1, size * 3.0f, size, func_00382538());
        }
        if (pvars->f4 == 0) {
            if (vis.c != 0) {
                color = func_0038DBD8(vis.d, 0xFF3020FF, 0xFF000000);
                func_003D9508(beam + 0x10, 0x39, color, 1, size + size, size, func_00382538());
                color = func_0038DBD8(vis.d, 0x4F3020FF, 0xFF000000);
                func_003D9508(beam + 0x10, 0x39, color, 1, size * 2.5f, size, func_00382538());
                color = func_0038DBD8(vis.d, 0x606040FF, 0xFF000000);
                func_003D9508(beam + 0x10, 0x31, color, 1, size * 3.0f, size, func_00382538());
            }
        }
    }
    if (n == 2) {
        if (vis.c != 0) {
            color = func_0038DBD8(vis.d, 0xFFFF2040, 0xFF000000);
            func_003D9508(beam + 0x10, 0x39, color, 1, size + size, size, func_00382538());
            color = func_0038DBD8(vis.d, 0x4FFF2040, 0xFF000000);
            func_003D9508(beam + 0x10, 0x39, color, 1, size * 2.5f, size, func_00382538());
            color = func_0038DBD8(vis.d, 0x60FF4060, 0xFF000000);
            func_003D9508(beam + 0x10, 0x31, color, 1, size * 3.0f, size, func_00382538());
        }
    }
    if (n == 3) {
        if (vis.a != 0) {
            color = func_0038DBD8(vis.b, 0xFFFF2040, 0xFF000000);
            func_003D9508(beam, 0x39, color, 1, size + size, size, func_00382538());
            color = func_0038DBD8(vis.b, 0x4FFF2040, 0xFF000000);
            func_003D9508(beam, 0x39, color, 1, size * 2.5f, size, func_00382538());
            color = func_0038DBD8(vis.b, 0x60FF4060, 0xFF000000);
            func_003D9508(beam, 0x31, color, 1, size * 3.0f, size, func_00382538());
        }
        if (vis.c != 0) {
            color = func_0038DBD8(vis.d, 0xFFFF2040, 0xFF000000);
            func_003D9508(beam + 0x10, 0x39, color, 1, size + size, size, func_00382538());
            color = func_0038DBD8(vis.d, 0x4FFF2040, 0xFF000000);
            func_003D9508(beam + 0x10, 0x39, color, 1, size * 2.5f, size, func_00382538());
            color = func_0038DBD8(vis.d, 0x60FF4060, 0xFF000000);
            func_003D9508(beam + 0x10, 0x31, color, 1, size * 3.0f, size, func_00382538());
        }
    }
}
/* localdecomp:end func_L04_0035C398 */

/* localdecomp:start func_L04_0035C9C8 */
#include "vu0.h"
typedef struct {
    vu0_v4 a;
    vu0_v4 b;
    s32 state;
    s32 time;
    u8 pad28[8];
} I_0035C9C8;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[4];
    s32 f20;
    u8 pad24[0x2C];
    I_0035C9C8 items[4];
} O_0035C9C8;
typedef struct {
    s32 f30;
    s32 f34;
    f32 f38;
    s32 col0;
    s32 col1;
    f32 size;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    s32 f64;
    f32 f68;
    f32 f6C;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
} P_0035C9C8;
extern f32 func_0038CF00(void *, void *);
extern f32 func_L01_00446630(void *, void *, void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_0038CDF8(void *, void *, void *, f32);
extern s32 func_0038DC20(void *, f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern s32 func_0038DBD8_0035C9C8(s32, s32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0040B858(void *, void *);
extern void func_003A9440(s32, unsigned long);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
extern u8 D_L04_001E2840[];
extern s32 D_L04_001DF940;
__asm__(".extern D_L04_001DD4F0, 4");
extern f32 D_L04_001DD4F0;
__asm__(".extern D_L04_001DD4F8, 8");
extern s32 D_L04_001DD4F8[2];
__asm__(".extern D_L04_001DD508, 8");
extern f32 D_L04_001DD508[2];

/* Draw callback of a laser emitter: draws each visible beam as fading rings, then the end glows
   of the live beams and the glow at the emitter's muzzle. Does nothing when the emitter is off
   and its main beam has stopped fading, or beyond its draw distance. */
void func_L04_0035C9C8(u8 *moby) {
    vu0_v4 closest;
    vu0_v4 muzzle;
    vu0_v4 sphere;
    P_0035C9C8 ring_params;
    vu0_v4 muzzle_step;
    O_0035C9C8 *pvars;
    I_0035C9C8 *beam;
    f32 camera_dist;
    f32 dist_sq;
    f32 t;
    f32 f1;
    f32 f2;
    s32 i;
    s32 r;

    pvars = *(O_0035C9C8 **)(moby + 0x68);
    if (pvars->f18 == 0) {
        beam = pvars->items;
        if (beam->state != 1) {
            if (beam->state != 2) {
                return;
            }
            if (D_L04_001DF940 - beam->time >= 8) {
                return;
            }
        }
    }
    camera_dist = func_0038CF00(D_L04_001E2840, moby + 0x10);
    if ((f32)*(s16 *)(moby + 0x32) < camera_dist) {
        return;
    }
    ring_params.f30 = 10;
    ring_params.f34 = 8;
    ring_params.f38 = 1.25f;
    ring_params.f50 = 0.06f;
    ring_params.f54 = 0.05f;
    ring_params.f58 = 0.2f;
    ring_params.f5C = 0.6f;
    ring_params.f60 = 1.2f;
    ring_params.f64 = 15;
    ring_params.f68 = 15.0f;
    ring_params.f6C = 20.0f;
    ring_params.f70 = 0;
    ring_params.f74 = 0;
    ring_params.f78 = 0;
    ring_params.f7C = 0x45;
    beam = pvars->items;
    for (i = 0; i < 4; i++, beam++) {
        func_L01_00446630(&closest, &beam->a, &beam->b, D_L04_001E2840);
        dist_sq = func_L01_0040E548(&closest, D_L04_001E2840);
        if (D_L04_001DD4F0 * D_L04_001DD4F0 < dist_sq) {
            continue;
        }
        func_0038CDF8(&sphere, &beam->a, &beam->b, 0.5f);
        sphere.w = func_0038CF00(&beam->a, &beam->b) * 0.5f;
        if (func_0038DC20(&sphere, D_L04_001DD4F0) == -1) {
            continue;
        }
        ring_params.col0 = D_L04_001DD4F8[i];
        ring_params.col1 = func_0038DBD8_0035C9C8(0xFF000000, ring_params.col0, 0.5f);
        t = D_L04_001DD4F0 - 4.0f;
        if (t * t < dist_sq) {
            f32 k;

            dist_sq = sqrt_asm(dist_sq) - t;
            k = dist_sq * 0.25f;
            ring_params.col0 = func_0038DBD8_0035C9C8(ring_params.col0, 0xFF000000, k);
            ring_params.col1 = func_0038DBD8_0035C9C8(ring_params.col1, 0xFF000000, k);
        }
        ring_params.size = D_L04_001DD508[i] * 0.225f * func_003824E0(1.0f, 1.0375f);
        if (pvars->items[1].state == 1) {
            if (i == 2) {
                ring_params.size *= 0.6f;
            } else if (i == 3) {
                ring_params.size *= 0.6f;
            }
        }
        if (i == 0) {
            ring_params.f48 = 0.5f;
            ring_params.f4C = 0.55f;
        } else {
            ring_params.f48 = 1.0f;
            ring_params.f4C = 0.0f;
        }
        func_L01_0040B858((u8 *)pvars + (i * 0x30 + 0x50), &ring_params);
    }
    func_003A9440(0x47, 0x513F1);
    beam = pvars->items;
    for (i = 0; i < 4; i++, beam++) {
        if (beam->state == 1) {
            func_L04_0035C398((O_35C398 *)pvars, i);
        }
    }
    if (camera_dist < D_L04_001DD4F0) {
        *(vu0_q *)&sphere = *(vu0_q *)(moby + 0x10);
        sphere.w = 2.0f;
        if (func_0038DC20(&sphere, D_L04_001DD4F0) == -1) {
            return;
        }
        r = pvars->f20;
        if (r == -1) {
            func_0038CE20(&muzzle, moby + 0xC0, 0.25f);
        } else if (r != 0) {
            func_0038CE20(&muzzle, moby + 0xC0, 0.35f);
        } else {
            func_0038CE20(&muzzle, moby + 0xC0, 0.45f);
        }
        vec_add_ba(&muzzle, &muzzle, moby + 0x10);
        f1 = func_003824E0(1.0f, 1.0375f) * 0.45f;
        func_003D9508(&muzzle, 0x39, 0x302020FF, 1, f1, 0.3f, func_00382538());
        if (pvars->f20 < 0) {
            return;
        }
        func_0038CE20(&muzzle_step, moby + 0xC0, 0.35f);
        vec_add_ab(&muzzle, &muzzle_step, &muzzle);
        f2 = func_003824E0(1.0f, 1.0375f) * 0.33749998f;
        func_003D9508(&muzzle, 0x39, 0x302020FF, 1, f2, 0.3f, func_00382538());
    }
}
/* localdecomp:end func_L04_0035C9C8 */
