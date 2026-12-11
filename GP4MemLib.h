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

#pragma once

/**
 * @def GP4MEMLIB_API
 * @brief API visibility specifier for GP4MEMLIB.
 * This macro is used to control symbol visibility when compiling as
 * a static or dynamic library.
 */
#ifdef GP4MEMLIB_STATIC
#define GP4MEMLIB_API 
#else
#ifdef GP4MEMLIB_EXPORTS
#define GP4MEMLIB_API __declspec(dllexport)
#else
#define GP4MEMLIB_API  __declspec(dllimport)
#endif
#endif

#include <string>
#include <wtypes.h>

/**
 * @brief Converts the given parameter to string literal.
 *
 * @param var The parameter to stringify.
 * @return The string literal of the given parameter.
*/
#define VAR_NAME(var) (#var)

namespace GP4MemLib {

	/**
	 * @class MemUtils
	 * @brief Utility class for memory operations, including converting addresses to strings,
	 * patching memory, and rerouting functions.
	 */
	class GP4MEMLIB_API MemUtils {
	public:
		/**
		 * @brief Converts a DWORD memory address to its string representation in hexadecimal.
		 *
		 * @param address The memory address to convert.
		 * @return The string representation of the address in hexadecimal.
		 */
		static std::string dwordToString(DWORD address);

		/**
		 * @brief Converts a pointer to its string representation in hexadecimal.
		 *
		 * @param address The pointer to convert.
		 * @return The string representation of the pointer.
		 */
		static std::string ptrToString(LPVOID address);

		/**
		 * @brief Patches the memory at a specific address with a given byte sequence.
		 *
		 * @param address The memory address to patch.
		 * @param patch The byte sequence to write to the memory address.
		 * @param size The size of the patch.
		 * @param debugOutput Optional. Whether to output debug information.
		 */
		static void patchAddress(LPVOID address, LPBYTE patch, SIZE_T size, bool debugOutput = true);

		/**
		 * @brief Redirects the execution flow to a target function by inserting a jump at the specified address.
		 *
		 * @param jumpAtAddress The address where the jump should occur.
		 * @param targetFunction The address of the function to reroute to.
		 * @param functionName Optional. The name of the function to reroute (used for debugging).
		 * @param debugOutput Optional. Whether to output debug information.
		 */
		static void rerouteFunction(DWORD jumpAtAddress, DWORD targetFunction, std::string functionName = "", bool debugOutput = true);

		/**
		* @brief Injects a call to a target function at a specified address.
		* 
		* @param callAtAddress The address where the call instruction should be injected.
		* @param targetFunction The address of the function to call.
		* @param functionName Optional. The name of the function to call (used for debugging).
		* @param debugOutput Optional. Whether to output debug information.
		*/
		static void injectFunctionCall(DWORD callAtAddress, DWORD targetFunction, std::string functionName = "", bool debugOutput = true);

		/**
		 * @brief Redirects the execution flow to a target function, padding the patch with NOPs.
		 *
		 * Same as rerouteFunction, for a jump that replaces an instruction longer than the 5-byte jump.
		 *
		 * @param jumpAtAddress The address where the jump should occur.
		 * @param targetFunction The address of the function to reroute to.
		 * @param patchSize The total size of the patch, the jump followed by NOPs. Sizes below 5 are treated as 5.
		 * @param functionName Optional. The name of the function to reroute (used for debugging).
		 * @param debugOutput Optional. Whether to output debug information.
		 */
		static void rerouteFunction(DWORD jumpAtAddress, DWORD targetFunction, SIZE_T patchSize, std::string functionName = "", bool debugOutput = true);

		/**
		 * @brief Injects a call to a target function at a specified address, padding the patch with NOPs.
		 *
		 * Same as injectFunctionCall, for a call that replaces an instruction longer than the 5-byte call.
		 *
		 * @param callAtAddress The address where the call instruction should be injected.
		 * @param targetFunction The address of the function to call.
		 * @param patchSize The total size of the patch, the call followed by NOPs. Sizes below 5 are treated as 5.
		 * @param functionName Optional. The name of the function to call (used for debugging).
		 * @param debugOutput Optional. Whether to output debug information.
		 */
		static void injectFunctionCall(DWORD callAtAddress, DWORD targetFunction, SIZE_T patchSize, std::string functionName = "", bool debugOutput = true);

		/**
		 * @brief Conditions of the 6-byte conditional jumps (0F 80 .. 0F 8F), as their second opcode byte.
		 */
		enum JumpCondition : BYTE
		{
			JO = 0x80, JNO = 0x81, JB = 0x82, JAE = 0x83, JZ = 0x84, JNZ = 0x85, JBE = 0x86, JA = 0x87,
			JS = 0x88, JNS = 0x89, JP = 0x8a, JNP = 0x8b, JL = 0x8c, JGE = 0x8d, JLE = 0x8e, JG = 0x8f
		};

		/**
		 * @brief Writes a conditional jump (0F 8x rel32) to a target, padding the patch with NOPs.
		 *
		 * @param jumpAtAddress The address where the jump is written.
		 * @param condition The jump condition.
		 * @param target The address to jump to.
		 * @param patchSize Optional. The total size of the patch, the jump followed by NOPs. Sizes below 6 are treated as 6.
		 * @param targetName Optional. The name of the target (used for debugging).
		 * @param debugOutput Optional. Whether to output debug information.
		 */
		static void patchConditionalJump(DWORD jumpAtAddress, JumpCondition condition, DWORD target, SIZE_T patchSize = 6,
			std::string targetName = "", bool debugOutput = true);

		/**
		 * @brief Checks whether the bytes at a memory address match the expected ones.
		 *
		 * Meant to verify the original code before patching it.
		 *
		 * @param address The memory address to check.
		 * @param expected The expected byte sequence.
		 * @param size The number of bytes to compare.
		 * @return True when all bytes match.
		 */
		static bool bytesMatch(DWORD address, const BYTE* expected, SIZE_T size);

		/**
		 * @brief Returns the target of the relative call (E8) at a memory address.
		 *
		 * @param address The address of the call instruction.
		 * @return The address the call goes to, or 0 when the instruction is not a relative call.
		 */
		static DWORD callTarget(DWORD address);

		/**
		 * @brief Checks whether the instruction at a memory address is a relative call (E8) to a given function.
		 *
		 * @param address The address of the call instruction.
		 * @param function The address of the expected target function.
		 * @return True when the instruction calls that function.
		 */
		static bool isCallTo(DWORD address, DWORD function);

		/**
		 * @brief Converts any given value of type T to a byte pointer (LPBYTE).
		 *
		 * @tparam T The type of the input parameter.
		 * @param value The value to convert.
		 * @return A pointer to the byte representation of the value.
		 */
		template <typename T>
		static LPBYTE toBytes(const T& value) {
			return (LPBYTE)reinterpret_cast<const byte *>(std::addressof(value));
		}
		
		/**
		 * @brief Converts a DWORD address to a pointer of type T.
		 * 
		 * This function takes a memory address in the form of a DWORD and converts it into a pointer
		 * of the specified type T.
		 * 
		 * @tparam T The type of the pointer to be returned.
		 * @param address The DWORD address to be converted.
		 * @return A pointer of type T pointing to the memory location represented by the address.
		 */
		template <typename T>
		static T* addressToPtr(DWORD address) {
			return  reinterpret_cast<T*>(address);
		}

		/**
		 * @brief Retrieves the value of type T at a given DWORD address.
		 *
		 * This function dereferences the memory address provided and returns the value stored
		 * at that address as the specified type T.
		 *
		 * @tparam T The type of the value to be returned.
		 * @param address The DWORD address where the value is stored.
		 * @return The value of type T located at the memory address.
		 */
		template <typename T>
		static T addressToValue(DWORD address) {
			return  *reinterpret_cast<T*>(address);
		}

		/**
		 * @brief Checks whether the bytes at a memory address match an expected byte array.
		 *
		 * @tparam N The size of the array, deduced.
		 * @param address The memory address to check.
		 * @param expected The expected byte array.
		 * @return True when all bytes match.
		 */
		template <SIZE_T N>
		static bool bytesMatch(DWORD address, const BYTE(&expected)[N]) {
			return bytesMatch(address, expected, N);
		}

		/**
		 * @brief Patches the memory at a specific address with a single value of type T.
		 *
		 * @tparam T The type of the value.
		 * @param address The memory address to patch.
		 * @param value The value to write.
		 * @param debugOutput Optional. Whether to output debug information.
		 */
		template <typename T>
		static void patchValue(DWORD address, const T& value, bool debugOutput = true) {
			patchAddress((LPVOID)address, toBytes(value), sizeof(T), debugOutput);
		}

		/**
		 * @brief Accesses a field of a structure in memory, by its offset from the structure's base address.
		 *
		 * @tparam T The type of the field.
		 * @param base The base address of the structure.
		 * @param offset The offset of the field, in bytes.
		 * @return A reference to the field.
		 */
		template <typename T>
		static T& field(BYTE* base, DWORD offset) {
			return *reinterpret_cast<T*>(base + offset);
		}

	private:
		/**
		 * @brief Writes a relative branch to a target, followed by NOPs up to patchSize.
		 *
		 * @param opcode The opcode bytes: E9 for a jump, E8 for a call, 0F 8x for a conditional jump.
		 * @param opcodeSize The number of opcode bytes.
		 * @param atAddress The address where the instruction is written.
		 * @param target The address of the target.
		 * @param patchSize The total size of the patch. Sizes below the branch size are treated as the branch size.
		 * @param debugOutput Whether to output debug information.
		 */
		static void writeBranch(const BYTE* opcode, SIZE_T opcodeSize, DWORD atAddress, DWORD target, SIZE_T patchSize, bool debugOutput);

	};

	/**
	 * @class RegUtils
	 * @brief Utility class for saving and restoring volatile CPU registers (EAX, ECX, EDX).
	 */
	class GP4MEMLIB_API RegUtils {
	public:

		/**
		 * @brief Saves the volatile CPU registers (EAX, ECX, EDX).
		 */
		static void saveVolatileRegisters();

		/**
		 * @brief Restores the volatile CPU registers (EAX, ECX, EDX).
		 */
		static void restoreVolatileRegisters();

	private:
		/**
		 * @brief Static variables to hold the values of the volatile registers (EAX, ECX, EDX) when saved.
		 */
		static DWORD eaxVar; ///< Holds the value of the EAX register.
		static DWORD ecxVar; ///< Holds the value of the ECX register.
		static DWORD edxVar; ///< Holds the value of the EDX register.
	};

} // namespace GP4MemLib
