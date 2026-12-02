#pragma once
#include "Bsp_pwm.hpp"
#include "MotorCommonMacros.hpp"
#include <cstdint>

extern TIM_HandleTypeDef htim1;
class Steer {
public:
    Steer();
    void setFrontSteerAng(uint8_t _steerAng);
    void setRearSteerAng(uint8_t _steerAng);

private:
    static constexpr float FRONT_CORRECTION = 2.87f / PI; // 等比缩放
    static constexpr float REAR_CORRECTION = 3.f / PI;

    Pwm frontSteerPwm{ &htim1, TIM_CHANNEL_2 }; // PE11
    Pwm rearSteerPwm{ &htim1, TIM_CHANNEL_4 };  // PE14
};
