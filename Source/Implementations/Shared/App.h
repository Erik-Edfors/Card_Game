#pragma once

class Engine;

namespace shared
{
	class App
	{
	public:
		virtual Engine& GetEngine() const = 0;
	};
}