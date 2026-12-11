# GP4MemLib

A C++ library of utility classes/functions for Grand Prix 4 modding 

## Description

A C++ library of classes and functions designed to help develop custom code for Grand Prix 4 modding and that will most likely be a constant WIP.

It can be included in your project by coping `GP4MemLib.h` and `GP4MemLib.cpp` directly into it, or by using the pre-compiled static or dynamic libraries.

## Documentation

The library is Doxygen-ready. Docs might be added to this section in the future

## Authors

Diego "Öggo" Noriega

## Version History

* 0.4
    * Added `bytesMatch`, `callTarget` and `isCallTo` to check the original code before patching
    * Added `patchValue` to patch a single value, and `field` to access a structure field by its offset
    * Added `rerouteFunction` and `injectFunctionCall` overloads that pad the patch with NOPs
    * Added `patchConditionalJump` to write a conditional jump (`JumpCondition`) to any address