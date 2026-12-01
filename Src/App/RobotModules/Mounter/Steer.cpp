#include "Steer.hpp"
#include "dsp/fast_math_functions.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>
Steer::Steer()
{
    frontSteerPwm.start();
    rearSteerPwm.start();
}

void Steer::setFrontSteerAng(uint8_t _steerAng)
{
    float realAng = static_cast<float>(_steerAng) * FRONT_CORRECTION;
    float ccrValue = 500 + ((realAng / PI) * 2000);
    frontSteerPwm.setDutyCycle(static_cast<uint32_t>(ccrValue));
}

void Steer::setRearSteerAng(uint8_t _steerAng)
{
    float realAng = static_cast<float>(_steerAng) * REAR_CORRECTION;
    float ccrValue = 500 + ((realAng / PI) * 2000);
    rearSteerPwm.setDutyCycle(static_cast<uint32_t>(ccrValue));
}
