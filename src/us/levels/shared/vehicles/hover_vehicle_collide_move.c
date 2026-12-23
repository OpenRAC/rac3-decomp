#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00543AA8 (src/levels/shared/L39_00543AA8.c) */
extern s32 current_level_mp_us;

/* localdecomp:start func_L39_00543220 */
#include "vu0.h"

typedef struct {
    u8 pad00[0x24];
    u8 *p24;
    u8 pad28[0x70];
    s32 f98;
    u8 pad9C[0xE];
    s16 fAA;
    u8 padAC[0x54];
} MpHoverMobyInstance;

typedef struct {
    u8 pad00[0x18];
    u8 *m18;
    u8 pad1C[0x14];
    vu0_v4 v30;
    vu0_v4 v40;
} MpHoverCollResult;

extern u8 *mp_hover_vehicle_mobys_us[2] __attribute__((section(".sdata")));
extern f32 D_L39_0024AFEC_00543220 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AFEC_00543220, 4");
extern u8 *mp_match_settings_ptr_us;
extern u8 *coll_query_moby_list_us[];
extern MpHoverMobyInstance *mp_moby_instances_us;
__asm__(".extern D_L39_0024C05C, 16");
extern u8 *level_cuboids_mp_us;
extern u8 *mp_level_paths_us;
extern MpHoverCollResult coll_result_mp_us;

extern void vehicle_restore_position(void *);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern u8 *moby_get_guber(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern f32 dist2_xy(void *, void *);
extern void segment_closest_point_xy(void *, void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388770(void *);
extern f32 coll_sphere_cast(void *, void *, s32, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_00388730(void *, void *);
extern void func_00388758(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 func_L01_003FBAF8(void *, s32, f32);

s32 hover_vehicle_collide_move(void *arg) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    u8 *list[12];
    vu0_v4 v90;
    s32 ret;
    s32 flag;
    s32 tries;
    s32 all;
    s32 n;
    u8 *a;
    u8 *s;
    u8 *opp;
    MpHoverMobyInstance *tbl;
    s32 *slots;
    s32 cnt;
    s32 i;
    f32 f;
    f32 f2;

    a = arg;
    ret = 0;
    opp = 0;
    s = *(u8 **)(a + 0x68);
    vehicle_restore_position(a);
    flag = 0;
    qzero(&v20);
    tries = 0;
    all = 1;
    if (mp_match_settings_ptr_us != 0) {
        if (((s8 *)mp_match_settings_ptr_us)[0x18F] == 0) {
            all = 0;
        }
    }
    {
        u8 *q = *(u8 **)(s + 0x384);
        if (q != 0) {
            u8 *r = *(u8 **)(q + 0x2D8);
            if (r != 0 && r[0x1A14] != 0) {
                if (mp_hover_vehicle_mobys_us[0] == a && mp_hover_vehicle_mobys_us[1] != 0) {
                    opp = mp_hover_vehicle_mobys_us[1];
                } else if (mp_hover_vehicle_mobys_us[1] == a && mp_hover_vehicle_mobys_us[0] != 0) {
                    opp = mp_hover_vehicle_mobys_us[0];
                }
            }
        }
    }

    n = 0;
    cnt = func_003CF790(a + 0x10, 0, a, 0, 4.5f);
    slots = (s32 *)(s + 0x308);
    for (i = 0; i < cnt; i++) {
        u8 *m = moby_get_guber(coll_query_moby_list_us[i]);
        if (m != 0) {
            u32 k = (*(u32 *)m & 0x0F000000) >> 24;
            if (k == 0 || k == 2) {
                *(s32 *)(coll_query_moby_list_us[i] + 0x98) = 0;
                list[n++] = coll_query_moby_list_us[i];
            }
        }
    }
    {
        MpHoverMobyInstance *t = mp_moby_instances_us;
        s32 *p = slots;
        for (i = 0; i < 18; i++, p++) {
            if (*p != -1) {
                MpHoverMobyInstance *e = &t[*p];
                if (all != 0 || e->fAA != 0x10C6) {
                    e->f98 = *(s32 *)(e->p24 + 0x10);
                }
            }
        }
    }
    if (*(s32 *)(s + 0x3BC) != 0) {
        if (*(s32 *)(s + 0x3EC) != -1 && func_0037E0F0(a + 0x10, *(s32 *)(s + 0x3EC), 0) == 0) {
            vec_sub_ba(&v20, level_cuboids_mp_us + *(s32 *)(s + 0x3EC) * 128 + 0x30, a + 0x10);
            v20.z = 0.0f;
            func_00388830(&v20, &v20, 0.00025f);
            vec_add_ab(s + 0x3F0, s + 0x3F0, &v20);
        } else if (*(s32 *)(s + 0x43C) != -1 && point_in_shape_group(a + 0x10, *(s32 *)(s + 0x43C)) == 0) {
            u8 *grp = mp_level_paths_us + (*(s32 *)(s + 0x43C) * 0x30 + 0x20);
            s32 j;
            s32 best = -1;
            s32 second = -1;
            f32 bestd = 999999.0f;
            f32 secondd = 999999.0f;
            for (j = 0; j < *(s16 *)(grp + 0x12); j++) {
                f32 d = dist2_xy(level_cuboids_mp_us + (*(s32 **)(grp + 0x20))[j] * 128 + 0x30, a + 0x10);
                if (d < bestd) {
                    second = best;
                    secondd = bestd;
                    bestd = d;
                    best = j;
                } else if (d < secondd) {
                    secondd = d;
                    second = j;
                }
            }
            segment_closest_point_xy(&v90, level_cuboids_mp_us + best * 128 + 0x30, level_cuboids_mp_us + second * 128 + 0x30, a + 0x10);
            vec_sub_ba(&v20, &v90, a + 0x10);
            v20.z = 0.0f;
            func_00388830(&v20, &v20, 0.00025f);
            vec_add_ab(s + 0x3F0, s + 0x3F0, &v20);
        } else {
            *(f32 *)(s + 0x3F0) -= *(f32 *)(s + 0x3F0) * 0.075f;
            if (fabs_asm(*(f32 *)(s + 0x3F0)) < 0.01f) {
                *(f32 *)(s + 0x3F0) = 0.0f;
            }
            *(f32 *)(s + 0x3F4) -= *(f32 *)(s + 0x3F4) * 0.075f;
            if (fabs_asm(*(f32 *)(s + 0x3F4)) < 0.01f) {
                *(f32 *)(s + 0x3F4) = 0.0f;
            }
            *(f32 *)(s + 0x3F8) -= *(f32 *)(s + 0x3F8) * 0.075f;
            if (fabs_asm(*(f32 *)(s + 0x3F8)) < 0.01f) {
                *(f32 *)(s + 0x3F8) = 0.0f;
            }
        }
        vec_add_ab(s + 0x290, s + 0x290, s + 0x3F0);
        if (*(f32 *)(a + 0x18) > *(f32 *)(s + 0x300)) {
            *(f32 *)(a + 0x18) = *(f32 *)(s + 0x300);
            if (0.0f < *(f32 *)(s + 0x298)) {
                *(f32 *)(s + 0x298) = 0.0f;
            }
        } else if (*(f32 *)(a + 0x18) < *(f32 *)(s + 0x304)) {
            *(f32 *)(s + 0x298) += 0.0097222226f;
        }
        if (*(s32 *)(s + 0x3BC) != 0) {
            *(vu0_q *)&v20 = *(vu0_q *)(s + 0x290);
        }
        if (*(s32 *)(s + 0x3BC) != 0) {
            *(f32 *)(a + 0x18) += 0.5f;
        }
    }
    vec_add_ba(&v0, a + 0x10, &v20);
    if (opp != 0 && opp[0xBC] != 7 && opp[0xBC] != 9 && opp[0xBC] != 10) {
        vec_sub_ab(&v20, &v0, opp + 0x10);
        if (func_00388770(&v20) < 5.0f) {
            func_00388830(&v20, &v20, 5.0f);
            vec_add_ba(&v0, &v20, opp + 0x10);
        }
    }
    vec_sub_ab(&v40, &v0, a + 0x10);
again:
    f = coll_sphere_cast(a + 0x10, &v0, 0x84, a, 2.5f);
    if (0.0f <= f && f < 1.0f) {
hit:
        func_00388830(&v30, &coll_result_mp_us.v40, 1.0f);
        func_003886E8(&v90, &v30, 0.008f);
        vec_add_ab(a + 0x10, a + 0x10, &v90);
        if (f == 0.0f) {
            if (tries == 0 || (tries < 3 && 0.0f < func_00388730(&v50, &v30))) {
                v50 = v30;
                flag = 0;
                tries++;
                goto again;
            }
        }
        f2 = func_00388730(&v40, &v30);
        ret = 1;
        func_003886E8(&v20, &v30, f2 * -1.01f);
        vec_add_ba(s + 0x290, s + 0x290, &v20);
        func_003886E8(&v10, &v40, f);
        vec_add_ab(a + 0x10, a + 0x10, &v10);
        if (current_level_mp_us == 0x2B || current_level_mp_us == 0x35) {
            if (coll_result_mp_us.m18 != 0 && *(s16 *)(coll_result_mp_us.m18 + 0xAA) == 0x1B23) {
                *(f32 *)(s + 0x298) += D_L39_0024AFEC_00543220 * 0.00027777778f;
                if (*(f32 *)(a + 0x18) < *(f32 *)(coll_result_mp_us.m18 + 0x18)) {
                    *(f32 *)(a + 0x18) = *(f32 *)(coll_result_mp_us.m18 + 0x18) + 0.15f;
                }
            }
        }
        {
            u8 *q = *(u8 **)(s + 0x384);
            if (q != 0) {
                u8 *m = coll_result_mp_us.m18;
                if (m != 0 && *(s32 *)(q + 0x2D8) == 0 && *(s32 *)(q + 0x2DC) == 0
                    && (*(s16 *)(m + 0xAA) == 0x10C6 || *(s16 *)(m + 0xAA) == 0x1A47)) {
                    func_00388758(&v90, &coll_result_mp_us.v40, a + 0xC0);
                    if (0.0f < v90.z) {
                        func_003886E8(&v90, &v90, -0.027222223f);
                    } else {
                        func_003886E8(&v90, &v90, 0.027222223f);
                    }
                    vec_add_ab(s + 0x290, s + 0x290, &v90);
                    *(f32 *)(s + 0x298) -= 0.008166667f;
                }
            }
        }
        if (*(f32 *)(s + 0x298) < 0.0f) {
            u8 *m = coll_result_mp_us.m18;
            if (m == 0 || *(s16 *)(m + 0xAA) == 0x10C6 || *(s16 *)(m + 0xAA) == 0x1A47) {
                *(f32 *)(s + 0x298) = 0.0f;
            }
        }
        if (flag == 0) {
            func_003886E8(&v40, s + 0x290, 1.0f - f);
            vec_add_ba(&v90, a + 0x10, &v40);
            f = coll_sphere_cast(a + 0x10, &v90, 0x84, a, 2.5f);
            if (f < 1.0f) {
                if (0.0f <= f) {
                    flag = 1;
                    goto hit;
                }
            } else {
                vec_add_ab(a + 0x10, a + 0x10, &v40);
            }
        }
    } else {
        vec_add_ab(a + 0x10, a + 0x10, &v40);
    }
    {
        s32 k;
        for (k = 0; k < 4; k++) {
            s32 moved = 0;
            if (coll_sphere_push(a + 0x10, 4, a, 2.5f) != 0) {
                *(vu0_q *)(a + 0x10) = *(vu0_q *)&coll_result_mp_us.v30;
                moved = 1;
            }
            if (func_L01_003FBAF8(a + 0x10, 0, 2.5f) != 0) {
                *(vu0_q *)(a + 0x10) = *(vu0_q *)&coll_result_mp_us.v30;
                moved = 1;
            }
            if (moved == 0) {
                break;
            }
        }
    }
    if (*(s32 *)(s + 0x3BC) != 0) {
        *(f32 *)(a + 0x18) -= 0.5f;
    }
    if (*(f32 *)(a + 0x10) < 10.0f) *(f32 *)(a + 0x10) = 10.0f;
    if (1013.0f < *(f32 *)(a + 0x10)) *(f32 *)(a + 0x10) = 1013.0f;
    if (*(f32 *)(a + 0x14) < 10.0f) *(f32 *)(a + 0x14) = 10.0f;
    if (1013.0f < *(f32 *)(a + 0x14)) *(f32 *)(a + 0x14) = 1013.0f;
    if (*(f32 *)(a + 0x18) < 10.0f) *(f32 *)(a + 0x18) = 10.0f;
    if (1013.0f < *(f32 *)(a + 0x18)) *(f32 *)(a + 0x18) = 1013.0f;
    tbl = mp_moby_instances_us;
    for (i = 0; i < 18; i++) {
        s32 idx = slots[i];
        if (idx != -1) {
            MpHoverMobyInstance *e = &tbl[idx];
            if (all != 0 || e->fAA != 0x10C6) {
                e->f98 = 0;
            }
        }
    }
    if (n > 0) {
        u8 **p = list;
        for (i = n; i != 0; i--) {
            u8 *m = *p++;
            *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
        }
    }
    *(f32 *)(s + 0x368) = *(f32 *)(a + 0x18);
    *(vu0_q *)(s + 0x420) = *(vu0_q *)(a + 0x10);
    return ret;
}
/* localdecomp:end func_L39_00543220 */
