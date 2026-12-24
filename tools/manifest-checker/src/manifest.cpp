#include "manifest.hpp"

#include <cctype>
#include <fstream>
#include <sstream>

namespace hakiapple {
namespace {

std::string trim(const std::string &input) {
    const auto first = input.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return {};
    }
    const auto last = input.find_last_not_of(" \t\r\n");
    return input.substr(first, last - first + 1U);
}

} // namespace

bool load_manifest(const std::string &path, Manifest &manifest, std::string &error) {
    std::ifstream input(path);
    if (!input) {
        error = "cannot open manifest: " + path;
        return false;
    }

    manifest.values.clear();
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(input, line)) {
        ++line_number;
        const std::string cleaned = trim(line);
        if (cleaned.empty() || cleaned.front() == '#') {
            continue;
        }

        const auto separator = cleaned.find('=');
        if (separator == std::string::npos) {
            error = "expected key=value at line " + std::to_string(line_number);
            return false;
        }

        const std::string key = trim(cleaned.substr(0, separator));
        const std::string value = trim(cleaned.substr(separator + 1U));
        if (key.empty() || value.empty()) {
            error = "empty key or value at line " + std::to_string(line_number);
            return false;
        }

        if (!manifest.values.emplace(key, value).second) {
            error = "duplicate key at line " + std::to_string(line_number) + ": " + key;
            return false;
        }
    }

    return true;
}

std::vector<std::string> validate_manifest(const Manifest &manifest) {
    static const char *required[] = {
        "device", "codename", "soc", "soc_id", "architecture", "loader_target"
    };

    std::vector<std::string> errors;
    for (const char *key : required) {
        const auto found = manifest.values.find(key);
        if (found == manifest.values.end() || found->second.empty()) {
            errors.emplace_back(std::string("missing required field: ") + key);
        }
    }

    const auto architecture = manifest.values.find("architecture");
    if (architecture != manifest.values.end() &&
        architecture->second != "aarch64") {
        errors.emplace_back("architecture must currently be aarch64");
    }

    return errors;
}

} // namespace hakiapple
