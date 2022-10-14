// this namespace contains all of the pre-built lua functions used for messing around with the lua VM for the console
namespace Lua
{
	// this function is used to execute/run lua code in a simpler way, arguments: [1] a pointer to a lua_State structure (in), [2] string / char array of code to be executed (in)
	void ExecuteCode(lua_State* L, const char* LuaCode);

	// this function is used to initalize all of the main functionality of the new lua state so it can operate with the disassembler, arguments: [1] pointer to a lua_State structure (in)
	void Initalize(lua_State* L);

	// this namespace contains functions that will be imported into the Lua VM specified by the Initalize function, these are not important to user level
	namespace Functions
	{
		int SetConsoleName(lua_State* L);

		int SetCommandLineColor(lua_State* L);

		int SetCommandLineMessage(lua_State* L);
	}

	// this namespace contains functions that are used to deobfuscate lua scripts
	namespace Deobfuscators
	{

	}
}