#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
/* localdecomp:start func_L39_0051A230 */
typedef struct NetContext {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ char unk_14[0x40];
    /* 0x54 */ s32 request;
} NetContext;
typedef struct {
    /* 0x00 */ void *h_name;
    /* 0x04 */ void *h_aliases;
    /* 0x08 */ s32 h_addrtype;
    /* 0x0C */ s32 h_length;
    /* 0x10 */ void *h_addr_list;
} NetHostEnt;
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 h_addr_list;
} NetContextHostError;
extern NetHostEnt gethostbyname_hostent;
extern u8 gethostbyname_address[];
extern u8 gethostbyname_aliases[];
extern void *gethostbyname_address_list[];
extern NetContext *net_context_get(s32);
extern s32 net_return(NetContext *, s32);
extern void net_unlock(void);
extern s32 net_lock(void);
extern s32 net_error_to_errno(s32);
extern void net_ip_from_sockaddr(void *, void *);
extern s32 net_rpc_resolve(void *, s32, s32, void *, s32, s32, s32);

/*
 * Looks up the address of a host. Returns 0 and sets the error if there is none.
 * Gethostbyname-style lookup: resolves the name arg through the resolver RPC (`net_rpc_resolve`,
 * command 0x41) and, on success, fills the static host record `gethostbyname_hostent` (alias list
 * `gethostbyname_aliases`, family 2, length 4, one address in `gethostbyname_address` listed in
 * `gethostbyname_address_list`) and returns it.
 */
NetHostEnt *gethostbyname(s32 name) {
    u8 addr_bytes[16];
    NetContext *ctx;
    NetHostEnt *host = &gethostbyname_hostent;
    s32 rpc_result;
    s32 code;

    ctx = net_context_get(0);
    if (ctx == 0) {
        return 0;
    }
    ((NetContextHostError *)ctx)->h_addr_list = 0;
    net_unlock();
    rpc_result = net_rpc_resolve(ctx->unk_14, ctx->request, 0x41, addr_bytes, name, 0, 0);
    if (net_lock() < 0) {
        ((NetContextHostError *)ctx)->h_addr_list = -1;
        net_return(ctx, -1);
        goto fail;
    }
    if (rpc_result < 0) {
        if (rpc_result == -0x1F4 || rpc_result == -0x203) {
            ((NetContextHostError *)ctx)->h_addr_list = 1;
            net_return(ctx, 0);
            goto fail;
        } else if (rpc_result == -0x204) {
            ((NetContextHostError *)ctx)->h_addr_list = 2;
            net_return(ctx, 0);
            goto fail;
        } else if (rpc_result == -0x205) {
            ((NetContextHostError *)ctx)->h_addr_list = 3;
            net_return(ctx, 0);
            goto fail;
        } else if (rpc_result == -0x206) {
            ((NetContextHostError *)ctx)->h_addr_list = 4;
            net_return(ctx, 0);
            goto fail;
        }
def:
        ((NetContextHostError *)ctx)->h_addr_list = -1;
        net_return(ctx, net_error_to_errno(rpc_result));
        goto fail;
    }
    host->h_name = 0;
    host->h_aliases = gethostbyname_aliases;
    host->h_addrtype = 2;
    host->h_length = 4;
    net_ip_from_sockaddr(gethostbyname_address, addr_bytes);
    ((NetContextHostError *)ctx)->h_addr_list = 0;
    gethostbyname_address_list[0] = gethostbyname_address;
    host->h_addr_list = gethostbyname_address_list;
    net_return(ctx, 0);
    return host;
fail:
    return 0;
}
/* localdecomp:end func_L39_0051A230 */
