#include <util/util.h>
#include "include/main.h"
#include "include/shaiya/include/CUser.h"
using namespace shaiya;

extern "C" __declspec(dllexport) bool EnableAttackRange(CUser* user, SVector* targetPos, int targetSize, int skillRange, int margin);

bool EnableAttackRange(CUser* user, SVector* targetPos, int targetSize, int skillRange, int margin)
{
    auto attackRange = user->abilityAttackRange;
    if (skillRange > attackRange)
        attackRange = skillRange;

    auto addedRange = targetSize + margin;

    auto distance = SVector::EuclideanDistance(&user->pos, targetPos);
    return distance <= static_cast<double>(attackRange + addedRange);
}
