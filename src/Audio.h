#pragma once

#include "raylib.h"
#include <array>
#include <string>

enum class SoundEffect { Sword, Spear, Pistol, Shotgun, Reload, Dash, Hurt, Impact,
    Pickup, Heal, Door, Interact, LevelUp, Victory, Defeat, Menu, Count };

class Audio
{
public:
    static void initialize(const std::string& appDirectory);
    static void shutdown();
    static void play(SoundEffect effect);
    static void stopAll();
    static void setVolume(float value);
    static float getVolume() { return volume; }
    static void toggleMuted();
    static bool isMuted() { return muted; }
    static bool isReady() { return ready; }

private:
    static constexpr std::size_t count = static_cast<std::size_t>(SoundEffect::Count);
    static std::array<Sound,count> sounds;
    static bool ready;
    static bool ownsDevice;
    static bool muted;
    static float volume;
    static void applyVolume();
};
