# MagmaCLIHook

Quick and dirty hooking DLL for RBN2's MagmaCompiler. 

## Installation

Compile and inject this into Magma using your favorite DLL loading/injection method. My preference is [ThirteenAG's Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader/releases). If you do decide to use that, winmm.dll for Win32 is the proper shim DLL for Magma.

## Usage

Double click on MagmaCompiler and it should print information about its usage and then immediately show a CLI waiting for input. You can then enter script commands such as `{load_objects}`, `{new}`, and any other DTA script command. Pretty much all of the basic ones are present and working. You can also run more complex scripts using `{do}`.


