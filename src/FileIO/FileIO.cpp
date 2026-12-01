//
// Created by Harry Skerritt on 02/11/2026.
//

#include "FileIO.h"

#include <iostream>
#include <sstream>

std::filesystem::path FileIO::m_file_path;

bool FileIO::SetConfigPath(const std::string &path) {
    if (path.empty()) {
        m_file_path.clear();
        return true;
    }

    std::filesystem::path file_path = path;
    auto parent_dir = file_path.parent_path();

    if (parent_dir.empty() || std::filesystem::exists(parent_dir)) {
        m_file_path = file_path;
        return true;
    }

    std::cerr << "Config path does not exist: " << path << std::endl;
    return false;
}

std::string FileIO::GetCurrentConfigPath() { return m_file_path.string(); }

bool FileIO::SaveConfig(const AppConfig &config) {
    if (m_file_path.empty()) return false;
    if (!config.can_edit && !config.is_preset) return false;

    std::ofstream config_file(m_file_path);

    if (!config_file.is_open()) {
        std::cerr << "Could not open config file " << m_file_path << std::endl;
        return false;
    }

    config_file << "TRIGGER_BOXES" << std::endl;
    for (size_t i = 0; i < config.trigger_boxes.size(); ++i) {
        const auto& box = config.trigger_boxes[i];
        config_file << i << ": "
            << static_cast<int>(box.start_pos.x) << "," << static_cast<int>(box.start_pos.y) << " "
            << static_cast<int>(box.end_pos.x) << "," << static_cast<int>(box.end_pos.y) << "\n";
    }

    config_file << "\nKEY_BINDS" << std::endl;
    for (size_t i = 0; i < config.key_binds.size(); ++i) {
        config_file << i << ": " << config.key_binds[i] << "\n";
    }

    config_file << "\nCAN_EDIT" << std::endl;
    if (config.can_edit) config_file << "TRUE" << std::endl;
    else config_file << "FALSE" << std::endl;

    config_file.close();
    return true;
}


AppConfig FileIO::LoadConfig() {
    AppConfig config;

    std::ifstream config_file(m_file_path);

    if (!config_file.is_open()) {
        std::cerr << "Could not open config file " << m_file_path << std::endl;
        return config;
    }

    config.trigger_boxes.clear();
    config.key_binds.clear();

    enum class Section { NONE, TRIGGER_BOXES, KEY_BINDS, CAN_EDIT };
    Section current_section = Section::NONE;

    std::string line;
    while (std::getline(config_file, line)) {
        if (line.empty()) continue;

        if (line == "TRIGGER_BOXES") {
            current_section = Section::TRIGGER_BOXES;
            continue;
        }
        if (line == "KEY_BINDS") {
            current_section = Section::KEY_BINDS;
            continue;
        }
        if (line == "CAN_EDIT") {
            current_section = Section::CAN_EDIT;
            continue;
        }

        if (current_section == Section::TRIGGER_BOXES) {
            int id;
            char colon, comma1, comma2;
            float x1, y1, x2, y2;

            std::stringstream ss(line);
            if (ss >> id >> colon >> x1 >> comma1 >> y1 >> x2 >> comma2 >> y2) {
                config.trigger_boxes.push_back({ {x1, y1}, {x2, y2} });
            }
        }
        else if (current_section == Section::KEY_BINDS) {
            int id;
            char colon;
            SDL_Keycode key_code;

            std::stringstream ss(line);
            if (ss >> id >> colon >> key_code) {
                config.key_binds.push_back(key_code);
            }
        }
        else if (current_section == Section::CAN_EDIT) {
            if (line == "TRUE" || line == "true" || line == "1") {
                config.can_edit = true;
            } else if (line == "FALSE" || line == "false" || line == "0") {
                config.can_edit = false;
            }
        }
    }

    config_file.close();
    return config;
}
