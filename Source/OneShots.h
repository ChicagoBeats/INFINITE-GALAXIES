#pragma once
#include <ShotData.h>
// User One Shots: library folder, sample player and browser
struct ShotPlayer
{
    juce::AudioFormatManager formats; juce::CriticalSection lock; juce::AudioBuffer<float> data; double dataRate = 44100; int root = 60;
    struct V { int note = -1; double pos = 0, step = 1; float gain = 0; bool releasing = false; } v[16];
    std::atomic<float> shotVolume { 0.8f }, synthVolume { 1.0f }; juce::String path;
    static juce::File folder() { return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Infinite Galaxies").getChildFile ("UserOneShots"); }
    ShotPlayer()
    {
        formats.registerBasicFormats(); folder().createDirectory();
        for (int i = 0; i < ShotData::namedResourceListSize; ++i)
        {
            const juce::String name (ShotData::originalFilenames[i]);
            auto f = folder().getChildFile (name.containsIgnoreCase ("ocarina") ? "Ocarina" : "Melodies and Leads").getChildFile (name);
            int n = 0; const char* d = ShotData::getNamedResource (ShotData::namedResourceList[i], n);
            if (d != nullptr && ! f.existsAsFile()) { f.getParentDirectory().createDirectory(); f.replaceWithData (d, (size_t) n); }
        }
    }
    static int rootOf (const juce::String& name)
    {
        for (auto& t : juce::StringArray::fromTokens (name, "_", ""))
        {
            const int letter = juce::String ("C D EF G A B").indexOfChar (t[0]);
            const bool sharp = t[1] == '#'; const auto octave = t[sharp ? 2 : 1];
            if (t[0] != ' ' && letter >= 0 && juce::CharacterFunctions::isDigit (octave) && t.length() == (sharp ? 3 : 2))
                return 12 * ((int) (octave - '0') + 1) + letter + (sharp ? 1 : 0);
        }
        return 60;
    }
    bool load (const juce::File& f)
    {
        std::unique_ptr<juce::AudioFormatReader> r (formats.createReaderFor (f));
        if (r == nullptr) return false;
        const int len = (int) juce::jmin<juce::int64> (r->lengthInSamples, (juce::int64) (r->sampleRate * 60));
        juce::AudioBuffer<float> b (2, len + 1); b.clear(); r->read (&b, 0, len, 0, true, true);
        const juce::ScopedLock l (lock);
        data = std::move (b); dataRate = r->sampleRate; root = rootOf (f.getFileNameWithoutExtension()); path = f.getFullPathName();
        for (auto& x : v) x.note = -1;
        return true;
    }
    void clear() { const juce::ScopedLock l (lock); data.setSize (0, 0); path.clear(); for (auto& x : v) x.note = -1; }
    void render (juce::AudioBuffer<float>& out, const juce::MidiBuffer& midi, double rate)
    {
        out.applyGain (synthVolume.load());
        const juce::ScopedTryLock l (lock);
        if (! l.isLocked() || data.getNumSamples() < 2) return;
        int done = 0;
        for (const auto meta : midi)
        {
            const int at = juce::jlimit (done, out.getNumSamples(), meta.samplePosition); mix (out, done, at, rate); done = at;
            const auto m = meta.getMessage();
            if (m.isNoteOn()) { V* use = &v[0]; for (auto& x : v) if (x.note < 0) { use = &x; break; }
                *use = { m.getNoteNumber(), 0.0, std::pow (2.0, (m.getNoteNumber() - root) / 12.0) * dataRate / rate, m.getFloatVelocity(), false }; }
            else if (m.isNoteOff()) { for (auto& x : v) if (x.note == m.getNoteNumber()) x.releasing = true; }
            else if (m.isAllNotesOff() || m.isAllSoundOff()) { for (auto& x : v) x.releasing = true; }
        }
        mix (out, done, out.getNumSamples(), rate);
    }
    void mix (juce::AudioBuffer<float>& out, int from, int to, double rate)
    {
        const float vol = shotVolume.load(), fade = (float) std::exp (-1.0 / (0.05 * rate));
        for (auto& x : v)
            for (int i = from; i < to && x.note >= 0; ++i)
            {
                const int p = (int) x.pos;
                if (p >= data.getNumSamples() - 1 || x.gain < 0.001f) { x.note = -1; break; }
                const float t = (float) (x.pos - p);
                for (int c = 0; c < 2; ++c) out.addSample (c, i, (data.getSample (c, p) * (1 - t) + data.getSample (c, p + 1) * t) * x.gain * vol);
                x.pos += x.step; if (x.releasing) x.gain *= fade;
            }
    }
};
struct ShotBrowser : juce::Component, juce::ListBoxModel, juce::FileDragAndDropTarget
{
    ShotPlayer& player; juce::ListBox list; juce::ComboBox cat; juce::Array<juce::File> files; std::unique_ptr<juce::FileChooser> chooser;
    juce::TextButton addFiles { "Add files" }, addFolder { "Add folder" }, none { "Synth only" }, close { "Close" };
    juce::Slider shot, synthVol; juce::Label shotName { {}, "One-shot volume" }, synthName { {}, "Synth volume" };
    const juce::String types { "*.wav;*.mp3;*.ogg;*.flac;*.aif;*.aiff;*.m4a" };
    ShotBrowser (ShotPlayer& s) : player (s)
    {
        for (auto* c : std::initializer_list<juce::Component*> { &list, &cat, &addFiles, &addFolder, &none, &close, &shot, &synthVol, &shotName, &synthName }) addAndMakeVisible (c);
        list.setModel (this);
        for (auto* k : { &shot, &synthVol }) { k->setRange (0.0, 1.0, 0.01); k->setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0); }
        shot.onValueChange = [this] { player.shotVolume = (float) shot.getValue(); };
        synthVol.onValueChange = [this] { player.synthVolume = (float) synthVol.getValue(); };
        cat.onChange = [this] { refresh(); };
        none.onClick = [this] { player.clear(); list.repaint(); };
        close.onClick = [this] { setVisible (false); };
        addFiles.onClick = [this] { choose (false); }; addFolder.onClick = [this] { choose (true); };
    }
    void choose (bool dirs)
    {
        chooser = std::make_unique<juce::FileChooser> ("Add one shots", juce::File(), dirs ? juce::String() : types);
        const int flags = juce::FileBrowserComponent::openMode | (dirs ? juce::FileBrowserComponent::canSelectDirectories
                          : juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::canSelectMultipleItems);
        chooser->launchAsync (flags, [this] (const juce::FileChooser& c) { for (auto& f : c.getResults()) import (f); open(); });
    }
    void import (const juce::File& f)   // copies into the library so it is remembered
    {
        if (f == ShotPlayer::folder() || f.isAChildOf (ShotPlayer::folder()) || ShotPlayer::folder().isAChildOf (f)) return;
        if (f.isDirectory()) f.copyDirectoryTo (ShotPlayer::folder().getChildFile (f.getFileName()));
        else if (f.hasFileExtension ("wav;mp3;ogg;flac;aif;aiff;m4a")) { auto d = ShotPlayer::folder().getChildFile ("My One Shots"); d.createDirectory(); f.copyFileTo (d.getChildFile (f.getFileName())); }
    }
    static juce::String folderOf (const juce::File& f) { return f.getParentDirectory().getRelativePathFrom (ShotPlayer::folder()); }
    void open()
    {
        const auto old = cat.getText(); juce::StringArray names;
        for (auto& f : ShotPlayer::folder().findChildFiles (juce::File::findFiles, true, types)) names.addIfNotAlreadyThere (folderOf (f));
        names.sort (true); cat.clear (juce::dontSendNotification); cat.addItem ("All folders", 1);
        for (int i = 0; i < names.size(); ++i) cat.addItem (names[i], i + 2);
        cat.setSelectedId (juce::jmax (0, names.indexOf (old)) + (names.contains (old) ? 2 : 1), juce::dontSendNotification);
        shot.setValue (player.shotVolume.load(), juce::dontSendNotification); synthVol.setValue (player.synthVolume.load(), juce::dontSendNotification);
        refresh();
    }
    void refresh()
    {
        files.clear();
        for (auto& f : ShotPlayer::folder().findChildFiles (juce::File::findFiles, true, types)) if (cat.getSelectedId() <= 1 || folderOf (f) == cat.getText()) files.add (f);
        files.sort(); list.updateContent(); list.repaint();
    }
    int getNumRows() override { return files.size(); }
    void paintListBoxItem (int row, juce::Graphics& g, int w, int h, bool) override
    {
        if (row >= files.size()) return;
        if (files[row].getFullPathName() == player.path) g.fillAll (juce::Colour (0xff1746d0));
        g.setColour (juce::Colours::white); g.drawText (files[row].getFileNameWithoutExtension(), 8, 0, w - 12, h, juce::Justification::centredLeft);
    }
    void listBoxItemClicked (int row, const juce::MouseEvent&) override { if (row < files.size()) player.load (files[row]); list.repaint(); }
    bool isInterestedInFileDrag (const juce::StringArray&) override { return true; }
    void filesDropped (const juce::StringArray& s, int, int) override { for (auto& p : s) import (juce::File (p)); open(); }
    void paint (juce::Graphics& g) override { g.fillAll (juce::Colour (0xfa06122b)); g.setColour (juce::Colours::lightblue); g.drawText ("Drag files or folders here", 8, getHeight() - 24, getWidth() - 16, 22, juce::Justification::centred); }
    void resized() override
    {
        const int w = getWidth() / 4;
        addFiles.setBounds (4, 4, w - 8, 26); addFolder.setBounds (w + 4, 4, w - 8, 26); none.setBounds (2 * w + 4, 4, w - 8, 26); close.setBounds (3 * w + 4, 4, w - 8, 26);
        shotName.setBounds (4, 34, w, 24); shot.setBounds (w, 34, w, 24); synthName.setBounds (2 * w, 34, w, 24); synthVol.setBounds (3 * w, 34, w - 4, 24);
        cat.setBounds (4, 62, getWidth() - 8, 26); list.setBounds (4, 92, getWidth() - 8, getHeight() - 118);
    }
};
