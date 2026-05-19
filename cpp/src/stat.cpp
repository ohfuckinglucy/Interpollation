#include "header.hpp"

#include <cmath>
#include <cstdint>
#include <fstream>
#include <vector>

float MAE_calc(const std::vector<float> &analog_signal, const std::vector<int16_t> &discrette_signal)
{
    float MAE = 0;
    for (size_t i = 0; i < analog_signal.size(); ++i)
    {
        float quantized_float = static_cast<float>(discrette_signal[i]) / 32768.0f;
        MAE += fabsf(analog_signal[i] - quantized_float);
    }

    return MAE / analog_signal.size();
}

float MSE_calc(const std::vector<float> &analog_signal, const std::vector<int16_t> &discrette_signal)
{
    float MSE = 0;
    for (size_t i = 0; i < analog_signal.size(); ++i)
    {
        float quantized_float = static_cast<float>(discrette_signal[i]) / 32768.0f;
        float diff = analog_signal[i] - quantized_float;
        MSE += diff * diff;
    }

    return MSE / analog_signal.size();
}

int write_in_file(const Sine<float> &float_signal, const Sine<float> &inter_float_signal, const Sine<int16_t> &int16_signal, const Sine<int16_t> &inter_int16_signal, const std::vector<float> &MSE, const std::vector<float> &MAE)
{
    auto signal_file = std::ofstream("sig.csv");
    if (!signal_file.is_open())
        return 1;
    if (signal_file.is_open())
        for (size_t i = 0; i < float_signal.time.size(); ++i)
            signal_file << float_signal.time[i] << "," << float_signal.signal[i] << std::endl;

    signal_file.close();

    auto inter_float_signal_file = std::ofstream("int_sig.csv");
    if (!inter_float_signal_file.is_open())
        return 1;
    if (inter_float_signal_file.is_open())
        for (size_t i = 0; i < inter_float_signal.time.size(); ++i)
            inter_float_signal_file << inter_float_signal.time[i] << "," << inter_float_signal.signal[i] << std::endl;

    inter_float_signal_file.close();

    auto int16_signal_file = std::ofstream("sig16.csv");
    if (!int16_signal_file.is_open())
        return 1;
    if (int16_signal_file.is_open())
        for (size_t i = 0; i < int16_signal.time.size(); ++i)
            int16_signal_file << int16_signal.time[i] << "," << int16_signal.signal[i] << std::endl;

    int16_signal_file.close();

    auto inter_int16_signal_file = std::ofstream("int_sig16.csv");
    if (!inter_int16_signal_file.is_open())
        return 1;
    if (inter_int16_signal_file.is_open())
        for (size_t i = 0; i < inter_int16_signal.time.size(); ++i)
            inter_int16_signal_file << inter_int16_signal.time[i] << "," << inter_int16_signal.signal[i] << std::endl;

    inter_int16_signal_file.close();

    auto stat = std::ofstream("stat.csv");
    if (!stat.is_open())
        return 1;
    if (stat.is_open())
        for (size_t i = 0; i < MSE.size(); ++i)
            stat << MSE[i] << "," << MAE[i] << std::endl;

    stat.close();

    return 0;
}