#pragma once
#include "Defines.h"
#include "Pins/Pin.h"
#include "Context.h"

#include <Core/CommonUtilities/Serialization/Reader.hpp>
#include <Core/CommonUtilities/Serialization/Writer.hpp>

#include <memory>

namespace scriptgraph
{
	class Context;
	class ScriptGraph;
	class Pin;

	class Node
	{
		friend class ScriptGraph;
		friend class Context;
	public:
		virtual ~Node();

		Node(const Node&) = delete;
		Node(Node&&) = delete;

		// Returns the Id of the node.
		NodeId GetId() const noexcept;

		// Returns the NodeType of the node.
		NodeType GetType() const noexcept;

		// Return the number of pins on this node.
		size_t GetNumPins() const noexcept;

		// Fetches a number of pins into a buffer.
		//   Returns how many pins were writter to the buffer.
		size_t GetPins(Pin** outPins, size_t aStart, size_t aCount);

		// Fethes a pin with the given name.
		Pin* GetPin(std::string_view aName) const noexcept;

		// Fethes the owning ScriptGraph.
		ScriptGraph* GetScriptGraph() const noexcept;
		// Fetches the ScriptGraph Context.
		Context* GetContext() const noexcept;

	protected:
		Node();

		// Called once Node has been constructed and staticly allocated.
		virtual void OnInit() = 0;
		// Called when saving ScriptGraph, allowing for saving additional information.
		virtual void OnSerialize(CommonUtilities::Writer& aWriter, Context* aContext) { aWriter; aContext; };
		// Called when loading ScriptGraph, allowing for loading saved information.
		virtual void OnDeserialize(CommonUtilities::Reader& aReader, Context* aContext) { aReader; aContext; };

		// Adds a pin of a given type to this node.
		Pin* AddPin(PinType aType, std::string_view aName);

		// Adds a pin to this node.
		template<class _PinTy>
		_PinTy* AddPin(std::string_view aName);

		// Removes a pin from this node.
		bool RemovePin(Pin* aPin);
		// Removes a pin from this node.
		bool RemovePin(std::string_view aName);

	private:
		void SetScriptGraph(ScriptGraph* aScriptGraph) noexcept;
		void Initialize(NodeType aType, NodeId aId) noexcept;

		void Serialize(CommonUtilities::Writer& aWriter, Context* aContext);
		void Deserialize(CommonUtilities::Reader& aReader, Context* aContext);

		ScriptGraph* myScriptGraph;

		NodeId myId;
		NodeType myType;
		std::vector<PinId> myPins;
	};

	template<class _PinTy>
	inline _PinTy* Node::AddPin(std::string_view aName)
	{
		Context* context = GetContext();
		return static_cast<_PinTy*>(
			AddPin(
				context->GetPinType<_PinTy>(), 
				aName
			)
		);
	}


	//class Node : public Object
	//{
	//public:
	//	Node(Context* aContext);
	//	virtual ~Node();

	//	void Capture() override;
	//	void Release() override;
	//	size_t GetRefCount() const override;

	//	virtual NODE_RESULT Run() = 0;

	//	bool GetPin(PinId aPinId, Pin** outPin) noexcept;
	//	bool GetPin(PinId aPinId, const Pin** outPin) const noexcept;

	//	size_t GetNumPins() const noexcept;
	//	size_t GetPins(Pin** outPins, size_t aIndex, size_t aCount) noexcept;
	//	size_t GetPins(const Pin** outPins, size_t aIndex, size_t aCount) const noexcept;

	//protected:
	//	PinId AddPin(Pin** outPin);

	//	bool RemovePin(PinId aPin);

	//private:
	//	size_t myRefCount;

	//	Context* myContext;
	//	NodeId myId;

	//	std::vector<Pin> myPins;
	//};

	//template<class _Ty>
	//inline bool Node::TrySetPinValue(CommonUtilities::StringHash aPinName, const _Ty& aValue)
	//{
	//	auto it = myPins.find(aPinName);
	//	if (it == myPins.end())
	//	{
	//		return false;
	//	}
	//	_PinData& pin = it->second;

	//	if (not pin.Value.IsType<_Ty>())
	//	{
	//		return false;
	//	}

	//	pin.Value = aValue;
	//}
	//template<class _Ty>
	//inline bool Node::TrySetPinValue(CommonUtilities::StringHash aPinName, _Ty&& aValue)
	//{
	//	auto it = myPins.find(aPinName);
	//	if (it == myPins.end())
	//	{
	//		return false;
	//	}
	//	_PinData& pin = it->second;

	//	if (not pin.Value.IsType<_Ty>())
	//	{
	//		return false;
	//	}

	//	pin.Value = std::move(aValue);
	//}
	//template<class _Ty>
	//inline bool Node::TryGetPinValue(CommonUtilities::StringHash aPinName, const _Ty** outValuePtr)
	//{
	//	if (outValuePtr == nullptr)
	//	{
	//		return false;
	//	}

	//	auto it = myPins.find(aPinName);
	//	if (it == myPins.end())
	//	{
	//		return false;
	//	}
	//	_PinData& pin = it->second;

	//	if (not pin.Value.IsType<_Ty>())
	//	{
	//		return false;
	//	}

	//	*outValuePtr = pin.Value.Get<_Ty>();

	//	return true;
	//}
	//template<class _Ty>
	//inline void Node::SetPin(std::string_view aName, PIN_FLAGS aFlags, const _Ty& aDefault) noexcept(std::is_nothrow_copy_constructible_v<_Ty>)
	//{
	//	myPins[aName] = _PinData{
	//		.Name = aName,
	//		.Value = aDefault
	//	};
	//}
	//template<class _Ty>
	//inline void Node::SetPin(std::string_view aName, PIN_FLAGS aFlags, _Ty&& aDefault) noexcept(std::is_nothrow_move_constructible_v<_Ty>)
	//{
	//	myPins[aName] = _PinData{
	//		.Name = aName,
	//		.Value = std::move(aDefault)
	//	};
	//}
}