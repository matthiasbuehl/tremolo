namespace tremolo {
namespace {
struct SerializableParameters {
  bool bypassed;
  float rate;
  float gain;
  float modulationDepth;
  juce::String waveform;

  static constexpr auto marshallingVersion = 1;

  template <typename Archive, typename T>
  static void serialise(Archive& archive, T& t) {
    using namespace juce;
    juce::String pluginName{TREMOLO_PLUGIN_NAME};
    archive(named("pluginName", pluginName), named("modulationRateHz", t.rate),
            named("modulationDepth", t.modulationDepth),
            named("bypassed", t.bypassed),
            named("modulationWaveform", t.waveform));
  }
};

SerializableParameters from(const Parameters& params) {
  return SerializableParameters{
      .bypassed = params.bypassed.get(),
      .rate = params.rate.get(),
      .gain = params.gain.get(),
      .modulationDepth = params.modulationDepth.get(),
      .waveform = params.waveform.getCurrentChoiceName()};
}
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
  juce::var parsedParams;
  auto result =
      juce::JSON::parse(input.readEntireStreamAsString(), parsedParams);

  if (result.failed()) {
    return result;
  }

  auto sparams = juce::FromVar::convert<SerializableParameters>(parsedParams);

  if (!sparams.has_value()) {
    return juce::Result::fail("can't parse");
  }

  const auto modulationWaveformIndex =
      parameters.waveform.choices.indexOf(sparams->waveform);
  if (modulationWaveformIndex < 0) {
    return juce::Result::fail("invalid waveform");
  }

  parameters.bypassed = sparams->bypassed;
  parameters.gain = sparams->gain;
  parameters.rate = sparams->rate;
  parameters.modulationDepth = sparams->modulationDepth;
  parameters.waveform = modulationWaveformIndex;

  return juce::Result::ok();
}
}  // namespace tremolo
