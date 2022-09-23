// this namespace contains functions used for debugging, hijacking, dumping and compromising external processes, mainly used for unpacking/dumping other processes memory but in meme cases can be used to inject cheat dll's
namespace Injector
{
	class Process
	{
	public:
		Process(const char* ProcessName)
		{

		}
	private:
		const char* ProcessName = "";

	};
}