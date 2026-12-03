#pragma once

#include <filesystem>
#include <string>
#include <vector>

void set_executable_dir(const char* argv0);

const std::filesystem::path& executable_dir();

const std::vector<std::filesystem::path>& search_roots();

void rebuild_roots();

// Searches for the relative data file in
// 1. exe dir
// 2. four anscestor directories
// 3. current directory
// returns original path if not found
std::string find_data_file(const std::string& relative);