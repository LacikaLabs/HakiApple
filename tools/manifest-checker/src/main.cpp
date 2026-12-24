#include "manifest.hpp"

#include <iostream>

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Usage: manifest-checker <device.conf>\n";
        return 2;
    }

    hakiapple::Manifest manifest;
    std::string error;
    if (!hakiapple::load_manifest(argv[1], manifest, error)) {
        std::cerr << "Manifest error: " << error << '\n';
        return 1;
    }

    const auto errors = hakiapple::validate_manifest(manifest);
    if (!errors.empty()) {
        for (const auto &message : errors) {
            std::cerr << "Validation error: " << message << '\n';
        }
        return 1;
    }

    std::cout << "Manifest syntax and required fields: OK\n";
    std::cout << "Device: " << manifest.values.at("device") << '\n';
    std::cout << "Codename: " << manifest.values.at("codename") << '\n';
    std::cout << "SoC: " << manifest.values.at("soc") << '\n';
    std::cout << "Architecture: " << manifest.values.at("architecture") << '\n';
    std::cout << "Loader target: " << manifest.values.at("loader_target") << '\n';
    std::cout << "Note: this validates metadata only; it does not validate bootability.\n";
    return 0;
}
