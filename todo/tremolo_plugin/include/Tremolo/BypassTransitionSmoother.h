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
    wetGain.reset(sampleRate, crossFadeLengthSeconds);

    reset();
  }

  void setDryBuffer(juce::AudioBuffer<float>& buffer) {
    // buffer before tremolo processing
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
      dryBuffer.copyFrom(channel, 0, buffer, channel, 0,
                         buffer.getNumSamples());
    }
  }

  bool isSmoothing() { return dryGain.isSmoothing() || wetGain.isSmoothing(); }

  // bool skipSmoothing() { return !isTransitioning(); }

  void setBypass(bool bypass = false) {
    isBypassOn = bypass;

    if (!isBypassOn && !isSmoothing())
      return;

    if (isBypassOn) {
      dryGain.setTargetValue(1.0);
      wetGain.setTargetValue(0.0);

      double duration =
          (1.0 - dryGain.getCurrentValue()) * crossFadeLengthSeconds;
      dryGain.reset(sampleRate, duration);
    } else {
      if (wetGain.getCurrentValue() == 1.0)
        return;

      dryGain.setTargetValue(0.0);
      wetGain.setTargetValue(1.0);

      double duration =
          (1.0 - wetGain.getCurrentValue()) * crossFadeLengthSeconds;
      dryGain.reset(sampleRate, duration);
    }
  }

  void mixinWithDryBuffer(juce::AudioBuffer<float>& wetBuffer) {
    if (!isBypassOn && !isSmoothing())
      return;

    int numChannels = wetBuffer.getNumChannels();
    int numSamples = wetBuffer.getNumSamples();

    jassert(numChannels <= dryBuffer.getNumChannels());
    jassert(numSamples <= dryBuffer.getNumSamples());

    for (int sample = 0; sample < wetBuffer.getNumSamples(); ++sample) {
      float wetGainVal = wetGain.getNextValue();
      float dryGainVal = dryGain.getNextValue();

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
    wetGain.setCurrentAndTargetValue(isBypassOn ? 0.0 : 1.0);
  }

private:
  juce::AudioBuffer<float> dryBuffer{};
  juce::LinearSmoothedValue<float> dryGain{0.f};
  juce::LinearSmoothedValue<float> wetGain{1.f};

  double sampleRate{0.0};
  double crossFadeLengthSeconds{0.0};
  bool isBypassOn{false};
};
}  // namespace tremolo
