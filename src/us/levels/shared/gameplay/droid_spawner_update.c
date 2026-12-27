#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* NTSC-U version of `droid_spawner_update`. Constants changed from PAL to NTSC-U: 418 -> 501. */
/* localdecomp:start func_L40_00420328 */

extern struct MpNetworkState mp_network_state_us;
__asm__(".extern D_L40_002417C0_00420328, 16");
extern struct MpMatchSettings *D_L40_002417C0_00420328;
__asm__(".extern D_L40_002485DC, 16");
extern u8 *moby_array_base_us;
extern s16 *D_L40_0028EBA0[];
extern s32 moby_group_last_index_l40_us;
extern void moby_remove_us(u8 *a0);
extern void autoaim_table_add(u8 *, s32);
extern void moby_sounds_stop_mp(void *, s32);
extern s32 net_class_register(s32, s32, s32, s32);
extern void droid_spawner_net_update_us();
extern void droid_spawner_net_think_us();
extern void droid_spawner_net_create_us();
extern void shock_droid_net_update_us();
extern void shock_droid_net_think_us();
extern void shock_droid_net_create();
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_next_object_id_us(s32);
extern s32 net_msg_header_us(s32, s32, s32, s32, struct MsgRecord *);
extern void fill_words_us(void *, s32, s32);

/* Moby update for a network-aware object: on first run removes it if a flag is clear, otherwise
 * registers its network callbacks (classes 0x1A91 and 0x1A1B), sets its flags and state, and walks
 * a list of attached objects. */
void droid_spawner_update_us(struct Moby *self) {
    struct DroidSpawnerVars *v = self->pvar;
    s16 *p;
    u8 *o;
    struct MsgRecord *msg;
    u8 *q;
    s32 st;

    if (v->unk_290 == -1 && self->state == 0) {
        if (D_L40_002417C0_00420328->options.droids == 0) {
            moby_remove_us(self);
            return;
        }
        autoaim_table_add(self, -1);
        self->state = 0x26;
        v->unk_2A0 = 2;
        self->collision = 0;
        self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        net_class_register(0x1A91, (s32)droid_spawner_net_update_us, (s32)droid_spawner_net_think_us, (s32)droid_spawner_net_create_us);
        net_class_register(0x1A1B, (s32)shock_droid_net_update_us, (s32)shock_droid_net_think_us, (s32)shock_droid_net_create);
        v->unk_2AC = -1;
        p = D_L40_0028EBA0[v->moby_group_index];
        while ((v->moby_group_index & 0xFF) != 0xFF && v->moby_group_index <= moby_group_last_index_l40_us && p != 0
               && (p[-1] >= 0 || p == D_L40_0028EBA0[v->moby_group_index])) {
            o = moby_array_base_us + ((*p & 0x7FFF) << 8);
            if (o == 0) {
                break;
            }
            autoaim_table_add(o, -1);
            p++;
        }
        return;
    }
    if (v->unk_2A0 == 0) {
        if (D_L40_002417C0_00420328->options.droids == 0) {
            moby_remove_us(self);
            return;
        }
        v->unk_2AC = -1;
        autoaim_table_add(self, -1);
        v->unk_2A0 = 1;
        self->update_dist = 0xFF;
        net_class_register(0x1A91, (s32)droid_spawner_net_update_us, (s32)droid_spawner_net_think_us, (s32)droid_spawner_net_create_us);
        net_class_register(0x1A1B, (s32)shock_droid_net_update_us, (s32)shock_droid_net_think_us, (s32)shock_droid_net_create);
        self->position.z = raycast_down_height_us(&self->position, 0, 0, 0.5f) + 0.6f;
        p = D_L40_0028EBA0[v->moby_group_index];
        while ((v->moby_group_index & 0xFF) != 0xFF && v->moby_group_index <= moby_group_last_index_l40_us && p != 0
               && (p[-1] >= 0 || p == D_L40_0028EBA0[v->moby_group_index])) {
            o = moby_array_base_us + ((*p & 0x7FFF) << 8);
            if (o == 0) {
                break;
            }
            autoaim_table_add(o, -1);
            p++;
        }
    } else if (mp_network_state_us.host != 0) {
        if (v->unk_2A0 == 1) {
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            q = (u8 *)msg + net_msg_header_us(0, net_next_object_id_us(2), mp_network_state_us.time + 500, 0x1A91, msg);
            *(s32 *)q = ((u8 *)self - moby_array_base_us) >> 8;
            q += 4;
            msg->msg = q - (u8 *)msg;
            v->unk_2A0 = 2;
            net_class_register(0x1A91, (s32)droid_spawner_net_update_us, (s32)droid_spawner_net_think_us, (s32)droid_spawner_net_create_us);
            net_class_register(0x1A1B, (s32)shock_droid_net_update_us, (s32)shock_droid_net_think_us, (s32)shock_droid_net_create);
            v->unk_2B0 = 0;
            self->mode_flags &= 0xFFBE;
            self->mode_flags |= self->pclass->mode_flags & 0x1000;
            self->collision = self->pclass->collision;
        }
    } else if (v->unk_2A0 == 1) {
        net_class_register(0x1A91, (s32)droid_spawner_net_update_us, (s32)droid_spawner_net_think_us, (s32)droid_spawner_net_create_us);
        net_class_register(0x1A1B, (s32)shock_droid_net_update_us, (s32)shock_droid_net_think_us, (s32)shock_droid_net_create);
        v->unk_2B0 = 0;
        v->unk_2A0 = 2;
        self->mode_flags &= 0xFFBE;
        self->mode_flags |= self->pclass->mode_flags & 0x1000;
        self->collision = self->pclass->collision;
    }
    if (self->state == 0x25) {
        /* BUG: this removes the moby again in every frame while it counts to the respawn. */
        moby_remove_us(self);
        if (++v->unk_2B0 >= 0x1F5) {
            v->unk_2B0 = 0;
            self->state = 0;
            v->unk_2A4 = 0;
            v->unk_2A0 = 1;
            fill_words_us(v->unk_294, 0, 0x1D8);
        }
    }
    if (self->state == 0x27) {
        v->unk_2B0 = 0;
        self->state = 0;
        v->unk_2A4 = 0;
        v->unk_2A0 = 1;
        fill_words_us(v->unk_294, 0, 0x1D8);
        msg = net_msg_alloc();
        if (msg == 0) {
            return;
        }
        q = (u8 *)msg + net_msg_header_us(0, net_next_object_id_us(2), mp_network_state_us.time + 500, 0x1A91, msg);
        *(s32 *)q = ((u8 *)self - moby_array_base_us) >> 8;
        q += 4;
        msg->msg = q - (u8 *)msg;
        v->unk_2A0 = 2;
        net_class_register(0x1A91, (s32)droid_spawner_net_update_us, (s32)droid_spawner_net_think_us, (s32)droid_spawner_net_create_us);
        net_class_register(0x1A1B, (s32)shock_droid_net_update_us, (s32)shock_droid_net_think_us, (s32)shock_droid_net_create);
        v->unk_2B0 = 0;
        self->mode_flags &= 0xFFBE;
        self->mode_flags |= self->pclass->mode_flags & 0x1000;
        self->collision = self->pclass->collision;
    }
}
/* localdecomp:end func_L40_00420328 */
