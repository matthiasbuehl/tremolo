namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p) : AudioProcessorEditor(&p) {
  background.setImage(juce::ImageCache::getFromMemory(
      assets::Background_png, assets::Background_pngSize));

  logo.setImage(
      juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));
  logo2.setImage(
      juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));
  logo3.setImage(
      juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

  addAndMakeVisible(background);
  addAndMakeVisible(logo);
  addAndMakeVisible(logo2);
  addAndMakeVisible(logo3);

  // Make sure that before the constructor has finished, you've set the
  // editor's size to whatever you need it to be.
  setSize(540, 270);
}

void PluginEditor::resized() {
  const auto bounds = getLocalBounds();
  // DBG(bounds.toString());

  background.setBounds(bounds);

  logo.setBounds({16, 16, 105, 24});
  // DBG(logo.getBounds().toString());

  logo2.setBounds({(bounds.getWidth() / 2 - logo.getWidth() / 2), 16, 105, 24});
  // DBG(logo2.getBounds().toString());

  logo3.setBounds({bounds.getWidth() - 16 - logo.getWidth(), 16, 105, 24});
  // DBG(logo3.getBounds().toString());
}
}  // namespace tremolo
