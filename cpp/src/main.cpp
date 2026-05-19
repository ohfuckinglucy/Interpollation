#include "header.hpp"

#include <cstdint>
#include <iostream>
#include <vector>

int main(int argc, char *argv[])
{
    float FREQ = 49;
    if (argc > 1)
        FREQ = std::atoi(argv[1]);
    SineManipulation sm = SineManipulation(100, 6);

    Sine<float> signal = sm.gen(FREQ);
    Sine<int16_t> int16_signal = sm.quantized(signal);

    std::cout << "MAE: " << MAE_calc(signal.signal, int16_signal.signal)
              << "\nMSE: " << MSE_calc(signal.signal, int16_signal.signal) << std::endl;

    Sine<float> inter_float_signal = sm.interpollation_float(signal);
    Sine<int16_t> inter_int16_signal = sm.interpollation_int16(int16_signal);

    std::vector<float> MSE;
    std::vector<float> MAE;
    MSE.reserve(50);
    MAE.reserve(50);

    for (int f = 1; f < 50; ++f)
    {
        Sine<float> sig_for_stat = sm.gen(f);
        Sine<int16_t> sig16_for_stat = sm.quantized(sig_for_stat);
        MSE.push_back(MSE_calc(sig_for_stat.signal, sig16_for_stat.signal));
        MAE.push_back(MAE_calc(sig_for_stat.signal, sig16_for_stat.signal));
    }

    write_in_file(signal, inter_float_signal, int16_signal, inter_int16_signal, MSE, MAE);

    return 0;
}