#pragma once

namespace tremolo {
class Tremolo {
public:
  enum class LfoWaveform : size_t { sine = 0, triangle, count };

  Tremolo() {}

  void prepare(double sampleRate, int expectedMaxFramesPerBlock) {
    juce::dsp::ProcessSpec spec{.sampleRate = sampleRate,
                                .maximumBlockSize = static_cast<juce::uint32>(
                                    expectedMaxFramesPerBlock),
                                .numChannels = 1u};
    for (auto& l : lfos) {
      l.prepare(spec);
      l.setFrequency(5.0f, true);
    }

    blendFactor.reset(sampleRate, 0.5f);
    blendFactor.setCurrentAndTargetValue(0.0f);

    depthSmoother.prepare(sampleRate, 0.1f, defaultModulationDepth);
  }

  void process(juce::AudioBuffer<float>& buffer) noexcept {
    updateLfo();
    // DBG(juce::toUnderlyingType(activeLfoWaveForm));

    // for each frame
    int numSamples = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();

    for (int frameIndex = 0; frameIndex < numSamples; ++frameIndex) {
      // TODO: generate the LFO value
      float lfo_value = getNextLfoValue();

      // TODO: calculate the modulation value
      auto unipolar_lfo = (lfo_value + 1) * 0.5f;
      auto modulationDepth = depthSmoother.getValue(modulation_depth);
      auto modulation_value = 1.0f - modulationDepth * (1 - unipolar_lfo);

      // for each channel sample in the frame
      for (int channelIndex = 0; channelIndex < numChannels; ++channelIndex) {
        // get the input sample
        const auto inputSample = buffer.getSample(channelIndex, frameIndex);

        // TODO: modulate the sample
        const auto outputSample = inputSample * modulation_value;
        // DBG(std::to_string(outputSample));

        // set the output sample
        buffer.setSample(channelIndex, frameIndex, outputSample);
      }
    }
  }

  void setParameters(Parameters& params) {
    for (auto& l : lfos) {
      l.setFrequency(params.rate.get());
    }

    setLfoWaveform(static_cast<LfoWaveform>(params.waveform.getIndex()));
    modulation_depth = params.modulationDepth.get();
  }

  void setLfoWaveform(LfoWaveform wf) {
    size_t i = juce::toUnderlyingType(wf);
    jassert(i < lfos.size());

    nextLfoWaveForm = wf;
  }

  void reset() noexcept {
    for (auto& l : lfos) {
      l.reset();
    }

    blendFactor.setCurrentAndTargetValue(0.0f);
    depthSmoother.reset(defaultModulationDepth);
  }

private:
  const float defaultModulationDepth{0.4f};
  float modulation_depth{defaultModulationDepth};
  ParameterSmoother<float> depthSmoother{};

  juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> blendFactor{
      0.f};

  std::array<juce::dsp::Oscillator<float>,
             juce::toUnderlyingType(LfoWaveform::count)>
      lfos{juce::dsp::Oscillator<float>{
               [](auto phase) { return std::sin(phase); }},
           juce::dsp::Oscillator<float>{triangle}};

  LfoWaveform activeLfoWaveForm = LfoWaveform::sine;
  LfoWaveform nextLfoWaveForm = activeLfoWaveForm;

  static float triangle(float phase) {
    float phiOverTwoPi = (phase + juce::MathConstants<float>::pi) /
                         (juce::MathConstants<float>::pi * 2);
    return 4.f * std::abs(phiOverTwoPi - std::floor(phiOverTwoPi + 0.5f)) - 1.f;
  }

  void updateLfo() {
    if (activeLfoWaveForm != nextLfoWaveForm && !blendFactor.isSmoothing()) {
      blendFactor.setCurrentAndTargetValue(0.0f);
      blendFactor.setTargetValue(1.0f);
    }
  }

  float getNextLfoValue() {
    float activeLfoValue =
        lfos[juce::toUnderlyingType(activeLfoWaveForm)].processSample(0.0f);

    if (activeLfoWaveForm == nextLfoWaveForm) {
      return activeLfoValue;
    }

    float nextLfoValue =
        lfos[juce::toUnderlyingType(nextLfoWaveForm)].processSample(0.0f);

    if (!blendFactor.isSmoothing()) {
      activeLfoWaveForm = nextLfoWaveForm;
      return nextLfoValue;
    }

    float bf = blendFactor.getNextValue();
    return nextLfoValue * bf + activeLfoValue * (1 - bf);
  }
};
}  // namespace tremolo
