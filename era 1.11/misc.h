#pragma once
#include <windows.h>
#include "SDK/Basic.hpp"
#include "SDK/CoreUObject_structs.hpp"
#include "SDK/CoreUObject_classes.hpp"
#include "SDK/Engine_structs.hpp"
#include "SDK/Engine_classes.hpp"
#include "SDK/FortniteGame_structs.hpp"
#include "SDK/FortniteGame_classes.hpp"
#include "SDK/FortniteGame_parameters.hpp"
using namespace SDK;

namespace misc
{
    inline bool tpPawns = false;
    inline bool testexploit = false;
    static void vft(void** VFT, int Index, PVOID Hook, void** OG = nullptr)
    {
        if (OG)
            *OG = VFT[Index];

        DWORD dwProtect;
        VirtualProtect(VFT[Index], 8, 0x40, &dwProtect);
        VFT[Index] = Hook;
        VirtualProtect(VFT[Index], 8, dwProtect, &dwProtect);
    }
}
