// launcher_music.h: damaged files are refused; with ABYSS_GAMEDATA=<a copy's gamedata.bin> the theme is found and decoded,
// past its end too.
#include "../src/launcher/launcher_music.h"

#include <cstdlib>

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("failed: %s (line %d)\n", #x, __LINE__); ++failures; } } while (0)

int main() {
    LauncherMusic music;
    CHECK(LauncherMusic::read("no_such_file.bin").empty());
    CHECK(!music.load({}));
    std::vector<unsigned char> riff(200);
    std::memcpy(riff.data(), "RIFF", 4);
    CHECK(!music.load(riff));
    std::memcpy(&riff[12], "fmt \xff\xff\xff\xff", 8);
    CHECK(!music.load(riff));
    if (const char* gamedata = std::getenv("ABYSS_GAMEDATA")) {
        std::vector<unsigned char> theme = LauncherMusic::read(gamedata);
        CHECK(!theme.empty());
        CHECK(music.load(theme));
        const size_t samples = static_cast<size_t>(music.info_.framesInSuperframe) * music.info_.frameSamples * music.info_.channels;
        int loudest = 0;
        size_t pieces = theme.size() / music.info_.superframeSize + 10;   // (round to the start again)
        for (size_t i = 0; i < pieces; ++i) {
            const std::vector<short>& pcm = music.next();
            CHECK(pcm.size() == samples);
            if (pcm.size() != samples) break;
            for (const short s : pcm) loudest = std::max(loudest, std::abs(static_cast<int>(s)));
        }
        CHECK(loudest > 3000);
        music.stop();
        theme.resize(theme.size() / 2);   // cut short: what is there plays
        CHECK(music.load(theme));
        CHECK(music.next().size() == samples);
        music.stop();
        std::printf("theme checked: %d Hz, %zu pieces, loudest %d\n", music.info_.samplingRate, pieces, loudest);
    }
    return failures != 0;
}
