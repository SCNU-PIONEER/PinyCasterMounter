#pragma once
#include "FSMState.hpp"
#include "Mounter.hpp"

namespace MOUNTER {

class DownState final : public FSMState<FSMState_e> {
public:
    DownState(Mounter *_mounter) : FSMState<FSMState_e>(FSMState_e::DOWN), mounter_(_mounter) {};

    void enter() override
    {
        mounter_->enter();
        arrived = false;
        lastTick = xTaskGetTickCount();
    };
    void run() override
    {
        mounter_->steerPreset();
        if ((xTaskGetTickCount() - lastTick) >= pdMS_TO_TICKS(500)) {
            arrived = mounter_->motorCtrl(Mounter::MOTOR_ASSEMBLE_ANGLE, Mounter::MOTOR_SPEED_LIMIT);
        }
    };
    void exit() override { mounter_->steerPreset(); };
    FSMState_e checkChange() final
    {
        if (arrived)
            return FSMState_e::UP;
        else
            return FSMState_e::DOWN;
    };

private:
    bool arrived = false;
    TickType_t lastTick = 0;
    Mounter *mounter_;
};

} // namespace MOUNTER
