#include "ScriptGraph.pch.h"
#include "Context.h"
#include "Node.h"

namespace scriptgraph
{
	Context::Context() noexcept
	{
		myNextNodeId = {};
		myNextPinId = {};
	}
	Context::~Context() noexcept
	{
	}
	NodeId Context::CreateNodeId() noexcept
	{
		return CommonUtilities::UUID::GenV4();
	}
	PinId Context::CreatePinId() noexcept
	{
		return CommonUtilities::UUID::GenV4();
	}
	std::unique_ptr<Node> Context::CreateNode(NodeType aType)
	{
		return CreateNode(aType, CreateNodeId());
	}
	std::unique_ptr<Node> Context::CreateNode(NodeType aType, NodeId aId)
	{
		auto it = myNodeConstructors.find(aType);
		if (it == myNodeConstructors.end())
		{
			return nullptr;
		}
		std::unique_ptr<Node> node = it->second();
		node->Initialize(aType, aId);
		return std::move(node);
	}
	std::unique_ptr<Pin> Context::CreatePin(Node* aNode, PinType aType, std::string_view aName)
	{
		auto it = myPinConstructors.find(aType);
		if (it == myPinConstructors.end())
		{
			return nullptr;
		}
		std::unique_ptr<Pin> pin = it->second();
		pin->Initialize(aNode, aType, CreatePinId(), aName);
		return std::move(pin);
	}
}
