#include <iostream>
#include <string>
#include <memory>

// Target Interface
class MediaPlayer {
public:
    virtual ~MediaPlayer() = default;
    virtual void play(const std::string& filename) = 0;
};

// Adaptee
class LegacyAudioPlayer {
public:
    void playWavFile(const std::string& filePath, int sampleRate) {
        std::cout << "Playing WAV file: " << filePath 
                  << " at " << sampleRate << "Hz via Legacy Audio Engine.\n";
    }
};

// Adapter
class AudioAdapter : public MediaPlayer {
private:
    std::unique_ptr<LegacyAudioPlayer> legacyPlayer;

public:
    AudioAdapter() : legacyPlayer(std::make_unique<LegacyAudioPlayer>()) {}

    void play(const std::string& filename) override {
        // Translate the modern interface call into the legacy interface call
        std::cout << "[Adapter] Converting request for '" << filename << "'...\n";
        legacyPlayer->playWavFile(filename, 44100);
    }
};

// Client Code
void startPlayback(MediaPlayer& player, const std::string& file) {
    player.play(file);
}

int main() {
    std::unique_ptr<MediaPlayer> player = std::make_unique<AudioAdapter>();
    startPlayback(*player, "soundtrack.wav");

    return 0;
}
