#pragma once
#include "FSMState.hpp"
#include "Mounter.hpp"

namespace MOUNTER {

class StopState final : public FSMState<FSMState_e> {
public:
    StopState(Mounter *_mounter) : FSMState<FSMState_e>(FSMState_e::STOP), mounter_(_mounter) {};

    void enter() override
    {
        mounter_->stop();
        LOG::info("Mounter Stop ", "enter");
    };
    void run() override
    {
        mounter_->stop();
        LOG::info("Mounter Stop ", "run");
    };
    void exit() override { LOG::info("Mounter Stop ", "exit"); };
    FSMState_e checkChange() final
    {
        if (!mounter_->isLaunched()) {
            mounter_->launch();
            return FSMState_e::DOWN;
        } else {
            return FSMState_e::STOP;
        }
    };

private:
    Mounter *mounter_;
};

} // namespace MOUNTER
