#include "common.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"


/* declared by functions of L39_00622990.c, which this file was cut from */

/* localdecomp:start func_L39_00626910 */
extern void hero_scale_flat_mp(void *, void *, void *, f32);
extern void hero_scale_up_component_mp(void *, void *, void *, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);

/* Shapes a knockback vector relative to the hero's up axis: with big set, scales its horizontal
   and up parts by the two numbers; otherwise sets the horizontal length and the up component to
   them. */
void hero_shape_knockback_mp(struct MpHero *ratchet, void *push, s32 big, f32 horizontal, f32 up)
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
    s32 (*unk_1C)(void *, s32);
} AttackerGuberVtable;

typedef struct AttackerGuber {
    s32 killer_uid;
    u8 pad4[0x10];
    AttackerGuberVtable *unk_14;
    u8 pad18[0x18];
    struct AttackerGuber *linked_guber;
} AttackerGuber;


extern AttackerGuber *moby_owner_player(struct Moby *);
extern s32 moby_get_guber(struct Moby *);

/*
 * Records who is attacking the hero from the attacking moby: the kind of source (from its class)
 * and the attacker's guber UID. Returns 0 when the attacker's guber counts as friendly to the
 * hero's team, else 1.
 */
s32 hero_record_attacker_mp(struct MpHero *ratchet, struct Moby *attacker_moby, s32 keep_uid) {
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
        if (guber->unk_14->unk_1C(guber, ratchet->team) != 0) {
            if (keep_uid != 0) {
                ratchet->killer_uid = guber->killer_uid;
            }
            return 0;
        }
        switch (attacker_moby->oclass) {
        case 0x1095:
            ratchet->unk_24D0 = 1;
            break;
        case 0x1087:
            ratchet->unk_24D0 = 2;
            break;
        case 0x1096:
        case 0x1097:
            ratchet->unk_24D0 = 3;
            break;
        case 0x108C:
            ratchet->unk_24D0 = 4;
            break;
        case 0x18AB:
            ratchet->unk_24D0 = 10;
            break;
        case 0x1099:
            ratchet->unk_24D0 = 6;
            break;
        case 0x10A4:
            ratchet->unk_24D0 = 7;
            break;
        case 0x108F:
            ratchet->unk_24D0 = 5;
            break;
        default:
            ratchet->unk_24D0 = -1;
            break;
        }
        ratchet->killer_uid = guber->killer_uid;
    } else {
        while (attacker_moby != 0 && attacker_moby->parent != 0 && attacker_moby->parent != attacker_moby) {
            switch (attacker_moby->oclass) {
            case 0x1094:
                ratchet->unk_24D0 = 1;
                break;
            case 0x1087:
                ratchet->unk_24D0 = 2;
                break;
            case 0x1096:
                ratchet->unk_24D0 = 3;
                break;
            case 0x108A:
                ratchet->unk_24D0 = 5;
                break;
            case 0x1089:
                ratchet->unk_24D0 = 4;
                break;
            case 0x18AB:
                ratchet->unk_24D0 = 10;
                break;
            case 0x1098:
                ratchet->unk_24D0 = 6;
                break;
            case 0x10A4:
                ratchet->unk_24D0 = 7;
                break;
            case 0x108F:
                ratchet->unk_24D0 = 5;
                attacker_vars = attacker_moby->pvar;
                if (attacker_vars != 0) {
                    linked_guber = attacker_vars->linked_guber;
                    if (linked_guber != 0) {
                        found = 1;
                        if (linked_guber->unk_14->unk_1C(linked_guber, ratchet->team) != 0) {
                            ratchet->unk_24D0 = -1;
                            return 0;
                        }
                        ratchet->killer_uid = attacker_vars->linked_guber->killer_uid;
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
            attacker_moby = attacker_moby->parent;
        }
        if (found != 0) {
            return 1;
        }
        guber = moby_get_guber(attacker_moby);
        if (guber != 0) {
            if (guber->unk_14->unk_1C(guber, ratchet->team) != 0) {
                if (keep_uid != 0) {
                    ratchet->killer_uid = guber->killer_uid;
                }
                return 0;
            }
            ratchet->killer_uid = guber->killer_uid;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00626998 */

/* localdecomp:start func_L39_00626D18 */
/* Forgets the hero's last attacker: clears the attacker's UID, source kind and moby. */
void hero_clear_attacker_mp(struct MpHero *ratchet) {
    ratchet->unk_24D0 = -1;
    *(u32 *)&ratchet->killer_uid = 0xFFFFFFFFU;
    ratchet->attacker = 0;
}
/* localdecomp:end func_L39_00626D18 */
