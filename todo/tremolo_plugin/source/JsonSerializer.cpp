namespace tremolo {
namespace {
struct SerializableParameters {
  bool bypassed;
  float rate;
  float gain;
  juce::String waveform;

  static constexpr auto marshallingVersion = 1;

  template <typename Archive, typename T>
  static void serialise(Archive& archive, T& t) {
    using namespace juce;
    archive(named("pluginName", TREMOLO_PLUGIN_NAME),
            named("modulationRateHz", t.rate), named("bypassed", t.bypassed),
            named("modulationWaveform", t.waveform));
  }
};

SerializableParameters from(const Parameters& params) {
  return SerializableParameters{
      .bypassed = params.bypassed.get(),
      .rate = params.rate.get(),
      .gain = params.gain.get(),
      .waveform = params.waveform.getCurrentChoiceName()};
}

// Parameters to(Parameters& params, const SerializableParameters& sparams) {
//   params.bypass = sparams.bypass;
//   params.rate = sparams.rate;
//   params.gain = sparams.gain;
//   params.waveform = juce::AudioParameterChoice {}
// }
}  // namespace
void JsonSerializer::serialize(const Parameters& parameters,
                               juce::OutputStream& output) {
  const SerializableParameters sparams = from(parameters);
  const auto json = juce::ToVar::convert(sparams);

  if (!json.has_value()) {
    DBG("serialization failed");
    return;
  }

  juce::JSON::writeToStream(output, *json,
                            juce::JSON::FormatOptions{}
                                .withSpacing(juce::JSON::Spacing::multiLine)
                                .withMaxDecimalPlaces(2));
  ;
}

juce::Result JsonSerializer::deserialize(juce::InputStream& input,
                                         Parameters& parameters) {
  juce::ignoreUnused(input, parameters);

  // TODO: deserialize parameters from the JSON input stream

  return juce::Result::fail("not implemented");
}
}  // namespace tremolo
