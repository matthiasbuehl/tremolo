namespace tremolo {
class LfoVisualizer : public juce::Component {
private:
  static constexpr float strokeWidth = 4.0f;
  static constexpr float halfStrokeWidth = strokeWidth / 2;

  juce::Path sine{};

  float calcSine(float x) {
    const auto halfHeight = getHeight() / 2;
    const auto amplitude = halfHeight - strokeWidth / 2;

    float omega = 0.1f;

    return amplitude * std::sin(omega * x) + halfHeight;
  }

  void paint(juce::Graphics& g) override {
    g.setColour(juce::Colours::orange);
    g.strokePath(sine, juce::PathStrokeType(strokeWidth));
  }

  void resized() override {
    sine.clear();
    sine.startNewSubPath({0, calcSine(0)});

    for (int x = 0 - halfStrokeWidth; x < getWidth() + halfStrokeWidth; ++x) {
      sine.lineTo(static_cast<float>(x), calcSine(static_cast<float>(x)));
    }
  }
};
}  // namespace tremolo