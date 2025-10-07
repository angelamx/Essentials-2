#pragma once
#include <map>
#include <string>

namespace shaiya
{
    class Configuration
    {
    public:

        static void load();
    };

    inline std::map<int, std::string> g_mapData;
}
