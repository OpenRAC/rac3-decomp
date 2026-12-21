#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 peer_api_join(PeerState *, s32);
extern s32 peer_api_leave(PeerState *, s32);
extern s32 peer_api_list_channels(PeerState *, ChannelVisitor, PeerSlot *);
extern s32 peer_api_list_members(PeerState *, ClientVisitor, PeerSlot *);
extern s32 peer_api_send_audio(PeerState *, s32, s32, s32);
extern u32 peer_api_status(PeerState *);
extern s32 peer_api_set_flags(PeerState *, u32, s32);
extern s32 peer_api_poll(void *);
extern s32 peer_api_disconnect(void *);
extern void peer_api_close(void *);
extern s32 peer_api_set_id(PeerState *, u32);
extern void peer_api_remove_member(PeerState *ptr, u32 id);
extern s32 peer_api_register_member(PeerState *, PeerParamsBlock *);
extern s32 peer_api_get_id(const u32 *, u32 *);
extern s32 peer_api_get_record(PeerState *, u32, PeerRecord *);
/* --- end of declarations from other files --- */

extern void *peer_allocate_state(void);
extern s32 peer_open_transport(void *, void *);

/* localdecomp:start peer_api_open */
/* peer_api_open: Allocate the peer returned in out and initialize its transport from params. */
void peer_api_open(void **out, void *params) {
    void *peer = peer_allocate_state();

    peer_open_transport(peer, params);
    *out = peer;
}
/* localdecomp:end peer_api_open */

/* localdecomp:start peer_api_connect */
extern s32 peer_connect_server(void);
/* peer_api_connect: Enter the server connection routine and return its status. The matched call
 * omits the peer and address arguments. */
s32 peer_api_connect(void *peer)
{
    return peer_connect_server();
}
/* localdecomp:end peer_api_connect */

/* localdecomp:start peer_api_create_channel */
extern s32 peer_create_channel(void);
/* peer_api_create_channel: Enter channel creation and return its result. The matched call omits
 * the peer and channel arguments. */
s32 peer_api_create_channel(void *peer)
{
    return peer_create_channel();
}
/* localdecomp:end peer_api_create_channel */

/* localdecomp:start peer_api_disconnect */
extern s32 peer_disconnect(void);
/* peer_api_disconnect: Enter peer disconnect. The wrapper declares an integer result although the
 * underlying routine returns void. */
s32 peer_api_disconnect(void *peer)
{
    return peer_disconnect();
}
/* localdecomp:end peer_api_disconnect */

/* localdecomp:start peer_api_set_id */
extern s32 peer_set_local_id(u32 *, u32);
/* peer_api_set_id: Set the local ID of peer to clientId and return 0. */
s32 peer_api_set_id(PeerState *peer, u32 clientId)
{
    return peer_set_local_id((u32 *)peer, clientId);
}
/* localdecomp:end peer_api_set_id */

extern s32 peer_get_local_id(const u32 *, u32 *);

/* localdecomp:start peer_api_get_id */
/* peer_api_get_id: Initialize out to the invalid ID and read the local ID of session. Return the
 * lookup status. */
s32 peer_api_get_id(const u32 *session, u32 *out) {
    *out = 0xFFFF;
    return peer_get_local_id(session, out);
}
/* localdecomp:end peer_api_get_id */

/* localdecomp:start peer_api_get_record */
extern s32 peer_copy_local_record(PeerState *peer, u32 index, PeerRecord *out);
/* peer_api_get_record: Write the local record of peer to out for a known index. Return 0 or -1. */
s32 peer_api_get_record(PeerState *peer, u32 index, PeerRecord *out)
{
    return peer_copy_local_record(peer, index, out);
}
/* localdecomp:end peer_api_get_record */

extern LobbyNode *peer_register_member(PeerState *, PeerParamsBlock *);

/* localdecomp:start peer_api_register_member */
/* peer_api_register_member: Register params in state. Return 0 with a member record or -1 without
 * one. */
s32 peer_api_register_member(PeerState *state, PeerParamsBlock *params) {
    return peer_register_member(state, params) ? 0 : -1;
}
/* localdecomp:end peer_api_register_member */

/* localdecomp:start peer_api_remove_member */
extern void peer_remove_member(PeerState *, u32);
/* peer_api_remove_member: Drop member id and its media bindings from peer. */
void peer_api_remove_member(PeerState *peer, u32 id)
{
    peer_remove_member(peer, id);
}
/* localdecomp:end peer_api_remove_member */

/* localdecomp:start peer_api_set_flags */
extern s32 peer_send_member_flags(PeerState *peer, u32 id, s32 value);
/* peer_api_set_flags: Send media flags to id on peer. Return 0 or -1 for an invalid member. */
s32 peer_api_set_flags(PeerState *peer, u32 id, s32 flags)
{
    return peer_send_member_flags(peer, id, flags);
}
/* localdecomp:end peer_api_set_flags */

/* localdecomp:start peer_api_join */
extern s32 peer_join_channel(PeerState *peer, s32 index);
/* peer_api_join: Join channel index on peer and return the announcement status. */
s32 peer_api_join(PeerState *peer, s32 index)
{
    return peer_join_channel(peer, index);
}
/* localdecomp:end peer_api_join */

/* localdecomp:start peer_api_leave */
extern s32 peer_leave_channel(PeerState *peer, s32 index);
/* peer_api_leave: Leave channel index on peer and return the departure status. */
s32 peer_api_leave(PeerState *peer, s32 index)
{
    return peer_leave_channel(peer, index);
}
/* localdecomp:end peer_api_leave */

/* localdecomp:start peer_api_status */
extern u32 peer_status(PeerState *peer);
/* peer_api_status: Return the flags of peer after checking audio readiness. */
u32 peer_api_status(PeerState *peer)
{
    return peer_status(peer);
}
/* localdecomp:end peer_api_status */

/* localdecomp:start peer_api_poll */
extern s32 peer_update(void *);
/* peer_api_poll: Service pending packets and media for peer. Return 0. */
s32 peer_api_poll(void *peer)
{
    return peer_update(peer);
}
/* localdecomp:end peer_api_poll */

/* localdecomp:start peer_api_send_audio */
extern s32 peer_send_audio(PeerState *peer, s32 opcode, void *first, s32 second);
/* peer_api_send_audio: Submit length bytes at data with stream type opcode for peer. Return the
 * encoded byte count. */
s32 peer_api_send_audio(PeerState *peer, s32 opcode, s32 data, s32 length)
{
    return peer_send_audio(peer, opcode, (void *)data, length);
}
/* localdecomp:end peer_api_send_audio */

/* localdecomp:start peer_api_close */
extern void peer_destroy_state(void *);

/* peer_api_close: Destroy peer and its bindings if present. */
void peer_api_close(void *peer) {
    if (peer) {
        peer_destroy_state(peer);
    }
}
/* localdecomp:end peer_api_close */

/* localdecomp:start peer_api_list_channels */
extern s32 peer_visit_channels(PeerState *peer, ChannelVisitor visit, PeerSlot *slot);
/* peer_api_list_channels: Enumerate peer channels through visit with slot. Return 0 or -1 without
 * a visitor. */
s32 peer_api_list_channels(PeerState *peer, ChannelVisitor visit, PeerSlot *slot)
{
    return peer_visit_channels(peer, visit, slot);
}
/* localdecomp:end peer_api_list_channels */

/* localdecomp:start peer_api_list_members */
extern s32 peer_visit_members(PeerState *peer, ClientVisitor visit, PeerSlot *slot);
/* peer_api_list_members: Enumerate peer members through visit with slot. Return 0 or -1 without
 * channels or a visitor. */
s32 peer_api_list_members(PeerState *peer, ClientVisitor visit, PeerSlot *slot)
{
    return peer_visit_members(peer, visit, slot);
}
/* localdecomp:end peer_api_list_members */

LINKER_REMNANT("asm/mp_core/remnants", func_0017C340);
