#include "ScriptGraph.pch.h"
#include "Pin.h"
#include "Node.h"
#include "ScriptGraph.h"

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
	Node& Pin::GetNode() const noexcept
	{
		return *myNode;
	}
	ScriptGraph& Pin::GetScriptGraph() const noexcept
	{
		return GetNode().GetScriptGraph();
	}

	void Pin::PushStack(const StackContext& aStackContext) const
	{
		GetScriptGraph().PushStack(aStackContext);
	}
	void Pin::PopStack() const
	{
		GetScriptGraph().PopStack();
	}

	void Pin::Initialize(Node* aNode, PinType aType, PinId aId, std::string_view aName) noexcept
	{
		myName = aName;
		myNode = aNode;
		myId = aId;
		myType = aType;
	}
}
