#pragma once

// The launcher's music: the theme of the game's own menu, read from the player's copy (gamedata.bin). Nothing of it is in
// the package, so there is none until the game is ready.

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <vector>

#include "third_party/libatrac9/libatrac9.h"

class LauncherMusic {
public:
    ~LauncherMusic() { close(); }

    // Every frame: fades towards `target` (0..1), the sound device open only while there is something to hear.
    void update(const std::filesystem::path& gamedata, float target) {
        const Uint64 now = SDL_GetTicks();
        const float dt = std::min(static_cast<float>(now - last_) / 1000.0f, 0.1f);
        last_ = now;
        if (!stream_) {
            if (target <= 0 || gamedata == failed_) return;
            if (!open(gamedata)) {
                failed_ = gamedata;
                stop();
                return;
            }
        }
        const float before = level_;
        level_ += std::clamp(target - level_, -dt * 2, dt * 0.7f);
        if (level_ != before) SDL_SetAudioStreamGain(stream_, level_);
        if (level_ <= 0 && target <= 0) SDL_PauseAudioStreamDevice(stream_);
        else if (SDL_AudioStreamDevicePaused(stream_)) SDL_ResumeAudioStreamDevice(stream_);
    }

    // Fades out at once and gives the sound device back (before the game starts, and at the end).
    void close() {
        for (int i = 9; stream_ && level_ > 0 && i >= 0; --i) {
            SDL_SetAudioStreamGain(stream_, level_ * static_cast<float>(i) / 10);
            SDL_Delay(20);
        }
        stop();
    }

    // The track in an HG2 archive: its index has {name's checksum, size, place} from +0x24 on, as many as +0x20 says.
    static std::vector<unsigned char> read(const std::filesystem::path& gamedata, unsigned name = 0xf697e029) {   // game/audio/music/wavs/05_frontend_main.xvag
        std::vector<unsigned char> track;
        FILE* file = _wfopen(gamedata.c_str(), L"rb");
        if (!file) return track;
        unsigned char head[0x30] = {};
        if (std::fread(head, 1, sizeof(head), file) == sizeof(head) && !std::memcmp(head, "HG2", 4)) {
            std::vector<unsigned char> index(static_cast<size_t>(std::min(u32(head + 0x20), 1u << 20)) * 12);
            _fseeki64(file, u32(head + 0x24), SEEK_SET);
            index.resize(std::fread(index.data(), 1, index.size(), file) / 12 * 12);
            for (size_t at = 0; at < index.size(); at += 12) {
                if (u32(&index[at]) != name || u32(&index[at + 4]) > 32u << 20) continue;
                track.resize(u32(&index[at + 4]));
                _fseeki64(file, u32(&index[at + 8]), SEEK_SET);
                track.resize(std::fread(track.data(), 1, track.size(), file));
                break;
            }
        }
        std::fclose(file);
        return track;
    }

    // Takes a RIFF file of ATRAC9 sound; false: it is something else.
    bool load(std::vector<unsigned char> track) {
        track_ = std::move(track);
        begin_ = end_ = 0;
        unsigned char config[4] = {};
        if (track_.size() < 12 || std::memcmp(track_.data(), "RIFF", 4)) return false;
        for (size_t at = 12; at + 8 <= track_.size();) {
            const size_t size = u32(&track_[at + 4]), body = at + 8;
            if (!std::memcmp(&track_[at], "fmt ", 4) && size >= 48 && body + 48 <= track_.size()) std::memcpy(config, &track_[body + 44], 4);
            if (!std::memcmp(&track_[at], "data", 4)) {
                begin_ = body;
                end_ = std::min(track_.size(), body + size);
                break;
            }
            at = body + size + (size & 1);
        }
        if (config[0] != 0xfe || !(decoder_ = Atrac9GetHandle()) || Atrac9InitDecoder(decoder_, config) || Atrac9GetCodecInfo(decoder_, &info_)) return false;
        at_ = begin_;
        return info_.superframeSize > 0 && begin_ + info_.superframeSize <= end_;
    }

    // The next piece, from the start again after the last; empty: it does not decode.
    const std::vector<short>& next() {
        if (at_ + info_.superframeSize > end_) at_ = begin_;
        pcm_.resize(static_cast<size_t>(info_.framesInSuperframe) * info_.frameSamples * info_.channels);
        int from = 0, used = 0;
        for (int i = 0; i < info_.framesInSuperframe; ++i, from += used) {
            if (from >= info_.superframeSize || Atrac9Decode(decoder_, &track_[at_ + from], &pcm_[static_cast<size_t>(i) * info_.frameSamples * info_.channels], &used)) {
                pcm_.clear();
                break;
            }
        }
        at_ += info_.superframeSize;
        return pcm_;
    }

    void stop() {
        if (stream_) {
            SDL_DestroyAudioStream(stream_);
            SDL_QuitSubSystem(SDL_INIT_AUDIO);
        }
        stream_ = nullptr;
        if (decoder_) Atrac9ReleaseHandle(decoder_);
        decoder_ = nullptr;
        level_ = 0;
    }

    Atrac9CodecInfo info_ = {};

private:
    static unsigned u32(const unsigned char* p) { return p[0] | p[1] << 8 | p[2] << 16 | static_cast<unsigned>(p[3]) << 24; }

    bool open(const std::filesystem::path& gamedata) {
        if (!load(read(gamedata)) || !SDL_InitSubSystem(SDL_INIT_AUDIO)) return false;
        const SDL_AudioSpec spec = {SDL_AUDIO_S16LE, info_.channels, info_.samplingRate};
        stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, [](void* self, SDL_AudioStream* stream, int needed, int) {
            while (needed > 0) {
                const std::vector<short>& pcm = static_cast<LauncherMusic*>(self)->next();
                if (pcm.empty()) return;
                const int bytes = static_cast<int>(pcm.size() * sizeof(short));
                SDL_PutAudioStreamData(stream, pcm.data(), bytes);
                needed -= bytes;
            }
        }, this);
        if (!stream_) SDL_QuitSubSystem(SDL_INIT_AUDIO);
        else SDL_SetAudioStreamGain(stream_, 0);
        return stream_ != nullptr;
    }

    std::vector<unsigned char> track_;
    std::vector<short> pcm_;
    size_t begin_ = 0, end_ = 0, at_ = 0;
    void* decoder_ = nullptr;
    SDL_AudioStream* stream_ = nullptr;
    std::filesystem::path failed_;
    float level_ = 0;
    Uint64 last_ = 0;
};
