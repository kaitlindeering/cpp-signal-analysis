#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>

#define M_PI 3.14159265358979323846

class SignalAnalyzer {
    private:
        std::vector<double> signal;
        std::vector<double> noisySignal;
        double frequency;
        double amplitude;
        double noiseLevel;

    public:
        SignalAnalyzer(double frequency, double amplitude, double noiseLevel);

        void generateSignal(int numSamples, double sampleRate);
        void addNoise();
        double computeMean();
        double computeSNR();
        void printResults();
            
};

SignalAnalyzer::SignalAnalyzer(double freq, double amp, double noise)
    : frequency(freq), amplitude(amp), noiseLevel(noise) {}

void SignalAnalyzer::generateSignal(int numSamples, double sampleRate) {
    signal.clear();
    for (int i = 0; i < numSamples; i++) {
        double t = i / sampleRate;
        signal.push_back(amplitude * sin(2 * M_PI * frequency * t));
    }
}

void SignalAnalyzer::addNoise() {
    noisySignal.clear();
    for (int i = 0; i < signal.size(); i++) {
        double noise = noiseLevel * ((double)rand() / RAND_MAX * 2 - 1);
        noisySignal.push_back(signal[i] + noise);
    }
}

double SignalAnalyzer::computeMean() {
    double sum = 0.0;
    for (int i = 0; i < noisySignal.size(); i++) {
        sum += noisySignal[i];
    }
    return sum / noisySignal.size();
}

double SignalAnalyzer::computeSNR() {
    double signalPower = amplitude * amplitude / 2; // Power of a sine wave
    double noisePower = noiseLevel * noiseLevel / 3; // Power of random noise
    return 10 * log10(signalPower / noisePower); // to express result in decibels
}

void SignalAnalyzer::printResults() {
    std::cout << "Signal Analysis Results" << std::endl;
    std::cout << "Frequency: " << frequency << " Hz" << std::endl;
    std::cout << "Amplitude: " << amplitude << std::endl;
    std::cout << "Noise Level: " << noiseLevel << std::endl;
    std::cout << "Mean of noisy signal: " << computeMean() << std::endl;
    std::cout << "Signal-to-Noise Ratio (SNR): " << computeSNR() << " dB" << std::endl;
}

int main() {
    SignalAnalyzer analyzer(10.0, 5.0, 0.5);
    analyzer.generateSignal(1000, 1000.0);
    analyzer.addNoise();
    analyzer.printResults();
    return 0;
}