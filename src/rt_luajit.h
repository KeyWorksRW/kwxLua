// The LuaJIT backend behind the same kwxlua_rt table shape the embedded
// upstream releases expose, so the host can run a script on either without a
// second set of calls.
//
// Only the entries the host calls are populated: LuaJIT ships its own `ffi`
// module, so the portable ffi and callback entries have no meaning here.
#ifndef KWXLUA_RT_LUAJIT_H
#define KWXLUA_RT_LUAJIT_H

#include "rt_table.h"

extern const struct kwxlua_rt kwxlua_rt_luajit;

// Version and copyright of the vendored LuaJIT build, printed by `-v`.
const char *kwxlua_luajit_version();
const char *kwxlua_luajit_copyright();

#endif
