#ifndef HAKIAPPLE_MANIFEST_HPP
#define HAKIAPPLE_MANIFEST_HPP

#include <string>
#include <unordered_map>
#include <vector>

namespace hakiapple {

struct Manifest {
    std::unordered_map<std::string, std::string> values;
};

bool load_manifest(const std::string &path, Manifest &manifest, std::string &error);
std::vector<std::string> validate_manifest(const Manifest &manifest);

} // namespace hakiapple

#endif // HAKIAPPLE_MANIFEST_HPP
