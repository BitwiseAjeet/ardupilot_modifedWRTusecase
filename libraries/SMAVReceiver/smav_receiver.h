#ifndef SMAV_RECEIVER_H
#define SMAV_RECEIVER_H
#include "common.h"
#include "crypto_utils.h"

extern crypto_context_t crypto_ctx;
extern int udp_socket;

int init_network(void);
int init_udp_receiver(const char *bind_ip);
int parse_outer_mavlink(const uint8_t *buffer, size_t len, mavlink_message_t *msg);
int process_secure_message(crypto_context_t *ctx, const secure_mavlink_t *msg, size_t len);
void log_message(const char* level, const char* format, ...);

#endif