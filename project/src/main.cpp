// src/main.cpp
// Moxa ioPAC 8600 CPU30 — Cross-Compile Smoke Test
// Run with: sudo ./app

#include <iostream>
#include <cstring>
#include <unistd.h>
#include <linux/rtc.h>

extern "C" {
#include <libmoxa_rtu.h>
}

int main() {
    std::cout << "=================================\n"
              << "  Welcome to Moxa ioPAC 8600    \n"
              << "=================================\n\n";

    // API version
    std::cout << "API version : 0x" << std::hex << MX_RTU_API_Version_Get() << std::dec << "\n";
    std::cout << "SYS version : 0x" << std::hex << MX_RTU_System_Version_Get() << std::dec << "\n\n";

    // Slot count
    UINT32 totalSlots = 0;
    MX_RTU_Total_Slots_Get(&totalSlots);
    std::cout << "Total slots : " << totalSlots << "\n\n";

    // Hardware RTC
    struct rtc_time rtc;
    std::memset(&rtc, 0, sizeof(rtc));
    if (MX_RTU_RTC_Get(&rtc) == MISC_ERR_OK) {
        std::cout << "RTC time    : "
                  << rtc.tm_year << "/"
                  << rtc.tm_mon  << "/"
                  << rtc.tm_mday << "  "
                  << rtc.tm_hour << ":"
                  << rtc.tm_min  << ":"
                  << rtc.tm_sec  << "\n\n";
    }

    // Power supply status
    UINT8 pwr1 = 0, pwr2 = 0;
    MX_RTU_Dual_Power1_Get(&pwr1);
    MX_RTU_Dual_Power2_Get(&pwr2);
    std::cout << "Power 1     : " << (pwr1 ? "OK" : "FAULT") << "\n";
    std::cout << "Power 2     : " << (pwr2 ? "OK" : "FAULT") << "\n\n";

    // LED blink — visual confirmation
    std::cout << "LED test    : GREEN -> RED -> OFF\n";
    MX_RTU_LED1_Set(LED_GREEN); usleep(600000);
    MX_RTU_LED1_Set(LED_RED);   usleep(600000);
    MX_RTU_LED1_Set(LED_DARK);

    std::cout << "\n=================================\n"
              << "  Cross-compile: SUCCESS         \n"
              << "=================================\n";
    return 0;
}