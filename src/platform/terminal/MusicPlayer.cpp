#include "MusicPlayer.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#include <stdexcept>

MusicPlayer::~MusicPlayer() {
    stop();
}

bool MusicPlayer::isAvailable(MusicTrack track) {
    const int id = track == MusicTrack::Classic ? 101 : 102;
    return FindResourceW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(id), L"WAVE") != nullptr;
}

void MusicPlayer::playLoop() {
    if (playing_) return; // Do not restart the track every frame.

    // Theme is resource 101; upbeat song is resource 102.
    const int id = track_ == MusicTrack::Classic ? 101 : 102;
    if (!PlaySoundW(MAKEINTRESOURCEW(id), GetModuleHandleW(nullptr),
                    SND_RESOURCE | SND_ASYNC | SND_LOOP | SND_NODEFAULT)) {
        throw std::runtime_error("Could not play the embedded soundtrack.");
    }
    playing_ = true;
}

void MusicPlayer::playGameOver() {
    // Replace the looping song with a one-shot effect, without blocking play.
    stop();
    if (!PlaySoundW(MAKEINTRESOURCEW(103), GetModuleHandleW(nullptr),
                    SND_RESOURCE | SND_ASYNC | SND_NODEFAULT)) {
        throw std::runtime_error("Could not play the embedded game-over sound.");
    }
    playing_ = true; // Quit/destruction can stop an unfinished effect.
}

void MusicPlayer::stop() {
    if (!playing_) return;
    PlaySoundW(nullptr, nullptr, 0);
    playing_ = false;
}
