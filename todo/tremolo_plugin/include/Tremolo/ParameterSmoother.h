#pragma once

namespace tremolo {
class ParameterSmoother {
public:
  void prepare(double sampleRate,
               double smoothTime,
               float defaultValue) noexcept {
    smoothValue.reset(sampleRate, smoothTime);
    smoothValue.setCurrentAndTargetValue(defaultValue);
  }

  void reset(float defaultValue) noexcept {
    smoothValue.setCurrentAndTargetValue(defaultValue);
  }

  float getValue(float targetValue) noexcept {
    if (!juce::approximatelyEqual(smoothValue.getTargetValue(), targetValue)) {
      smoothValue.setTargetValue(targetValue);
    }

    return smoothValue.getNextValue();
  }

private:
  juce::LinearSmoothedValue<float> smoothValue{};
};

}  // namespace tremolo