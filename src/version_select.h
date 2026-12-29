// Chooses which compiled-in Lua ABI runs a script.
#ifndef KWXLUA_VERSION_SELECT_H
#define KWXLUA_VERSION_SELECT_H

#include "rt_table.h"

// What the host is about to run: a script file, an `-e` chunk, or both.
struct kwxlua_source
{
    const char *filename = nullptr;
    const char *chunk = nullptr;
    const char *chunk_name = "=(chunk)";
};

// Chooses the backend for `source`.
//
// LuaJIT runs everything it can compile, because its `ffi` module is what the
// generated wx bindings need and its language is what they are written for —
// including code written for 5.2-5.5 that LuaJIT still understands. Only when
// LuaJIT reports a syntax error are the embedded upstream releases tried, and
// the oldest one that compiles the source wins.
//
// The probe compiles into a throwaway state per candidate and never executes
// any of the source.
const struct kwxlua_rt *kwxlua_select_backend(const kwxlua_source &source);

#endif
