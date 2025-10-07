#include <util/util.h>
#include <shaiya/include/network/TP_MAIN.h>
#include <shaiya/include/network/game/incoming/F800.h>
#include <shaiya/include/network/game/outgoing/F800.h>
#include "include/main.h"
#include "include/shaiya/include/CUser.h"
#include "include/shaiya/include/CWorld.h"
#include "include/shaiya/include/CZone.h"
#include "include/shaiya/include/NetworkHelper.h"
#include "include/shaiya/include/SConnection.h"
using namespace shaiya;

namespace packet_admin_c
{
    void handler_0xF811(CUser* user, GameAdminCmdCFactionChangeIncoming* incoming)
    {
        if (user->authStatus > AuthStatus::AdminC)
        {
            SConnection::Close(user, 9, 0);
            return;
        }

        if (!user->zone)
            return;

        auto target = CZone::FindUser(user->zone, incoming->objectId);
        if (!target)
            return;

        if (!target->zone)
            return;

        target->country = incoming->country;

        GameAdminCmdCFactionChangeOutgoing outgoing{};
        outgoing.objectId = target->id;
        outgoing.country = target->country;
        CZone::SendView(user->zone , &outgoing, sizeof(GameAdminCmdCFactionChangeOutgoing), user->cellX, user->cellZ);

        // Update the shape to see a red name
        CZone::SendUserShape(user->zone, user, target->id);
    }

    void handler(CUser* user, TP_MAIN* packet)
    {
        switch (packet->opcode)
        {
        case 0xF811:
        {
            auto incoming = reinterpret_cast<GameAdminCmdCFactionChangeIncoming*>(packet);
            handler_0xF811(user, incoming);
            break;
        }
        default:
            SConnection::Close(user, 9, 0);
            break;
        }
    }
}

unsigned u0x4825E0 = 0x4825E0;
void __declspec(naked) naked_0x4825D5()
{
    __asm
    {
        pushad

        push ebx // packet
        push ebp // user
        call packet_admin_c::handler
        add esp,0x8

        popad

        // original
        jmp u0x4825E0
    }
}

void hook::packet_admin_c()
{
    // CUser::PacketAdminCmdC
    util::detour((void*)0x4825D5, naked_0x4825D5, 6);
}
