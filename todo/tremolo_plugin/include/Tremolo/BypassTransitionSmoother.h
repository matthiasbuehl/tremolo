#pragma once

namespace tremolo {
class BypassTransitionSmoother {
public:
  BypassTransitionSmoother(double crossFadeLengthSecondsIn = 0.01)
      : crossFadeLengthSeconds(crossFadeLengthSecondsIn) {}

  void prepare(const juce::dsp::ProcessSpec& spec) {
    sampleRate = spec.sampleRate;
    dryBuffer.setSize(static_cast<int>(spec.numChannels),
                      static_cast<int>(spec.maximumBlockSize));

    dryGain.reset(sampleRate, crossFadeLengthSeconds);

    reset();
  }

  void setDryBuffer(juce::AudioBuffer<float>& buffer) {
    if (!isBypassOn && !isTransitioning())
      return;

    // buffer before tremolo processing
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
      dryBuffer.copyFrom(channel, 0, buffer, channel, 0,
                         buffer.getNumSamples());
    }
  }

  bool isTransitioning() { return dryGain.isSmoothing(); }

  void setBypassForced(bool bypass) {
    dryGain.setCurrentAndTargetValue(bypass ? 1.0f : 0.0f);
  }

  void setBypass(bool bypass = false) {
    if (bypass == isBypassOn)
      return;

    isBypassOn = bypass;

    float currentDryGain = dryGain.getCurrentValue();
    float target = isBypassOn ? 1.0 : 0.0;
    double duration = abs(target - currentDryGain) * crossFadeLengthSeconds;

    dryGain.reset(sampleRate, duration);
    dryGain.setCurrentAndTargetValue(currentDryGain);
    dryGain.setTargetValue(target);
  }

  void mixToWetBuffer(juce::AudioBuffer<float>& wetBuffer) {
    if (!isBypassOn && !isTransitioning())
      return;

    int numChannels = wetBuffer.getNumChannels();
    int numSamples = wetBuffer.getNumSamples();

    jassert(numChannels <= dryBuffer.getNumChannels());
    jassert(numSamples <= dryBuffer.getNumSamples());

    for (int sample = 0; sample < wetBuffer.getNumSamples(); ++sample) {
      float dryGainVal = dryGain.getNextValue();
      float wetGainVal = 1 - dryGainVal;

      for (int channel = 0; channel < wetBuffer.getNumChannels(); ++channel) {
        float* wet = wetBuffer.getWritePointer(channel);
        const float* dry = dryBuffer.getReadPointer(channel);
        wet[sample] = wet[sample] * wetGainVal + dry[sample] * dryGainVal;
      }
    }
  }

  void reset() {
    dryBuffer.clear();

    dryGain.setCurrentAndTargetValue(isBypassOn ? 1.0 : 0.0);
  }

private:
  juce::AudioBuffer<float> dryBuffer{};
  juce::LinearSmoothedValue<float> dryGain{0.f};

  double sampleRate{0.0};
  double crossFadeLengthSeconds{0.0};
  bool isBypassOn{false};
};
}  // namespace tremolo
