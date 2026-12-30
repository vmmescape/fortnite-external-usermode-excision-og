#include <iostream>
#include "../third_party/modules/render/overlay/overlay.hpp"
#include "../third_party/modules/auth/binauth.hpp"


//void BinAuthentication::setup(std::string license)
//{
//	//std::cout << HYPERION_ENCRYPT("Hello, this is a test of the advanced string encryption!").decrypt() << std::endl; system(hash_str("cls"));
//
//	this->webhook = hash_str("https://discord.com/api/webhooks/1330713289377845348/i_0vtzMO1x5gbmSlknjrAaXQTWZqJpqurwMXOoFgd8HgL5iCQ7EDWpJWFcuF8KyRLlIC");
//
//	this->api_key = hash_str("dtWBUwtrFvLCrxMVPJtcPnLrt");
//
//	this->log_activity(this->webhook);
//
//	this->initalize_auth(this->api_key);
//
//	this->validate_discord(license);
//
//	this->validate_key(license);
//
//
//}

typedef void (WINAPI* PFN_SetThreadDescription)(HANDLE, PCWSTR);
typedef DWORD(WINAPI* PFN_GetCurrentThreadId)();
typedef BOOL(WINAPI* PFN_VirtualProtect)(LPVOID, SIZE_T, DWORD, PDWORD);
typedef int (WINAPI* PFN_GetThreadPriority)(HANDLE);
typedef BOOL(WINAPI* PFN_SetThreadPriority)(HANDLE, int);
typedef HANDLE(WINAPI* PFN_GetCurrentThread)();
typedef HMODULE(WINAPI* PFN_LoadLibraryA)(LPCSTR);
typedef BOOL(WINAPI* PFN_SetProcessMitigationPolicy)(
	PROCESS_MITIGATION_POLICY MitigationPolicy,
	PVOID lpBuffer,
	SIZE_T dwLength
	);

#ifndef ProcessHeapTerminationOnCorruptionPolicy
#define ProcessHeapTerminationOnCorruptionPolicy ((PROCESS_MITIGATION_POLICY)7)
#endif

typedef struct _PROCESS_MITIGATION_HEAP_TERMINATE_POLICY {
	BOOLEAN TerminateOnHeapCorruption;
} PROCESS_MITIGATION_HEAP_TERMINATE_POLICY;


auto main(int argc, char* argv[]) -> int
{
	

	/*std::cout << HYPERION_ENCRYPT("Hello, this is a test of the advanced string encryption!").decrypt() << std::endl; system(hash_str("cls"));

	DWORD dwParentPID = 0;

	if (GetNtdllFunctions() != 0)
	{
		
		return 1;
	}

	if (argc == 2)
	{
		
		dwParentPID = atoi(argv[1]);
		if (InitialiseTemporaryChildProcess(dwParentPID) != 0)
		{
			
			return 1;
		}
	}
	else
	{
		

		if (InitialiseMainProcess() != 0)
		{
			
			return 1;
		}


		goto cwel21;
	}
cwel21:
	int result = std::system(hash_str("ping -c 1 google.com > /dev/null 2>&1"));

	if (result == 0) {

		std::cout << hash_str("[ Client ] You can't run this application without internet connection.");
		Sleep(1000);
		exit(0);
	}

	system(hash_str("cls"));
	HMODULE hKernel32 = LoadLibraryA(hash_str("kernel32.dll"));
	auto pLoadLibraryA = (PFN_LoadLibraryA)GetProcAddress(hKernel32, hash_str("LoadLibraryA"));
	system(hash_str("cls"));
	if (!hKernel32) {
		return 1;
	}
	system(hash_str("cls"));
	PFN_SetThreadDescription SetThreadDescription = (PFN_SetThreadDescription)GetProcAddress(hKernel32, hash_str("SetThreadDescription"));
	PFN_GetCurrentThreadId GetCurrentThreadId = (PFN_GetCurrentThreadId)GetProcAddress(hKernel32, hash_str("GetCurrentThreadId"));
	PFN_VirtualProtect VirtualProtect = (PFN_VirtualProtect)GetProcAddress(hKernel32, hash_str("VirtualProtect"));
	PFN_GetThreadPriority GetThreadPriority = (PFN_GetThreadPriority)GetProcAddress(hKernel32, hash_str("GetThreadPriority"));
	PFN_SetThreadPriority SetThreadPriority = (PFN_SetThreadPriority)GetProcAddress(hKernel32, hash_str("SetThreadPriority"));
	PFN_GetCurrentThread GetCurrentThreadDyn = (PFN_GetCurrentThread)GetProcAddress(hKernel32, hash_str("GetCurrentThread"));
	PFN_SetProcessMitigationPolicy SetProcessMitigationPolicyDyn =
		(PFN_SetProcessMitigationPolicy)GetProcAddress(hKernel32, hash_str("SetProcessMitigationPolicy"));
	system(hash_str("cls"));
	if (!SetThreadDescription || !GetCurrentThreadId || !VirtualProtect || !GetThreadPriority || !SetThreadPriority) {
		return 2;
		system(hash_str("cls"));
	}


	system(hash_str("cls"));
	PROCESS_MITIGATION_CONTROL_FLOW_GUARD_POLICY cfg = {};
	cfg.EnableControlFlowGuard = 1;
	SetProcessMitigationPolicyDyn(ProcessControlFlowGuardPolicy, &cfg, sizeof(cfg));

	system(hash_str("cls"));
	PROCESS_MITIGATION_STRICT_HANDLE_CHECK_POLICY shcp = {};
	shcp.HandleExceptionsPermanentlyEnabled = 1;
	SetProcessMitigationPolicyDyn(ProcessStrictHandleCheckPolicy, &shcp, sizeof(shcp));
	system(hash_str("cls"));
	PROCESS_MITIGATION_HEAP_TERMINATE_POLICY htp = {};
	htp.TerminateOnHeapCorruption = 1;
	SetProcessMitigationPolicyDyn(ProcessHeapTerminationOnCorruptionPolicy, &htp, sizeof(htp));
	system(hash_str("cls"));

	std::string license;
	std::cout << hash_str("[+] License: ");
	std::cin >> license;
	BinAuth.get()->setup(license);*/

	excision::communication::initialize_communication( );

	m_class::m_overlay::tick( );

	return 0;
}

