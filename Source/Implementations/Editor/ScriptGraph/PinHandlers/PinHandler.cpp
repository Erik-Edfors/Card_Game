#include "Editor.pch.h"
#include "PinHandler.h"

#include <Core/ScriptGraph/Pins/Pin.h>

namespace editor
{
	PinHandler::PinHandler()
	{
	}
	PinHandler::~PinHandler()
	{
	}

	const char* PinHandler::GetName() const
	{
		return myPin->GetName();
	}
}