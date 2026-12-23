#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_004133A8 (src/levels/shared/L40_004132C8.c): 12 -> 14; 350 -> 420; 100 -> 120 (twice) */
extern u8 *moby_array_base_us;

/* localdecomp:start func_L40_00412B88 */
typedef int Q_004133A8 __attribute__((mode(TI)));

typedef union VehiclePadDecodeBuffer {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
    Q_004133A8 q;
} VehiclePadDecodeBuffer;

typedef struct Rec_004133A8 {
    s32 w0;
    s32 w4;
    s32 w8;
    u8 padC[0x10];
} Rec_004133A8;

typedef struct VehiclePadVehicleVars {
    u8 pad0[0x1C];
    s32 w1C;
    u8 pad20[0x20];
    s32 w40;
} VehiclePadVehicleVars;

typedef struct VehiclePadVehicleMoby {
    u8 pad0[0x68];
    VehiclePadVehicleVars *p68;
} VehiclePadVehicleMoby;

typedef struct VehiclePadVars {
    s32 w0;
    u8 pad4[0x18];
    s32 w1C;
    u8 pad20[0x20];
    s16 h40[4];
    s32 w48[2];
    s32 w50[4];
    s32 w60[4];
} VehiclePadVars;

extern u8 *D_L40_002417C0;
extern s32 *D_L40_002412A0;
typedef struct Tab_004133A8 { u8 pad0[0x88]; s32 w88[1]; } Tab_004133A8;
extern Tab_004133A8 *team_code_table_us[];
extern Rec_004133A8 D_L40_003AA820[];
extern u8 scramble_table_us[];
__asm__(".extern D_L40_002417C0, 16");
__asm__(".extern D_L40_002412A0, 16");
__asm__(".extern D_L40_002485DC, 16");

static __inline__ u32 Decode_004133A8(u8 *q) {
    VehiclePadDecodeBuffer buf;
    s32 n, k, m, i;
    u32 r;
    u8 *d;

    if (*q == 0) {
        r = 0;
    } else {
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table_us[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)q;
    buf.w[1] ^= buf.w[0];
        r = buf.w[1];
    }
    return r;
}

static __inline__ s32 IsState_004133A8(u8 *o, u32 st) {
    u8 r;

    if (*(u8 **)(o + 0x2530) != 0) {
        r = 0;
        if ((*(u8 **)(o + 0x2530))[0x27B] != 0 && (Decode_004133A8(o + 0x19E4) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}

void vehicle_pad_update(u8 *self) {
    extern void fe_func_003C2880(void *);
    extern void moby_make_guber(void *, s32, s32);
    extern void moby_set_state(void *, s32, s32);
    extern u8 *hero_local_get(s32);
    extern void fe_func_0038CB00(void *);
    extern s32 guber_event_exists_mp(void *, s32);
    extern void vehicle_pad_event_send_board(void *, s32, void *, s32, f32);
    extern s32 hud_label_active(s32);
    extern void message_show(s32, s32, s32);
    VehiclePadVars *s3;
    u8 *s0;
    s32 fp;
    s32 s7;
    s32 s5;
    s32 a1;
    u8 *ent;
    s32 j;

    s3 = *(VehiclePadVars **)(self + 0x68);
    if (*(u16 *)(self + 0x96) < 0x7FFD) {
        *(u16 *)(self + 0x96) = *(u16 *)(self + 0x96) + 1;
    }
    switch (self[0x20]) {
    case 0:
        if (*(s8 *)(D_L40_002417C0 + 0x195) == 0) {
            fe_func_003C2880(self);
            return;
        }
        moby_make_guber(self, -1, 1);
        for (j = 3; j >= 0; j--) {
            s3->h40[j] = 0;
        }
        moby_set_state(self, 1, -1);
        return;
    case 1:
        break;
    default:
        return;
    }
    if (s3->w0 == -1) {
        return;
    }
    fp = -1;
    ent = 0;
    s7 = 1;
    if (s3->w1C >= 0) {
        VehiclePadVehicleVars *sb;

        ent = moby_array_base_us + s3->w1C * 256;
        sb = ((VehiclePadVehicleMoby *)ent)->p68;
        s7 = sb->w40;
        fp = team_code_table_us[0]->w88[sb->w1C];
        if (*(s32 *)(D_L40_002417C0 + 0x180) == 2) {
            s7 = 1;
        } else if (*(s32 *)(D_L40_002417C0 + 0x180) == 1) {
            s7 = 0;
        }
    }
    for (s5 = 0; s5 < *D_L40_002412A0; s5++) {
        s0 = hero_local_get(s5);
        fe_func_0038CB00((u8 *)s3 + 0x40 + s0[0x24C9] * 2);
        if (s0 != 0) {
            s3->w50[s0[0x24C9]] = 0;
            if (*(s32 *)(s0 + 0x2CC) == (s32)self) {
                if ((Decode_004133A8(s0 + 0x19E6) ^ 0x14) != 0) {
                    if ((u8)IsState_004133A8(s0, 0x31)) {
                        continue;
                    }
                    if (*(s16 *)(s0 + 0x2DE) < 0xE && D_L40_003AA820[*(s32 *)(s0 + 0x2544)].w0 != 5) {
                        a1 = *(s32 *)(s0 + 0x251C) != 0;
                        s3->w50[s0[0x24C9]] = (s32)s0;
                        if ((s7 != 0 || fp == *(s32 *)(s0 + 0x2548)) && a1 == 0) {
                            D_L40_003AA820[*(s32 *)(s0 + 0x2544)].w0 = 4;
                            D_L40_003AA820[*(s32 *)(s0 + 0x2544)].w8 = 10;
                            if (ent != 0) {
                                s3->w60[s0[0x24C9]] = 0xA40;
                            } else {
                                s3->w60[s0[0x24C9]] = 0xA41;
                            }
                            if ((*(s32 *)(*(u8 **)(s0 + 0x2534) + 0x1A4) & 0x10) != 0) {
                                if (guber_event_exists_mp(self, *(s32 *)(s0 + 0x2544)) != 0) {
                                    return;
                                }
                                if ((Decode_004133A8(s0 + 0x19E4) ^ 0x66) == 0) {
                                    return;
                                }
                                {
                                    VehiclePadDecodeBuffer pos;

                                    pos.q = *(Q_004133A8 *)(self + 0x10);
                                    pos.f[2] = pos.f[2] + 0.2f;
                                    vehicle_pad_event_send_board(self, *(s32 *)(s0 + 0x2544), &pos, ent != 0, *(f32 *)(*(u8 **)(s0 + 0x2524) + 0xF8));
                                }
                                return;
                            }
                        } else {
                            s3->w60[s0[0x24C9]] = -1;
                            if (a1 != 0) {
                                if (*(s32 *)(s0 + 0x2548) == fp) {
                                    s3->w60[s0[0x24C9]] = 0x1701;
                                } else if (*(s32 *)(D_L40_002417C0 + 0x180) == 0) {
                                    s3->w60[s0[0x24C9]] = 0xA3F;
                                }
                            } else if (*(s32 *)(D_L40_002417C0 + 0x180) == 0) {
                                s3->w60[s0[0x24C9]] = 0xA3F;
                            }
                        }
                        a1 = hud_label_active(s0[0x24C9]);
                        if (a1 == 0) {
                            if (s3->h40[s0[0x24C9]] == 0 && s3->w60[s0[0x24C9]] != -1) {
                                message_show(s3->w60[s0[0x24C9]], -1, s0[0x24C9]);
                                s3->h40[s0[0x24C9]] = 0x1A4;
                                continue;
                            }
                        }
                        if (a1 != 0) {
                            if (s3->h40[s0[0x24C9]] < 120) {
                                s3->h40[s0[0x24C9]] = 120;
                            }
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L40_00412B88 */
