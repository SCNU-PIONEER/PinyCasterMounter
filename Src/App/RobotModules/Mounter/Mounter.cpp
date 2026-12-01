#include "Mounter.hpp"

#include "MotorCommonMacros.hpp"
#include "SMC.hpp"
#include "Soc.hpp"
#include "DM4340.hpp"

#include "./State/StopState.hpp"
#include "./State/DownState.hpp"
#include "./State/UpState.hpp"
#include <cstdlib>

using namespace PINYMOTOR;
using namespace MOUNTER;
using namespace SMC;

Mounter::Mounter()
{
    InitConfig_s mounter4340Config = {
        .pComHandle = reinterpret_cast<uint32_t *>(&HCAN1),
        .comType = ComType_e::CAN,
        .motorType = SupportMotor_e::DA_MIAO,
        .offsetId = 1,
        .txFreq = 1000.0f,
    };
    motor_ = new DMMOTOR::DM4340("Mounter", mounter4340Config, DMMOTOR::WorkMode_e::PDESVDES);

    steer_.setFrontSteerAng(0);
    steer_.setRearSteerAng(0);

    MounterCtrl.posPid = new PositionalPid(0.1f, 0.0f, 0.0f, 0.0f, 10000.0f, 10000.0f);
    MounterCtrl.velPid = new PositionalPid(0.1f, 0.0f, 0.0f, 0.0f, 10000.0f, 10000.0f);

    MounterSmcCtrl.smc = new MounterSmc_t(DoubleIntegratorModel(1.f, 1.f), CompositeReach(1.f, 0.f, 0.f), 0.001);

    stateFactory_.addState(FSMState_e::STOP, std::make_unique<StopState>(this));
    stateFactory_.addState(FSMState_e::DOWN, std::make_unique<DownState>(this));
    stateFactory_.addState(FSMState_e::UP, std::make_unique<UpState>(this));
    stateFactory_.init(stateFactory_.getNextState(FSMState_e::STOP));
}

void Mounter::stop() { motor_->cmd(MotorCmdType_e::OFF); }

void Mounter::enter() { motor_->cmd(MotorCmdType_e::ON); }

void Mounter::update(void *_param)
{
    (void)_param;
    this->stateFactory_.update();
}

bool Mounter::motorCtrl(float _targetPos, float _targetVel)
{
    motor_->cmdPosVel(_targetPos, _targetVel);
    return std::abs(motor_->pos() - _targetPos) < MOTOR_DEADBAND;
}

void Mounter::smcCtrl(float _targetPos, float _targetVel)
{
    MounterSmcCtrl.torq = MounterSmcCtrl.smc->posVelGravityCompCalc(_targetPos, motor_->pos(), _targetVel,
                                                                    motor_->vel(), GRAVITY_COMPESATION);
    motor_->cmdTorq(MounterSmcCtrl.torq);
}

void Mounter::steerPreset()
{
    steer_.setFrontSteerAng(PI);
    steer_.setRearSteerAng(PI);
}

void Mounter::steerBack()
{
    steer_.setFrontSteerAng(0);
    steer_.setRearSteerAng(0);
}
