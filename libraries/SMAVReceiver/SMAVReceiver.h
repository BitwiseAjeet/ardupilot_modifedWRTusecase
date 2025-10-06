#pragma once
#include "AP_HAL.h"

extern "C" {
#include "smav_receiver.h"  
#include "common.h"
#include "crypto_utils.h"
}

class SMAVReceiver {
public:
    static bool fc_initialized;
    static void init();
    static void update();
};