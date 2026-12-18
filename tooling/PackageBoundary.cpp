// Copyright PipeLang contributors. SPDX-License-Identifier: Apache-2.0
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>

namespace {
namespace fs = std::filesystem;

std::string folded(std::string name)
{
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char value) {
        return static_cast<char>(std::tolower(value));
    });
    return name;
}

void checkTree(const fs::path& root)
{
    std::set<std::string> paths;
    const std::set<std::string> excluded = {
        ".git", ".pipelang", "node_modules", "vendor", "go.mod", "go.sum", "pyproject.toml"
    };
    for (const auto& entry : fs::recursive_directory_iterator(root)) {
        const auto& path = entry.path();
        const auto relative = path.lexically_relative(root).generic_string();
        if (entry.is_symlink() || (!entry.is_directory() && !entry.is_regular_file()))
            throw std::runtime_error("Unsupported filesystem entry: " + relative);
        if (!paths.insert(folded(relative)).second)
            throw std::runtime_error("Case-insensitive path collision: " + relative);
        if (excluded.contains(folded(path.filename().string())))
            throw std::runtime_error("Embedded dependency or cache: " + relative);

        const auto extension = folded(path.extension().string());
        if (extension == ".go" || extension == ".py" || extension == ".pyc")
            throw std::runtime_error("Unsupported implementation language: " + relative);
    }
}

void checkPackages(const fs::path& root)
{
    if (fs::is_symlink(root) || !fs::is_directory(root))
        throw std::runtime_error("Expected a real packages directory");
    checkTree(root);
    for (const auto& entry : fs::directory_iterator(root)) {
        const auto& path = entry.path();
        if (entry.is_regular_file() && path.filename() == "README.md")
            continue;
        if (!entry.is_directory() || !fs::is_regular_file(path / "pipelang.json") ||
            !fs::is_regular_file(path / "README.md") || !fs::is_directory(path / "tests") ||
            !fs::is_directory(path / "src"))
            throw std::runtime_error("Incomplete package: " + path.filename().string());
    }
}
}

int main(int argc, char** argv)
{
    if (argc != 2)
        return 2;
    try {
        checkPackages(argv[1]);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
