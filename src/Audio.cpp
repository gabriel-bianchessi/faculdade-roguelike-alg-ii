#include "Audio.h"

#include <algorithm>

namespace
{
    struct EffectFile { const char* path; float gain; float pitch; };
    constexpr EffectFile files[] = {
        {"rpg/knifeSlice.ogg",0.7f,1}, {"rpg/knifeSlice2.ogg",0.65f,0.9f},
        {"digital/laser1.ogg",0.3f,0.8f}, {"digital/laser5.ogg",0.35f,0.6f},
        {"rpg/metalLatch.ogg",0.5f,1}, {"digital/phaseJump1.ogg",0.3f,1.1f},
        {"digital/lowDown.ogg",0.5f,0.85f}, {"rpg/chop.ogg",0.3f,1},
        {"rpg/handleCoins.ogg",0.55f,1}, {"digital/highUp.ogg",0.4f,1},
        {"rpg/doorOpen_1.ogg",0.4f,1}, {"rpg/metalClick.ogg",0.5f,1},
        {"digital/phaseJump3.ogg",0.4f,1}, {"interface/confirmation_004.ogg",0.65f,1},
        {"interface/error_004.ogg",0.55f,0.8f}, {"interface/click_001.ogg",0.35f,1}
    };
    static_assert(std::size(files) == static_cast<std::size_t>(SoundEffect::Count));
}

std::array<Sound,Audio::count> Audio::sounds{};
std::array<std::array<Sound,3>,4> Audio::attackAliases{};
bool Audio::ready = false;
bool Audio::ownsDevice = false;
bool Audio::muted = false;
float Audio::volume = 0.6f;

void Audio::initialize(const std::string& appDirectory)
{
    if (ready) return;
    ownsDevice = !IsAudioDeviceReady();
    if (ownsDevice) InitAudioDevice();
    ready = IsAudioDeviceReady();
    if (!ready) { ownsDevice = false; return; }
    for (std::size_t i=0; i<count; ++i)
    {
        const std::string resource = std::string("resources/audio/")+files[i].path;
        const std::string paths[] = {resource,appDirectory+resource,appDirectory+"../"+resource,
            appDirectory+"../../"+resource};
        for (const std::string& path : paths)
            if (FileExists(path.c_str()))
            {
                sounds[i] = LoadSound(path.c_str());
                break;
            }
        if (IsSoundValid(sounds[i]))
        {
            SetSoundPitch(sounds[i],files[i].pitch);
            if (i < attackAliases.size())
                for (Sound& alias : attackAliases[i])
                {
                    alias = LoadSoundAlias(sounds[i]);
                    if (IsSoundValid(alias)) SetSoundPitch(alias,files[i].pitch);
                }
        }
        else TraceLog(LOG_WARNING,"Efeito sonoro nao carregado: %s",resource.c_str());
    }
    applyVolume();
}

void Audio::play(SoundEffect effect)
{
    if (!ready || muted || volume <= 0) return;
    const auto index = static_cast<std::size_t>(effect);
    if (index >= count || !IsSoundValid(sounds[index])) return;
    if (IsSoundPlaying(sounds[index]))
    {
        // Cada ataque aceito tem som, mesmo enquanto a cauda do anterior toca.
        if (index < attackAliases.size())
        {
            for (Sound alias : attackAliases[index])
                if (IsSoundValid(alias) && !IsSoundPlaying(alias))
                {
                    PlaySound(alias);
                    return;
                }
            // Se todas as vozes estiverem ocupadas, reinicia a principal.
        }
        else return; // Mantem a deduplicacao de impactos e outros efeitos.
    }
    PlaySound(sounds[index]);
}

void Audio::stopAll()
{
    if (!ready) return;
    for (Sound sound : sounds) if (IsSoundValid(sound)) StopSound(sound);
    for (const auto& aliases : attackAliases)
        for (Sound alias : aliases) if (IsSoundValid(alias)) StopSound(alias);
}

void Audio::applyVolume()
{
    if (!ready) return;
    for (std::size_t i=0; i<count; ++i)
        if (IsSoundValid(sounds[i])) SetSoundVolume(sounds[i],muted ? 0 : volume*files[i].gain);
    for (std::size_t i=0; i<attackAliases.size(); ++i)
        for (Sound alias : attackAliases[i])
            if (IsSoundValid(alias)) SetSoundVolume(alias,muted ? 0 : volume*files[i].gain);
}

void Audio::setVolume(float value)
{
    volume = std::clamp(value,0.0f,1.0f);
    applyVolume();
}

void Audio::toggleMuted()
{
    muted = !muted;
    if (muted) stopAll();
    applyVolume();
}

void Audio::shutdown()
{
    if (ready)
    {
        // Os aliases compartilham amostras; devem ser liberados antes dos originais.
        for (auto& aliases : attackAliases)
            for (Sound& alias : aliases)
            {
                if (IsSoundValid(alias)) UnloadSoundAlias(alias);
                alias = {};
            }
        for (Sound& sound : sounds)
        {
            if (IsSoundValid(sound)) UnloadSound(sound);
            sound = {};
        }
    }
    if (ownsDevice) CloseAudioDevice();
    ready = false;
    ownsDevice = false;
}
