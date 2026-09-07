#pragma once

namespace tremolo {
class Tremolo {
public:
  enum class LfoWaveForm : size_t { sine = 0, triangle, count };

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
  }

  void process(juce::AudioBuffer<float>& buffer) noexcept {
    updateLfo();

    // for each frame
    int numSamples = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();

    for (int frameIndex = 0; frameIndex < numSamples; ++frameIndex) {
      // TODO: generate the LFO value
      auto lfo_value =
          lfos[juce::toUnderlyingType(activeLfoWaveForm)].processSample(0.0f);

      // TODO: calculate the modulation value
      constexpr auto modulation_depth = 0.4f;
      auto unipolar_lfo = (lfo_value + 1) * 0.5f;
      auto modulation_value = 1.0f - modulation_depth * (1 - unipolar_lfo);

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

  void setNextLfo(LfoWaveForm wf) {
    size_t i = juce::toUnderlyingType(wf);
    jassert(i < lfos.size());

    nextLfoWaveForm = wf;
  }

  void reset() noexcept {
    for (auto& l : lfos) {
      l.reset();
    }
  }

private:
  static float triangle(float phase) {
    float phiOverTwoPi = phase / (juce::MathConstants<float>::pi * 2);
    return 4.f * std::abs(phiOverTwoPi - std::floor(phiOverTwoPi + 0.5f)) - 1.f;
  }

  std::array<juce::dsp::Oscillator<float>,
             juce::toUnderlyingType(LfoWaveForm::count)>
      lfos{juce::dsp::Oscillator<float>{
               [](auto phase) { return std::sin(phase); }},
           juce::dsp::Oscillator<float>{triangle}};

  LfoWaveForm activeLfoWaveForm = LfoWaveForm::sine;
  LfoWaveForm nextLfoWaveForm = activeLfoWaveForm;

  void updateLfo() {
    if (activeLfoWaveForm != nextLfoWaveForm) {
      activeLfoWaveForm = nextLfoWaveForm;
    }
  }
};
}  // namespace tremolo
