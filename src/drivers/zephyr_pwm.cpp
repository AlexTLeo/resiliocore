#include "drivers/zephyr_pwm.hpp"

#include <algorithm>

namespace resiliocore::drivers {
ZephyrPwm::ZephyrPwm(const pwm_dt_spec& pwm_spec) noexcept : pwm_spec_(pwm_spec) {}

PwmStatus ZephyrPwm::init() noexcept {
    if (!pwm_is_ready_dt(&pwm_spec_)) {
        return PwmStatus::DeviceNotReady;
    }

    initialised_ = true;
    return stop();
}

PwmStatus ZephyrPwm::start() noexcept {
    if (!initialised_) {
        return PwmStatus::NotInitialised;
    }

    enabled_ = true;
    return pwm_set_pulse_dt(&pwm_spec_, last_pulse_ns_) == 0
               ? PwmStatus::Success
               : PwmStatus::PwmOperationFailed;
}

PwmStatus ZephyrPwm::stop() noexcept {
    if (!initialised_) {
        return PwmStatus::NotInitialised;
    }

    enabled_ = false;
    return pwm_set_dt(&pwm_spec_, 0, 0) == 0
               ? PwmStatus::Success
               : PwmStatus::PwmOperationFailed;
}

PwmStatus ZephyrPwm::set_duty_cycle(float duty) noexcept {
    if (!initialised_) {
        return PwmStatus::NotInitialised;
    }

    const float clamped = std::clamp(duty, 0.0f, 1.0f);
    const uint32_t period_ns = pwm_spec_.period;
    last_pulse_ns_ = static_cast<uint32_t>(static_cast<float>(period_ns) * clamped);
    return set_pulse_ns(last_pulse_ns_);
}

PwmStatus ZephyrPwm::set_pulse_ns(uint32_t pulse_ns) noexcept {
    if (!initialised_) {
        return PwmStatus::NotInitialised;
    }
    if (pulse_ns > pwm_spec_.period) {
        return PwmStatus::InvalidPulseWidth;
    }

    last_pulse_ns_ = pulse_ns;

    if (!enabled_) {
        return PwmStatus::Success;
    }

    return pwm_set_pulse_dt(&pwm_spec_, last_pulse_ns_) == 0
               ? PwmStatus::Success
               : PwmStatus::PwmOperationFailed;
}

} // namespace resiliocore::drivers