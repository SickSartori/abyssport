// The player's copies of the saves (src/launcher/saves_backup.h): made, put back, and a copy that fails leaves the saves alone.
#include <cstdio>
#include "saves_backup.h"
namespace fs = std::filesystem;

static int failed;
#define CHECK(x) do { if (!(x)) { failed = 1; std::printf("%s:%d: %s\n", __FILE__, __LINE__, #x); } } while (0)

static void write(const fs::path& path, const std::string& text) { fs::create_directories(path.parent_path()); std::ofstream(path, std::ios::binary) << text; }
static std::string read(const fs::path& path) { std::ifstream in(path, std::ios::binary); return std::string(std::istreambuf_iterator<char>(in), {}); }

int main() {
    const fs::path data = "saves_backup_test", saves = data / "saves";
    fs::remove_all(data);
    CHECK(saves_backup::make(data, saves) == 0 && saves_backup::list(data).empty());   // no saves, no copy
    write(saves / "SAVE0" / "data.bin", "first");
    write(saves / "SAVE0" / "sce_sys" / "param.sfo", "sfo");
    const auto old = fs::file_time_type::clock::now() - std::chrono::hours(30);
    fs::last_write_time(saves / "SAVE0" / "data.bin", old);
    const auto date = fs::last_write_time(saves / "SAVE0" / "data.bin");
    CHECK(saves_backup::make(data, saves) == 1);
    CHECK(read(data / "saves_backup" / "1" / "SAVE0" / "sce_sys" / "param.sfo") == "sfo");
    CHECK(fs::last_write_time(data / "saves_backup" / "1" / "SAVE0" / "data.bin") == date);
    write(saves / "SAVE0" / "data.bin", "second");
    write(saves / "SAVE1" / "data.bin", "new");
    // put back: the first one whole, the later ones in a copy of their own
    CHECK(saves_backup::restore(data, saves, 1));
    CHECK(read(saves / "SAVE0" / "data.bin") == "first" && !fs::exists(saves / "SAVE1"));
    CHECK(read(data / "saves_backup" / "2" / "SAVE0" / "data.bin") == "second" && read(data / "saves_backup" / "2" / "SAVE1" / "data.bin") == "new");
    CHECK(saves_backup::list(data).size() == 2 && saves_backup::list(data)[0].number == 2);
    // a copy that is not there, and a save some program holds open: the saves stay as they are
    CHECK(!saves_backup::restore(data, saves, 9) && read(saves / "SAVE0" / "data.bin") == "first");
#ifdef _WIN32
    {
        std::ifstream held(saves / "SAVE0" / "data.bin", std::ios::binary);
        if (!saves_backup::restore(data, saves, 2)) CHECK(read(saves / "SAVE0" / "data.bin") == "first" && !fs::exists(data / "saves.restored") && !fs::exists(data / "saves_backup" / "3"));
    }
#endif
    // over no saves at all, and beside folders that are not copies
    fs::remove_all(saves);
    fs::create_directories(data / "saves_backup" / "mine");
    fs::create_directories(data / "saves_backup" / "7");
    CHECK(saves_backup::restore(data, saves, 2) && read(saves / "SAVE1" / "data.bin") == "new");
    CHECK(saves_backup::make(data, saves) > 0 && read(data / "saves_backup" / "2" / "SAVE1" / "data.bin") == "new");
    fs::remove_all(data);
    return failed;
}
