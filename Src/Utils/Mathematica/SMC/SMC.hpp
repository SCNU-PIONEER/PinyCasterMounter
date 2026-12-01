#pragma once

#include "ReachingLaw.hpp"
#include "SmcModel.hpp"
#include "../Extensions/Motor/Utils/MotorCommonMacros.hpp"
#include <utility>

namespace SMC {

template <class T> concept ModelLike = requires(const T &_m, float _e, float _eDot, float _sDot)
{
    { _m.surface(_e, _eDot) }->std::convertible_to<float>;
    { _m.uFromSurfaceRate(_eDot, _sDot) }->std::convertible_to<float>;
};

template <class TModel, class TLaw> requires ModelLike<TModel> &&ReachingLawLike<TLaw> class Smc final {
public:
    Smc(TModel _model, TLaw _law, float _dt) : model_(_model), law_(_law), dt_(_dt) {}

    float simplePosCalc(float _posErr)
    {
        float ePrev = std::exchange(e_, _posErr);
        eDot_ = (e_ - ePrev) / dt_;
        s_ = model_.surface(e_, eDot_);
        sDot_ = law_(s_);
        u_ = model_.uFromSurfaceRate(eDot_, sDot_);

        return u_;
    }

    float posVelCalc(float _posErr, float _velErr)
    {
        e_ = _posErr;
        eDot_ = _velErr;
        s_ = model_.surface(e_, eDot_);
        sDot_ = law_(s_);
        u_ = model_.uFromSurfaceRate(eDot_, sDot_);

        return u_;
    }

    float posVelCalc(float _posRef, float _pos, float _velRef, float _vel)
    {
        e_ = _posRef - _pos;
        eDot_ = _velRef - _vel;
        s_ = model_.surface(e_, eDot_);
        sDot_ = law_(s_);
        u_ = model_.uFromSurfaceRate(eDot_, sDot_);

        return u_;
    }

    float posVelGravityCompCalc(float _posRef, float _pos, float _velRef, float _vel, float _gravity)
    {
        e_ = PINYMOTOR::getMinorArc(_posRef, _pos);
        eDot_ = _velRef - _vel;
        s_ = model_.surface(e_, eDot_);
        sDot_ = law_(s_);
        u_ = model_.uFromSurfaceRate(eDot_, sDot_) + (_gravity * cosf(_pos));

        return u_;
    }

    // float smcModelBaseCalc(float _refDdot, float _refDot, float _ref, float _pos, float _vel, float _dist)
    // {
    //     e_ = _pos - _ref;
    //     eDot_ = _vel - _refDot;
    //     s_ = model_.surface(e_, eDot_);

    //     float gain = (b0 > 1e-6f) ? b0 : 1e-6f;
    //     float iEq = (_refDdot - (c * eDot_) + (damp * _vel) - _dist) / gain;
    //     float sDot = law_(s_);

    //     iSw = sDot / gain;
    //     return iEq + iSw;
    // }

    float lyapunovFcn() const { return powf(s_, 2.f) / 2.f; }

private:
    TModel model_;
    TLaw law_;
    float dt_;
    float e_ = 0.f;
    float eDot_ = 0.f;
    float ePrev_ = 0.f;
    float s_ = 0.f;
    float sDot_ = 0.f;
    float u_ = 0.f;
};

} // namespace SMC