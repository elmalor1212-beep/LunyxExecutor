#include "runtime.hpp"
#include <Luau/Compiler.h>
#include <lua.h>
#include <lualib.h>
#include <luacode.h>
#include <sstream>
#include <iostream>

namespace {
struct Capture {
    std::ostringstream stream;
};
int Print(lua_State* L) {
    auto* capture = static_cast<Capture*>(lua_getthreaddata(L));
    const int count = lua_gettop(L);
    for (int i = 1; i <= count; ++i) {
        if (i > 1) capture->stream << "\\t";
        size_t len = 0;
        const char* value = luaL_tolstring(L, i, &len);
        if (value) capture->stream.write(value, static_cast<std::streamsize>(len));
        lua_pop(L, 1);
    }
    capture->stream << "\\n";
    return 0;
}
}

RuntimeResult RunLuau(const std::string& source) {
    RuntimeResult result;
    Capture capture;
    lua_State* L = luaL_newstate();
    if (!L) {
        result.error = "Could not create Luau state.";
        return result;
    }

    luaL_openlibs(L);
    lua_setthreaddata(L, &capture);
    lua_pushcfunction(L, Print, "print");
    lua_setglobal(L, "print");

    Luau::CompileOptions options;
    options.optimizationLevel = 1;
    options.debugLevel = 1;
    size_t bytecodeSize = 0;
    char* bytecode = Luau::compile(source.data(), source.size(), options, &bytecodeSize);
    if (!bytecode || bytecodeSize == 0) {
        result.error = "Luau compiler returned empty bytecode.";
        if (bytecode) Luau::free(bytecode);
        lua_close(L);
        return result;
    }

    int loadStatus = luau_load(L, "LunyxScript", bytecode, bytecodeSize, 0);
    Luau::free(bytecode);
    if (loadStatus != 0) {
        const char* msg = lua_tostring(L, -1);
        result.error = msg ? msg : "Failed to load compiled Luau.";
        lua_close(L);
        return result;
    }

    int callStatus = lua_pcall(L, 0, LUA_MULTRET, 0);
    if (callStatus != 0) {
        const char* msg = lua_tostring(L, -1);
        result.error = msg ? msg : "Runtime error.";
    } else {
        result.success = true;
    }
    result.output = capture.stream.str();
    lua_close(L);
    return result;
}
