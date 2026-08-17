#include <iostream>
#include <vector>
#include <cmath>
#include <cstring>
#include <windows.h>

#include "flux_base.h"
#include "stft_algorithm.h"
#include "feature/spectral_algorithm.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    std::cout << "=== AudioFlux Real Spectral Features ===" << std::endl;
    std::cout << std::endl;
    
    // Параметры
    const int sampleRate = 22050;
    const int duration = 2;
    const int numSamples = sampleRate * duration;
    const int fftSize = 2048;
    const int hopSize = 512;
    
    // Сигнал
    std::vector<float> audio(numSamples);
    for (int i = 0; i < numSamples; ++i) {
        double t = static_cast<double>(i) / sampleRate;
        audio[i] = 0.7f * sin(2.0 * M_PI * 440.0 * t) +
                   0.3f * sin(2.0 * M_PI * 880.0 * t);
    }
    
    std::cout << "Сигнал: " << duration << " сек, " << sampleRate << " Гц" << std::endl;
    std::cout << "FFT размер: " << fftSize << ", шаг: " << hopSize << std::endl;
    std::cout << std::endl;
    
    // ============================================================
    // 1. СОЗДАНИЕ STFT С ОКНОМ КАЙЗЕРА
    // ============================================================
    std::cout << "1. Создание STFT с окном Кайзера..." << std::endl;
    STFTObj stft = NULL;
    int radix2Exp = 11;  // 2^11 = 2048
    
    // Окно Кайзера — даёт лучший баланс
    WindowType windowType = Window_Kaiser;
    
    int slideLength = hopSize;
    int isContinue = 0;
    
    int result = stftObj_new(&stft, radix2Exp, &windowType, &slideLength, &isContinue);
    if (result != 0 || stft == NULL) {
        std::cerr << "Ошибка создания STFT! Код: " << result << std::endl;
        return 1;
    }
    std::cout << "   ✓ STFT создан с окном Кайзера" << std::endl;
    
    // ============================================================
    // 2. ВЫЧИСЛЕНИЕ STFT
    // ============================================================
    std::cout << "2. Вычисление STFT..." << std::endl;
    int timeFrames = (numSamples - fftSize) / hopSize + 1;
    int freqBins = fftSize / 2 + 1;
    int dataSize = timeFrames * freqBins;
    
    std::vector<float> realArr(dataSize);
    std::vector<float> imageArr(dataSize);
    
    stftObj_stft(stft, audio.data(), numSamples, realArr.data(), imageArr.data());
    std::cout << "   ✓ STFT вычислен" << std::endl;
    std::cout << "   Фреймов: " << timeFrames << ", бинов: " << freqBins << std::endl;
    
    // ============================================================
    // 3. МАГНИТУДА
    // ============================================================
    std::vector<float> magnitude(dataSize);
    for (int i = 0; i < dataSize; ++i) {
        magnitude[i] = sqrt(realArr[i] * realArr[i] + imageArr[i] * imageArr[i]);
    }
    
    // ============================================================
    // 4. SPECTRAL OBJECT
    // ============================================================
    std::cout << "3. Создание SpectralObj..." << std::endl;
    SpectralObj spectral = NULL;
    
    std::vector<float> freBandArr(freqBins);
    for (int i = 0; i < freqBins; ++i) {
        freBandArr[i] = static_cast<float>(i) * sampleRate / fftSize;
    }
    
    result = spectralObj_new(&spectral, freqBins, freBandArr.data());
    if (result != 0 || spectral == NULL) {
        std::cerr << "Ошибка создания SpectralObj! Код: " << result << std::endl;
        stftObj_free(stft);
        return 1;
    }
    std::cout << "   ✓ SpectralObj создан" << std::endl;
    
    // ============================================================
    // 5. ПРИЗНАКИ
    // ============================================================
    std::cout << "4. Извлечение признаков..." << std::endl;
    std::vector<float> centroidArr(timeFrames);
    std::vector<float> bandwidthArr(timeFrames);
    std::vector<float> flatnessArr(timeFrames);
    std::vector<float> rolloffArr(timeFrames);
    
    for (int t = 0; t < timeFrames; ++t) {
        float* frameData = magnitude.data() + t * freqBins;
        
        spectralObj_centroid(spectral, frameData, &centroidArr[t]);
        spectralObj_flatness(spectral, frameData, &flatnessArr[t]);
        spectralObj_bandWidth(spectral, frameData, 0.5f, &bandwidthArr[t]);
        spectralObj_rolloff(spectral, frameData, 0.85f, &rolloffArr[t]);
    }
    
    // ============================================================
    // 6. СРЕДНИЕ
    // ============================================================
    float avgCentroid = 0, avgBandwidth = 0, avgFlatness = 0, avgRolloff = 0;
    for (int i = 0; i < timeFrames; ++i) {
        avgCentroid += centroidArr[i];
        avgBandwidth += bandwidthArr[i];
        avgFlatness += flatnessArr[i];
        avgRolloff += rolloffArr[i];
    }
    avgCentroid /= timeFrames;
    avgBandwidth /= timeFrames;
    avgFlatness /= timeFrames;
    avgRolloff /= timeFrames;
    
    // ============================================================
    // 7. ВЫВОД
    // ============================================================
    std::cout << std::endl;
    std::cout << "--- Спектральные признаки (средние по времени) ---" << std::endl;
    std::cout << "Центроид:     " << avgCentroid << " Гц" << std::endl;
    std::cout << "Ширина:       " << avgBandwidth << " Гц" << std::endl;
    std::cout << "Плоскостность: " << avgFlatness << std::endl;
    std::cout << "Спад (85%):   " << avgRolloff << " Гц" << std::endl;
    
    // ============================================================
    // 8. ОЧИСТКА
    // ============================================================
    std::cout << std::endl;
    std::cout << "5. Очистка ресурсов..." << std::endl;
    spectralObj_free(spectral);
    stftObj_free(stft);
    std::cout << "   ✓ Ресурсы освобождены" << std::endl;
    
    std::cout << std::endl;
    std::cout << "✅ Пример успешно выполнен!" << std::endl;
    
    return 0;
}