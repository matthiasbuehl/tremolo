#pragma once

namespace tremolo {
class GainSmoother {
public:
  void prepare(double sampleRate, double smoothTimeSec = 0.01) noexcept {
    smoothGain.reset(sampleRate, smoothTimeSec);
    smoothGain.setCurrentAndTargetValue(1.0f);
  }

  void applyGain(juce::AudioBuffer<float>& buffer, float newGainDb) noexcept {
    int numChannels = buffer.getNumChannels();
    int numSamples = buffer.getNumSamples();

    if (numChannels <= 0 || numSamples <= 0) {
      return;
    }

    const float newGain = dbToGain(newGainDb);

    if (!juce::approximatelyEqual(newGain, smoothGain.getTargetValue(),
                                  juce::absoluteTolerance(1.0e-5f))) {
      smoothGain.setTargetValue(newGain);
    }

    if (!smoothGain.isSmoothing()) {
      buffer.applyGain(smoothGain.getCurrentValue());
      return;
    }

    auto samples = buffer.getArrayOfWritePointers();

    if (!samples)
      return;

    for (int sample = 0; sample < numSamples; ++sample) {
      auto nextVal = smoothGain.getNextValue();
      for (int channel = 0; channel < numChannels; ++channel) {
        samples[channel][sample] *= nextVal;
      }
    }
  }

private:
  juce::LinearSmoothedValue<float> smoothGain{};

  static float dbToGain(float db) noexcept {
    return juce::Decibels::decibelsToGain(db);
  }
};
}  // namespace tremolo