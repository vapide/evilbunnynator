#include "paths.hpp"

#include <windows.h>

#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

fs::path executable_directory;

fs::path executable_directory;
static std::vector<fs::path> roots;

void set_executable_dir(const char* argv0) {
  wchar_t buffer[MAX_PATH];

  DWORD length = GetModuleFileNameW(nullptr, buffer, MAX_PATH);

  if (length > 0) {
    fs::path exe_path(buffer);
    executable_directory = exe_path.parent_path();
  } else if (argv0 != nullptr) {
    fs::path exe_path(argv0);

    if (exe_path.has_parent_path()) {
      executable_directory = fs::absolute(exe_path).parent_path();
    } else {
      executable_directory = fs::current_path();
    }
  } else {
    executable_directory = fs::current_path();
  }

  rebuild_roots();
}

void rebuild_roots() {
  roots.clear();

  // return iterator to the matching element. if not found->roots.end();
  auto add = [](const fs::path& p) {
    if (std::find(roots.begin(), roots.end(), p) == roots.end()) {
      roots.push_back(p);
    }
  };

  fs::path p = executable_directory;
  add(p);

  for (int i = 0; i < 4; ++i) {
    if (!p.has_parent_path() || p.parent_path() == p) {
      break;
    }

    p = p.parent_path();
    add(p);
  }

  add(fs::current_path());
}

const std::vector<fs::path>& search_roots() {
  if (roots.empty()) {
    set_executable_dir(nullptr);
  }

  return roots;
}

const fs::path& executable_dir() { return executable_directory; }

// searches through the vector instead of manually
std::string find_data_file(const std::string& relative) {
  fs::path file_path(relative);

  if (file_path.is_absolute()) {
    return relative;
  }

  for (const fs::path& root : search_roots()) {
    fs::path candidate = root / file_path;

    if (fs::exists(candidate)) {
      return candidate.make_preferred().string();
    }
  }

  return relative;
}