#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00550780 */
#include "vu0.h"


extern struct MpWeaponTable mp_weapon_table_us[];
extern struct CollResult coll_result_mp_us;
extern u8 hero_weapon_bits_decode_table_us[];
extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 func_L01_0032FE90_00550780(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} SniperShotImpactMpArgs;


/* Fills the segment with the impact point as its first end and the shot's position as its second.
   */
static __inline__ void init_005510B0(SniperShotImpactView *s, vu0_v4 *pos, vu0_q *v) {
    vu0_q *b = (vu0_q *)&s->b;
    vu0_q t = *(vu0_q *)pos;
    vu0_q u = *v;
    *b = t;
    s->a = u;
}

/* Returns the weapon's bit of the hero's scrambled weapon-upgrade word. */
static __inline__ s32 chk_005510B0(u8 *o, s32 sh) {
    u32 buf[2];
    u8 *p;
    u8 *dst;
    u32 n, m, base, t, a, b, q;
    s32 i;
    u16 x;

    p = o + 0x1A41;
    if (o[0x1A41] == 0) {
        x = 0;
    } else {
        n = o[0x1A41];
        m = n + 1;
        base = ((u32)p - n) & 7;
        dst = (u8 *)buf;
        i = 0;
        do {
            t = (base + i) & 7;
            i += 3;
            *dst++ = hero_weapon_bits_decode_table_us[t * 209 + m];
        } while (i < 24);
        a = buf[0] ^ (u32)p;
        b = buf[1] ^ a;
        buf[0] = a;
        q = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        buf[1] = q;
        x = *(u16 *)&buf[1];
    }
    return ((s16)x >> sh) & 1;
}

/* Impact of the shot: if the spot is in view (or the shot's mode is 1) it spawns an explosion and
   two glare particles thrown towards the camera. It also does splash damage with radius 2 when
   the weapon is upgraded, or when the shot had a target other than what it hit. */
void sniper_shot_impact_mp_us(struct Moby *a0, void *a1) {
    SniperShotImpactView seg;
    struct SniperVars *st;
    struct MpWeaponTable *p;
    s32 i;
    s32 vis;

    init_005510B0(&seg, &a0->position, a1);
    st = a0->pvar;
    seg.b.w = 1.5f;
    if (sphere_in_view_mp(&seg.b, 0, 96.0f) >= 0 || st->unk_38 == 1) {
        vu0_v4 dir;

        func_L01_0032FE90_00550780(&seg, 0, 0xC, 4, 5, 5, 0, 0, 0.13f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF20FF, 0xFF8F00,
                          0xFF6430, 0x7FFFA0FF, 0x28FF00FF, 0xFF6430, 0);

        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(a0->position));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(((struct MpHero *)st->ratchet)->camera_pos));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(dir) : "j"(qr));
            vec_set_length_us(&dir, &dir, rand_range_mp_us(0.1f, 0.2f));
            for (i = 0; i < 2; i++) {
                dir.x += rand_range_mp_us(-0.05f, 0.05f);
                dir.y += rand_range_mp_us(-0.05f, 0.05f);
                dir.z += rand_range_mp_us(-0.05f, 0.05f);
                particle_spawn_glare_us(&seg, &dir, rand_int_mp_us(0x19, 0x28), 0.004055556f);
            }
        }
    }
    vis = (s32)(void *)st->target;
    if ((vis == 0 || vis == (s32)coll_result_mp_us.moby) && !chk_005510B0(st->ratchet, 3)) {
        return;
    }
    {
    Coll args;
    args.moby = a0;
    args.unk_14 = 0x1010001;
    if (hero_weapon_upgraded_mp_us(st->ratchet, 3)) {
        struct MpWeaponTable *tb = mp_weapon_table_us;
        p = tb + tb[3].mp_weapon_index2;
    } else {
        p = mp_weapon_table_us;
        p += 3;
    }
    args.damage = p->damage2;
    args.unk_20 = 1;
    args.unk_00 = *(vu0_q *)&st->unk_00;
    vec_set_length_us(&args, &args, 1.0f);
    args.unk_18 = 3;
    ((SniperShotImpactMpArgs *)(&args))->unk_0C = 5627.9248f;
    args.unk_19 = 2;
    args.oclass = (u16)a0->oclass;
    ball_damage_us(&seg, 1, ((struct MpHero *)st->ratchet)->body_moby, &args, 2.0f);
    }
}
/* localdecomp:end func_L39_00550780 */
