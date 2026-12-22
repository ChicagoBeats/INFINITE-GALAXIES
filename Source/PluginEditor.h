#pragma once

// INFINITE GALAXIES by Hazel Bandz - plugin editor (JUCE 8, C++17).
//
// Processor API used (PluginProcessor.h, class InfiniteGalaxiesProcessor):
//   juce::AudioProcessorValueTreeState apvts;   juce::MidiKeyboardState keyboardState;
//   void loadPreset (int cat, int64_t idx);     bool loadGalaxy (const juce::String&);
//   void randomize (uint32_t seed);             void applyFxSynth (name, engine, detune,
//                                               cutoffHz, res, env, a, d, s, r, shape,
//                                               reverb, chorus, delay);
//   juce::String currentName() const;           int currentCat() const;
//   int64_t currentIndex() const;               juce::String galaxyText() const;
//   juce::StringArray favorites;                void toggleFavorite (const juce::String&);
//   bool isFavorite (const juce::String&) const; std::function<void()> onPresetChanged;
// APVTS parameter IDs: "engine" (choice: Analog, Supersaw, FM, Wavetable, Acid,
// Drums, String, Vocal) and "detune", "cutoff", "resonance", "filterEnv", "attack",
// "decay", "sustain", "release", "shape", "reverb", "chorus", "delay", "volume".
// Favorite keys are "cat:index" (e.g. "12:345"), or "galaxy:<number>" for Galaxy
// presets (loadGalaxy does not move currentCat/currentIndex).

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "Library.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>

class InfiniteGalaxiesEditor : public juce::AudioProcessorEditor,
                               private juce::Timer
{
public:
    explicit InfiniteGalaxiesEditor (InfiniteGalaxiesProcessor& processor);
    ~InfiniteGalaxiesEditor() override;

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    //==========================================================================
    struct PresetRef
    {
        int cat = -1;
        int64_t index = -1;
        juce::String name;
    };

    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    // Galaxy / chrome / blue-red glow look and feel.
    class GalaxyLookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        GalaxyLookAndFeel();
        void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                               float sliderPosProportional, float rotaryStartAngle,
                               float rotaryEndAngle, juce::Slider&) override;
        void drawButtonBackground (juce::Graphics&, juce::Button&,
                                   const juce::Colour& backgroundColour,
                                   bool shouldDrawButtonAsHighlighted,
                                   bool shouldDrawButtonAsDown) override;
        void drawComboBox (juce::Graphics&, int width, int height, bool isButtonDown,
                           int buttonX, int buttonY, int buttonW, int buttonH,
                           juce::ComboBox&) override;
        juce::Font getLabelFont (juce::Label&) override;
        juce::Font getTextButtonFont (juce::TextButton&, int buttonHeight) override;
        juce::Font getComboBoxFont (juce::ComboBox&) override;
        juce::Font getPopupMenuFont() override;
    };

    // ListBox models (separate objects so each list knows which one it is).
    class CategoryModel : public juce::ListBoxModel
    {
    public:
        explicit CategoryModel (InfiniteGalaxiesEditor& e) : editor (e) {}
        int getNumRows() override;
        void paintListBoxItem (int row, juce::Graphics&, int width, int height,
                               bool rowIsSelected) override;
        void selectedRowsChanged (int lastRowSelected) override;
    private:
        InfiniteGalaxiesEditor& editor;
    };

    class PresetModel : public juce::ListBoxModel
    {
    public:
        explicit PresetModel (InfiniteGalaxiesEditor& e) : editor (e) {}
        int getNumRows() override;
        void paintListBoxItem (int row, juce::Graphics&, int width, int height,
                               bool rowIsSelected) override;
        void listBoxItemClicked (int row, const juce::MouseEvent& event) override;
        void listBoxReturnKeyPressed (int lastRowSelected) override;
        juce::String getTooltipForRow (int row) override;
    private:
        InfiniteGalaxiesEditor& editor;
    };

    //==========================================================================
    // Keyboard with smooth press/release animation. Always on (interface
    // feedback, independent of background animations); its 30fps timer only
    // runs while a key is moving, so idle CPU is zero. Mouse/touch presses
    // and incoming MIDI notes both light keys via MidiKeyboardState.
    class GalaxyKeyboard : public juce::MidiKeyboardComponent,
                           private juce::Timer
    {
    public:
        explicit GalaxyKeyboard (juce::MidiKeyboardState& state)
            : MidiKeyboardComponent (state, horizontalKeyboard), stateRef (state) {}
        void kickAnimation()
        {
            if (! isTimerRunning() && needsAnimation())
                startTimerHz (30);
        }
    protected:
        void drawWhiteKey (int note, juce::Graphics& g, juce::Rectangle<float> area,
                           bool isDown, bool isOver, juce::Colour lineColour,
                           juce::Colour textColour) override;
        void drawBlackKey (int note, juce::Graphics& g, juce::Rectangle<float> area,
                           bool isDown, bool isOver, juce::Colour noteFillColour) override;
    private:
        bool needsAnimation() const
        {
            for (int n = 0; n < 128; ++n)
                if (press[(size_t) n] > 0.01f
                    || stateRef.isNoteOnForChannels (0xffff, n))
                    return true;
            return false;
        }
        void timerCallback() override
        {
            bool moving = false;
            for (int n = 0; n < 128; ++n)
            {
                const float target = stateRef.isNoteOnForChannels (0xffff, n) ? 1.0f : 0.0f;
                float& p = press[(size_t) n];
                if (std::abs (target - p) > 0.01f)
                {
                    p += (target - p) * 0.45f;   // fast, smooth depress/release
                    moving = true;
                }
                else p = target;
            }
            repaint();
            if (! moving)
                stopTimer();
        }
        juce::MidiKeyboardState& stateRef;
        float press[128] {};
    };

    void timerCallback() override;

    // Background animation (OFF by default; quality tiers cap particles/fps,
    // background layer only; off = animation timer stopped, zero cost).
    struct AnimTimer : juce::Timer
    {
        InfiniteGalaxiesEditor& editor;
        explicit AnimTimer (InfiniteGalaxiesEditor& e) : editor (e) {}
        void timerCallback() override { editor.repaint(); }
    };
    AnimTimer animTimer { *this };
    void updateAnimation();
    void showOptionsMenu();
    void paintAnimation (juce::Graphics& g, juce::Rectangle<float> bounds);

    void buildExpansions();
    void rebuildCategories();
    void rebuildPresets (bool centreOnCurrent);
    void updateBrowserInfo();
    void updateStatus (bool alsoGalaxyField);
    void loadPresetAt (int cat, int64_t index);
    void movePreset (int delta);
    void goGalaxy();
    void doRandom();
    void applyFxSynth();
    void selectCategoryRowFor (int cat);
    void selectPresetRowFor (int cat, int64_t index);

    bool isFavoritesMode() const { return expansionBox.getSelectedId() == 2; }
    bool isSearchMode() const
    {
        return ! isFavoritesMode() && searchBox.getText().trim().isNotEmpty();
    }
    int presetRowCount() const;
    bool presetRefForRow (int row, PresetRef& out) const;
    juce::String categoryPrefix (const lib::Cat& cat) const;
    juce::String formatCount (const lib::Cat& cat) const;

    static juce::String keyFor (int cat, int64_t index)
    {
        return juce::String (cat) + ":" + juce::String (index);
    }
    static bool parseKey (const juce::String& key, int& cat, int64_t& index);
    // Full patch character for one FX synth, in processor units
    // (cutoff in Hz, envelope times in seconds, the rest 0..1-ish).
    struct FxCharacter
    {
        int engine = 3;
        float detune = 0.008f, cutoff = 3200.0f, resonance = 0.3f, env = 0.45f;
        float attack = 0.01f, decay = 0.6f, sustain = 0.75f, release = 0.6f;
        float shape = 0.4f, reverb = 0.3f, chorus = 0.3f, delay = 0.12f;
    };
    static FxCharacter fxCharacterFor (const juce::String& synthName);

    juce::String currentFavoriteKey() const;
    static juce::String favoriteKeyForRef (const PresetRef& ref);
    void loadRef (const PresetRef& ref);
    void showGalaxyCategory (const juce::String& galaxyNumber);

    //==========================================================================
    InfiniteGalaxiesProcessor& proc;
    GalaxyLookAndFeel galaxyLnf;

    CategoryModel categoryModel { *this };
    PresetModel presetModel { *this };

    // Header / browser toolbar
    juce::TextButton prevButton { "< Prev" }, nextButton { "Next >" },
                     randomButton { "Random" }, galaxyGoButton { "Go" },
                     favoriteButton { juce::String::fromUTF8 ("\xe2\x99\xa1 Favorite") },
                     starButton { juce::String::fromUTF8 ("\xe2\x98\x85") },
                     optionsButton { "Options" };
    juce::TextEditor galaxyBox, searchBox;
    juce::ComboBox expansionBox;
    juce::Label browserInfoLabel, currentPresetLabel;

    // Nexus-2 style browser: categories left, presets right.
    juce::ListBox categoryList { "Categories", &categoryModel };
    juce::ListBox presetList { "Presets", &presetModel };

    // Sound design
    juce::Label engineLabel, fxSynthLabel;
    juce::ComboBox engineBox, fxSynthBox;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> engineAttachment;
    std::vector<std::unique_ptr<Knob>> knobs;

    GalaxyKeyboard keyboard;

    // Browser state
    juce::StringArray expansionNames;          // parallel to combo ids 3, 4, 5, ...
    std::vector<int> visibleCats;              // indices into lib::cats()
    int selectedCat = -1;                      // -1 = Favorites / none
    int64_t presetWindowStart = 0;             // first index shown (normal mode)
    std::vector<PresetRef> filteredPresets;    // search / favorites rows (capped)
    int presetRowWidth = 0;
    bool updatingUi = false;
    bool searchDirty = false;
    int64_t searchDeadlineMs = 0;
    int timerTicks = 0;

    // Last processor state seen, for picking up external (host) changes.
    juce::String lastSeenName;
    int lastSeenCat = -2;
    int64_t lastSeenIndex = -2;

    // Panel rectangles, set in resized(), drawn in paint().
    juce::Rectangle<int> headerRect, browserRect, controlsRect, keyboardRect;

    static constexpr int maxPresetRows = 500;        // never render more rows than this
    static constexpr int64_t maxSearchScan = 20000;  // names checked per search
    static constexpr int64_t maxHugeSearchScan = 2000; // ...for astronomically large cats

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InfiniteGalaxiesEditor)
};
