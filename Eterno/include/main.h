#pragma once

void Main();
extern "C" __declspec(dllexport) void DllExport();

namespace hook
{
    void admin();
    void camera_limit();
    void character();
    void command();
    void configuration();
    void craft_stats();
    void custom_game();
    void discord();
    void effect_data();
    void exp_view();
    void icon_view();
    void image();
    void input();
    void mini_map();
    void market();
    void name_color();
    void options();
    void overlay();
    void packet();
    void patch();
    void quick_slot();
    void rank_stats();
    void rebirth();
    void vehicle();
    void weapon_step();
    void window();
}
