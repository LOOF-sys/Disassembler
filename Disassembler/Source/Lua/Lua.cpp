#include "..\Main.hpp"

namespace Lua
{
	void ExecuteCode(lua_State* L, const char* LuaCode)
	{
		if (luaL_dostring(L, LuaCode) != LUA_OK)
		{
			cstring Error = (char*)lua_tostring(L, -1);
			CF::Console::SetTextColor(CONSOLE_RED);
			CF::Console::print(Error.noconstc_str(), Error.length());
			CF::Console::SetTextColor(CONSOLE_BASECOLOR);
			CF::Console::print("\n", 1);
		}
	}

	void Initalize(lua_State* L)
	{
		// console table
		lua_newtable(L);

		lua_pushcfunction(L, Functions::SetConsoleName);
		lua_setfield(L, -2, "setconsolename");
		
		lua_pushcfunction(L, Functions::SetCommandLineColor);
		lua_setfield(L, -2, "setcommandlinecolor");

		lua_pushcfunction(L, Functions::SetCommandLineMessage);
		lua_setfield(L, -2, "setcommandlinemessage");

		lua_setglobal(L, "console");
	}

	namespace Functions
	{
		int SetConsoleName(lua_State* L)
		{
			if (lua_isstring(L, 1))
			{
				lua_pushboolean(L, SetConsoleTitleA(lua_tostring(L, 1)));
			}
			else
			{
				lua_pushboolean(L, false);
			}

			return 1;
		}

		int SetCommandLineColor(lua_State* L)
		{
			if (lua_isinteger(L, 1))
			{
				lua_pushboolean(L, CF::Console::SetTextColor(lua_tointeger(L, 1)));
			}
			else
			{
				lua_pushboolean(L, false);
			}

			return 1;
		}

		int SetCommandLineMessage(lua_State* L)
		{
			cstring Error = "This function is disabled";
			CF::Console::SetTextColor(CONSOLE_YELLOW);
			CF::Console::print(Error.noconstc_str(), Error.length());
			CF::Console::SetTextColor(CONSOLE_BASECOLOR);
			CF::Console::print("\n", 1);

			return 0;
		}
	}

	namespace Deobfuscators
	{

	}
}