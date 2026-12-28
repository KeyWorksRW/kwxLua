#include "version_select.h"

#include <cstring>

#include "rt_luajit.h"

// Lua's LUA_ERRSYNTAX, identical in LuaJIT and every upstream release.
static constexpr int KWXLUA_ERRSYNTAX = 3;

// Compiles every supplied source into a throwaway state for `rt` and returns
// the loader's status: 0 when all of it compiled, LUA_ERRSYNTAX when that
// release does not understand the source, or another loader status (such as
// LUA_ERRFILE) when the failure is not about the language.
static int kwxlua_probe_backend(const struct kwxlua_rt *rt, const kwxlua_source &source)
{
    struct lua_State *state = rt->open();
    if (state == nullptr)
    {
        return -1;
    }

    int status = 0;
    if (source.filename != nullptr)
    {
        status = rt->loadfile(state, source.filename);
    }
    if (status == 0 && source.chunk != nullptr)
    {
        const char *chunk_name = source.chunk_name != nullptr ? source.chunk_name : "=(chunk)";
        status = rt->loadbuffer(state, source.chunk, std::strlen(source.chunk), chunk_name);
    }

    // The loaded function is discarded with the state; nothing in the source
    // is ever called.
    rt->close(state);
    return status;
}

const struct kwxlua_rt *kwxlua_select_backend(const kwxlua_source &source)
{
    if (source.filename == nullptr && source.chunk == nullptr)
    {
        return &kwxlua_rt_luajit;
    }

    const int luajit_status = kwxlua_probe_backend(&kwxlua_rt_luajit, source);
    if (luajit_status == 0)
    {
        return &kwxlua_rt_luajit;
    }

    // Only "LuaJIT does not understand this source" is a reason to switch. A
    // file that cannot be opened or an out-of-memory failure behaves the same
    // on every release, so stay on LuaJIT and let the usual error report print
    // it.
    if (luajit_status != KWXLUA_ERRSYNTAX)
    {
        return &kwxlua_rt_luajit;
    }

#if defined(KWXLUA_HAS_UPSTREAM)
    // kwxlua_rt_all[] is generated oldest first (v51 .. v55), so the first
    // release that compiles the source is the lowest one the script can run on.
    for (const struct kwxlua_rt *const *entry = kwxlua_rt_all; *entry != nullptr; ++entry)
    {
        if (kwxlua_probe_backend(*entry, source) == 0)
        {
            return *entry;
        }
    }
#endif

    // No compiled release compiles it either: run on LuaJIT so the usual
    // error report prints LuaJIT's diagnostic.
    return &kwxlua_rt_luajit;
}
