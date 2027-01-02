// The player's own copies of the saves: <the player's folder>/saves_backup/<number>, each the saves' folder whole (1 the
// first made). Putting one back moves the saves that were there to a new copy: nothing of the player's is ever deleted.
// Tested in tests/saves_backup_test.cpp.
#pragma once

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace saves_backup {
namespace fs = std::filesystem;

// Copies a folder to a new name and compares it file by file; under another name until it is whole, so that a copy cut
// short never looks like the saves. False: nothing is left of it.
inline bool copy_checked(const fs::path& from, const fs::path& to) {
    fs::path partial = to;
    partial += ".copying";
    std::error_code error, ignored;
    fs::remove_all(partial, ignored);
    fs::create_directories(to.parent_path(), ignored);
    fs::copy(from, partial, fs::copy_options::recursive, error);
    bool same = !error;
    for (fs::recursive_directory_iterator it(from, error), end; same && !error && it != end; it.increment(error)) {
        if (!it->is_regular_file(error)) continue;
        const fs::path copy = partial / fs::relative(it->path(), from, error);
        {
            std::ifstream a(it->path(), std::ios::binary), b(copy, std::ios::binary);
            same = a && b && std::equal(std::istreambuf_iterator<char>(a), std::istreambuf_iterator<char>(), std::istreambuf_iterator<char>(b), std::istreambuf_iterator<char>());
        }
        fs::last_write_time(copy, fs::last_write_time(it->path(), ignored), ignored);   // (the game shows a save's date)
    }
    if (same && !error) fs::rename(partial, to, error);
    if (same && !error) return true;
    fs::remove_all(partial, ignored);
    return false;
}

struct Backup {
    int number = 0;
    fs::file_time_type newest = fs::file_time_type::min();   // its last written file; min() without any
};

inline fs::file_time_type newest_file(const fs::path& folder) {
    std::error_code error;
    fs::file_time_type newest = fs::file_time_type::min();
    for (fs::recursive_directory_iterator it(folder, error), end; !error && it != end; it.increment(error)) {
        if (it->is_regular_file(error)) newest = std::max(newest, it->last_write_time(error));
    }
    return newest;
}

inline fs::path folder_of(const fs::path& data, int number) { return data / "saves_backup" / std::to_string(number); }

// The numbered folders, the last first; an empty one too, which is no copy (list) but has its number taken.
inline std::vector<int> numbers(const fs::path& data) {
    std::vector<int> found;
    std::error_code error;
    for (fs::directory_iterator it(data / "saves_backup", error), end; !error && it != end; it.increment(error)) {
        const std::string name = it->path().filename().u8string();
        if (!name.empty() && name.size() <= 6 && name.find_first_not_of("0123456789") == std::string::npos) found.push_back(std::atoi(name.c_str()));
    }
    std::sort(found.rbegin(), found.rend());
    return found;
}

// The copies made, the last first.
inline std::vector<Backup> list(const fs::path& data) {
    std::vector<Backup> backups;
    for (const int number : numbers(data)) {
        const Backup backup = {number, newest_file(folder_of(data, number))};
        if (backup.newest != fs::file_time_type::min()) backups.push_back(backup);
    }
    return backups;
}

inline int next_number(const fs::path& data) {
    const std::vector<int> taken = numbers(data);
    return taken.empty() ? 1 : taken.front() + 1;
}

// The number of the copy made of `saves`; 0: none there, or it failed.
inline int make(const fs::path& data, const fs::path& saves) {
    const int number = next_number(data);
    return newest_file(saves) != fs::file_time_type::min() && copy_checked(saves, folder_of(data, number)) ? number : 0;
}

// Copy `number` becomes `saves`; what was there becomes a new copy. False: `saves` is as it was.
inline bool restore(const fs::path& data, const fs::path& saves, int number) {
    fs::path ready = saves;
    ready += ".restored";
    std::error_code error, ignored;
    fs::remove_all(ready, ignored);
    if (!copy_checked(folder_of(data, number), ready)) return false;
    const fs::path kept = folder_of(data, next_number(data));
    const bool had = newest_file(saves) != fs::file_time_type::min();
    if (had) fs::rename(saves, kept, error);
    else fs::remove_all(saves, error);   // (an empty folder)
    if (!error) {
        fs::rename(ready, saves, error);
        if (!error) return true;
        if (had) fs::rename(kept, saves, ignored);
    }
    fs::remove_all(ready, ignored);
    return false;
}

}  // namespace saves_backup
