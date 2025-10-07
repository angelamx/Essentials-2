#include <format>
#include <map>
#include <string>
#include <strsafe.h>
#include <util/util.h>
#include "include/main.h"
#include <shaiya/include/network/game/outgoing/0200.h>
#include "include/shaiya/include/Configuration.h"
#include "include/shaiya/include/CUser.h"
#include "include/shaiya/include/CWorld.h"
#include "include/shaiya/include/RevengeMark.h"
using namespace shaiya;

namespace packet_main_interface
{
    void send_revenge_mark(CUser* target, CUser* killer)
    {
        if (auto outer = g_revengeMarks.find(killer->id); outer != g_revengeMarks.end())
        {
            if (auto inner = outer->second.find(target->id); inner != outer->second.end())
            {
                outer->second.erase(inner);
                RevengeMark::send(killer, target->id, 0);
            }
        }

        if (auto outer = g_revengeMarks.find(target->id); outer != g_revengeMarks.end())
        {
            if (auto inner = outer->second.find(killer->id); inner != outer->second.end())
            {
                if (inner->second < RevengeMark::maxKillCount)
                {
                    ++inner->second;
                    RevengeMark::send(target, inner->first, inner->second);
                }
            }
            else
            {
                outer->second.insert({ killer->id, 1 });
                RevengeMark::send(target, killer->id, 1);
            }
        }
        else
        {
            g_revengeMarks.insert({ target->id, {{ killer->id, 1 }} });
            RevengeMark::send(target, killer->id, 1);
        }
    }

    void send_feed_message(CUser* target, CUser* killer)
    {
        GamePvPKillNoticeOutgoing outgoing{};

        std::string targetName(target->charName.data());
        std::string killerName(killer->charName.data());

        auto mapName = std::format("Map {}", killer->mapId);
        if (auto it = g_mapData.find(killer->mapId); it != g_mapData.end())
            mapName = it->second;

        auto message = std::format("{} killed {} in {}",
            killerName, targetName, mapName);

        outgoing.messageLength = static_cast<uint8_t>(message.length()) + 1;
        StringCbCopyA(outgoing.message.data(), outgoing.message.size(), message.c_str());
        CWorld::SendAll(&outgoing, outgoing.length());
    }

    void user_death_hook(CUser* target, CUser* killer)
    {
        send_revenge_mark(target, killer);
        send_feed_message(target, killer);
    }
}

unsigned u0x4656FD = 0x4656FD;
void __declspec(naked) naked_0x4656F7()
{
    __asm
    {
        pushad

        push esi // killer
        push edi // target
        call packet_main_interface::user_death_hook
        add esp,0x8

        popad

        // original
        mov ebx,[esi+0x17F4]
        jmp u0x4656FD
    }
}

void hook::packet_main_interface()
{
    // CUser::Death
    util::detour((void*)0x4656F7, naked_0x4656F7, 6);
}
