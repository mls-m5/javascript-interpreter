# mjavascript

A small JavaScript interpreter written from scratch in C++ (2016–2019): a
lexer, an abstract syntax tree, a compiler to statements, a virtual machine
with a garbage collector, and a few built-in objects (`console`, `Date`,
arrays, functions and arrow functions).

Run it without arguments for an interactive prompt (`>> `), or give it a
file to run:

    mjavascript script.js
    mjavascript --ast     # print the syntax tree of stdin
    mjavascript --token   # print the tokens of stdin

## Building

With CMake (the old Makefiles are kept, but CMake is the documented way):

    cmake -S . -B build
    cmake --build build
    ./build/mjavascript
    ctest --test-dir build

For the web, with Emscripten:

    emcmake cmake -S . -B build-web
    cmake --build build-web

This gives `build-web/mjavascript.html`. Set `-DWEB_SHELL_FILE=<file>` to
use another Emscripten shell page.

## Status

- Native: builds with current gcc and clang and the interactive prompt and
  file execution work for the supported subset of JavaScript.
- Tests: all five (`ast`, `compiler`, `gc`, `lexer`, `vm`) pass. Two small
  fixes were needed: clang does not accept `case unit.Word:` (an enum value
  through a reference) as a constant, so those are now `AstUnit::Word`, and
  the lexer looked up the character type with a signed `char`, which read
  outside its table for non-ASCII letters (the "då" in the lexer test).
- Web: the prompt reads its lines through Emscripten's default standard
  input, which in a browser is a `prompt()` dialog per line; cancelling the
  dialog ends the input. There is no file to run in the web build. Not
  tested in a browser yet.
