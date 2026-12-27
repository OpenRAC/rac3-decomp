#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_collision_records.h"

typedef struct {
    /* 0x00 */ s32 w[4];
} B_003F4080;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/sound.h"
#include "structs/globals_network.h"
#include "structs/vehicles_types.h"
extern u8 *target_resolve(s32, void *, s32, s32);

/* localdecomp:start func_L40_003F3BC0 */
extern struct MpNetworkState mp_network_state_us;

extern ShockDroidNetMessagesView D_L40_001FE1A0[];
__asm__(".extern D_L40_00242AB0, 16");
extern Vec4f ranger_debris_pieces_us __attribute__((section(".sdata")));
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern u32 moby_guber_kind(struct Moby *);
extern s32 moby_guber_take_ownership_us(struct Moby *, s32);
extern s32 moby_guber_give_away(struct Moby *, s32, s32);
extern u8*target_resolve(s32, void*, s32, s32);
extern struct MpHero *hero_local_get_us(s32);
extern void sound_stop_mp(s32);
extern void moby_guber_destroy_us(struct Moby *);
extern void moby_sounds_stop_mp(void *, s32);
extern GuberMessage *net_msg_recv_free(GuberMessage *, GuberMessage **);
extern void spawn_explosion_effects_mp_us(struct Moby *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn_us(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);

/* Processes the Shock Droid's queued network messages once they are due. Type 1: kind 0 walk to a
   spot (state 7), kind 1 attack a target UID (state 2), kind 2 hover (state 3), kind 3 fire
   (state 4). Type 2: destroy it with an explosion and debris, stop its sound slot and remove it.
   Finally resolves the target's position into pVar +0x2D0. @param unit unused first argument
   @param moby the droid */
void shock_droid_net_messages_us(s32 a0, struct Moby *self) {
    struct GuberRecord *mv = self->guber;
    GuberMessage *p = mv->msg;
    struct ShockDroidNetVars *v = self->pvar;
    s32 *q;
    s32 i;
    struct MpHero *e;

    while (p != 0) {
        q = &p->type;
        if (q[2] > mp_network_state_us.time) {
            p = p->next;
            continue;
        }
        switch (p->type) {
        case 1:
            switch (q[3]) {
            case 0:
                moby_set_state(self, 7, -1);
                if (self->cur_seq != 2) {
                    moby_anim_blend_us(self, 2, 0, 6);
                }
                *(B_003F4080 *)&v->unk_220 = *(B_003F4080 *)p->data;
                p = net_msg_recv_free(p, (GuberMessage **)&mv->msg);
                continue;
            case 2:
                v->unk_230 = 0.8f;
                v->unk_238 = 0.5f;
                if (self->cur_seq != 2) {
                    moby_anim_blend_us(self, 2, 0, 3);
                }
                moby_set_state(self, 3, -1);
                if (moby_guber_kind(self) == 0) {
                    v->unk_2A4 = 1;
                }
                p = net_msg_recv_free(p, (GuberMessage **)&mv->msg);
                continue;
            case 3:
                moby_set_state(self, 4, -1);
                if (self->cur_seq != 3) {
                    moby_anim_blend_us(self, 3, 0, 3);
                }
                if (moby_guber_kind(self) == 0) {
                    v->unk_2A4 = 10;
                }
                p = net_msg_recv_free(p, (GuberMessage **)&mv->msg);
                continue;
            case 1:
                moby_set_state(self, 2, -1);
                v->unk_230 = 0.8f;
                v->unk_238 = 0.1f;
                if (self->cur_seq != 2) {
                    moby_anim_blend_us(self, 2, 0, 6);
                }
                v->uid = p->data[0];
                if (moby_guber_kind(self) == 0) {
                    v->unk_2A4 = 4;
                    v->uid2 = v->uid;
                }
                p = net_msg_recv_free(p, (GuberMessage **)&mv->msg);
                if (v->uid != -1) {
                    for (i = 0; i < 4; i++) {
                        e = hero_local_get_us(i);
                        if (e->collector_uid == v->uid) {
                            moby_guber_take_ownership_us(self, q[2]);
                        }
                    }
                    if (i == 8) {
                        moby_guber_give_away(self, *(s32 *)e->net_data, q[2]);
                    }
                }
                continue;
            default:
                p = net_msg_recv_free(p, (GuberMessage **)&mv->msg);
                continue;
            }
            break;
        case 2: {
            s32 idx = v->sound_slot;
            if (idx != -1) {
                if (((struct SoundSlot *)&D_L40_001FE1A0[idx])->owner == self && ((struct SoundSlot *)&D_L40_001FE1A0[idx])->state) {
                    sound_stop_mp(idx);
                }
            }
            v->sound_slot = -1;
            spawn_explosion_effects_mp_us(self, &v->unk_2B0, &self->position, 5, 2, 4, 2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, 0.0f, -1, 0, 1, -1, 0, 0x1010001);
            crate_debris_spawn_us(self, 15, &ranger_debris_pieces_us, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_guber_destroy_us(self);
            moby_set_state(self, 0x25, -1);
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
        default:
            break;
        }
        p = net_msg_recv_free(p, (GuberMessage **)&mv->msg);
    }
    if (v->uid != 0) {
        target_resolve(v->uid, &v->home, -1, 0);
    }
}
/* localdecomp:end func_L40_003F3BC0 */
