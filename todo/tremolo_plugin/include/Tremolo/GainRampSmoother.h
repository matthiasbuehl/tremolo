#pragma once

namespace tremolo {
class GainRampSmoother {
public:
  void reset(float gainDb) {
    float gain = dbToGain(gainDb);
    previousGain = gain;
    currentGain = gain;
  }

  void applyGain(juce::AudioBuffer<float>& buffer, float newGaindB) {
    if (!std::isfinite(newGaindB))
      return;

    if (newGaindB <= 0)
      return;

    previousGain = currentGain;
    currentGain = dbToGain(newGaindB);

    if (juce::approximatelyEqual(previousGain, currentGain,
                                 juce::absoluteTolerance(1.0e-5f))) {
      buffer.applyGain(currentGain);
    } else {
      buffer.applyGainRamp(0, buffer.getNumSamples(), previousGain,
                           currentGain);
    }
  }

private:
  float previousGain{1.0};
  float currentGain{1.0};

  static float dbToGain(float db) noexcept {
    return juce::Decibels::decibelsToGain(db);
  }
};
}  // namespace tremolo