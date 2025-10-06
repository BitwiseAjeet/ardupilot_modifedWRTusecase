#include "SMAVReceiver.h"
#include "AP_Arming_Copter.h"

bool SMAVReceiver::fc_initialized = false;

void SMAVReceiver::init() {
    if (init_network() != 0) {
        AP_HAL::panic("SMAV: Network init failed");
    }
    if (crypto_init(&crypto_ctx, "drone_secure_2024") != 0) {
        AP_HAL::panic("SMAV: Crypto init failed");
    }
    if (init_udp_receiver("0.0.0.0") != 0) {
        AP_HAL::panic("SMAV: UDP init failed");
    }
}

void SMAVReceiver::update() {
    uint8_t buffer[1024];
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    ssize_t len = recvfrom(udp_socket, buffer, sizeof(buffer), 0, (struct sockaddr*)&client_addr, &addr_len);
    if (len > 0) {
        mavlink_message_t msg;  // Use mavlink_message_t
        if (parse_outer_mavlink(buffer, len, &msg) == 0 && msg.msgid == 250) {
            secure_mavlink_t secure_msg;
            memcpy(&secure_msg, msg.payload, len - 12);
            if (process_secure_message(&crypto_ctx, &secure_msg, len - 12) == 0) {
                fc_initialized = true;
                AP_HAL::get_HAL().console->printf("SMAV: Fingerprint auth successful\n");
            }
        }
    }
}