#pragma once

namespace tremolo {
class PluginEditor : public juce::AudioProcessorEditor {
public:
  explicit PluginEditor(PluginProcessor&);

  void resized() override;

private:
  class RateSliderListener : public juce::SliderListener<juce::Slider> {
  public:
    RateSliderListener(juce::AudioParameterFloat& r, juce::Slider& s)
        : rate(r), slider(s) {
      slider.addListener(this);
    }

    ~RateSliderListener() override { slider.removeListener(this); }

    void sliderValueChanged(juce::Slider* s) override {
      rate = static_cast<float>(s->getValue());
    }

  private:
    juce::AudioParameterFloat& rate;
    juce::Slider& slider;
  };

  juce::ImageComponent background;
  juce::ImageComponent logo;
  juce::Slider rateSlider;
  juce::Slider lfoCurveWidthSlider;
  LfoVisualizer lfoVisualizer;
  RateSliderListener rateListener;
  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
}  // namespace tremolo
