namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p),
      rateAttachment{p.getParameterRefs().rate, rateSlider},
      depthAttachment{p.getParameterRefs().modulationDepth, depthSlider} {
  background.setImage(juce::ImageCache::getFromMemory(
      assets::Background_png, assets::Background_pngSize));

  logo.setImage(
      juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

  addAndMakeVisible(background);
  addAndMakeVisible(logo);
  addAndMakeVisible(rateSlider);
  addAndMakeVisible(depthSlider);
  addAndMakeVisible(lfoVisualizer);
  addAndMakeVisible(lfoCurveWidthSlider);

  // Make sure that before the constructor has finished, you've set the
  // editor's size to whatever you need it to be.
  setSize(540, 300);
}

void PluginEditor::resized() {
  const auto bounds = getLocalBounds();

  auto backgroundBounds = bounds;
  backgroundBounds.removeFromBottom(30);
  background.setBounds(backgroundBounds);
  logo.setBounds({16, 16, 105, 24});

  auto sliderBounds = bounds;
  sliderBounds.removeFromTop(40);
  sliderBounds.removeFromBottom(150);

  auto rateSliderBounds =
      sliderBounds.removeFromLeft(sliderBounds.getWidth() / 2);
  rateSlider.setBounds(rateSliderBounds);

  rateSlider.setPopupDisplayEnabled(true, true, this);
  rateSlider.setTextValueSuffix(" Hz");
  // rateSlider.setRange(0.0, 30.0, 0.5);
  rateSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
  rateSlider.setTextBoxStyle(juce::Slider::TextEntryBoxPosition::NoTextBox,
                             false, 0, 0);

  auto depthSliderBounds = sliderBounds;
  depthSlider.setBounds(depthSliderBounds);

  depthSlider.setPopupDisplayEnabled(true, true, this);
  depthSlider.setSliderStyle(juce::Slider::SliderStyle::Rotary);
  depthSlider.setTextBoxStyle(juce::Slider::TextEntryBoxPosition::NoTextBox,
                              false, 0, 0);

  lfoVisualizer.setBounds(18, 149, 504, 92);

  lfoCurveWidthSlider.setBounds(16, 270, bounds.getWidth() / 2, 30);
  lfoCurveWidthSlider.setRange(0, 10, 1);
  lfoCurveWidthSlider.onValueChange = [this]() {
    lfoVisualizer.setStrokeWidth(
        static_cast<float>(lfoCurveWidthSlider.getValue()));
  };
  lfoCurveWidthSlider.setValue(lfoVisualizer.getStrokeWidth());
}
}  // namespace tremolo
