#include "../cryptography/hash.hpp"
#include "../cryptography/binarycrypt.hpp"
#include "../cryptography/brkida.hpp"

#define ObjectTypeInformation 2
#define SystemExtendedHandleInformation 64
#define ThreadHideFromDebugger 17
#define ThreadBasicInformation 0
#define SystemProcessInformation 5

#define STATUS_INFO_LENGTH_MISMATCH 0xC0000004


#define ENABLE_PRINT 0

#if ENABLE_PRINT
#define ADVANCED_PRINT()                                      \
        do {                                                      \
            static bool should_print = true;                      \
            if (should_print) {                                   \
                std::cout << HYPERION_ENCRYPT(                    \
                    "Hello, this is a test of the advanced string encryption!" \
                ).decrypt() << std::endl;                         \
                system(hash_str("cls"));                          \
                should_print = false;                             \
            }                                                     \
        } while (0)
#else
#define ADVANCED_PRINT() do {} while (0)
#endif



struct SYSTEM_HANDLE_TABLE_ENTRY_INFO_EX
{
	PVOID Object;
	PVOID UniqueProcessId;
	PVOID HandleValue;
	ULONG GrantedAccess;
	USHORT CreatorBackTraceIndex;
	USHORT ObjectTypeIndex;
	ULONG HandleAttributes;
	ULONG Reserved;
};

struct SYSTEM_HANDLE_INFORMATION_EX
{
	PVOID NumberOfHandles;
	PVOID Reserved;
	SYSTEM_HANDLE_TABLE_ENTRY_INFO_EX HandleList[1];
};

DWORD(WINAPI* pNtQueryObject)(HANDLE Handle, DWORD ObjectInformationClass, PVOID ObjectInformation, DWORD ObjectInformationLength, DWORD* ReturnLength) = NULL;
DWORD(WINAPI* pNtQuerySystemInformation)(DWORD SystemInformationClass, PVOID SystemInformation, ULONG SystemInformationLength, PULONG ReturnLength) = NULL;
DWORD(WINAPI* pNtOpenThread)(HANDLE* ThreadHandle, DWORD DesiredAccess, OBJECT_ATTRIBUTES* ObjectAttributes, CLIENT_ID* ClientId) = NULL;

SYSTEM_PROCESS_INFORMATION* pGlobal_SystemProcessInfo = NULL;
SYSTEM_HANDLE_INFORMATION_EX* pGlobal_SystemHandleInfo = NULL;

DWORD GetNtdllFunctions()
{
	ADVANCED_PRINT();
	HMODULE hNtdll = NULL;

	// get ntdll base
	hNtdll = GetModuleHandleA(hash_str("ntdll.dll"));
	if (hNtdll == NULL)
	{
		return 1;
	}

	// get NtQuerySystemInformation ptr
	pNtQuerySystemInformation = (DWORD(WINAPI*)(DWORD, PVOID, ULONG, PULONG))GetProcAddress(hNtdll, hash_str("NtQuerySystemInformation"));
	if (pNtQuerySystemInformation == NULL)
	{
		return 1;
	}

	// get NtOpenThread ptr
	pNtOpenThread = (DWORD(WINAPI*)(HANDLE*, DWORD, OBJECT_ATTRIBUTES*, CLIENT_ID*))GetProcAddress(hNtdll, hash_str("NtOpenThread"));
	if (pNtOpenThread == NULL)
	{
		return 1;
	}

	// get NtQueryObject ptr
	pNtQueryObject = (DWORD(WINAPI*)(HANDLE, DWORD, PVOID, DWORD, DWORD*))GetProcAddress(hNtdll, hash_str("NtQueryObject"));
	if (pNtQueryObject == NULL)
	{
		return 1;
	}

	return 0;
}

DWORD WaitForDebuggerAttach()
{
	ADVANCED_PRINT();
	BYTE* pPEB = NULL;

	// get PEB ptr
#if _WIN64
	pPEB = (BYTE*)__readgsqword(0x60);
#else
	pPEB = (BYTE*)__readfsdword(0x30);
#endif

	for (;;)
	{
		// check BeingDebugged flag
		if (*(BYTE*)(pPEB + 0x2) != 0)
		{
			// debugger found
			break;
		}

		// wait for 100ms before retrying
		Sleep(100);
	}

	return 0;
}

HANDLE GetDebugObject()
{
	ADVANCED_PRINT();
	BYTE* pTEB = NULL;
	HANDLE hDebugObject = NULL;

	// get DbgSsReserved[1] from TEB
#if _WIN64
	pTEB = (BYTE*)__readgsqword(0x30);
	hDebugObject = *(HANDLE*)(pTEB + 0x16A8);
#else
	pTEB = (BYTE*)__readfsdword(0x18);
	hDebugObject = *(HANDLE*)(pTEB + 0xF24);
#endif

	return hDebugObject;
}

BYTE* GetSystemInformationBlock(DWORD dwSystemInformationClass)
{
	ADVANCED_PRINT();
	
	DWORD dwAllocSize = 0;
	DWORD dwStatus = 0;
	DWORD dwLength = 0;
	BYTE* pSystemInfoBuffer = NULL;

	// get system process list
	dwAllocSize = 0;
	for (;;)
	{
		if (pSystemInfoBuffer != NULL)
		{
			// free previous inadequately sized buffer
			free(pSystemInfoBuffer);
			pSystemInfoBuffer = NULL;
		}

		if (dwAllocSize != 0)
		{
			// allocate new buffer
			pSystemInfoBuffer = (BYTE*)malloc(dwAllocSize);
			if (pSystemInfoBuffer == NULL)
			{
				return NULL;
			}
		}

		// query system info block
		dwStatus = pNtQuerySystemInformation(dwSystemInformationClass, (void*)pSystemInfoBuffer, dwAllocSize, &dwLength);
		if (dwStatus == 0)
		{
			// success
			break;
		}
		else if (dwStatus == STATUS_INFO_LENGTH_MISMATCH)
		{
			// not enough space - allocate a larger buffer and try again (also add an extra 1kb to allow for additional data between checks)
			dwAllocSize = (dwLength + 1024);
		}
		else
		{
			// other error
			free(pSystemInfoBuffer);
			return NULL;
		}
	}

	return pSystemInfoBuffer;
}



DWORD GetSystemProcessInformation()
{
	ADVANCED_PRINT();
	// free previous process info list
	if (pGlobal_SystemProcessInfo != NULL)
	{
		free(pGlobal_SystemProcessInfo);
	}

	// get system process list
	pGlobal_SystemProcessInfo = (SYSTEM_PROCESS_INFORMATION*)GetSystemInformationBlock(SystemProcessInformation);
	if (pGlobal_SystemProcessInfo == NULL)
	{
		return 1;
	}

	return 0;
}

DWORD GetSystemHandleList()
{
	ADVANCED_PRINT();
	// free previous handle info list
	if (pGlobal_SystemHandleInfo != NULL)
	{
		free(pGlobal_SystemHandleInfo);
	}

	// get system handle list
	pGlobal_SystemHandleInfo = (SYSTEM_HANDLE_INFORMATION_EX*)GetSystemInformationBlock(SystemExtendedHandleInformation);
	if (pGlobal_SystemHandleInfo == NULL)
	{
		return 1;
	}

	return 0;
}

DWORD TerminateAllThreadpoolThreads()
{
	ADVANCED_PRINT();
	
	HANDLE hThread = NULL;
	SYSTEM_PROCESS_INFORMATION* pCurrProcessInfo = NULL;
	SYSTEM_PROCESS_INFORMATION* pNextProcessInfo = NULL;
	SYSTEM_PROCESS_INFORMATION* pTargetProcessInfo = NULL;
	SYSTEM_THREAD_INFORMATION* pCurrThreadInfo = NULL;
	OBJECT_ATTRIBUTES ObjectAttributes;
	DWORD dwStatus = 0;

	// get snapshot of processes/threads
	if (GetSystemProcessInformation() != 0)
	{
		return 1;
	}

	// find the target process in the list
	pCurrProcessInfo = pGlobal_SystemProcessInfo;
	for (;;)
	{
		// check if this is the target PID
		if ((SIZE_T)pCurrProcessInfo->UniqueProcessId == (SIZE_T)GetCurrentProcessId())
		{
			// found target process
			pTargetProcessInfo = pCurrProcessInfo;
			break;
		}

		// check if this is the end of the list
		if (pCurrProcessInfo->NextEntryOffset == 0)
		{
			// end of list
			break;
		}
		else
		{
			// get next process ptr
			pNextProcessInfo = (SYSTEM_PROCESS_INFORMATION*)((BYTE*)pCurrProcessInfo + pCurrProcessInfo->NextEntryOffset);
		}

		// go to next process
		pCurrProcessInfo = pNextProcessInfo;
	}

	// ensure the target process was found in the list
	if (pTargetProcessInfo == NULL)
	{
		return 1;
	}

	// loop through all threads within the target process
	pCurrThreadInfo = (SYSTEM_THREAD_INFORMATION*)((BYTE*)pTargetProcessInfo + sizeof(SYSTEM_PROCESS_INFORMATION));
	for (DWORD i = 0; i < pTargetProcessInfo->NumberOfThreads; i++)
	{
		// ignore current (main) thread
		if ((SIZE_T)pCurrThreadInfo->ClientId.UniqueThread != (SIZE_T)GetCurrentThreadId())
		{
			// open thread
			memset((void*)&ObjectAttributes, 0, sizeof(ObjectAttributes));
			ObjectAttributes.Length = sizeof(ObjectAttributes);
			dwStatus = pNtOpenThread(&hThread, THREAD_ALL_ACCESS, &ObjectAttributes, &pCurrThreadInfo->ClientId);
			if (dwStatus == 0)
			{
				// terminate thread
				TerminateThread(hThread, 0);

				// close handle
				CloseHandle(hThread);
			}
		}

		// move to the next thread
		pCurrThreadInfo++;
	}

	return 0;
}

DWORD CloseAllThreadpoolHandles()
{
	ADVANCED_PRINT();
	
	BYTE bObjectTypeBuffer[4096];
	DWORD dwObjectTypeLength = 0;
	DWORD dwStatus = 0;
	UNICODE_STRING* pObjectNameUnicodeString = NULL;

	// get system handle list
	if (GetSystemHandleList() != 0)
	{
		return 1;
	}

	// find threadpool handles
	for (SIZE_T i = 0; i < (SIZE_T)pGlobal_SystemHandleInfo->NumberOfHandles; i++)
	{
		// check if this handle exists within the current process
		if ((SIZE_T)pGlobal_SystemHandleInfo->HandleList[i].UniqueProcessId != (SIZE_T)GetCurrentProcessId())
		{
			continue;
		}

		// get object type
		memset(bObjectTypeBuffer, 0, sizeof(bObjectTypeBuffer));
		dwStatus = pNtQueryObject(pGlobal_SystemHandleInfo->HandleList[i].HandleValue, ObjectTypeInformation, bObjectTypeBuffer, sizeof(bObjectTypeBuffer), &dwObjectTypeLength);
		if (dwStatus != 0)
		{
			continue;
		}

		// check if this is a threadpool object
		pObjectNameUnicodeString = (UNICODE_STRING*)bObjectTypeBuffer;
		if (wcsncmp(pObjectNameUnicodeString->Buffer, hash_str(L"TpWorkerFactory"), pObjectNameUnicodeString->Length / 2) == 0)
		{
			// close threadpool handle
			CloseHandle(pGlobal_SystemHandleInfo->HandleList[i].HandleValue);
		}
	}

	return 0;
}

DWORD InitialiseTemporaryChildProcess(DWORD dwParentPID)
{
	ADVANCED_PRINT();
	HANDLE hProcess = NULL;
	HANDLE hDebug = NULL;
	HANDLE hClonedDebugHandle = NULL;
	DEBUG_EVENT DBEvent;
	DWORD dwTimeoutCount = 0;

	// open parent process
	hProcess = OpenProcess(PROCESS_ALL_ACCESS, 0, dwParentPID);
	if (hProcess == NULL)
	{
		return 1;
	}

	// debug parent process
	if (DebugActiveProcess(dwParentPID) == 0)
	{
		CloseHandle(hProcess);
		return 1;
	}

	// get the local debug object from the TEB
	hDebug = GetDebugObject();
	if (hDebug == NULL)
	{
		CloseHandle(hProcess);
		return 1;
	}

	// duplicate the debug object from the temporary child process (debugger) into the parent process (debugee)
	if (DuplicateHandle(GetCurrentProcess(), hDebug, hProcess, &hClonedDebugHandle, 0, 0, DUPLICATE_SAME_ACCESS) == 0)
	{
		CloseHandle(hDebug);
		CloseHandle(hProcess);
		return 1;
	}

	// flush the debug message queue
	dwTimeoutCount = 0;
	for (;;)
	{
		// check timeout count
		if (dwTimeoutCount >= 10)
		{
			// no debug events for 1 second
			break;
		}

		// wait for event
		if (WaitForDebugEvent(&DBEvent, 100) == 0)
		{
			dwTimeoutCount++;
			continue;
		}

		// reset counter
		dwTimeoutCount = 0;

		// continue
		ContinueDebugEvent(DBEvent.dwProcessId, DBEvent.dwThreadId, DBG_CONTINUE);
	}

	// manually close the debug handle in the temporary child process
	CloseHandle(hDebug);

	return 0;
}

DWORD InitialiseMainProcess()
{
	ADVANCED_PRINT();
	
	STARTUPINFOA StartupInfo;
	PROCESS_INFORMATION ProcessInfo;
	char szCurrentPath[512];
	char szChildProcessCommandLine[512];
	DWORD dwChildProcessExitCode = 0;

	// get current exe path
	memset(szCurrentPath, 0, sizeof(szCurrentPath));
	GetModuleFileNameA(NULL, szCurrentPath, sizeof(szCurrentPath) - 1);

	// set child process command line
	memset(szChildProcessCommandLine, 0, sizeof(szChildProcessCommandLine));
	_snprintf_s(szChildProcessCommandLine, sizeof(szChildProcessCommandLine) - 1, hash_str("\"%s\" %u"), szCurrentPath, GetCurrentProcessId());

	// launch temporary child process
	memset(&StartupInfo, 0, sizeof(StartupInfo));
	StartupInfo.cb = sizeof(StartupInfo);
	if (CreateProcessA(NULL, szChildProcessCommandLine, NULL, NULL, 0, 0, NULL, NULL, &StartupInfo, &ProcessInfo) == 0)
	{
		return 1;
	}

	// close all threadpool handles in the main process
	CloseAllThreadpoolHandles();

	// close all threadpool threads
	TerminateAllThreadpoolThreads();

	// free process info list
	if (pGlobal_SystemProcessInfo != NULL)
	{
		free(pGlobal_SystemProcessInfo);
	}

	// free handle info list
	if (pGlobal_SystemHandleInfo != NULL)
	{
		free(pGlobal_SystemHandleInfo);
	}

	// wait for debugger to attach
	WaitForDebuggerAttach();

	// wait for child process to end, get exit code
	WaitForSingleObject(ProcessInfo.hProcess, INFINITE);
	GetExitCodeProcess(ProcessInfo.hProcess, &dwChildProcessExitCode);

	// close handles
	CloseHandle(ProcessInfo.hProcess);
	CloseHandle(ProcessInfo.hThread);

	// ensure child process returned success code
	if (dwChildProcessExitCode != 0)
	{
		return 1;
	}

	return 0;
}