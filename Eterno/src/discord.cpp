#include <chrono>
#include <format>
#include <string>
#include <util/util.h>
#include <discord-rpc/include/discord_register.h>
#include <discord-rpc/include/discord_rpc.h>
#include <shaiya/include/common/Job.h>
#include "include/main.h"
using namespace shaiya;

namespace discord
{
    const auto applicationId = "1404101610052915210";

    inline DiscordRichPresence g_presence{};
    inline DiscordRichPresenceButton g_button1{ u8"Discord", u8"https://discord.gg/MYxTSNanqY" };
    inline DiscordRichPresenceButton g_button2{};

    const char8_t* get_small_image_key(Job job)
    {
        switch (job)
        {
        case Job::Fighter:
            return u8"fighter";
        case Job::Defender:
            return u8"defender";
        case Job::Ranger:
            return u8"ranger";
        case Job::Archer:
            return u8"archer";
        case Job::Mage:
            return u8"mage";
        case Job::Priest:
            return u8"priest";
        default:
            break;
        }

        return u8"";
    }

    void init()
    {
        Discord_Initialize(applicationId, nullptr, true, nullptr);

        using namespace std::chrono;
        g_presence.startTimestamp = duration_cast<seconds>(system_clock::now()
            .time_since_epoch())
            .count();

        g_presence.buttons[0] = &g_button1;
        //g_presence.buttons[1] = &g_button2;
    }

    void set_player_data()
    {
        auto charName = reinterpret_cast<char*>(0x9144CE);
        auto level = *reinterpret_cast<uint32_t*>(0x90D1E4);
        auto job = *reinterpret_cast<Job*>(0x913473);
        auto kills = *reinterpret_cast<uint32_t*>(0x22AAE3C);

        auto details = std::format("Lv.{} {}", level, charName);
        auto state = std::format("Kills: {}", kills);

        g_presence.details = reinterpret_cast<const char8_t*>(details.data());
        g_presence.state = reinterpret_cast<const char8_t*>(state.data());
        g_presence.smallImageKey = get_small_image_key(job);
    }

    void set_user_logout()
    {
        g_presence.details = u8"";
        g_presence.state = u8"Offline";
        g_presence.smallImageKey = u8"";
    }

    void update_presence()
    {
        Discord_UpdatePresence(&g_presence);
    }
}

unsigned u0x5DE890 = 0x5DE890;
unsigned u0x5F1F1A = 0x5F1F1A;
void __declspec(naked) naked_0x5F1F15()
{
    __asm
    {
        // original
        call u0x5DE890

        pushad

        call discord::set_user_logout
        call discord::update_presence

        popad

        jmp u0x5F1F1A
    }
}

unsigned u0x5DF2B0 = 0x5DF2B0;
unsigned u0x5F1EE2 = 0x5F1EE2;
void __declspec(naked) naked_0x5F1EDD()
{
    __asm
    {
        // original
        call u0x5DF2B0

        pushad

        call discord::set_player_data
        call discord::update_presence

        popad

        jmp u0x5F1EE2
    }
}

unsigned u0x5E0670 = 0x5E0670;
unsigned u0x5F20AC = 0x5F20AC;
void __declspec(naked) naked_0x5F20A7()
{
    __asm
    {
        // original
        call u0x5E0670

        pushad

        call discord::set_player_data
        call discord::update_presence

        popad

        jmp u0x5F20AC
    }
}

unsigned u0x5E10F0 = 0x5E10F0;
unsigned u0x5F23B3 = 0x5F23B3;
void __declspec(naked) naked_0x5F23AE()
{
    __asm
    {
        // original
        call u0x5E10F0

        pushad

        call discord::set_player_data
        call discord::update_presence

        popad

        jmp u0x5F23B3
    }
}

unsigned u0x5E1190 = 0x5E1190;
unsigned u0x5F23C1 = 0x5F23C1;
void __declspec(naked) naked_0x5F23BC()
{
    __asm
    {
        // original
        call u0x5E1190

        pushad

        call discord::set_player_data
        call discord::update_presence

        popad

        jmp u0x5F23C1
    }
}

unsigned u0x5E75C0 = 0x5E75C0;
unsigned u0x5F2565 = 0x5F2565;
void __declspec(naked) naked_0x5F2560()
{
    __asm
    {
        // original
        call u0x5E75C0

        pushad

        call discord::set_player_data
        call discord::update_presence

        popad

        jmp u0x5F2565
    }
}

void hook::discord()
{
    // 0x107 (logout)
    util::detour((void*)0x5F1F15, naked_0x5F1F15, 5);
    // 0x105
    util::detour((void*)0x5F1EDD, naked_0x5F1EDD, 5);
    // 0x20E (kills, deaths)
    util::detour((void*)0x5F20A7, naked_0x5F20A7, 5);
    // 0x508 (level)
    util::detour((void*)0x5F23AE, naked_0x5F23AE, 5);
    // 0x51E (level)
    util::detour((void*)0x5F23BC, naked_0x5F23BC, 5);
    // 0x522 (kills)
    util::detour((void*)0x5F2560, naked_0x5F2560, 5);

    discord::init();
    discord::set_user_logout();
    discord::update_presence();
}
