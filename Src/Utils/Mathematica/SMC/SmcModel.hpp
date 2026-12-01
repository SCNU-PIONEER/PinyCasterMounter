#pragma once

namespace SMC {

// Jx'' = u
class DoubleIntegratorModel {
public:
    DoubleIntegratorModel(float _j, float _c) : J_(_j), c_(_c) {}

    float surface(float _e, float _eDot) const { return (c_ * _e) + _eDot; }

    float uFromSurfaceRate(float _eDot, float _sDot) const { return J_ * ((c_ * _eDot) - _sDot); }

private:
    float J_;
    float c_;
};

// x'' = ax' + bu + d(t)
class DampedInertiaModel {
public:
    DampedInertiaModel(float _c, float _a, float _b) : c_(_c), a_(_a), b_(_b) {}

    float surface(float _e, float _eDot) const { return (c_ * _e) + _eDot; }

    float uFromSurfaceRate(float _eDot, float _sDot) const { return (((c_ - a_) * _eDot) - _sDot) / b_; }

private:
    float c_;
    float a_;
    float b_;
};

} // namespace SMC