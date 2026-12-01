#include "MusicPlayer.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>
#include <stdexcept>

namespace {
    int resourceForTrack(MusicTrack track) {
        switch (track) {
            case MusicTrack::Classic: return 101;
            case MusicTrack::Custom: return 102;
            case MusicTrack::Upbeat: return 104;
        }
        throw std::invalid_argument("Unknown music track.");
    }
}

MusicPlayer::~MusicPlayer() {
    stop();
}

bool MusicPlayer::isAvailable(MusicTrack track) {
    const int id = resourceForTrack(track);
    return FindResourceW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(id), L"WAVE") != nullptr;
}

void MusicPlayer::playLoop() {
    if (playing_) return; // Do not restart the track every frame.

    const int id = resourceForTrack(track_);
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
