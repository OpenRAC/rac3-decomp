#include "structs/mp_dme_item.h"
#include "common.h"
#include "structs/mp_rt_dns.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 rt_dns_start();
extern s32 rt_dns_retry(void *);
extern s32 rt_dns_poll_reply(void *);
extern DmeItem *rt_socket_allocate(void);
extern void rt_socket_free(void *);
extern s32 rt_socket_is_valid(DmeItem *);
/* --- end of declarations from other files --- */

/* The pending name query at D_001D3A18 (0x220 bytes, see 00160668). */
typedef struct {
    DmeItem *handle;
    DmeTime timer;
    u32 destination;
    u8 payload[0x200];
    u32 length;
    u16 id;
    u8 pad216[2];
    u32 attempts;
    void (*callback)(QueryResponse *);
} PendingQuery;

typedef struct {
    char name[0x100];
    u32 server;
    void (*callback)(QueryResponse *);
} QueryRequest;

extern u16 rt_dns_next_id;
extern PendingQuery rt_pending_dns_query;
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_write_be16(u8 *, u16);
extern s32 dme_write_u8(u8 *, u8);
extern s32 dme_timer_start(DmeTime *);
extern s32 rt_socket_create(DmeItem **, u32, s32, SocketOptions *);
extern void rt_socket_close(DmeItem *);
extern s32 rt_socket_send_to(DmeItem *, u32, s32, const void *, u32, u32 *);
extern s32 rt_dns_starts_with_digit(s32);
s32 rt_dns_build_question(PendingQuery *query, const char *name);

/* localdecomp:start rt_dns_start */
/* rt_dns_start: Start a single asynchronous lookup using the requested name, server and
 * callback. Return zero on submission, 14 if busy or an error. */
s32 rt_dns_start(QueryRequest *request)
{
    SocketOptions options;
    u32 sent = 0;
    s32 result;

    if (request == 0) {
        return 2;
    }
    if (request->callback == 0) {
        return 2;
    }
    if (request->name[0] == 0) {
        return 2;
    }
    if (request->server == 0) {
        return 2;
    }
    if (rt_pending_dns_query.callback != 0) {
        goto busy;
    }
    rt_pending_dns_query.callback = request->callback;
    if (rt_dns_starts_with_digit(request->name[0]) != 0 || request->server == 0) {
        func_0011D534(&rt_pending_dns_query, 0, sizeof(rt_pending_dns_query));
        return 2;
    }
    rt_pending_dns_query.destination = request->server;
    func_0011D534(&options, 0, sizeof(options));
    /* Use a datagram socket and a 512-byte DNS message. */
    options.flags = 1;
    options.capacity = 0x200;
    if (rt_socket_create(&rt_pending_dns_query.handle, 0, 0, &options) != 0) {
        result = rt_socket_create(&rt_pending_dns_query.handle, 0, 0x35, &options);
        if (result != 0) {
            func_0011D534(&rt_pending_dns_query, 0, sizeof(rt_pending_dns_query));
            return result;
        }
    }
    rt_dns_build_question(&rt_pending_dns_query, request->name);
    /* Send the question to DNS port 53. */
    result = rt_socket_send_to(rt_pending_dns_query.handle, rt_pending_dns_query.destination, 0x35, rt_pending_dns_query.payload, rt_pending_dns_query.length, &sent);
    if (result != 0) {
        rt_socket_close(rt_pending_dns_query.handle);
        func_0011D534(&rt_pending_dns_query, 0, sizeof(rt_pending_dns_query));
        return result;
    }
    dme_timer_start(&rt_pending_dns_query.timer);
    rt_pending_dns_query.attempts = 0;
    return 0;
busy:
    return 14;
}
/* localdecomp:end rt_dns_start */
/* localdecomp:start rt_dns_build_question */
/* rt_dns_build_question: Encode the dotted name as length-prefixed labels in the pending query.
 * Save the packet length and return zero. */
s32 rt_dns_build_question(PendingQuery *query, const char *name)
{
    u8 *packet = query->payload;
    u32 labelStart = 12;
    u32 pos = 13;
    s32 labelLength = 0;
    u16 nameLength;

    query->id = rt_dns_next_id++;
    dme_write_be16(packet, query->id);
    /* Request recursion and send one question with no resource records. */
    dme_write_be16(&query->payload[2], 0x100);
    dme_write_be16(&query->payload[4], 1);
    dme_write_be16(&query->payload[6], 0);
    dme_write_be16(&query->payload[8], 0);
    dme_write_be16(&query->payload[10], 0);
    nameLength = 1;
    do {
        if (*name == '.') {
            dme_write_u8(packet + labelStart, labelLength);
            labelStart = pos;
            labelLength = 0;
            pos++;
        } else if (*name == 0) {
            dme_write_u8(packet + labelStart, labelLength);
            dme_write_u8(packet + pos, 0);
            pos++;
            break;
        } else {
            dme_write_u8(packet + pos, *name);
            labelLength++;
            pos++;
        }
        nameLength++;
        name++;
    } while (nameLength < 0x100);
    /* Ask for an IPv4 address (A) in the Internet class (IN). */
    dme_write_be16(packet + pos, 1);
    pos += 2;
    dme_write_be16(packet + pos, 1);
    pos += 2;
    query->length = pos;
    return 0;
}
/* localdecomp:end rt_dns_build_question */

typedef struct {
    DmeItem *handle;
    DmeTime timer;
    u32 destination;
    u8 payload[0x200];
    u32 length;
    u32 id;
    u32 attempts;
    void (*callback)(QueryResponse *);
} DnsTimeoutQuery;
extern QueryResponse rt_dns_timeout_response;
extern s32 dme_timer_elapsed(DmeTime *, u32 *);
extern s32 dme_timer_start(DmeTime *);
extern s32 rt_socket_send_to(DmeItem *, u32, s32, const void *, u32, u32 *);
extern void rt_socket_close(DmeItem *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start rt_dns_retry */
/* rt_dns_retry: Resend the pending query after 500 ms. After 60 retries report a timeout
 * through its callback and free the socket. Return zero. */
s32 rt_dns_retry(void *state) {
    DnsTimeoutQuery *request = state;
    u32 elapsed;
    u32 sent;

    sent = 0;
    if (request->callback) {
        dme_timer_elapsed(&request->timer, &elapsed);
        if (elapsed > 500U) {
            rt_socket_send_to(request->handle, request->destination, 0x35, request->payload, request->length, &sent);
            dme_timer_start(&request->timer);
            request->attempts = request->attempts + 1U;
        }
        if (request->attempts == 0x3CU) {
            QueryResponse *response;
            response = &rt_dns_timeout_response;
            func_0011D534(response, 0, sizeof(*response));
            response->status = 0xF;
            request->callback(response);
            rt_socket_close(request->handle);
            func_0011D534(request, 0, sizeof(*request));
        }
    }
    return 0;
}
/* localdecomp:end rt_dns_retry */

typedef struct { u8 bytes[4]; } QueryAddress;
typedef struct { QueryAddress addresses[16]; u32 count; s32 status; } DnsAddressResponse;

/* The pending name query at D_001D3A18 (0x220 bytes, see 00160668). */
typedef struct {
    DmeItem *handle;
    DmeTime timer;
    u32 destination;
    u8 payload[0x200];
    u32 length;
    u16 id;
    u8 pad216[2];
    u32 attempts;
    void (*callback)(DnsAddressResponse *);
} DnsAddressQuery;

extern u8 rt_dns_reply_packet[0x200];
extern DnsAddressResponse rt_dns_reply_result;
s32 rt_dns_read_header(DnsAddressQuery *, u8 *, u32, u32 *, u32 *);
s32 rt_dns_skip_question(DnsAddressQuery *, u8 *, u32, u32 *);
s32 rt_dns_read_answer(DnsAddressQuery *, u8 *, u32, u32 *, QueryAddress *, u32 *);
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_read_u8(u8 *, u8 *);
extern s32 dme_read_be16(u8 *, u16 *);
extern void rt_socket_close(DmeItem *);
extern s32 rt_socket_receive_from(DmeItem *, u32 *, s32 *, void *, u32, u32 *);

/* localdecomp:start rt_dns_poll_reply */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 63 diffs: query and response sit in $s0/$s1 where retail has $s1/$s0 (the
 * other saved registers shift with them) and the answer loop is not rotated as retail's is (for,
 * goto and do-while forms give 63-105). Retail's instructions, with symbol names. */
#if 0 /* C version (63 diffs) */
/* rt_dns_poll_reply: Check the pending query's socket for a reply from its server. Deliver
 * addresses or an error to the callback and close the completed query. Return zero. */
s32 rt_dns_poll_reply(void *state)
{
    DnsAddressQuery *query = state;
    u32 address;
    s32 port;
    u32 received = 0;
    u32 pos = 0;
    u32 answers = 0;
    DnsAddressResponse *response;
    s32 result;
    u32 answerIndex;

    if (query->callback != 0) {
        address = 0;
        port = 0;
        rt_socket_receive_from(query->handle, &address, &port, rt_dns_reply_packet, sizeof(rt_dns_reply_packet), &received);
        if (received != 0) {
            response = &rt_dns_reply_result;
            func_0011D534(response, 0, sizeof(*response));
            if (address != query->destination) {
                return 0;
            }
            if (port != 0x35) {
                return 0;
            }
            if (received < 12) {
                return 0;
            }
            result = rt_dns_read_header(query, rt_dns_reply_packet, received, &pos, &answers);
            if (result != 0) {
            fail:
                response->status = result;
                query->callback(response);
                rt_socket_close(query->handle);
                func_0011D534(query, 0, sizeof(*query));
                return 0;
            }
            answerIndex = 0;
        next:
            if (answerIndex < answers) {
                result = rt_dns_read_answer(query, rt_dns_reply_packet, received, &pos,
                                       &response->addresses[response->count], &response->count);
                if (result != 0) {
                    goto fail;
                }
                answerIndex++;
                goto next;
            }
            rt_dns_reply_result.status = result;
            query->callback(&rt_dns_reply_result);
            rt_socket_close(query->handle);
            func_0011D534(query, 0, sizeof(*query));
        }
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl rt_dns_poll_reply\n"
    ".ent rt_dns_poll_reply\n"
    "rt_dns_poll_reply:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	sd $17, 0x28($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $16, 0x20($sp)\n"
    "	sd $18, 0x30($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $20, 0x40($sp)\n"
    "	sd $31, 0x48($sp)\n"
    "	sw $0, 0x8($sp)\n"
    "	lw $2, 0x21C($17)\n"
    "	sw $0, 0xC($sp)\n"
    "	beqz $2, .L001608B8\n"
    "	sw $0, 0x10($sp)\n"
    "	lui $19, %hi(rt_dns_reply_packet_short)\n"
    "	lw $4, 0x0($17)\n"
    "	addiu $18, $19, %lo(rt_dns_reply_packet_short)\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $sp, 0x4\n"
    "	daddu $7, $18, $0\n"
    "	addiu $8, $0, 0x200\n"
    "	addiu $9, $sp, 0x8\n"
    "	sw $0, 0x0($sp)\n"
    "	jal rt_socket_receive_from\n"
    "	sw $0, 0x4($sp)\n"
    "	lw $3, 0x8($sp)\n"
    "	beqz $3, .L001608B8\n"
    "	lui $20, %hi(rt_dns_reply_result_short)\n"
    "	daddu $5, $0, $0\n"
    "	addiu $16, $20, %lo(rt_dns_reply_result_short)\n"
    "	addiu $6, $0, 0x48\n"
    "	jal func_0011D534\n"
    "	daddu $4, $16, $0\n"
    "	lw $4, 0xC($17)\n"
    "	lw $3, 0x0($sp)\n"
    "	bne $3, $4, .L001608BC\n"
    "	daddu $2, $0, $0\n"
    "	lw $4, 0x4($sp)\n"
    "	addiu $3, $0, 0x35\n"
    "	bnel $4, $3, .L001608C0\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $6, 0x8($sp)\n"
    "	sltiu $3, $6, 0xC\n"
    "	bnel $3, $0, .L001608C0\n"
    "	ld $16, 0x20($sp)\n"
    "	daddu $5, $18, $0\n"
    "	daddu $4, $17, $0\n"
    "	addiu $7, $sp, 0xC\n"
    "	jal rt_dns_read_header\n"
    "	addiu $8, $sp, 0x10\n"
    "	daddu $3, $2, $0\n"
    "	beqz $3, .L00160840\n"
    "	lw $2, 0x10($sp)\n"
    "	sw $3, 0x44($16)\n"
    ".L00160814:\n"
    "	lw $2, 0x21C($17)\n"
    "	jalr $2\n"
    "	daddu $4, $16, $0\n"
    "	jal rt_socket_close\n"
    "	lw $4, 0x0($17)\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x220\n"
    "	b .L001608BC\n"
    "	daddu $2, $0, $0\n"
    ".L00160840:\n"
    "	sltu $2, $3, $2\n"
    "	beqz $2, .L00160890\n"
    "	daddu $18, $0, $0\n"
    "	lw $8, 0x40($16)\n"
    ".L00160850:\n"
    "	daddu $4, $17, $0\n"
    "	lw $6, 0x8($sp)\n"
    "	addiu $5, $19, %lo(rt_dns_reply_packet_short)\n"
    "	sll $8, $8, 2\n"
    "	addiu $7, $sp, 0xC\n"
    "	addu $8, $8, $16\n"
    "	jal rt_dns_read_answer\n"
    "	addiu $9, $16, 0x40\n"
    "	daddu $3, $2, $0\n"
    "	bnel $3, $0, .L00160814\n"
    "	sw $3, 0x44($16)\n"
    "	lw $2, 0x10($sp)\n"
    "	addiu $18, $18, 0x1\n"
    "	sltu $2, $18, $2\n"
    "	.word 0x5440FFF1\n" /* bnel $2, $0, .L00160850 -- raw so ee-as can't pad the short loop */
    "	lw $8, 0x40($16)\n"
    ".L00160890:\n"
    "	addiu $4, $20, %lo(rt_dns_reply_result_short)\n"
    "	lw $2, 0x21C($17)\n"
    "	jalr $2\n"
    "	sw $3, 0x44($4)\n"
    "	jal rt_socket_close\n"
    "	lw $4, 0x0($17)\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x220\n"
    ".L001608B8:\n"
    "	daddu $2, $0, $0\n"
    ".L001608BC:\n"
    "	ld $16, 0x20($sp)\n"
    ".L001608C0:\n"
    "	ld $17, 0x28($sp)\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $31, 0x48($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end rt_dns_poll_reply\n"
);
#endif
/* localdecomp:end rt_dns_poll_reply */
/* localdecomp:start rt_dns_read_header */
/* rt_dns_read_header: Check the query ID and reply flags in the packet of the given length.
 * Write the answer count and advance the offset past the questions. Return a parse status. */
s32 rt_dns_read_header(DnsAddressQuery *query, u8 *packet, u32 length, u32 *offset, u32 *answers)
{
    u16 word = 0;
    u16 answerCount = 0;
    u32 question;
    s32 result;

    dme_read_be16(packet + *offset, &word);
    *offset += 2;
    if (word != query->id) {
        return 0x10;
    }
    dme_read_be16(packet + *offset, &word);
    *offset += 2;
    /* The low four bits hold the response code. Code 3 means the name does not exist. */
    if (word & 0xF) {
        if ((word & 0xF) == 3) {
            return 0x13;
        }
        return 0x12;
    }
    if (!(word & 0x8000)) {
        return 0x12;
    }
    dme_read_be16(packet + *offset, &word);
    *offset += 2;
    dme_read_be16(packet + *offset, &answerCount);
    *offset += 2;
    *answers = answerCount;
    *offset += 4;
    if (length < *offset) {
        return 0x10;
    }
    for (question = 0; question < word; question++) {
        result = rt_dns_skip_question(query, packet, length, offset);
        if (result != 0) {
            return result;
        }
    }
    return (length < *offset) << 4;
}
/* localdecomp:end rt_dns_read_header */
/* localdecomp:start rt_dns_skip_question */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 2 diffs: in the tail retail schedules `addiu $v1, $v1, 5` (*pos += 5) before
 * `addiu $v0, $zero, 0x11`; this C gives the reverse order (ternary, result variable, local
 * position and asm barriers do not change it). Retail's instructions, with symbol names. */
#if 0 /* C version (2 diffs) */
/* rt_dns_skip_question: Advance the packet offset over one name, type and class. Return 0x11 if
 * it runs past the supplied length, otherwise zero. Query state is unused. */
s32 rt_dns_skip_question(DnsAddressQuery *unusedQuery, u8 *packet, u32 length, u32 *offset)
{
    u8 labelLength = 0;

    do {
        dme_read_u8(packet + *offset, &labelLength);
        if (labelLength == 0) {
            goto end;
        }
        *offset += labelLength + 1;
    } while (length >= *offset);
    return 0x11;
end:
    *offset += 5;
    if (length < *offset) {
        return 0x11;
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl rt_dns_skip_question\n"
    ".ent rt_dns_skip_question\n"
    "rt_dns_skip_question:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x30\n"
    "	sd $31, 0x28($sp)\n"
    "	sb $0, 0x0($sp)\n"
    "	sd $16, 0x10($sp)\n"
    "	daddu $16, $7, $0\n"
    "	sd $17, 0x18($sp)\n"
    "	daddu $17, $6, $0\n"
    "	sd $18, 0x20($sp)\n"
    "	daddu $18, $5, $0\n"
    "	nop\n"
    ".L00160A70:\n"
    "	lw $4, 0x0($16)\n"
    "	daddu $5, $sp, $0\n"
    "	jal dme_read_u8\n"
    "	addu $4, $18, $4\n"
    "	lbu $3, 0x0($sp)\n"
    "	beqz $3, .L00160AB0\n"
    "	daddu $2, $3, $0\n"
    "	lw $3, 0x0($16)\n"
    "	addiu $2, $2, 0x1\n"
    "	addu $3, $3, $2\n"
    "	sltu $4, $17, $3\n"
    "	.word 0x1080FFF4\n" /* beqz $4, .L00160A70 -- raw so ee-as can't pad the short loop */
    "	sw $3, 0x0($16)\n"
    "	b .L00160AC8\n"
    "	addiu $2, $0, 0x11\n"
    "	nop\n"
    ".L00160AB0:\n"
    "	lw $3, 0x0($16)\n"
    "	addiu $3, $3, 0x5\n"
    "	addiu $2, $0, 0x11\n"
    "	sltu $4, $17, $3\n"
    "	sw $3, 0x0($16)\n"
    "	movz $2, $0, $4\n"
    ".L00160AC8:\n"
    "	ld $16, 0x10($sp)\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $31, 0x28($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x30\n"
    ".set at\n"
    ".set reorder\n"
    ".end rt_dns_skip_question\n"
);
#endif
/* localdecomp:end rt_dns_skip_question */
/* localdecomp:start rt_dns_read_answer */
/* rt_dns_read_answer: Advance past one answer within the packet length. Copy an IN A result to
 * the output slot and increment the count up to 16. Return a parse status. Query state is
 * unused. */
s32 rt_dns_read_answer(DnsAddressQuery *unusedQuery, u8 *packet, u32 length, u32 *offset, QueryAddress *out, u32 *count)
{
    u16 type = 0;
    u16 recordClass = 0;
    u16 dataLength = 0;
    u8 label = 0;

    if (*count >= 16) {
        return 0;
    }
    for (;;) {
        dme_read_u8(packet + *offset, &label);
        *offset += 1;
        /* A compressed name ends in a two-byte pointer. */
        if (label & 0xC0) {
            *offset += 1;
            break;
        }
        if (label == 0) {
            break;
        }
        *offset += label;
    }
    if (length < *offset) {
        return 0x11;
    }
    dme_read_be16(packet + *offset, &type);
    *offset += 2;
    dme_read_be16(packet + *offset, &recordClass);
    *offset += 6;
    dme_read_be16(packet + *offset, &dataLength);
    *offset += 2;
    if (type == 1 && recordClass == 1 && dataLength == 4) {
        __builtin_memcpy(out, packet + *offset, 4);
        *count += 1;
    }
    *offset += dataLength;
    if (length < *offset) {
        return 0x11;
    }
    return 0;
}
/* localdecomp:end rt_dns_read_answer */

/* localdecomp:start rt_dns_starts_with_digit */
/* rt_dns_starts_with_digit: Return one if the first character is an ASCII digit. The
 * asynchronous resolver rejects these names. */
s32 rt_dns_starts_with_digit(s32 firstChar) {
    if (firstChar < 0x3A) {
        if (firstChar >= 0x30) return 1;
    }
    return 0;
}
/* localdecomp:end rt_dns_starts_with_digit */

extern s32 dme_heap_calloc(void *, unsigned long);

/* localdecomp:start rt_socket_allocate */
/* rt_socket_allocate: Allocate a 32-byte socket record and mark it allocated. Return the record
 * or null. */
DmeItem *rt_socket_allocate(void) {
    DmeItem *entry = 0;

    dme_heap_calloc(&entry, 32);
    if (!entry) {
        return 0;
    }
    entry->field00 = 1;
    return entry;
}
/* localdecomp:end rt_socket_allocate */

extern s32 dme_heap_free(void *);

/* localdecomp:start rt_socket_free */
/* rt_socket_free: Release the socket record after a failed open or a close. */
void rt_socket_free(void *socket) {
    dme_heap_free(&socket);
}
/* localdecomp:end rt_socket_free */

/* localdecomp:start rt_socket_is_valid */
/* rt_socket_is_valid: Return one for an allocated, open socket with a mode from 0 to 3,
 * otherwise zero. */
s32 rt_socket_is_valid(DmeItem *socket) {
    if (socket && socket->field00 && socket->field04 && socket->options.flags < 4) {
        return 1;
    }
    return 0;
}
/* localdecomp:end rt_socket_is_valid */
