namespace tremolo {
class LfoVisualizer : public juce::Component {
  static constexpr float strokeWidth = 4.0f;

  float calcSine(float x) {
    const auto halfHeight = getHeight() / 2;
    const auto amplitude = halfHeight - strokeWidth / 2;

    float omega = 0.1f;

    return amplitude * std::sin(omega * x) + halfHeight;
  }

  void paint(juce::Graphics& g) override {
    juce::Path sine;
    sine.startNewSubPath({0, calcSine(0)});

    for (int x = 0; x < getWidth(); ++x) {
      sine.lineTo(static_cast<float>(x), calcSine(static_cast<float>(x)));
    }

    g.setColour(juce::Colours::orange);
    g.strokePath(sine, juce::PathStrokeType(strokeWidth));
  }
};
}  // namespace tremolo