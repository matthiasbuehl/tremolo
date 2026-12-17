namespace tremolo {
class LfoVisualizer : public juce::Component {
public:
  enum class Waveform : size_t { Sine, Triangle, Count };

  void SetWaveform(Waveform w) { currentWaveform = w; }

private:
  const float strokeWidth = 4.0f;
  const float halfStrokeWidth = strokeWidth / 2;

  Waveform currentWaveform{Waveform::Triangle};

  juce::Path sine{};

  using WaveFn = float (LfoVisualizer::*)(float);

  std::array<WaveFn, static_cast<size_t>(Waveform::Count)> waveFunctions{
      &LfoVisualizer::calcSine, &LfoVisualizer::calcTriangle};

  float calcWave(float phase) {
    size_t index = juce::toUnderlyingType(currentWaveform);
    WaveFn fn = waveFunctions[index];
    return (this->*fn)(phase);
  }

  float calcSine(float x) {
    const float halfHeight = getHeight() / 2;
    const auto amplitude = halfHeight - strokeWidth / 2;

    float omega = 0.1f;

    return amplitude * std::sin(omega * x) + halfHeight;
  }

  float calcTriangle(float phase) {
    int amplitude = 30;
    return amplitude * Tremolo::triangle(0.1 * phase) + 2 * amplitude;
  }

  void paint(juce::Graphics& g) override {
    g.setColour(juce::Colours::orange);
    g.strokePath(sine, juce::PathStrokeType(strokeWidth));
  }

  void resized() override {
    sine.clear();
    sine.startNewSubPath({0, calcWave(0)});

    for (int x = 0 - halfStrokeWidth; x < getWidth() + halfStrokeWidth; ++x) {
      sine.lineTo(static_cast<float>(x), calcWave(static_cast<float>(x)));
    }
  }
};
}  // namespace tremolo