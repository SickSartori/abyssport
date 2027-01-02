// The user's name in the logs (src/core/user_names.h, src/launcher/crash_report.h): stars in its place, every other byte as it
// was, and a crash found at the launcher's next start still gets its report.
#include <cstdio>
#include "crash_report.h"
namespace fs = std::filesystem;

static int failed;
#define CHECK(x) do { if (!(x)) { failed = 1; std::printf("%s:%d: %s\n", __FILE__, __LINE__, #x); } } while (0)

static void write(const fs::path& path, const std::string& text) { std::ofstream(path, std::ios::binary) << text; }
static std::string read(const fs::path& path) { std::string text; crash_report::read_file(path, text); return text; }

int main() {
    const fs::path folder = "user_names_test";
    fs::remove_all(folder);
    fs::create_directories(folder);
    const fs::path log = folder / "abyss.log", dump = folder / "abyss-crash.dmp";
    // a name with a space, one that ends its line, either slash, accents, Wine; what is no name stays, and a 0 stops nothing
    const std::string before = std::string("in C:\\Users\\Mario Rossi\\Documents\nto C:\\Users\\Mario\r\nopen c:/users/Zo\xC3\xAB/a.bin (fd 0x3)\n") + '\0' +
                               "Z:\\home\\deck\\x D:\\Games\\Users guide\\a app0:home.bin\n== crash: access violation\n  fn_811e1016\n/home/";
    const std::string after = std::string("in C:\\Users\\***********\\Documents\nto C:\\Users\\*****\r\nopen c:/users/****/a.bin (fd 0x3)\n") + '\0' +
                              "Z:\\home\\****\\x D:\\Games\\Users guide\\a app0:home.bin\n== crash: access violation\n  fn_811e1016\n/home/";
    write(log, before);
    write(dump, "dump");
    const auto hour_ago = fs::file_time_type::clock::now() - std::chrono::hours(1);
    fs::last_write_time(log, hour_ago);
    fs::last_write_time(dump, hour_ago);
    const auto date = fs::last_write_time(log);
    crash_report::hide_user_names_in(log);
    CHECK(read(log) == after);
    CHECK(fs::last_write_time(log) == date);
    std::string summary;
    CHECK(crash_report::make(folder, summary));
    CHECK(summary == "== crash: access violation\n  fn_811e1016\n");
    const std::string zip = read(crash_report::path_in(folder));
    CHECK(zip.find(after) != std::string::npos && zip.find("Mario") == std::string::npos);
    crash_report::hide_user_names_in(folder / "none.log");
    CHECK(!fs::exists(folder / "none.log"));
    fs::remove_all(folder);
    if (!failed) std::puts("ok");
    return failed;
}
