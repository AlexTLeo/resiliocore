#pragma once

#include <cstdint>
#include <zephyr/drivers/pwm.h>

namespace resiliocore::drivers {

enum class PwmStatus {
    Success,
    DeviceNotReady,
    NotInitialised,
    InvalidPulseWidth,
    PwmOperationFailed
};

class ZephyrPwm {
public:
    explicit ZephyrPwm(const pwm_dt_spec& pwm_spec) noexcept;
    
    // Non-copyable hardware handle
    ZephyrPwm(const ZephyrPwm&) = delete;
    ZephyrPwm& operator=(const ZephyrPwm&) = delete;

    /** Initializes the PWM device. 
    * @return PwmStatus::Success if the device is ready and initialized successfully, otherwise returns an appropriate error status.
    */
    [[nodiscard]] PwmStatus init() noexcept;

    /** Starts the PWM output. 
    * @return PwmStatus::Success if the PWM output is started successfully, otherwise returns an appropriate error status.
    */
    [[nodiscard]] PwmStatus start() noexcept;

    /** Stops the PWM output.
    * @return PwmStatus::Success if the PWM output is stopped successfully, otherwise returns an appropriate error status.
    */
    [[nodiscard]] PwmStatus stop() noexcept;

    /** Sets the duty cycle for the PWM output.
    * @param duty The duty cycle as a float between 0.0 and 1.0.
    * @return PwmStatus::Success if the duty cycle is set successfully, otherwise returns an appropriate error status.
    */
    [[nodiscard]] PwmStatus set_duty_cycle(float duty) noexcept;
    
    /** Sets the pulse width for the PWM output.
    * @param pulse_ns The pulse width in nanoseconds.
    * @return PwmStatus::Success if the pulse width is set successfully, otherwise returns an appropriate error status.
    */
    [[nodiscard]] PwmStatus set_pulse_ns(uint32_t pulse_ns) noexcept;

private:
    pwm_dt_spec pwm_spec_;
    bool initialised_{false};
    bool enabled_{false};
    uint32_t last_pulse_ns_{0};
};

} // namespace resiliocore::drivers
