namespace tremolo {
class LfoVisualizer : public juce::Component {
public:
  enum class Waveform : size_t { Sine, Triangle, Count };

  void setWaveform(Waveform w) { currentWaveform = w; }

  void setStrokeWidth(float w) {
    strokeWidth = w;
    drawViz();
    repaint();
  }

  float getStrokeWidth() { return strokeWidth; }

private:
  float strokeWidth = 10.0f;

  Waveform currentWaveform{Waveform::Sine};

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
    const float halfHeight = static_cast<float>(getHeight()) / 2.0f;
    const auto amplitude = halfHeight - strokeWidth / 2;

    float omega = 0.1f;

    return amplitude * std::sin(omega * x) + halfHeight;
  }

  float calcTriangle(float phase) {
    float amplitude = 30.f;
    return amplitude * Tremolo::triangle(0.1f * phase) + 2.0f * amplitude;
  }

  void paint(juce::Graphics& g) override {
    g.setColour(juce::Colours::orange);
    g.strokePath(sine, juce::PathStrokeType(strokeWidth));
  }

  void resized() override { drawViz(); }

  void drawViz() {
    const float halfStrokeWidth = strokeWidth / 2;
    sine.clear();
    sine.startNewSubPath({0 - halfStrokeWidth, calcWave(0 - halfStrokeWidth)});

    for (int x = 0; x < getWidth() - 1; ++x) {
      sine.lineTo(static_cast<float>(x), calcWave(static_cast<float>(x)));
    }

    const auto lastX = static_cast<float>(getWidth() - 1) + halfStrokeWidth;
    sine.lineTo(static_cast<float>(lastX), calcWave(static_cast<float>(lastX)));
  }
};
}  // namespace tremolo