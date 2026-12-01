#pragma once

#include <cmath>

namespace SMC {

__always_inline float sigmoid(float _s, float _m = 10.f) { return std::tanh(_m * _s); }

class ConstantReach final {
public:
    ConstantReach(float _epsilon) : epsilon(_epsilon) {}

    float operator()(float _s) const { return -epsilon * sigmoid(_s); }

private:
    float epsilon;
};

class ExponReach final {
public:
    ExponReach(float _epsilon, float _k) : epsilon(_epsilon), k(_k) {}

    float operator()(float _s) const { return -(epsilon * sigmoid(_s)) - (k * _s); }

private:
    float epsilon;
    float k;
};

class PowerReach final {
public:
    PowerReach(float _epsilon, float _alpha) : epsilon(_epsilon), alpha(_alpha) {}

    float operator()(float _s) const { return -(epsilon * powf(fabsf(_s), alpha) * sigmoid(_s)); }

private:
    float epsilon;
    float alpha; // 0 < alpha < 1
};

class CompositeReach final {
public:
    CompositeReach(float _epsilon, float _alpha, float _k) : epsilon(_epsilon), alpha(_alpha), k(_k) {}

    float operator()(float _s) const
    {
        float power = alpha == 0.f ? 1.f : powf(fabsf(_s), alpha);
        return (-epsilon * power * sigmoid(_s)) - (k * _s);
    }

private:
    float epsilon;
    float alpha; // 0 <= alpha < 1
    float k;
};

template <class T> concept ReachingLawLike = requires(const T &_law, float _s)
{
    { _law(_s) }->std::convertible_to<float>;
};

} // namespace SMC