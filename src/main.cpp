#include <zephyr/drivers/pwm.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include "drivers/zephyr_pwm.hpp"

namespace {
constexpr pwm_dt_spec kPwm = PWM_DT_SPEC_GET(DT_ALIAS(pwm_led0));
}  // namespace

int main() {
    resiliocore::drivers::ZephyrPwm zPwm(kPwm);

    printk("[main] Initializing ZephyrPwm device...\n");
    if (zPwm.init() != resiliocore::drivers::PwmStatus::Success) {
        printk("[main] ERROR: ZephyrPwm device not ready\n");
        return -1;
    }
    printk("[main] ZephyrPwm device initialized successfully\n");

    printk("[main] Setting duty cycle to 5%%...\n");
    if (zPwm.set_duty_cycle(0.05f) != resiliocore::drivers::PwmStatus::Success) {
        printk("[main] ERROR: Failed to set duty cycle\n");
        return -1;
    }
    printk("[main] Duty cycle set to 5%% successfully\n");

    printk("[main] Starting PWM output...\n");
    if (zPwm.start() != resiliocore::drivers::PwmStatus::Success) {
        printk("[main] ERROR: Failed to start PWM output\n");
        return -1;
    }
    printk("[main] PWM output started successfully\n");

    while (true)
    {
        printk("[main] Alive.\n");
        k_msleep(1000);
    }

    return 0;
}