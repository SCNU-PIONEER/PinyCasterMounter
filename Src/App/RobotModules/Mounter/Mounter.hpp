#pragma once

#include "FSMState.hpp"
#include "IMotor.hpp"
#include "Steer.hpp"
#include "StmLog.hpp"

#include "PidBasic.hpp"
#include "SMC.hpp"

namespace MOUNTER {

enum class FSMState_e : uint8_t { STOP, DOWN, UP };

using MounterSmc_t = SMC::Smc<SMC::DoubleIntegratorModel, SMC::CompositeReach>;
struct MotorCtrl_s {
    PositionalPid *posPid;
    PositionalPid *velPid;
    float targetVel;
    float torq;
};

struct MounterSmcCtrl_s {
    MounterSmc_t *smc;
    float targetPos;
    float targetVel;
    float torq;
};

class Mounter {
public:
    static constexpr float MOTOR_ASSEMBLE_ANGLE = 3.f;
    static constexpr float MOTOR_SPEED_LIMIT = 1.f;
    static constexpr float MOTOR_DISASSEMBLE_ANGLE = 0.f;
    static constexpr float GRAVITY_COMPESATION = 0.5f;
    static constexpr float MOTOR_DEADBAND = 0.01f;

    Mounter();

    void stop();
    void enter();
    void update(void *_param);

    bool motorCtrl(float _targetPos, float _targetVel);
    void smcCtrl(float _targetPos, float _targetVel);
    Steer getSteer() { return steer_; }
    void steerPreset();
    void steerBack();
    float torq() { return motor_->torq(); }

    bool isLaunched() { return launched; };
    void launch() { launched = true; };

private:
    bool launched = false;
    PINYMOTOR::IMotor *motor_;
    Steer steer_;
    MotorCtrl_s MounterCtrl;
    MounterSmcCtrl_s MounterSmcCtrl;
    StateFactory<FSMState_e> stateFactory_;
};

} // namespace MOUNTER
