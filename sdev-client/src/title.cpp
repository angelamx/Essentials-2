#include <map>
#include <string>
#include <tuple>
#include <util/util.h>
#include "include/main.h"
#include "include/static.h"
#include "include/shaiya/include/CCharacter.h"
#include "include/shaiya/include/CDataFile.h"
#include "include/shaiya/include/CMonster.h"
#include "include/shaiya/include/CStaticText.h"
#include "include/shaiya/include/ItemInfo.h"
#include "include/shaiya/include/HexColor.h"
using namespace shaiya;

namespace title
{
    using ItemId = uint32_t;

    std::map<ItemId, std::tuple<std::string, HexColor>> items
    {
        { 24028, { "Paladin", HexColor::Red } },
        { 24029, { "Gladiator", HexColor::Green } },
        { 24030, { "Protector", HexColor::Blue } },
        { 24031, { "Mage", HexColor::Yellow } },
        { 24032, { "Healer", HexColor::Aqua } },
        { 24033, { "Assasin", HexColor::Fuchsia } },
        { 24034, { "Best Healer", HexColor::DarkGreen } },
        { 24035, { "Best DPS", HexColor::DarkGreen } },
        { 24036, { "Best Support", HexColor::NavyBlue } },
        { 24037, { "Queen of Arena", HexColor::Rose } },
        { 24038, { "King of Arena", HexColor::Purple } },
        { 24039, { "Veteran", HexColor::Gold } },
        { 24040, { "Eternal Soulmate", HexColor::Rose } },
        { 24041, { "Nightmare", HexColor::DarkPurple } },
        { 24042, { "Santa Claus", HexColor::DarkBlueGray } },
        { 24043, { "No Hands", HexColor::Teal } },
        { 24044, { "God of Teos", HexColor::CadetBlue } },
        { 24045, { "Goddess of Teos", HexColor::DarkGreen } },
        { 24046, { "Solo Player", HexColor::NavyBlue } },
        { 24047, { "Otaku", HexColor::Orange } },
        { 24048, { "Lider", HexColor::Purple } },
        { 24049, { "Killer", HexColor::Teal } },
        { 24050, { "Ghost", HexColor::MediumSpringGreen } },
        { 24051, { "Vicio", HexColor::GoldenRod } },
        { 24052, { "VIP", HexColor::FireBrick } },
        { 24053, { "Arena Player", HexColor::GreenYellow } },
        { 24054, { "Full PvP", HexColor::Chartreuse } },
        { 24055, { "Full Versus", HexColor::Crimson } },
        { 24056, { "Brave", HexColor::HotPink } },
        { 24057, { "Perma F", HexColor::Orange } },
        { 24058, { "Close the game", HexColor::BlueViolet } },
        { 24059, { "Best Guild", HexColor::CadetBlue } },
        { 24060, { "Master", HexColor::PowderBlue } },
        { 24061, { "F1", HexColor::FireBrick } },
        { 24062, { "F2", HexColor::SaddleBrown } },
        { 24063, { "F3", HexColor::AntiqueWhite } },
        { 24064, { "F4", HexColor::LawnGreen } },
        { 24065, { "F5", HexColor::Gold } },
        { 24066, { "F6", HexColor::Orchid } },
        { 24067, { "Your father", HexColor::SpringGreen } },
        { 24068, { "Son", HexColor::SteelBlue } },
        { 24069, { "Pride", HexColor::LimeGreen } },
        { 24104, { "Greed", HexColor::DeepPink } },
        { 24105, { "Anger", HexColor::LightSlateBlue } },
        { 24106, { "Envy", HexColor::Turquoise } },
        { 24107, { "Lust", HexColor::DodgerBlue } },
        { 24108, { "Gluttony", HexColor::MediumSlateBlue } },
        { 24109, { "Sloth", HexColor::DarkGoldenRod } },
        { 24110, { "Quest Master", HexColor::DarkBlueGray } },
        { 24114, { "Staff", HexColor::Black } },
        { 24127, { "Strike", HexColor::Gold } },
        { 24154, { "ANTIPERRAS", HexColor::Orange } },
        { 24155, { "Escudo de Luz", HexColor::Yellow } }
    };

    constexpr float chat_y_add = 1.75F;

    void hook(CCharacter* user, float x, float y, float extrusion)
    {
        auto cloakType = user->equipment.type[EquipmentSlot::Cloak];
        auto cloakTypeId = user->equipment.typeId[EquipmentSlot::Cloak];

        if (!cloakType)
            return;

        auto itemInfo = CDataFile::GetItemInfo(cloakType, cloakTypeId);
        if (!itemInfo)
            return;

        auto itemId = (itemInfo->type * 1000) + itemInfo->typeId;

        auto it = items.find(itemId);
        if (it == items.end())
            return;

        auto& text = std::get<0>(it->second);
        auto color = std::to_underlying(std::get<1>(it->second));

        if (!user->title.text)
        {
            user->title.text = CStaticText::Create(text.c_str());
            auto w = CStaticText::GetTextWidth(text.c_str());
            user->title.pointX = static_cast<int>(w * 0.5);
        }

        if (!user->title.text)
            return;

        auto posY = static_cast<int>(y - 30.0);
        auto posX = static_cast<int>(x - user->title.pointX);

        CStaticText::Draw(user->title.text, posX, posY, extrusion, color);
    }

    void reset(CCharacter* user)
    {
        if (user->title.text)
        {
            if (user->title.text->texture)
            {
                user->title.text->texture->Release();
                user->title.text->texture = nullptr;
            }

            Static::operator_delete(user->title.text);
            user->title.text = nullptr;
        }
    }
}

unsigned u0x453E81 = 0x453E81;
void __declspec(naked) naked_0x453E7C()
{
    __asm
    {
        pushad
        pushfd

        sub esp,0xC
        fld dword ptr[esp+0x4C]
        fstp dword ptr[esp+0x8]

        fld dword ptr[esp+0x48]
        fstp dword ptr[esp+0x4]

        fld dword ptr[esp+0x44]
        fstp dword ptr[esp]

        push esi // user
        call title::hook
        add esp,0x10

        popfd
        popad

        // original
        mov eax,dword ptr ds:[0x22B69A8]
        jmp u0x453E81
    }
}

unsigned n0x4184CF = 0x4184CF;
unsigned u0x418312 = 0x418312;
void __declspec(naked) naked_0x41830D()
{
    __asm 
    {
        // monster->model
        cmp dword ptr[eax+0x74],0x0
        je _0x4184CF
        
        // original
        cmp dword ptr[esp+0x38],0x0
        jmp u0x418312

        _0x4184CF:
        jmp n0x4184CF
    }
}

unsigned u0x412765 = 0x412765;
void __declspec(naked) naked_0x41275F()
{
    __asm
    {
        fld dword ptr[title::chat_y_add]
        jmp u0x412765
    }
}

unsigned u0x59F0C8 = 0x59F0C8;
void __declspec(naked) naked_0x59F0C3()
{
    __asm
    {
        pushad

        push esi // user
        call title::reset
        add esp,0x4

        popad

        // original 
        cmp byte ptr[esp+0x14],0x0
        jmp u0x59F0C8
    }
}

void hook::title()
{
    util::detour((void*)0x453E7C, naked_0x453E7C, 5);
    // hide pets without a model
    util::detour((void*)0x41830D, naked_0x41830D, 5);
    // increase chat balloon height (1.5 to 1.75)
    util::detour((void*)0x41275F, naked_0x41275F, 6);
    // 0x507 packet method
    util::detour((void*)0x59F0C3, naked_0x59F0C3, 5);
}
