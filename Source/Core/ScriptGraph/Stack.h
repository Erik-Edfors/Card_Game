#pragma once

namespace scriptgraph
{
	class Pin;

	struct StackContext
	{
		const Pin* InputPin;
		const Pin* OutputPin;
	};
}