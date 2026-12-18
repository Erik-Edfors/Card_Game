#include "ScriptGraph.pch.h"
#include "Node.h"
#include "ScriptGraph.h"
#include "Context.h"

#include <Core/CommonUtilities/Serialization/Serializer.hpp>
#include <Core/CommonUtilities/Serialization/MemoryWrapper.hpp>

namespace scriptgraph
{
	Node::Node() :
		myScriptGraph(nullptr),
		myId(INVALID_NODE_ID),
		myType("N/A")
	{
	}
	Node::~Node()
	{
		// Pins belong to nodes, but are owned by the scriptgraph. Must be removed from ScriptGraph at destruction.
		ScriptGraph* scriptGraph = GetScriptGraph();
		if (scriptGraph != nullptr)
		{
			for (PinId id : myPins)
			{
				scriptGraph->RemovePin(id);
			}
		}
		myPins.clear();
	}
	NodeId Node::GetId() const noexcept
	{
		return myId;
	}
	NodeType Node::GetType() const noexcept
	{
		return myType;
	}
	size_t Node::GetNumPins() const noexcept
	{
		return myPins.size();
	}
	size_t Node::GetPins(Pin** outPins, size_t aStart, size_t aCount)
	{
		ScriptGraph* scriptGraph = GetScriptGraph();
		if (aStart >= myPins.size())
		{
			return 0;
		}
		const size_t count = std::min(aCount, myPins.size() - aStart);
		for (size_t i = 0; i < count; i++)
		{
			outPins[i] = scriptGraph->GetPin(myPins[aStart + i]);
		}
		return count;
	}
	Pin* Node::GetPin(std::string_view aName) const noexcept
	{
		ScriptGraph* scriptGraph = GetScriptGraph();
		for (PinId id : myPins)
		{
			Pin* pin = scriptGraph->GetPin(id);
			if (pin != nullptr && pin->GetName() == aName)
			{
				return pin;
			}
		}
		return nullptr;
	}
	ScriptGraph* Node::GetScriptGraph() const noexcept
	{
		return myScriptGraph;
	}
	Context* Node::GetContext() const noexcept
	{
		return myScriptGraph->GetContext();
	}

	Pin* Node::AddPin(PinType aType, std::string_view aName)
	{
		Pin* pin = GetScriptGraph()->AddPin(aType, aName);
		if (pin != nullptr)
		{
			myPins.push_back(pin->GetId());
		}
		return pin;
	}

	bool Node::RemovePin(Pin* aPin)
	{
		PinId id = aPin->GetId();
		size_t count = std::erase_if(
			myPins,
			[id](PinId aId)
			{
				return aId == id;
			}
		);
		if (count != 0)
		{
			return GetScriptGraph()->RemovePin(id);
		}
		return false;
	}
	bool Node::RemovePin(std::string_view aName)
	{
		ScriptGraph* scriptGraph = GetScriptGraph();

		bool anyRemoved = false;

		auto it = myPins.begin();
		while (it != myPins.end())
		{
			PinId id = *it;

			if (scriptGraph->GetPin(id)->GetName() == aName)
			{
				it = myPins.erase(it);
				anyRemoved = true;
			}
			else
			{
				it = std::next(it);
			}
		}

		return anyRemoved;
	}


	void Node::SetScriptGraph(ScriptGraph* aScriptGraph) noexcept
	{
		myScriptGraph = aScriptGraph;
	}

	void Node::Initialize(NodeType aType, NodeId aId) noexcept
	{
		myType = aType;
		myId = aId;
	}

	void Node::Serialize(CommonUtilities::Writer& aWriter, Context* aContext)
	{
		/*
		* Serialized format:
		* * NodeData (Unknown Size)
		* * PinCount (size_t)
		* * Pins (List #PinCount)
		* | * Name (std::string)
		* | * PinDataSize (unsigned short)
		* | * PinData (list #PinDataSize)
		*/

		// NodeData
		OnSerialize(aWriter, aContext);

		ScriptGraph* scriptGraph = GetScriptGraph();

		// PinCount
		CommonUtilities::Serializer serializer;
		size_t numPins = GetNumPins();
		if (not serializer.Write(numPins, aWriter))
		{
			//TODO: Log error.
			return;
		}

		// Temporary buffer for PinData so size can be retreived before writing.
		constexpr size_t bufferSize = 10'240;	// 10 KB buffer size
		static char buffer[bufferSize];

		// Pins
		for (PinId id : myPins)
		{
			Pin* pin = scriptGraph->GetPin(id);
			CommonUtilities::MemoryWriter bufferedWriter(buffer, bufferSize);

			// Name
			std::string name = pin->GetName();
			if (not serializer.Write(name, aWriter))
			{
				//TODO: Log error.
				return;
			}

			// PinData (Written to buffer)
			pin->Serialize(bufferedWriter, aContext);

			// PinDataSize
			unsigned short pinSerializedDataSize = static_cast<unsigned short>(bufferedWriter.GetCount());
			if (not serializer.Write(pinSerializedDataSize, aWriter))
			{
				//TODO: Log error.
				return;
			}

			// PinData
			aWriter.Write(buffer, pinSerializedDataSize);
		}
	}
	void Node::Deserialize(CommonUtilities::Reader& aReader, Context* aContext)
	{
		/*
		* Serialized format:
		* * NodeData (Unknown Size)
		* * PinCount (size_t)
		* * Pins (List #PinCount)
		* | * Name (std::string)
		* | * PinDataSize (size_t)
		* | * PinData (list #PinDataSize)
		*/

		// Node needs to be deserialized first, because it may add otherwise nonexistant pins.
		// NodeData
		OnDeserialize(aReader, aContext);

		// PinCount
		CommonUtilities::Serializer serializer;
		size_t numPins;
		if (not serializer.Read(numPins, aReader, sizeof(numPins)))
		{
			//TODO: Log error.
			return;
		}

		// Pins
		for (size_t i = 0; i < numPins; i++)
		{
			// Name
			std::string name;
			if (not serializer.Read(name, aReader, 1'024))
			{
				// TODO: Log error
				return;

			}

			// PinDataSize
			unsigned short pinDataSize;
			if (not serializer.Read(pinDataSize, aReader, sizeof(pinDataSize)))
			{
				// TODO: Log error
				return;
			}

			Pin* pin = GetPin(name);
			if (pin == nullptr)
			{
				// Ignore PinData
				aReader.Ignore(pinDataSize);
				continue;
			}

			// PinData
			pin->Deserialize(aReader, aContext);
		}
	}
	//Node::Node(Context* aContext) : 
	//	myRefCount(0),
	//	myContext(aContext),
	//	myId(aContext->GenNodeId())
	//{
	//}
	//Node::~Node()
	//{
	//}
	//bool Node::RemovePin(std::string_view aName)
	//{
	//	return myPins.erase(aName) != 0;
	//}
}
