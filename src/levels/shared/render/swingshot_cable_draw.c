#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0052A2B8 */
#include "vu0.h"
struct SwingshotMoby;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0052A2B8;
typedef struct {
    V4_0052A2B8 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long tag[4];
} SwingshotCableQuad;
typedef struct {
    u8 pad0[0x14];
    u8 *f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    u8 *f24;
    f32 f28;
    s32 f2C;
    u32 f30;
} SwingshotCableVars;
extern u8 *sparkle_textures __attribute__((section(".data")));
extern unsigned long texture_tex0_get(int);
extern void moby_point_position(struct SwingshotMoby *, s32, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_int_mp(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 angle_wrap_front(f32);
extern void fx_quad_draw(void *, s32, s32);

/* from rac2-decomp's func_L01_0038EF40 (the wavy link strip), here drawn twice with sparks */
/* Draw callback that draws the swingshot's cable as a wavy textured strip from the claw to the
   weapon, twice with different widths and colors, with sparks and glows at the claw end. */
void swingshot_cable_draw(struct SwingshotMoby *self) {
    u8 *moby = (u8 *)self;
    SwingshotCableQuad q;
    V4_0052A2B8 start;
    V4_0052A2B8 cur;
    V4_0052A2B8 end;
    V4_0052A2B8 dir;
    V4_0052A2B8 side;
    V4_0052A2B8 up;
    V4_0052A2B8 tmp;
    V4_0052A2B8 to;
    V4_0052A2B8 off;
    V4_0052A2B8 pos;
    V4_0052A2B8 vel;
    SwingshotCableVars *data;
    u8 *player;
    s32 i;
    s32 n;
    f32 ang;
    f32 dang;
    f32 half_width;
    f32 length;
    f32 t;
    f32 step;
    f32 wave;
    f32 s;
    f32 sn;
    f32 a;
    f32 amplitude;
    f32 sc;
    u8 *r;
    s32 k;
    unsigned long tex;
    unsigned long t2 = 0xFF9000000260;
    unsigned long t3 = 0xFF00000044;

    if (moby == 0) {
        return;
    }
    data = *(SwingshotCableVars **)(moby + 0x68);
    if (data == 0) {
        return;
    }
    data->f28 += 0.2f;
    player = data->f24;
    if (data->f28 >= 3.0f) {
        data->f28 = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            data->f2C = 14;
            data->f30 = 0x3020FF20;
            half_width = 0.11f;
        } else {
            data->f2C = 0x45;
            data->f30 = 0x80208040;
            half_width = 0.05f;
        }
        tex = texture_tex0_get(data->f2C);
        q.col[3] = data->f30;
        q.col[2] = data->f30;
        q.col[1] = data->f30;
        q.col[0] = data->f30;
        q.tag[1] = tex;
        q.tag[2] = t2;
        q.tag[0] = 0;
        q.tag[3] = t3;
        q.uv[0][0] = data->f28 + 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = data->f28 + 1.0f;
        q.uv[1][1] = 0.0f;
        q.uv[2][0] = data->f28 + 0.0f;
        q.uv[2][1] = 1.0f;
        q.uv[3][0] = data->f28 + 1.0f;
        q.uv[3][1] = 1.0f;
        moby_point_position(self, 1, &end);
        start = *(V4_0052A2B8 *)(data->f14 + 0x10);
        cur = start;
        dang = fast_atan2(*(f32 *)(player + 0x23A0) - *(f32 *)(moby + 0x10),
                            *(f32 *)(player + 0x23A4) - *(f32 *)(moby + 0x14));
        n = rand_range_signed_mp(2.0f, 5.0f);
        pos.x = *(f32 *)(moby + 0x10) + rand_range_mp(-0.01f, 0.01f);
        pos.y = *(f32 *)(moby + 0x14) + rand_range_mp(-0.01f, 0.01f);
        pos.z = *(f32 *)(moby + 0x18) + rand_range_mp(-0.01f, 0.01f);
        s = rand_range_mp(0.4f, 0.6f);
        sc = rand_range_mp(4.5f, 6.0f);
        ang = angle_add(dang, rand_range_signed_mp(0.0f, 1.3962634f));
        sc *= 0.020000001f;
        vel.x = fast_cos(ang);
        vel.x *= sc;
        vel.y = fast_sin(ang);
        vel.y *= sc;
        vel.z = 0.0f;
        vel.z = rand_range_mp(0.0f, 0.5f);
        vel.z *= 0.020000001f;
        particle_spawn_sprite(&start, &vel, (rand_int_mp(15, 25) * 5 + 2) / 6, 0x40FF7F, n, 0x7F, 0x7F,
                          s * 210000.0f, 2100.0f, 0.0064000003f, 6);
        n = -(n * 2);
        k = rand_int_mp(15, 25);
        s *= 3.0f;
        r = particle_spawn_sprite(&start, &vel, (k * 5 + 2) / 6, 0xFF20, n, 0x30, 0x30,
                              s * 210000.0f, 4200.0f, 0.0064000003f, 0);
        if (r != 0) {
            r[2] = *sparkle_textures;
        }
        fx_billboard(&start, 0x31, 0x2F208040, 1, 0.25f, 0.125f, 0.0f);
        fx_billboard(&start, 0x31, 0x2F208040, 1, 0.4f, 0.124f, 0.0f);
        fx_billboard(&start, 0xB, 0x2F007F00, 1, 0.55f, 0.123f, 0.0f);
        vec_sub_ab(&dir, &end, &start);
        length = vec_length(&dir);
        tmp = dir;
        tmp.z -= 0.1f;
        vec3_cross(&side, &dir, &tmp);
        vec3_cross(&up, &dir, &side);
        q.v[0] = start;
        q.v[2] = start;
        q.v[2].z += half_width;
        q.v[0].z -= half_width;
        amplitude = fast_cos(angle_wrap_front(data->f18));
        t = 0.0f;
        while (t < length) {
            step = 0.4f;
            if (length - t < step) {
                step = length - t;
            }
            t += step;
            a = t * 3.1415927f;
            sn = fast_sin(a / length);
            wave = fast_sin(angle_wrap_front(a / data->f1C)) * sn;
            wave *= amplitude;
            wave *= data->f20;
            vec_set_length(&dir, &dir, step);
            vec_add_ab(&cur, &cur, &dir);
            q.v[1] = cur;
            q.v[3] = cur;
            vec_sub_ba(&to, player + 0x23A0, &cur);
            vec3_cross(&off, &to, &dir);
            vec_set_length(&off, &off, half_width);
            vec_add_ab(&q.v[1], &q.v[1], &off);
            vec_sub_ab(&q.v[3], &q.v[3], &off);
            vec_set_length(&tmp, &side, wave);
            vec_add_ab(&q.v[1], &q.v[1], &tmp);
            vec_add_ab(&q.v[3], &q.v[3], &tmp);
            fx_quad_draw(&q, 0, 1);
            start = cur;
            q.v[0] = q.v[1];
            q.v[2] = q.v[3];
        }
    }
}
/* localdecomp:end func_L39_0052A2B8 */

/* localdecomp:start func_L39_0052AA00 */
#include "vu0.h"

typedef struct SwingshotHeroVtable {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} SwingshotHeroVtable;

typedef struct SwingshotClawFlight {
    u8 pad0[4];
    f32 f4;
} SwingshotClawFlight;

typedef struct SwingshotRotation {
    vu0_v4 v[3];
} SwingshotRotation;

typedef struct SwingshotClawInstance {
    u8 pad0[0x10];
    vu0_v4 v10;
    u8 pad20[0x34 - 0x20];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    SwingshotClawFlight *p68;
    u8 pad6C[0xC0 - 0x6C];
    SwingshotRotation m;
} SwingshotClawInstance;

typedef struct SwingshotHero {
    u8 pad0[0x14];
    SwingshotHeroVtable *vt;
    u8 pad18[0x180 - 0x18];
    u8 b180[0x2F0 - 0x180];
    s32 s2F0;
    u8 pad2F4[0x470 - 0x2F4];
    s32 s470;
    u8 pad474[0x610 - 0x474];
    f32 f610;
    u8 pad614[0x15E0 - 0x614];
    u8 *p15E0;
    u8 *p15E4;
    u8 pad15E8[0x15EC - 0x15E8];
    s16 h15EC;
    u8 pad15EE[0x19E4 - 0x15EE];
    u8 b19E4;
    u8 pad19E5[0x1A14 - 0x19E5];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 b1A40;
    u8 pad1A41[0x2488 - 0x1A41];
    s16 h2488;
    u8 pad248A[0x24C9 - 0x248A];
    u8 b24C9;
} SwingshotHero;

typedef struct SwingshotVars {
    u8 pad0[0x14];
    SwingshotClawInstance *p14;
    f32 f18;
    f32 f1C;
    f32 f20;
    SwingshotHero *p24;
} SwingshotVars;

typedef struct SwingshotMoby {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u8 b34;
    u8 pad35[0x60 - 0x35];
    u8 b60;
    u8 pad61[0x68 - 0x61];
    SwingshotVars *p68;
    u8 pad6C[0xC0 - 0x6C];
    SwingshotRotation m;
} SwingshotMoby;

typedef union Buf_0052AA00 {
    u8 b[8];
    u32 w[2];
} Buf_0052AA00;

typedef union Tmp_0052AA00 {
    vu0_v4 v;
    Buf_0052AA00 buf;
} Tmp_0052AA00;

extern u8 hero_value_decode_table[];
extern vu0_v4 swingshot_joint_0_position __attribute__((section(".sdata")));
extern f32 swingshot_joint_1_position[] __attribute__((section(".sdata")));
extern s32 D_L39_0024AA84;
__asm__(".extern D_L39_0024AA84, 4");

extern void mp_player_find_by_moby(SwingshotMoby *, void *);
extern SwingshotClawInstance *swingshot_claw_spawn(SwingshotMoby *, f32);
extern void reticle_marker_add(s32, SwingshotMoby *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_point_position(SwingshotMoby *, s32, void *);
extern f32 vec_distance(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void draw_callback2_add(void (*)(SwingshotMoby *), SwingshotMoby *);
extern void draw_callback_add(void (*)(SwingshotMoby *), SwingshotMoby *);
extern void electric_arc_update(SwingshotMoby *);
extern void hook_gadget_glow_draw(SwingshotMoby *);
extern s32 moby_play_sound_mp(s32, s32, SwingshotMoby *);
extern s32 gadget_event_take(void *, s32, s32, s32);
extern s32 timer_tick(void *);
extern void swingshot_cable_draw(SwingshotMoby *);

/* Decodes the scrambled 32-bit value kept at q: the byte there and its address select eight
   table bytes, which are unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 Dec_0052AA00(u8 *scrambled) {
    Buf_0052AA00 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        return 0;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)scrambled;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Like Dec_0052AA00, but uses the caller's 8-byte work buffer. */
static __inline__ u32 DecQ_0052AA00(u8 *scrambled, Buf_0052AA00 *work) {
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        return 0;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = work->b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = work->w[0] ^ (u32)scrambled;
    b = work->w[1] ^ a;
    work->w[0] = a;
    work->w[1] = b;
    return b;
}

/* Update of the held swingshot (probably the Hypershot): creates its claw, shows markers over
   swing targets, and runs the states that fire the claw at the target, hold it there while the
   player swings and reel it back. */
void swingshot_update(SwingshotMoby *moby) {
    SwingshotVars *data;
    SwingshotHero *player;
    SwingshotClawFlight *claw_pvars;
    f32 distance;
    s32 n;

    data = moby->p68;
    if (moby->b20 == 0) {
        mp_player_find_by_moby(moby, (u8 *)data + 0x24);
    }
    player = data->p24;
    if ((Dec_0052AA00(&player->b19E4) ^ 1) == 0) {
        player->vt->fn34(player, 0x1D, 1, 0, 1);
    }
    if (data != 0) {
        claw_pvars = 0;
        if (data->p14 == 0) {
            data->p14 = swingshot_claw_spawn(moby, 0.96000004f);
        }
        if (data->p14 != 0) {
            claw_pvars = data->p14->p68;
        }
        if ((Dec_0052AA00(&player->b19E4) ^ 1) == 0 || (Dec_0052AA00(&player->b19E4) ^ 0x1D) == 0) {
            if (player->s2F0 >= 2) {
                if (player->b1A14 != 0) {
                    reticle_marker_add(player->b24C9, moby, 0xFF0000FF, 0, 0x24, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
                if (player->p15E0 != 0) {
                    u8 *pos = player->p15E0 + 0x10;
                    if (player->b1A14 != 0) {
                        reticle_marker_add(player->b24C9, moby, 0xFFFF0000, pos, 0x24, -1, 4, 1.4f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                    }
                }
            }
        }
        moby_point_position(moby, 0, &swingshot_joint_0_position);
        moby_point_position(moby, 1, &swingshot_joint_1_position);
        {
        vu0_v4 sv = swingshot_joint_0_position;
        Tmp_0052AA00 b;
        vu0_v4 a;
        swingshot_joint_1_position[2] -= 0.02f;
        if ((u32)(moby->b20 - 2) >= 0x13) {
            if (data->p14 != 0) {
                moby_point_position(moby, 0, (u8 *)data->p14 + 0x10);
                data->p14->m = moby->m;
                data->p14->h34 |= 0x41;
            }
        }
        switch (moby->b20) {
        case 0:
        case 1:
            if (moby->b60 & 2) {
                moby->b20 = 1;
            }
            gadget_event_take(&player->b1A40, 0, 1, 0);
            if ((DecQ_0052AA00(&player->b19E4, &b.buf) ^ 0x2B) == 0 && claw_pvars != 0 && player->p15E4 != 0) {
                distance = vec_distance(player->p15E4 + 0x10, (u8 *)data->p14 + 0x10);
                n = player->s470 <= 0x18 ? 4 : 6;
                claw_pvars->f4 = distance / (f32)n;
                data->f20 = 0.28f;
                data->f1C = 1.0f;
                data->f18 = 0;
                moby_play_sound_mp(0, 0, moby);
                moby->b20 = 9;
            }
            break;
        case 6:
            draw_callback2_add(swingshot_cable_draw, moby);
            claw_pvars->f4 = 1.6000001f;
            moby->b20 = 7;
            break;
        case 7: {
            moby_point_position(moby, 0, &a);
            vec_sub_ab(&b.v, &a, (u8 *)data->p14 + 0x10);
            distance = claw_pvars->f4;
            distance += vec_length(player->b180);
            if (distance < vec_distance((u8 *)data->p14 + 0x10, &a)) {
                vec_set_length(&b.v, &b.v, distance);
                vec_add_ba((u8 *)data->p14 + 0x10, (u8 *)data->p14 + 0x10, &b.v);
                draw_callback2_add(swingshot_cable_draw, moby);
            } else {
                data->p14->v10 = a;
                moby->b20 = 1;
            }
            break;
        }
        case 9: {
            draw_callback2_add(swingshot_cable_draw, moby);
            vec_sub_ab(&b.v, player->p15E4 + 0x10, (u8 *)data->p14 + 0x10);
            if (claw_pvars->f4 < vec_length(&b.v)) {
                vec_set_length(&b.v, &b.v, claw_pvars->f4);
                vec_add_ba((u8 *)data->p14 + 0x10, (u8 *)data->p14 + 0x10, &b.v);
            } else {
                data->p14->v10 = *(vu0_v4 *)(player->p15E4 + 0x10);
                moby->b20 = 0xB;
                moby_play_sound_mp(1, 0, moby);
            }
            break;
        }
        case 10:
            draw_callback2_add(swingshot_cable_draw, moby);
            moby->b20 = 0xB;
            break;
        case 11:
            draw_callback2_add(swingshot_cable_draw, moby);
            data->f20 *= 0.27999997f;
            data->f18 += 0.69813168f;
            if (data->f20 < 0.16800001f) {
                player->h15EC = 1;
                moby->b20 = 0xC;
            }
            break;
        case 12:
            if (player->p15E4 != 0) {
                data->p14->v10 = *(vu0_v4 *)(player->p15E4 + 0x10);
            }
            data->f20 *= 0.27999997f;
            data->f18 += 0.69813168f;
            draw_callback2_add(swingshot_cable_draw, moby);
            if ((DecQ_0052AA00(&player->b19E4, &b.buf) ^ 0x2B) != 0) {
                moby->b20 = 0xD;
            }
            break;
        case 13:
            draw_callback2_add(swingshot_cable_draw, moby);
            claw_pvars->f4 = 1.6000001f;
            moby->b20 = 0xE;
            break;
        case 14: {
            moby_point_position(moby, 0, &a);
            vec_sub_ab(&b.v, &a, (u8 *)data->p14 + 0x10);
            if (claw_pvars->f4 < vec_distance((u8 *)data->p14 + 0x10, &a)) {
                vec_set_length(&b.v, &b.v, claw_pvars->f4);
                vec_add_ba((u8 *)data->p14 + 0x10, (u8 *)data->p14 + 0x10, &b.v);
                draw_callback2_add(swingshot_cable_draw, moby);
            } else {
                data->p14->v10 = a;
                moby->b20 = 1;
            }
            if ((Dec_0052AA00(&player->b19E4) ^ 0x2B) == 0 && claw_pvars != 0 && player->p15E4 != 0) {
                claw_pvars->f4 = vec_distance(player->p15E4 + 0x10, (u8 *)data->p14 + 0x10) / 10.0f;
                data->f18 = 0;
                data->f20 = 0;
                data->f1C = 1.0f;
                moby->b20 = 9;
            }
            break;
        }
        case 25:
            break;
        case 22:
            if (timer_tick(&D_L39_0024AA84) != 0) {
                player->f610 = 1.0f;
                D_L39_0024AA84 = 6;
                moby->b20 = 0x17;
            }
            break;
        }
        }
        electric_arc_update(moby);
        if ((moby->b34 ^ 1) & 1) {
            if (player != 0) {
                if (player->h2488 == 0) {
                    draw_callback_add(hook_gadget_glow_draw, moby);
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0052AA00 */
