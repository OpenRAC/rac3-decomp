#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 b0;
    u8 b1;
    u8 b2;
} HeroPositionPacket;

/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern void hero_collision_size_update_mp(void *);
extern void hero_ground_probe_mp(u8 *);

/* localdecomp:start func_L39_00626910 */
extern void hero_scale_flat_mp(void *, void *, void *, f32);
extern void hero_scale_up_component_mp(void *, void *, void *, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);

/* Shapes a knockback vector relative to the hero's up axis: with big set, scales its horizontal
   and up parts by the two numbers; otherwise sets the horizontal length and the up component to
   them. */
void hero_shape_knockback_mp(void *ratchet, void *push, s32 big, f32 horizontal, f32 up)
{
    if (big != 0) {
        hero_scale_flat_mp(ratchet, push, push, horizontal);
        hero_scale_up_component_mp(ratchet, push, push, up);
    } else {
        hero_set_flat_length_mp(ratchet, push, push, horizontal);
        hero_set_up_component_mp(ratchet, push, push, up);
    }
}
/* localdecomp:end func_L39_00626910 */

/* localdecomp:start func_L39_00626998 */
typedef struct AttackerGuberVtable {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
} AttackerGuberVtable;

typedef struct AttackerGuber {
    s32 f0;
    u8 pad4[0x10];
    AttackerGuberVtable *f14;
    u8 pad18[0x18];
    struct AttackerGuber *f30;
} AttackerGuber;

typedef struct AttackerMoby {
    u8 pad0[0x68];
    AttackerGuber *f68;
    u8 pad6C[0x3E];
    s16 hAA;
    u8 padAC[0xC];
    struct AttackerMoby *fB8;
} AttackerMoby;

extern AttackerGuber *moby_owner_player(AttackerMoby *);
extern s32 moby_get_guber(AttackerMoby *);

/* Records who is attacking the hero from the attacking moby: the kind of source at +0x24D0 (from
   its class) and the attacker's guber UID at +0x24CC. Returns 0 when the attacker's guber counts
   as friendly to the hero's team, else 1. */
s32 hero_record_attacker_mp(u8 *ratchet, AttackerMoby *attacker_moby, s32 keep_uid) {
    s32 found;
    AttackerGuber *guber;
    AttackerGuber *linked_guber;
    AttackerGuber *attacker_vars;

    found = 0;
    if (attacker_moby != 0) {
        guber = moby_owner_player(attacker_moby);
    } else {
        guber = 0;
    }
    if (guber != 0) {
        if (guber->f14->f1C(guber, *(s32 *)(ratchet + 0x2548)) != 0) {
            if (keep_uid != 0) {
                *(s32 *)(ratchet + 0x24CC) = guber->f0;
            }
            return 0;
        }
        switch (attacker_moby->hAA) {
        case 0x1095:
            *(s32 *)(ratchet + 0x24D0) = 1;
            break;
        case 0x1087:
            *(s32 *)(ratchet + 0x24D0) = 2;
            break;
        case 0x1096:
        case 0x1097:
            *(s32 *)(ratchet + 0x24D0) = 3;
            break;
        case 0x108C:
            *(s32 *)(ratchet + 0x24D0) = 4;
            break;
        case 0x18AB:
            *(s32 *)(ratchet + 0x24D0) = 10;
            break;
        case 0x1099:
            *(s32 *)(ratchet + 0x24D0) = 6;
            break;
        case 0x10A4:
            *(s32 *)(ratchet + 0x24D0) = 7;
            break;
        case 0x108F:
            *(s32 *)(ratchet + 0x24D0) = 5;
            break;
        default:
            *(s32 *)(ratchet + 0x24D0) = -1;
            break;
        }
        *(s32 *)(ratchet + 0x24CC) = guber->f0;
    } else {
        while (attacker_moby != 0 && attacker_moby->fB8 != 0 && attacker_moby->fB8 != attacker_moby) {
            switch (attacker_moby->hAA) {
            case 0x1094:
                *(s32 *)(ratchet + 0x24D0) = 1;
                break;
            case 0x1087:
                *(s32 *)(ratchet + 0x24D0) = 2;
                break;
            case 0x1096:
                *(s32 *)(ratchet + 0x24D0) = 3;
                break;
            case 0x108A:
                *(s32 *)(ratchet + 0x24D0) = 5;
                break;
            case 0x1089:
                *(s32 *)(ratchet + 0x24D0) = 4;
                break;
            case 0x18AB:
                *(s32 *)(ratchet + 0x24D0) = 10;
                break;
            case 0x1098:
                *(s32 *)(ratchet + 0x24D0) = 6;
                break;
            case 0x10A4:
                *(s32 *)(ratchet + 0x24D0) = 7;
                break;
            case 0x108F:
                *(s32 *)(ratchet + 0x24D0) = 5;
                attacker_vars = attacker_moby->f68;
                if (attacker_vars != 0) {
                    linked_guber = attacker_vars->f30;
                    if (linked_guber != 0) {
                        found = 1;
                        if (linked_guber->f14->f1C(linked_guber, *(s32 *)(ratchet + 0x2548)) != 0) {
                            *(s32 *)(ratchet + 0x24D0) = -1;
                            return 0;
                        }
                        *(s32 *)(ratchet + 0x24CC) = attacker_vars->f30->f0;
                    }
                }
                break;
            case 0x16DB:
            case 0x1700:
            case 0x1900:
            case 0x1902:
            case 0x1904:
            case 0x1ADC:
            case 0x1B00:
            case 0x1CF0 ... 0x1CFE:
            case 0x1D00:
            case 0x1D02:
            case 0x1D04:
            case 0x1E59:
            case 0x1E5B:
            case 0x1E5D:
            case 0x1E5F:
            case 0x1E77:
            case 0x1E78:
            case 0x1E7A:
            case 0x1E7C:
                break;
            }
            if (found != 0) {
                return 1;
            }
            attacker_moby = attacker_moby->fB8;
        }
        if (found != 0) {
            return 1;
        }
        guber = moby_get_guber(attacker_moby);
        if (guber != 0) {
            if (guber->f14->f1C(guber, *(s32 *)(ratchet + 0x2548)) != 0) {
                if (keep_uid != 0) {
                    *(s32 *)(ratchet + 0x24CC) = guber->f0;
                }
                return 0;
            }
            *(s32 *)(ratchet + 0x24CC) = guber->f0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00626998 */

/* localdecomp:start func_L39_00626D18 */
/* Forgets the hero's last attacker: clears the attacker's UID, source kind and moby. */
void hero_clear_attacker_mp(u8 *ratchet) {
    *(s32 *)(ratchet + 9424) = -1;
    *(u32 *)(ratchet + 9420) = 0xFFFFFFFFU;
    *(s32 *)(ratchet + 9308) = 0;
}
/* localdecomp:end func_L39_00626D18 */
