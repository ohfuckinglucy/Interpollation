#include "header.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

Sine<float> SineManipulation::gen(float f)
{
    std::vector<float> time_vec(time_ * fs_);
    std::vector<float> signal(time_ * fs_);

    for (size_t i = 0; i < time_vec.size(); ++i)
    {
        time_vec[i] = static_cast<float>(i) / fs_;
        signal[i] = sin(2 * M_PI * f * time_vec[i]);
    }

    return { time_vec, signal };
}

Sine<int16_t> SineManipulation::quantized(const Sine<float> &analog_signal)
{
    Sine<int16_t> quantized_signal;
    quantized_signal.signal.reserve(analog_signal.signal.size());
    quantized_signal.time = analog_signal.time;

    for (const auto &p : analog_signal.signal)
        quantized_signal.signal.push_back(static_cast<int16_t>(p * 0x7FFF));

    return quantized_signal;
}

template <typename T>
static Sine<T> upsample(const Sine<T> &signal, size_t L = 2, float fs = 100)
{
    Sine<T> upsampled_signal;
    upsampled_signal.signal.resize(signal.signal.size() * L);
    upsampled_signal.time.resize(signal.time.size() * L);

    for (size_t i = 0; i < upsampled_signal.time.size(); ++i)
        upsampled_signal.time[i] = i / (fs * L);

    for (size_t i = 0; i < signal.signal.size(); ++i)
        upsampled_signal.signal[i * L] = signal.signal[i];

    return upsampled_signal;
}

static Sine<float> lpf_float(Sine<float> &signal, size_t L = 2, float fs = 100)
{
    static std::vector<float> h(31);
    static std::vector<float> ham(31);
    Sine<float> lpf_signal;
    lpf_signal.signal.resize(signal.signal.size(), 0);
    lpf_signal.time = signal.time;

    float fc_norm = 1.f / (2.f * L);

    int N = h.size();

    for (int i = 0; i < N; ++i)
    {
        ham[i] = 0.54f - 0.46f * cos(2.f * M_PIf * i / (N - 1));
        h[i] *= ham[i];
    }

    for (int i = 0; i < N; ++i)
    {
        if (i == N / 2)
        {
            h[i] = 1;
            continue;
        }

        int idx = i - N / 2;
        h[i] = sin(2 * M_PIf * fc_norm * idx) / (M_PIf * idx) * L;
    }

    for (size_t n = 0; n < signal.signal.size(); ++n)
    {
        float sum = 0;
        for (int k = 0; k < N; ++k)
        {
            if ((static_cast<int>(n) - k) < 0)
                continue;
            sum += signal.signal[n - k] * h[k];
        }

        if (n >= static_cast<size_t>(N / 2))
            lpf_signal.signal[n - N / 2] = sum;
    }

    return lpf_signal;
}

static Sine<int16_t> lpf_int16(Sine<int16_t> &signal, size_t L = 2, float fs = 100)
{
    static std::vector<float> h(31);
    Sine<int16_t> lpf_signal;
    lpf_signal.signal.resize(signal.signal.size(), 0);
    lpf_signal.time = signal.time;

    float fc_norm = 1.f / (2.f * L);

    int N = h.size();

    for (int i = 0; i < N; ++i)
    {
        if (i == N / 2)
        {
            h[i] = 0x7FFF;
            continue;
        }

        int idx = i - N / 2;
        h[i] = (0x7FFF * sin(2 * M_PIf * fc_norm * idx) / (M_PIf * idx));
    }

    static std::vector<float> ham(31);
    for (int i = 0; i < N; ++i)
    {
        ham[i] = 0.54f - 0.46f * cos(2.f * M_PIf * i / (N - 1));
        h[i] *= ham[i];
    }

    for (size_t n = 0; n < signal.signal.size(); ++n)
    {
        int64_t sum = 0;
        for (int k = 0; k < N; ++k)
        {
            if ((static_cast<int>(n) - k) < 0)
                continue;
            sum += signal.signal[n - k] * static_cast<int16_t>(h[k]);
        }

        if (n >= static_cast<size_t>(N / 2))
            lpf_signal.signal[n - N / 2] = sum / 0x7FFF;
    }

    return lpf_signal;
}

Sine<float> SineManipulation::interpollation_float(const Sine<float> &signal)
{
    Sine<float> upsampled_signal = upsample(signal);
    Sine<float> interpollated_signal = lpf_float(upsampled_signal);

    return interpollated_signal;
}

Sine<int16_t> SineManipulation::interpollation_int16(const Sine<int16_t> &signal)
{
    Sine<int16_t> upsampled_signal = upsample(signal);
    Sine<int16_t> interpollated_signal = lpf_int16(upsampled_signal);

    return interpollated_signal;
}