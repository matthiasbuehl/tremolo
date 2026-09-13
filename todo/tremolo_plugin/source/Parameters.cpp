
namespace tremolo {
Parameters::Parameters(juce::AudioProcessor& processor)
// TODO: create parameters
// TODO: retrieve references to parameters
// TODO: add parameters to the processor
{
  processor.addParameter(
      frequency = new juce::AudioParameterFloat(
          juce::ParameterID{"rate", 1}, "Frequency",
          juce::NormalisableRange<float>{0.3f, 2.f, 1.1f}, 5.f,
          juce::AudioParameterFloatAttributes{}.withLabel("Hz")));
}
}  // namespace tremolo
