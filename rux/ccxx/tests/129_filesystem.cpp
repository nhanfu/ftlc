// <filesystem> over a scratch tree, namespace aliases, istreambuf_iterator and map::try_emplace.
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <system_error>
#include <vector>

namespace fs = std::filesystem;

namespace app {
struct Entry {
    int size;
};
inline std::string slurp(const fs::path &path) {
    std::ifstream file(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}
inline void save(const fs::path &path, const std::string &text) {
    std::error_code error;
    if (fs::is_regular_file(path, error) && slurp(path) == text)
        return;
    fs::path tmp = path.string() + ".tmp";
    std::ofstream(tmp, std::ios::binary) << text;
    fs::rename(tmp, path, error);
    if (error)
        printf("cannot write %s\n", path.string().c_str());
}
inline int count() {
    std::vector<Entry> entries;
    entries.push_back(Entry{1});
    return (int)entries.size();
}
}

int main() {
    fs::path root = "ccxx-fs-test.d";
    fs::create_directories(root / "a" / "b");
    app::save(root / "a" / "b" / "deep.txt", "deep\n");
    app::save(root / "a" / "top.txt", "top file\n");
    app::save(root / "a-b.txt", "dash\n");
    app::save(root / "a-b.txt", "dash\n");

    std::vector<fs::path> files;
    for (const auto &entry : fs::recursive_directory_iterator(root))
        if (entry.is_regular_file())
            files.push_back(entry.path().lexically_relative(root));
    std::sort(files.begin(), files.end());
    for (const fs::path &file : files)
        printf("%s %s [%s]\n", file.string().c_str(), file.filename().string().c_str(),
               file.parent_path().string().c_str());
    printf("%s", app::slurp(root / "a/b/deep.txt").c_str());

    std::error_code error;
    int seen = 0;
    for (auto it = fs::recursive_directory_iterator(root, error);
         !error && it != fs::recursive_directory_iterator(); it.increment(error))
        if (it->is_regular_file(error))
            seen++;
    printf("%d %d %d\n", seen, fs::is_directory(root), app::count());
    auto missing = fs::recursive_directory_iterator(root / "nothing", error);
    printf("%d %d\n", static_cast<bool>(error), missing == fs::recursive_directory_iterator());

    std::map<std::string, std::string> codes;
    if (auto [at, fresh] = codes.try_emplace("key"); fresh)
        at->second = "first";
    auto [at, fresh] = codes.try_emplace("key", "second");
    printf("%d %s\n", fresh, at->second.c_str());

    remove((root / "a" / "b" / "deep.txt").c_str());
    remove((root / "a" / "b").c_str());
    remove((root / "a" / "top.txt").c_str());
    remove((root / "a").c_str());
    remove((root / "a-b.txt").c_str());
    remove(root.c_str());
    printf("%d\n", fs::exists(root));
    return 0;
}
