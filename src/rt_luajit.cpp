#include "rt_luajit.h"

extern "C"
{
#include "lauxlib.h"
#include "lua.h"
#include "luajit.h"
#include "lualib.h"
}

// LuaJIT's 5.1 API spells several of these operations as macros, and the
// table stores function pointers, so each one is wrapped in a real function
// with the signature rt_shim.h declares.

extern "C"
{
static const char *luajit_tostring(struct lua_State *state, int index)
{
    return lua_tolstring(state, index, nullptr);
}

static void luajit_getglobal(struct lua_State *state, const char *name)
{
    lua_getfield(state, LUA_GLOBALSINDEX, name);
}

static void luajit_setglobal(struct lua_State *state, const char *name)
{
    lua_setfield(state, LUA_GLOBALSINDEX, name);
}

static void luajit_rawseti(struct lua_State *state, int index, long long value)
{
    lua_rawseti(state, index, static_cast<int>(value));
}

static int luajit_istable(struct lua_State *state, int index)
{
    return lua_type(state, index) == LUA_TTABLE;
}

static int luajit_isfunction(struct lua_State *state, int index)
{
    return lua_type(state, index) == LUA_TFUNCTION;
}

static int luajit_version(void)
{
    // LUA_RELEASE in the vendored LuaJIT tree is "Lua 5.1.4".
    // LUAJIT_VERSION_NUM is LuaJIT's own build number and is not comparable
    // with the upstream LUA_VERSION_NUM values (501..505).
    return (5 * 10000) + (1 * 100) + 4;
}

static const char *luajit_abi_tag(void)
{
    return LUAJIT_VERSION;
}
}

const char *kwxlua_luajit_version()
{
    return LUAJIT_VERSION;
}

const char *kwxlua_luajit_copyright()
{
    return LUAJIT_COPYRIGHT;
}

const struct kwxlua_rt kwxlua_rt_luajit =
{
    .tag = "luajit",
    .major = 5,
    .minor = 1,
    .patch = 4,
    .open = luaL_newstate,
    .close = lua_close,
    .loadfile = luaL_loadfile,
    .loadbuffer = luaL_loadbuffer,
    .pcall = lua_pcall,
    .tostring = luajit_tostring,
    .pushstring = lua_pushstring,
    .settop = lua_settop,
    .getglobal = luajit_getglobal,
    .setglobal = luajit_setglobal,
    .getfield = lua_getfield,
    .setfield = lua_setfield,
    .createtable = lua_createtable,
    .rawseti = luajit_rawseti,
    .istable = luajit_istable,
    .isfunction = luajit_isfunction,
    .openlibs = luaL_openlibs,
    .version = luajit_version,
    .abi_tag = luajit_abi_tag,
};
