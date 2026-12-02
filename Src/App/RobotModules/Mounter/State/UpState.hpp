#pragma once
#include "FSMState.hpp"
#include "IMotor.hpp"
#include "Mounter.hpp"

namespace MOUNTER {

class UpState final : public FSMState<FSMState_e> {
public:
    UpState(Mounter *_mounter) : FSMState<FSMState_e>(FSMState_e::UP), mounter_(_mounter) {};

    void enter() override
    {
        mounter_->enter();
        lastTick = xTaskGetTickCount();
        LOG::info("Mounter Up ", "enter");
    };
    void run() override
    {
        if (xTaskGetTickCount() - lastTick >= pdMS_TO_TICKS(10000))
            arrived = mounter_->motorCtrl(Mounter::MOTOR_DISASSEMBLE_ANGLE, Mounter::MOTOR_SPEED_LIMIT);
        LOG::info("Mounter Up ", "run");
    };
    void exit() override
    {
        mounter_->steerBack();
        LOG::info("Mounter Up ", "exit");
    };
    FSMState_e checkChange() final
    {
        if (arrived)
            return FSMState_e::STOP;
        else if (mounter_->torq() > STALL_TORQUE)
            return FSMState_e::DOWN;
        else
            return FSMState_e::UP;
    };

private:
    static constexpr float STALL_TORQUE = 5.f;

    Mounter *mounter_;
    TickType_t lastTick = 0;
    bool arrived = false;
};

} // namespace MOUNTER
