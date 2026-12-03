#include "Audio.h"
#include "Combat.h"
#include "Player.h"
#include "Room.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

// Backend deterministico: os sons continuam tocando ate StopSound, sem hardware.
// Isso reproduz a cauda longa que anteriormente suprimia o ataque seguinte.
struct rAudioBuffer
{
    bool playing = false;
    float volume = 1, pitch = 1;
    int plays = 0, aliases = 0;
    rAudioBuffer* source = nullptr;
};
static bool device = false;
static std::vector<rAudioBuffer*> buffers;
void InitAudioDevice() { device = true; }
void CloseAudioDevice() { assert(buffers.empty()); device = false; }
bool IsAudioDeviceReady() { return device; }
Sound LoadSound(const char*)
{
    Sound sound{};
    sound.stream.buffer = new rAudioBuffer;
    buffers.push_back(sound.stream.buffer);
    return sound;
}
Sound LoadSoundAlias(Sound source)
{
    Sound alias = LoadSound(nullptr);
    alias.stream.buffer->source = source.stream.buffer;
    ++source.stream.buffer->aliases;
    return alias;
}
bool IsSoundValid(Sound sound) { return sound.stream.buffer != nullptr; }
bool IsSoundPlaying(Sound sound) { return sound.stream.buffer->playing; }
void PlaySound(Sound sound) { sound.stream.buffer->playing = true; ++sound.stream.buffer->plays; }
void StopSound(Sound sound) { sound.stream.buffer->playing = false; }
void SetSoundVolume(Sound sound, float value) { sound.stream.buffer->volume = value; }
void SetSoundPitch(Sound sound, float value) { sound.stream.buffer->pitch = value; }
void UnloadSound(Sound sound)
{
    auto* buffer = sound.stream.buffer;
    assert(buffer->aliases == 0);
    if (buffer->source) --buffer->source->aliases;
    const auto found = std::find(buffers.begin(),buffers.end(),buffer);
    assert(found != buffers.end());
    buffers.erase(found);
    delete buffer;
}
void UnloadSoundAlias(Sound sound) { assert(sound.stream.buffer->source); UnloadSound(sound); }

int main()
{
    Audio::initialize("");
    assert(Audio::isReady());
    Room room(5000,5000);
    room.setObstacles({});
    Player player({300,300});
    for (WeaponType weapon : {WeaponType::Sword,WeaponType::Spear,WeaponType::Pistol,WeaponType::Shotgun})
    {
        Audio::stopAll();
        Combat combat;
        combat.replaceWeapon(weapon);
        const auto playing = [] {
            return std::count_if(buffers.begin(),buffers.end(),[](auto* buffer) { return buffer->playing; });
        };
        combat.update(0,true,player,room);
        assert(playing() == 1);
        combat.update(0,true,player,room); // Clique dentro do cooldown nao e ataque.
        assert(playing() == 1);
        for (int attack=2; attack<=4; ++attack)
        {
            combat.update(weaponConfig(weapon).interval,true,player,room);
            assert(playing() == attack); // Regressao: antes permanecia em 1.
        }
        combat.update(weaponConfig(weapon).interval,true,player,room);
        assert(playing() == 4); // Limite de vozes sem descartar o quinto ataque.
        int plays = 0;
        for (auto* buffer : buffers) if (buffer->playing) plays += buffer->plays;
        assert(plays == 5);
        Audio::setVolume(.4f);
        for (auto* buffer : buffers)
            if (buffer->source)
            {
                assert(std::abs(buffer->volume-buffer->source->volume)<.0001f);
                assert(buffer->pitch == buffer->source->pitch);
            }
        Audio::toggleMuted();
        assert(playing() == 0);
        combat.update(weaponConfig(weapon).interval,true,player,room);
        assert(playing() == 0);
        Audio::toggleMuted();
    }
    Audio::stopAll();
    Audio::play(SoundEffect::Impact);
    Audio::play(SoundEffect::Impact);
    for (auto* buffer : buffers) if (buffer->playing) assert(buffer->plays == 1);
    Audio::shutdown();
    Audio::shutdown();
    assert(buffers.empty() && !device);
    Audio::initialize("");
    assert(buffers.size() == 28);
    Audio::shutdown();
    std::cout << "OK: ataques aceitos sobrepostos nas quatro armas, cooldown, limite de vozes, volume/mudo e liberacao.\n";
}
