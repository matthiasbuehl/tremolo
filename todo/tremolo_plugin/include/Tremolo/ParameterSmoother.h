#pragma once

namespace tremolo {
template <typename T>
class ParameterSmoother {
public:
  void prepare(double sampleRate, double smoothTime, T defaultValue) noexcept {
    smoothValue.reset(sampleRate, smoothTime);
    smoothValue.setCurrentAndTargetValue(defaultValue);
  }

  void reset(T defaultValue) noexcept {
    smoothValue.setCurrentAndTargetValue(defaultValue);
  }

  T getValue(T targetValue) noexcept {
    if (!juce::approximatelyEqual(smoothValue.getTargetValue(), targetValue)) {
      smoothValue.setTargetValue(targetValue);
    }

    return smoothValue.getNextValue();
  }

private:
  juce::LinearSmoothedValue<T> smoothValue{};
};

}  // namespace tremolo