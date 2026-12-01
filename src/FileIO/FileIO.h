//
// Created by Harry Skerritt on 02/11/2026.
//

#ifndef FILEIO_H
#define FILEIO_H

#include <string>
#include <fstream>
#include <filesystem>
#include <vector>
#include "../Tools/types.h"
#include "SDL3/SDL_keycode.h"

struct AppConfig {
    std::vector<BoundingBox> trigger_boxes;
    std::vector<SDL_Keycode> key_binds;
    bool can_edit;
    bool is_preset;
};

class FileIO {
public:
    static bool SetConfigPath(const std::string &path);
    static std::string GetCurrentConfigPath();

    static AppConfig LoadConfig();
    static bool SaveConfig(const AppConfig &config);

private:
    static std::filesystem::path m_file_path;
};



#endif //FILEIO_H
