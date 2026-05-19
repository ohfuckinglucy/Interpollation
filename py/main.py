import numpy as np
from matplotlib import pyplot as plt

plt.rcParams.update({
    'axes.facecolor': '#1e1e1e',
    'figure.facecolor': '#1e1e1e',
    'text.color': 'white',
    'axes.labelcolor': 'white',
    'xtick.color': 'white',
    'ytick.color': 'white',
    'grid.color': "#747474",
    'font.size': 9
})

time, signal = np.loadtxt('sig.csv', delimiter=',', unpack=True)
time_int, signal_int = np.loadtxt('int_sig.csv', delimiter=',', unpack=True)
time16, signal16 = np.loadtxt('sig16.csv', delimiter=',', unpack=True)
time_int16, signal_int16 = np.loadtxt('int_sig16.csv', delimiter=',', unpack=True)
MSE, MAE = np.loadtxt('stat.csv', delimiter=',', unpack=True)

fs1 = 100
fs2 = 200

stat_freqz = np.arange(1, 50)

amp_signal = np.fft.fftshift(np.fft.fft(signal))
freq_signal = np.fft.fftshift(np.fft.fftfreq(len(signal), d=1/fs1))

amp_signal16 = np.fft.fftshift(np.fft.fft(signal16))
freq_signal16 = np.fft.fftshift(np.fft.fftfreq(len(signal16), d=1/fs1))

amp_inter_signal = np.fft.fftshift(np.fft.fft(signal_int))
freq_inter_signal = np.fft.fftshift(np.fft.fftfreq(len(signal_int), d=1/fs2))

amp_inter_signal16 = np.fft.fftshift(np.fft.fft(signal_int16))
freq_inter_signal16 = np.fft.fftshift(np.fft.fftfreq(len(signal_int16), d=1/fs2))


plt.figure(1, figsize=(14, 8))
plt.suptitle('Анализ базовых сигналов (Float vs Int16)', fontsize=12, fontweight='bold')

plt.subplot(2, 2, 1)
plt.plot(time, signal, color='#1f77b4')
plt.title('Исходный сигнал: Временная область')
plt.xlabel('Время (с)')
plt.ylabel('Амплитуда')
plt.grid(True, linestyle='--', alpha=0.5)

plt.subplot(2, 2, 2)
plt.plot(freq_signal, np.abs(amp_signal), color='#1f77b4')
plt.title('Спектр исходного сигнала')
plt.xlabel('Частота (Гц)')
plt.ylabel('Модуль спектра')
plt.grid(True, linestyle='--', alpha=0.5)

plt.subplot(2, 2, 3)
plt.plot(time16, signal16, color='#ff7f0e')
plt.title('Сигнал 16 (Int16): Временная область')
plt.xlabel('Время (с)')
plt.ylabel('Амплитуда')
plt.grid(True, linestyle='--', alpha=0.5)

plt.subplot(2, 2, 4)
plt.plot(freq_signal16, np.abs(amp_signal16), color='#ff7f0e')
plt.title('Спектр сигнала 16 (Int16)')
plt.xlabel('Частота (Гц)')
plt.ylabel('Модуль спектра')
plt.grid(True, linestyle='--', alpha=0.5)

plt.tight_layout()


plt.figure(2, figsize=(14, 8))
plt.suptitle('Анализ интерполированных сигналов (Float vs Int16)', fontsize=12, fontweight='bold')

plt.subplot(2, 2, 1)
plt.plot(time_int, signal_int, color='#2ca02c')
plt.title('Интерполированный сигнал: Временная область')
plt.xlabel('Время (с)')
plt.ylabel('Амплитуда')
plt.grid(True, linestyle='--', alpha=0.5)

plt.subplot(2, 2, 2)
plt.plot(freq_inter_signal, np.abs(amp_inter_signal), color='#2ca02c')
plt.title('Спектр интерполированного сигнала')
plt.xlabel('Частота (Гц)')
plt.ylabel('Модуль спектра')
plt.grid(True, linestyle='--', alpha=0.5)

plt.subplot(2, 2, 3)
plt.plot(time_int16, signal_int16, color='#d62728')
plt.title('Интерполированный 16 (Int16): Временная область')
plt.xlabel('Время (с)')
plt.ylabel('Амплитуда')
plt.grid(True, linestyle='--', alpha=0.5)

plt.subplot(2, 2, 4)
plt.plot(freq_inter_signal16, np.abs(amp_inter_signal16), color='#d62728')
plt.title('Спектр интерполированного 16 (Int16)')
plt.xlabel('Частота (Гц)')
plt.ylabel('Модуль спектра')
plt.grid(True, linestyle='--', alpha=0.5)

plt.tight_layout()

MSE_db = 10 * np.log10(MSE)
MAE_db = 20 * np.log10(MAE)

plt.figure(3, figsize=(14, 8))
plt.subplot(2, 1, 1)
plt.plot(stat_freqz, MSE_db, color='blue', label='MSE')
plt.title('Сравнение ошибки квантования (MSE)')
plt.xlabel('Частота (Гц)')
plt.ylabel('Значение ошибки, Дб')
plt.grid(True, linestyle='--', alpha=0.5)
plt.legend()

plt.subplot(2, 1, 2)
plt.plot(stat_freqz, MAE_db, color='orange', label='MAE')
plt.title('Сравнение ошибки квантования (MAE)')
plt.xlabel('Частота (Гц)')
plt.ylabel('Значение ошибки, Дб')
plt.grid(True, linestyle='--', alpha=0.5)
plt.legend()

plt.tight_layout()
plt.show()