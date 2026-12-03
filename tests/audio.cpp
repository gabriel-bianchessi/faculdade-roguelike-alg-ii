#include "Audio.h"
#include "Game.h"
#include <cassert>
#include <cmath>
#include <filesystem>
#include <iostream>

int main()
{
    int files=0;
    for (const auto& entry:std::filesystem::recursive_directory_iterator("resources/audio"))
    {
        if (entry.path().extension()!=".ogg") continue;
        Wave wave=LoadWave(entry.path().c_str());
        assert(IsWaveValid(wave) && wave.frameCount>0 && wave.sampleRate>=22050);
        const float seconds=static_cast<float>(wave.frameCount)/wave.sampleRate;
        assert(seconds>0.01f && seconds<5);
        float* samples=LoadWaveSamples(wave);
        assert(samples);
        float peak=0;
        for (unsigned int i=0;i<wave.frameCount*wave.channels;++i)
        {
            assert(std::isfinite(samples[i]));
            peak=std::max(peak,std::abs(samples[i]));
        }
        assert(peak>0.01f); // O arquivo contem sinal sonoro, nao apenas silencio.
        UnloadWaveSamples(samples);
        UnloadWave(wave);
        ++files;
    }
    assert(files==static_cast<int>(SoundEffect::Count));
    assert(!Audio::isReady());
    Audio::play(SoundEffect::Sword); // Sem dispositivo, permanece um no-op.
    Audio::setVolume(2);
    assert(Audio::getVolume()==1);
    Audio::setVolume(-2);
    assert(Audio::getVolume()==0);
    Audio::setVolume(.6f);
    Game game;
    game.input.mute=true;
    game.update(0);
    assert(Audio::isMuted() && !game.input.mute);
    game.update(0);
    assert(Audio::isMuted());
    game.input.volumeUp=true;
    game.update(0);
    assert(std::abs(Audio::getVolume()-.7f)<.001f && Audio::isMuted());
    game.input.mute=true;
    game.input.volumeDown=true;
    game.update(0);
    assert(!Audio::isMuted() && std::abs(Audio::getVolume()-.6f)<.001f);
    game.startNewGame();
    assert(std::abs(Audio::getVolume()-.6f)<.001f);
    game.autonomous=true;
    game.input.mute=true;
    game.update(0);
    assert(Audio::isMuted()); // Entrada de audio nao e substituida pelo agente.
    Audio::toggleMuted();
    Audio::stopAll();
    Audio::shutdown();
    Audio::shutdown();
    assert(!Audio::isReady());
    std::cout<<"OK: 16 efeitos validos/com sinal, volume/mudo, reinicio e modo sem dispositivo.\n";
}
