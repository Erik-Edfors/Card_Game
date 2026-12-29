#pragma once
#include "Defines.h"

#include <unordered_map>
#include <memory>
#include <typeindex>

namespace scriptgraph
{
	class ScriptGraph;
	class Node;
	class Pin;

	class Context
	{
		friend class ScriptGraph;
		friend class Node;
		friend class Pin;
	public:
		Context() noexcept;
		~Context() noexcept;

		template<class _NodeTy>
		bool RegisterNodeType(NodeType aTypeIdentifier);

		template<class _PinTy>
		bool RegisterPinType(PinType aTypeIdentifier);

		template<class _NodeTy>
		NodeType GetNodeType() const noexcept;

		template<class _PinTy>
		PinType GetPinType() const noexcept;

		NodeId CreateNodeId() noexcept;
		PinId CreatePinId() noexcept;

	private:
		template<class _NodeTy>
		static std::unique_ptr<Node> ConstructNode();
		template<class _PinTy>
		static std::unique_ptr<Pin> ConstructPin();

		std::unique_ptr<Node> CreateNode(NodeType aType);
		std::unique_ptr<Node> CreateNode(NodeType aType, NodeId aId);
		std::unique_ptr<Pin> CreatePin(Node* aNode, PinType aType, std::string_view aName);

		using NodeConstructor = std::unique_ptr<Node>(*)();
		using PinConstructor = std::unique_ptr<Pin>(*)();

		std::unordered_map<NodeType, NodeConstructor> myNodeConstructors;
		std::unordered_map<std::type_index, NodeType> myNodeTypeMap;

		std::unordered_map<PinType, PinConstructor> myPinConstructors;
		std::unordered_map<std::type_index, NodeType> myPinTypeMap;

		NodeId myNextNodeId;
		PinId myNextPinId;
	};

	template<class _NodeTy>
	inline bool Context::RegisterNodeType(NodeType aTypeIdentifier)
	{
		if (myNodeConstructors.contains(aTypeIdentifier))
		{
			return false;
		}
		myNodeConstructors[aTypeIdentifier] = &ConstructNode<_NodeTy>;
		myNodeTypeMap[typeid(_NodeTy)] = aTypeIdentifier;
		return true;
	}

	template<class _PinTy>
	inline bool Context::RegisterPinType(PinType aTypeIdentifier)
	{
		if (myPinConstructors.contains(aTypeIdentifier))
		{
			return false;
		}
		myPinConstructors[aTypeIdentifier] = &ConstructPin<_PinTy>;
		myPinTypeMap[typeid(_PinTy)] = aTypeIdentifier;
		return true;
	}

	template<class _NodeTy>
	inline std::unique_ptr<Node> Context::ConstructNode()
	{
		return std::unique_ptr<Node>(new _NodeTy());
	}

	template<class _PinTy>
	inline std::unique_ptr<Pin> Context::ConstructPin()
	{
		return std::unique_ptr<Pin>(new _PinTy());
	}

	template<class _NodeTy>
	inline NodeType Context::GetNodeType() const noexcept
	{
		auto it = myNodeTypeMap.find(typeid(_NodeTy));
		if (it != myNodeTypeMap.end())
		{
			return it->second;
		}
		return {};
	}

	template<class _PinTy>
	inline PinType Context::GetPinType() const noexcept
	{
		auto it = myPinTypeMap.find(typeid(_PinTy));
		if (it != myPinTypeMap.end())
		{
			return it->second;
		}
		return {};
	}
}