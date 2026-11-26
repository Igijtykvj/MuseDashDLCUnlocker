#include <Windows.h>
#include <cstdio>
#include "MinHookMod/mhook.h"

using BIsDlcInstalled_t = __int64(__fastcall*)(__int64, __int64);

static BIsDlcInstalled_t original_BIsDlcInstalled = nullptr;

static __int64 __fastcall hooked_BIsDlcInstalled(
    __int64 a1,
    __int64 a2)
{
    printf("[SteamAPI] BIsDlcInstalled called\n");

    return  (a2 == 2593750U || a2 == 1055810U);
}

static void Main()
{
    while (!GetModuleHandleA("steam_api64.dll"))
        Sleep(50);

    HMODULE steam = GetModuleHandleA("steam_api64.dll");

    auto target = reinterpret_cast<LPVOID>(
        GetProcAddress(steam, "SteamAPI_ISteamApps_BIsDlcInstalled")
        );

    if (!target)
        return;

    if (MH_Initialize() != MH_OK)
        return;

    if (MH_CreateHook(
        target,
        &hooked_BIsDlcInstalled,
        reinterpret_cast<LPVOID*>(&original_BIsDlcInstalled)
    ) != MH_OK)
        return;

    MH_EnableHook(target);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        CreateThread(0, 0, (LPTHREAD_START_ROUTINE)Main, 0, 0, 0);
        break;
    case DLL_PROCESS_DETACH:
        MH_Uninitialize();
        FreeConsole();
        FreeLibraryAndExitThread(hModule, 0);
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
        break;
    }
    return TRUE;
}