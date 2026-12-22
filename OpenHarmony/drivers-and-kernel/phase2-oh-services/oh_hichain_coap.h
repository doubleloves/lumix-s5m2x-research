// SPDX-License-Identifier: GPL-2.0
/*
 * oh_hichain_coap.h — OpenHarmony CoAP (RFC 7252) Discovery + HiChain Device Auth (#1)
 */
#ifndef OH_HICHAIN_COAP_H
#define OH_HICHAIN_COAP_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HICHAIN_DEFAULT_PIN "520822"
#define HICHAIN_TRUST_DB    "/tmp/oh_trusted_peers.db"

static char g_hichain_pin[16] = HICHAIN_DEFAULT_PIN;
static char g_session_token[65] = {0};

/* Simple FNV-1a + salted mixing for lightweight session token derivation */
static void hichain_derive_token(const char *peer_id, const char *pin, char *out65)
{
    uint64_t h1 = 0xcbf29ce484222325ULL, h2 = 0x9e3779b97f4a7c15ULL;
    const char *s;
    for (s = peer_id; *s; s++) { h1 ^= (unsigned char)*s; h1 *= 0x100000001b3ULL; }
    for (s = pin; *s; s++)     { h2 ^= (unsigned char)*s; h2 *= 0x100000001b3ULL; }
    uint64_t salt = (uint64_t)time(NULL) ^ 0x53354D3258ULL;
    snprintf(out65, 65, "%016llx%016llx",
             (unsigned long long)(h1 ^ salt),
             (unsigned long long)(h2 ^ (salt >> 7)));
}

static int hichain_pair(const char *peer_id, const char *pin, char *resp, size_t sz)
{
    if (!peer_id || !pin || strcmp(pin, g_hichain_pin) != 0) {
        snprintf(resp, sz, "{\"ok\":false,\"error\":\"invalid_pin\"}\n");
        return 0;
    }
    hichain_derive_token(peer_id, pin, g_session_token);
    FILE *fp = fopen(HICHAIN_TRUST_DB, "a");
    if (fp) {
        fprintf(fp, "%s|%s|%ld\n", peer_id, g_session_token, (long)time(NULL));
        fclose(fp);
    }
    snprintf(resp, sz,
             "{\"ok\":true,\"protocol\":\"HiChain-Lite\",\"peerId\":\"%s\","
             "\"trusted\":true,\"sessionToken\":\"%s\"}\n",
             peer_id, g_session_token);
    return 1;
}

static int hichain_verify_token(const char *tok)
{
    return (g_session_token[0] != '\0' && tok && strcmp(tok, g_session_token) == 0);
}

/*
 * Check if incoming UDP 5684 packet is RFC 7252 CoAP (Ver=1 -> (b0 >> 6) == 1).
 * If so, wrap JSON payload into a valid CoAP 2.05 Content response matching Message ID & Token.
 */
static int coap_is_binary_packet(const unsigned char *buf, ssize_t len)
{
    if (len < 4) return 0;
    unsigned int ver = (buf[0] >> 6) & 0x3;
    unsigned int tkl = buf[0] & 0x0F;
    return (ver == 1 && tkl <= 8 && len >= (ssize_t)(4 + tkl));
}

static ssize_t coap_build_response(const unsigned char *req, ssize_t req_len,
                                   const char *json_payload,
                                   unsigned char *out, size_t out_sz)
{
    if (req_len < 4) return -1;
    unsigned int type = (req[0] >> 4) & 0x3;
    unsigned int tkl  = req[0] & 0x0F;
    if (tkl > 8 || req_len < (ssize_t)(4 + tkl)) return -1;

    unsigned int resp_type = (type == 0) ? 2 : 1; /* CON->ACK, NON->NON */
    size_t plen = strlen(json_payload);
    size_t need = 4 + tkl + 3 + 1 + plen;
    if (need > out_sz) return -1;

    size_t pos = 0;
    out[pos++] = (unsigned char)((1 << 6) | (resp_type << 4) | tkl);
    out[pos++] = 0x45; /* 2.05 Content */
    out[pos++] = req[2]; /* Message ID hi */
    out[pos++] = req[3]; /* Message ID lo */
    if (tkl > 0) {
        memcpy(out + pos, req + 4, tkl);
        pos += tkl;
    }
    /* Option 12: Content-Format = 50 (application/json) */
    out[pos++] = 0xC1; /* delta=12, len=1 */
    out[pos++] = 50;
    out[pos++] = 0xFF; /* Payload marker */
    memcpy(out + pos, json_payload, plen);
    pos += plen;
    return (ssize_t)pos;
}

#endif /* OH_HICHAIN_COAP_H */
