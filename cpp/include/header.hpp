#include <cmath>
#include <cstdint>
#include <vector>

template <typename T>
struct Sine
{
    std::vector<float> time;
    std::vector<T> signal;
};

class SineManipulation {
  private:
    float fs_, time_;
  public:
    SineManipulation(float fs, float time) : fs_(fs), time_(time) {};

    Sine<float> gen(float f);
    Sine<int16_t> quantized(const Sine<float> &analog_signal);

    Sine<float> interpollation_float(const Sine<float> &signal);
    Sine<int16_t> interpollation_int16(const Sine<int16_t> &signal);
};

float MAE_calc(const std::vector<float> &analog_signal, const std::vector<int16_t> &discrette_signal);
float MSE_calc(const std::vector<float> &analog_signal, const std::vector<int16_t> &discrette_signal);
int write_in_file(const Sine<float> &float_signal, const Sine<float> &inter_float_signal, const Sine<int16_t> &int16_signal, const Sine<int16_t> &inter_int16_signal, const std::vector<float> &MSE, const std::vector<float> &MAE);