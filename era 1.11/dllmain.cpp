#include <windows.h>
#include <thread>
#include "ud.h"

void udmain()
{
	AllocConsole();
	SetConsoleTitleA("era 1.11 aloadlibrary ud");
	FILE* Console;
	freopen_s(&Console, "CONOUT$", "w", stdout);
	
	while (true)
	{
		if (GetAsyncKeyState(VK_F12) & 1)
		{
			ud::hook();
			break;
		}
		
		Sleep(10);
	}
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
	if (ul_reason_for_call == DLL_PROCESS_ATTACH)
		std::thread(udmain).detach();

	return TRUE;
}
