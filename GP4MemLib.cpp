/*
MIT License

Copyright (c) 2024

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include "GP4MemLib.h"
#include <iomanip>
#include <sstream>
#include <vector>
#include <windows.h>

namespace GP4MemLib {

	std::string MemUtils::dwordToString(DWORD address) {

		std::ostringstream outputString;

		outputString.str(std::string());
		outputString << "0x" << std::hex << std::setw(static_cast<std::streamsize>(sizeof(DWORD)) * 2) << std::setfill('0') << address;

		return outputString.str();

	}

	std::string MemUtils::ptrToString(LPVOID address) {

		return dwordToString(PtrToUlong(address));
	}

	void MemUtils::patchAddress(LPVOID address, LPBYTE patch, SIZE_T size, bool debugOutput) {
		DWORD oldProtect;

		std::string addressString = ptrToString(address);

		if (VirtualProtect(address, size, PAGE_EXECUTE_READWRITE, &oldProtect)) {

			memcpy(address, patch, size);
			VirtualProtect(address, size, oldProtect, &oldProtect);

			if (debugOutput)
				OutputDebugStringA(("Memory patched successfully at address " + addressString + "\n").c_str());
		}
		else {
			if (debugOutput)
				OutputDebugStringA(("Error while patching address " + addressString + "\n").c_str());
		}
	}

	void MemUtils::rerouteFunction(DWORD jumpAtAddress, DWORD targetFunction, std::string functionName, bool debugOutput)
	{
		rerouteFunction(jumpAtAddress, targetFunction, 5, functionName, debugOutput);
	}

	void MemUtils::rerouteFunction(DWORD jumpAtAddress, DWORD targetFunction, SIZE_T patchSize, std::string functionName, bool debugOutput)
	{
		if (debugOutput)
			OutputDebugStringA(("Rerouting starting at address " + dwordToString(jumpAtAddress) + "\n").c_str());

		if (functionName == "")
			functionName = "target function";

		if (debugOutput)
			OutputDebugStringA(("Address of " + functionName + ": " + dwordToString(targetFunction) + "\n").c_str());

		// Patch memory to jump
		const BYTE opcode[] = { 0xe9 };

		writeBranch(opcode, sizeof(opcode), jumpAtAddress, targetFunction, patchSize, debugOutput);
	}

	void MemUtils::injectFunctionCall(DWORD callAtAddress, DWORD targetFunction, std::string functionName, bool debugOutput)
	{
		injectFunctionCall(callAtAddress, targetFunction, 5, functionName, debugOutput);
	}

	void MemUtils::injectFunctionCall(DWORD callAtAddress, DWORD targetFunction, SIZE_T patchSize, std::string functionName, bool debugOutput)
	{
		if (debugOutput)
			OutputDebugStringA(("Injecting call at address " + dwordToString(callAtAddress) + "\n").c_str());

		if (functionName == "")
			functionName = "target function";

		if (debugOutput)
			OutputDebugStringA(("Address of " + functionName + ": " + dwordToString(targetFunction) + "\n").c_str());

		// Patch memory to inject the call
		const BYTE opcode[] = { 0xe8 };

		writeBranch(opcode, sizeof(opcode), callAtAddress, targetFunction, patchSize, debugOutput);
	}

	void MemUtils::patchConditionalJump(DWORD jumpAtAddress, JumpCondition condition, DWORD target, SIZE_T patchSize, std::string targetName, bool debugOutput)
	{
		if (debugOutput)
			OutputDebugStringA(("Conditional jump at address " + dwordToString(jumpAtAddress) + " to " + (targetName == "" ? "target" : targetName) + ": " + dwordToString(target) + "\n").c_str());

		const BYTE opcode[] = { 0x0f, condition };

		writeBranch(opcode, sizeof(opcode), jumpAtAddress, target, patchSize, debugOutput);
	}

	void MemUtils::writeBranch(const BYTE* opcode, SIZE_T opcodeSize, DWORD atAddress, DWORD target, SIZE_T patchSize, bool debugOutput)
	{
		SIZE_T branchSize = opcodeSize + sizeof(DWORD);

		// The branch, then NOPs over the rest of the replaced instructions
		std::vector<BYTE> code(patchSize < branchSize ? branchSize : patchSize, 0x90);

		// Offset from the end of the branch to the target
		DWORD offset = target - atAddress - branchSize;

		memcpy(&code[0], opcode, opcodeSize);
		memcpy(&code[opcodeSize], &offset, sizeof(DWORD));

		patchAddress((LPVOID)atAddress, code.data(), code.size(), debugOutput);
	}

	bool MemUtils::bytesMatch(DWORD address, const BYTE* expected, SIZE_T size)
	{
		return memcmp(reinterpret_cast<const BYTE*>(address), expected, size) == 0;
	}

	DWORD MemUtils::callTarget(DWORD address)
	{
		const BYTE* code = reinterpret_cast<const BYTE*>(address);

		if (code[0] != 0xe8)
			return 0;

		// Relative to the end of the 5-byte call
		return address + 5 + *reinterpret_cast<const DWORD*>(code + 1);
	}

	bool MemUtils::isCallTo(DWORD address, DWORD function)
	{
		return callTarget(address) == function;
	}

	// Definition of static variables in the RegUtils class
	DWORD RegUtils::eaxVar = 0;
	DWORD RegUtils::ecxVar = 0;
	DWORD RegUtils::edxVar = 0;

	// Save the volatile CPU registers
	__declspec(naked) void RegUtils::saveVolatileRegisters() {

		__asm {
			mov eaxVar, EAX
			mov ecxVar, ECX
			mov edxVar, EDX
			ret
		}
	}

	// Restore the volatile CPU registers
	__declspec(naked) void RegUtils::restoreVolatileRegisters() {

		__asm {
			mov EAX, eaxVar
			mov ECX, ecxVar
			mov EDX, edxVar
			ret
		}
	}

} // namespace GP4MemLib