
namespace tremolo {
namespace {
template <typename T>
T& addParameterToProcessor(juce::AudioProcessor& processor,
                           std::unique_ptr<T> parameter) {
  // T& ref = *parameter;
  // processor.addParameter(parameter.release());
  // return ref;
  T* raw = parameter.release();
  processor.addParameter(raw);
  return *raw;
}

juce::AudioParameterFloat& makeRateParameter(juce::AudioProcessor& processor) {
  auto p = std::make_unique<juce::AudioParameterFloat>(
      juce::ParameterID{"rate", 1}, "Frequency",
      juce::NormalisableRange<float>{0.1f, 20.f, 0.01f, 0.4f}, 5.f,
      juce::AudioParameterFloatAttributes{}.withLabel("Hz"));

  return addParameterToProcessor(processor, std::move(p));
}

juce::AudioParameterFloat& makeGainParameter(juce::AudioProcessor& processor) {
  return addParameterToProcessor(
      processor, std::make_unique<juce::AudioParameterFloat>(
                     juce::ParameterID{"gain", 1}, "Gain",
                     juce::NormalisableRange<float>{-5.0f, 5.0f, 0.01f}, 0.f,
                     juce::AudioParameterFloatAttributes{}.withLabel("db"))

  );
}

juce::AudioParameterFloat& makeModulationDepthParameter(
    juce::AudioProcessor& processor) {
  return addParameterToProcessor(
      processor,
      std::make_unique<juce::AudioParameterFloat>(
          juce::ParameterID{"modulationDepth", 1}, "Modulation Depth",
          juce::NormalisableRange<float>{0.0f, 1.0f, 0.01f}, 0.4f,
          juce::AudioParameterFloatAttributes{}.withLabel("d"))

  );
}

juce::AudioParameterBool& makeBypassParameter(juce::AudioProcessor& processor) {
  return addParameterToProcessor(
      processor, std::make_unique<juce::AudioParameterBool>(
                     juce::ParameterID{"bypass", 1}, "Bypass", false));
}

juce::AudioParameterChoice& makeWaveformParameter(
    juce::AudioProcessor& processor) {
  return addParameterToProcessor(
      processor, std::make_unique<juce::AudioParameterChoice>(
                     juce::ParameterID{"waveform", 1}, "waveform",
                     juce::StringArray{"Sine", "Triangle"}, 0));
}

}  // namespace
Parameters::Parameters(juce::AudioProcessor& processor)
    :  // TODO: create parameters
       // TODO: retrieve references to parameters
       // TODO: add parameters to the processor
      rate{makeRateParameter(processor)},
      gain{makeGainParameter(processor)},
      modulationDepth{makeModulationDepthParameter(processor)},
      waveform{makeWaveformParameter(processor)},
      bypassed{makeBypassParameter(processor)} {}

}  // namespace tremolo
