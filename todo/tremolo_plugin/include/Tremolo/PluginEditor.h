#pragma once

namespace tremolo {
class PluginEditor : public juce::AudioProcessorEditor {
public:
  explicit PluginEditor(PluginProcessor&);

  void resized() override;

private:
  juce::ImageComponent background;
  juce::ImageComponent logo;
  juce::Slider rateSlider;
  juce::Slider depthSlider;
  juce::Slider lfoCurveWidthSlider;
  LfoVisualizer lfoVisualizer;
  juce::SliderParameterAttachment rateAttachment;
  juce::SliderParameterAttachment depthAttachment;
  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
}  // namespace tremolo
