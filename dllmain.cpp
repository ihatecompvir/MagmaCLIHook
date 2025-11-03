#define _CRT_SECURE_NO_WARNINGS

#include <Windows.h>
#include <cstdio>
#include <cstring>
#include "Data.h"
#include <consoleapi.h>
#include <cstdarg>
#include <excpt.h>
#include <libloaderapi.h>
#include "MinHook.h"

#pragma comment(lib, "libMinHook.x86.lib")

constexpr uintptr_t TARGET_ADDR = 0x00401500;
constexpr uintptr_t DATAREADSTRING_ADDR = 0x00452710;
constexpr uintptr_t DATARRAYEXECUTE_ADDR = 0x00450210;

typedef int(__stdcall* OriginalFuncT)(void* param_1);
typedef DataArray* (__fastcall* DataReadStringT)(char* string); // DataReadString
typedef void(__stdcall* DataArrayExecuteT)(DataArray* thisDataArray, DataNode* returnNode); // DataArray::Execute
typedef void(__thiscall* RndPreInitT)(void* this_ptr); // Rnd::PreInit
constexpr uintptr_t RND_PREINIT_ADDR = 0x004eaa90; // Rnd::PreInit starting address
constexpr uintptr_t THEDXRND_ADDR = 0x007a7370; // TheDxRnd


OriginalFuncT g_originalFunc = nullptr;
bool g_consoleSetup = false;

void SetupConsole() {
	if (g_consoleSetup) return;
	AllocConsole();
	FILE* fDummy;
	freopen_s(&fDummy, "CONIN$", "r", stdin);
	freopen_s(&fDummy, "CONOUT$", "w", stdout);
	freopen_s(&fDummy, "CONOUT$", "w", stderr);
	g_consoleSetup = true;
}

/// <summary>
/// Calls Rnd::PreInit which registers the object factory for all supported Rnd classes
/// Probably does more too but for our purposes this is the important bit
/// </summary>
void CallRndPreInit() {
	RndPreInitT RndPreInit = (RndPreInitT)RND_PREINIT_ADDR;
	void* theDxRnd = (void*)THEDXRND_ADDR;

	__try {
		RndPreInit(theDxRnd);
		printf("Rnd::PreInit called successfully\n");
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		// should never happen but if so catch it
		printf("Rnd::PreInit CRASHED (0x%08X)\n", GetExceptionCode());
	}
}

int __stdcall HookHandler(void* param_1) {
	if (!g_consoleSetup) {
		SetupConsole();
	}

	int result = g_originalFunc(param_1);

	DataReadStringT DataReadString = (DataReadStringT)DATAREADSTRING_ADDR;
	DataArrayExecuteT DataArrayExecute = (DataArrayExecuteT)DATARRAYEXECUTE_ADDR;

	CallRndPreInit();

	while (true) {
		char buffer[2048];
		fputs("\n> ", stdout);
		fflush(stdout);

		if (!fgets(buffer, sizeof(buffer), stdin)) break;

		size_t len = strlen(buffer);
		if (len > 0 && buffer[len - 1] == '\n')
		{
			buffer[len - 1] = '\0';
		}
		if (strcmp(buffer, "exit") == 0)
		{
			break;
		}

		DataArray* dataArray = DataReadString(buffer);
		if (!dataArray) {
			// this should never be a possible condition, even if you enter nothing it should still return an empty DataArray
			printf("After reading the string, a DataArray was not returned, please check your input\n");
			continue;
		}

		DataArray* execArray = dataArray;

		// seems to require unwrapping if the DataArray contains a single ARRAY or COMMAND node like most would
		// I'm, sure I am just doing something wrong but this works for now
		if (dataArray->mNodeCount == 1 && dataArray->mNodes) {
			DataNode* firstNode = &dataArray->mNodes->n[0];
			if (firstNode->type == ARRAY || firstNode->type == COMMAND) {
				execArray = (DataArray*)firstNode->value.dataArray;
			}
		}

		if (!execArray || !execArray->mNodes || execArray->mNodeCount == 0) {
			printf("Invalid array\n");
			continue;
		}

		DataNode returnNode = { 0 };

		__try {
			DataArrayExecute(execArray, &returnNode);
		}
		__except (EXCEPTION_EXECUTE_HANDLER) {
			printf("CRASHED WITH EXCEPTION CODE (0x%08X)\n", GetExceptionCode());
		}

		fflush(stdout);
	}

	return result;
}

bool InstallHook() {
	if (MH_Initialize() != MH_OK) return false;
	void* target = (void*)TARGET_ADDR;
	if (MH_CreateHook(target, &HookHandler, (LPVOID*)&g_originalFunc) != MH_OK) {
		MH_Uninitialize();
		return false;
	}
	if (MH_EnableHook(target) != MH_OK) {
		MH_Uninitialize();
		return false;
	}
	return true;
}

extern "C" __declspec(dllexport) bool SetupMyHook() {
	return InstallHook();
}

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID) {
	if (reason == DLL_PROCESS_ATTACH) {
		DisableThreadLibraryCalls(hinst);
		SetupMyHook();
	}
	else if (reason == DLL_PROCESS_DETACH) {
		MH_Uninitialize();
	}
	return TRUE;
}