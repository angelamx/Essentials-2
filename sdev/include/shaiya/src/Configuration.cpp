#include <filesystem>
#include <fstream>
#include <map>
#include <ranges>
#include <string>
#include <vector>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <util/ini/ini.h>
#include "include/shaiya/include/Configuration.h"
using namespace shaiya;

void Configuration::load()
{
    std::wstring buffer(INT16_MAX, 0);
    if (!GetModuleFileNameW(nullptr, buffer.data(), INT16_MAX))
        return;

    try
    {
        std::filesystem::path path(buffer);
        path.remove_filename();
        path.append("Data");
        path.append("MapName.txt");

        std::ifstream input(path);
        if (input)
        {
            std::string line;
            while (std::getline(input, line, '\n'))
            {
                auto rng = std::views::split(line, ',');
                auto vec = std::ranges::to<std::vector<std::string>>(rng);
                if (vec.size() != 2)
                    continue;

                auto mapId = std::stoi(vec[0]);
                if (mapId < 0 || mapId > 109)
                    continue;

                auto& mapName = vec[1];
                if (mapName.empty())
                    continue;

                g_mapData.insert({ mapId, mapName });
            }

            input.close();
        }
    }
    catch (...)
    {
        g_mapData.clear();
    }
}
