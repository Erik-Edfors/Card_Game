#include "ScriptGraph.pch.h"
#include "Pin.h"

namespace scriptgraph
{
	Pin::Pin() noexcept :
		myName("N/A"),
		myType("N/A"),
		myId(INVALID_PIN_ID)
	{
	}
	Pin::~Pin()
	{
	}
	const char* Pin::GetName() const noexcept
	{
		return myName.c_str();
	}
	PinType Pin::GetType() const noexcept
	{
		return myType;
	}
	PinId Pin::GetId() const noexcept
	{
		return myId;
	}
	void Pin::Initialize(PinType aType, PinId aId, std::string_view aName) noexcept
	{
		myName = aName;
		myId = aId;
		myType = aType;
	}
}
