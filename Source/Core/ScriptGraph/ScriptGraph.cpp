#include "ScriptGraph.pch.h"
#include "ScriptGraph.h"

#include "Node.h"
#include "Pins/Pin.h"

#include <Core/CommonUtilities/Serialization/Serialization.hpp>
#include <Core/CommonUtilities/Serialization/Serializer.hpp>
#include <Core/CommonUtilities/IO/StreamWrapper.hpp>
#include <Core/CommonUtilities/IO/MemoryWrapper.hpp>

#include <Core/CommonUtilities/UUID.hpp>

#include <unordered_set>
#include <ranges>

#define FILE_CATEGORY "ScriptGraph.cpp"
#define CLASS_CATEGORY FILE_CATEGORY"->ScriptGraph"

namespace scriptgraph
{
	struct ScriptGraphFile
	{
		struct Node
		{
			unsigned short IdIndex;
			NodeType Type;
			std::vector<char> Data;
		};

		struct Link
		{
			unsigned short InputNodeIndex;
			std::string InputPin;

			unsigned short OutputNodeIndex;
			std::string OutputPin;
		};

		std::vector<NodeId> Ids;
		std::vector<Node> Nodes;
		std::vector<Link> Links;
	};
	NBS_DEFINE_TYPE(
		ScriptGraphFile::Node,
		IdIndex,
		Type,
		Data
	);
	NBS_DEFINE_TYPE(
		ScriptGraphFile::Link,
		InputNodeIndex,
		InputPin,
		OutputNodeIndex,
		OutputPin
	);
	NBS_DEFINE_TYPE(
		ScriptGraphFile,
		Ids,
		Nodes,
		Links
	);

	ScriptGraph::ScriptGraph(Context* aContext) :
		myContext(aContext),
		myNextCallbackId(1)
	{
	}
	ScriptGraph::~ScriptGraph()
	{
		// Nodes needs to be destroyed first, as they may interact with events.
		myNodes.clear();
		myEvents.clear();
	}
	ScriptGraph::ScriptGraph(ScriptGraph&& aScriptGraph) noexcept
	{
		myContext = std::move(aScriptGraph.myContext);
		myNodes = std::move(aScriptGraph.myNodes);
		myNextCallbackId = std::move(aScriptGraph.myNextCallbackId);

		// Set new ScriptGraph address.
		for (const std::unique_ptr<Node>& node : std::views::values(myNodes))
		{
			node->SetScriptGraph(this);
		}
	}

	bool ScriptGraph::Load(CommonUtilities::Reader& aReader)
	{
#define LOG_CATEGORY CLASS_CATEGORY"::Load"
		Reset();

		CommonUtilities::Serializer serializer;

		constexpr size_t allocationLimit = 10'485'760;	// 10 MB allocation limit.

		ScriptGraphFile file;
		if (not serializer.Read(file, aReader, allocationLimit))
		{
			return false;
		}

		std::unordered_map<CommonUtilities::UUID, Node*> nodeMap;

		for (const ScriptGraphFile::Node& fileNode : file.Nodes)
		{
			CommonUtilities::MemoryReader fileNodeReader(fileNode.Data.data(), fileNode.Data.size());

			NodeId id = file.Ids[fileNode.IdIndex];

			Node* node = AddNode(fileNode.Type, id);
			if (node == nullptr)
			{
				LOG_ERROR(LOG_CATEGORY, "Failed to load node (%s)! Node had invalid type '%u'.", id.ToString(), fileNode.Type.Hash);
				continue;
			}

			nodeMap[id] = node;
			node->Deserialize(fileNodeReader, myContext);
		}

		for (const ScriptGraphFile::Link& fileLink : file.Links)
		{
			const NodeId& inputId = file.Ids[fileLink.InputNodeIndex];
			const NodeId& outputId = file.Ids[fileLink.OutputNodeIndex];

			Node* inputNode = nullptr;
			{
				auto it = nodeMap.find(inputId);
				if (it == nodeMap.end())
				{
					LOG_ERROR(LOG_CATEGORY, "Failed to load link (%s <-> %s)! Node %s did not exist.", inputId.ToString(), outputId.ToString(), inputId.ToString());
					continue;
				}
				inputNode = it->second;
			}

			Node* outputNode = nullptr;
			{
				auto it = nodeMap.find(outputId);
				if (it == nodeMap.end())
				{
					LOG_ERROR(LOG_CATEGORY, "Failed to load link (%s <-> %s)! Node %s did not exist.", inputId.ToString(), outputId.ToString(), outputId.ToString());
					continue;
				}
				outputNode = it->second;
			}

			Pin* inputPin = inputNode->GetPin(fileLink.InputPin);
			if (inputPin == nullptr)
			{
				LOG_ERROR(LOG_CATEGORY, "Failed to load link (%s <-> %s)! Node %s did not contain a Pin named '%s'.", inputId.ToString(), outputId.ToString(), inputId.ToString(), fileLink.InputPin);
				continue;
			}
			Pin* outputPin = outputNode->GetPin(fileLink.OutputPin);
			if (outputPin == nullptr)
			{
				LOG_ERROR(LOG_CATEGORY, "Failed to load link (%s <-> %s)! Node %s did not contain a Pin named '%s'.", inputId.ToString(), outputId.ToString(), outputId.ToString(), fileLink.InputPin);
				continue;
			}

			if (not inputPin->Link(outputPin))
			{
				LOG_ERROR(LOG_CATEGORY, "Failed to load link (%s <-> %s)! Call to Pin::Link failed.", inputId.ToString(), outputId.ToString());
				continue;
			}
		}

		return true;
#undef LOG_CATEGORY
	}
	bool ScriptGraph::Load(const std::filesystem::path& aFile)
	{
		std::ifstream fileStream(aFile, std::ifstream::binary);
		if (not fileStream.is_open())
		{
			return false;
		}
		CommonUtilities::StreamReader reader(fileStream);
		return Load(reader);
	}

	bool ScriptGraph::Save(CommonUtilities::Writer& aWriter)
	{
		constexpr size_t serializationBufferSize = 10'240;	// 10 KB node serialization limit.
		std::unique_ptr<char[]> serializationBuffer = std::make_unique<char[]>(serializationBufferSize);

		std::map<NodeId, unsigned short> idIndexMap;

		ScriptGraphFile file = {};

		struct _PinData
		{
			Pin* Pin;
			CommonUtilities::UUID NodeId;
		};

		std::vector<_PinData> pins;

		for (const std::unique_ptr<Node>& node : std::views::values(myNodes))
		{
			CommonUtilities::MemoryWriter nodeWriter(serializationBuffer.get(), serializationBufferSize);

			ScriptGraphFile::Node& fileNode = file.Nodes.emplace_back();

			const unsigned short idIndex = static_cast<unsigned short>(file.Ids.size());
			idIndexMap[node->GetId()] = idIndex;
			file.Ids.push_back(node->GetId());

			fileNode.IdIndex = idIndex;
			fileNode.Type = node->GetType();
			node->Serialize(nodeWriter, myContext);
			const size_t serializedSize = nodeWriter.GetCursor();
			if (serializedSize != 0)
			{
				fileNode.Data.resize(serializedSize);
				memcpy(fileNode.Data.data(), serializationBuffer.get(), serializedSize);
			}

			Pin* pinBuffer[16];
			size_t cursor = 0;
			while (size_t count = node->GetPins(pinBuffer, cursor, 16))
			{
				cursor += count;
				for (size_t i = 0; i < count; i++)
				{
					_PinData& pinData = pins.emplace_back();
					pinData.Pin = pinBuffer[i];
					pinData.NodeId = node->GetId();
				}
			}
		}

		// TODO: Very slow, should be able to fetch linked pins.
		for (size_t i = 0; i < pins.size(); i++)
		{
			const _PinData& pinData = pins[i];
			for (size_t j = i; j < pins.size(); j++)
			{
				const _PinData& otherPinData = pins[j];

				if (pinData.Pin->IsLinked(otherPinData.Pin))
				{
					ScriptGraphFile::Link& fileLink = file.Links.emplace_back();

					if (pinData.Pin->GetKind() == PIN_KIND_INPUT)
					{
						fileLink.InputPin = pinData.Pin->GetName();
						fileLink.InputNodeIndex = idIndexMap.at(pinData.NodeId);

						fileLink.OutputPin = otherPinData.Pin->GetName();
						fileLink.OutputNodeIndex = idIndexMap.at(otherPinData.NodeId);
					}
					else
					{
						fileLink.InputPin = otherPinData.Pin->GetName();
						fileLink.InputNodeIndex = idIndexMap.at(otherPinData.NodeId);

						fileLink.OutputPin = pinData.Pin->GetName();
						fileLink.OutputNodeIndex = idIndexMap.at(pinData.NodeId);
					}
				}
			}
		}

		CommonUtilities::Serializer serializer;
		return serializer.Write(file, aWriter);
	}
	bool ScriptGraph::Save(const std::filesystem::path& aFile)
	{
		std::ofstream fileStream(aFile, std::ofstream::binary | std::ofstream::trunc);
		if (not fileStream.is_open())
		{
			return false;
		}
		CommonUtilities::StreamWriter writer(fileStream);
		return Save(writer);
	}

	void ScriptGraph::Reset()
	{
		myNodes.clear();
	}

	void ScriptGraph::SetStackCallback(StackCallback aCallback, const CommonUtilities::Something& aUserData)
	{
		myStackCallback = aCallback;
		myStackCallbackUserData = aUserData;
	}

	void ScriptGraph::InvokeEvent(Event aEvent, const CommonUtilities::Something& aValue)
	{
		auto it = myEvents.find(aEvent);
		if (it != myEvents.end())
		{
			EventCallbackData data = {
				.ScriptGraph = *this,
				.Value = aValue,
				.UserData = nullptr
			};

			// A copy is made to prevent crashes if an event is removed or added during iteration.
			auto callbacks = std::views::values(it->second);
			std::vector<_EventCallbackInfo> staged(callbacks.begin(), callbacks.end());
			for (_EventCallbackInfo& eventCallbackInfo : staged)
			{
				data.UserData = eventCallbackInfo.UserData;
				(eventCallbackInfo.Callback)(data);
			}
		}
	}
	ScriptGraph::CallbackId ScriptGraph::AddEvent(Event aEvent, EventCallback aCallback, void* aUserData)
	{
		const CallbackId id = myNextCallbackId++;
		myEvents[aEvent][id] = _EventCallbackInfo{
			.Callback = aCallback,
			.UserData = aUserData
		};
		return id;
	}
	void ScriptGraph::RemoveEvent(CallbackId aId)
	{
		auto it = myEvents.begin();
		while (it != myEvents.end())
		{
			it->second.erase(aId);
			if (it->second.empty())
			{
				it = myEvents.erase(it);
			}
			else
			{
				it = std::next(it);
			}
		}
	}

	size_t ScriptGraph::GetNumNodes() const noexcept
	{
		return myNodes.size();
	}
	size_t ScriptGraph::GetNodes(Node** outNodes, size_t aStart, size_t aCount)
	{
		if (aStart >= myNodes.size())
		{
			return 0;
		}
		const size_t count = std::min(aCount, myNodes.size() - aStart);

		auto it = std::next(myNodes.begin(), aStart);
		for (size_t i = 0; i < count; i++)
		{
			outNodes[i] = it->second.get();
			it = std::next(it);
		}
		return count;
	}

	size_t ScriptGraph::GetNumPins() const noexcept
	{
		return myPins.size();
	}
	size_t ScriptGraph::GetPins(Pin** outPins, size_t aStart, size_t aCount)
	{
		if (aStart >= myPins.size())
		{
			return 0;
		}
		const size_t count = std::min(aCount, myPins.size() - aStart);

		auto it = std::next(myPins.begin(), aStart);
		for (size_t i = 0; i < count; i++)
		{
			outPins[i] = it->second.get();
			it = std::next(it);
		}
		return count;
	}

	Node* ScriptGraph::AddNode(NodeType aType)
	{
		// Cannot save more than this in a file without overflow.
		if (myNodes.size() >= std::numeric_limits<unsigned short>::max())
		{
			return nullptr;
		}

		std::unique_ptr<Node> node = myContext->CreateNode(aType);
		if (node == nullptr)
		{
			return nullptr;
		}
		Node* nodePtr = node.get();
		myNodes[nodePtr->GetId()] = std::move(node);
		nodePtr->SetScriptGraph(this);
		nodePtr->OnInit();
		return nodePtr;
	}
	bool ScriptGraph::RemoveNode(Node* aNode)
	{
		return myNodes.erase(aNode->GetId()) != 0;
	}
	bool ScriptGraph::RemoveNode(NodeId aNodeId)
	{
		return myNodes.erase(aNodeId) != 0;
	}
	Node* ScriptGraph::GetNode(NodeId aNodeId) noexcept
	{
		auto it = myNodes.find(aNodeId);
		if (it != myNodes.end())
		{
			return it->second.get();
		}
		return nullptr;
	}

	Node* ScriptGraph::AddNode(NodeType aType, NodeId aId)
	{
		// Cannot save more than this in a file without overflow.
		if (myNodes.size() >= std::numeric_limits<unsigned short>::max())
		{
			return nullptr;
		}

		std::unique_ptr<Node> node = myContext->CreateNode(aType, aId);
		if (node == nullptr)
		{
			return nullptr;
		}
		Node* nodePtr = node.get();
		myNodes[nodePtr->GetId()] = std::move(node);
		nodePtr->SetScriptGraph(this);
		nodePtr->OnInit();
		return nodePtr;
	}

	Pin* ScriptGraph::AddPin(Node* aNode, PinType aType, std::string_view aName)
	{
		std::unique_ptr<Pin> pin = myContext->CreatePin(aNode, aType, aName);
		if (pin == nullptr)
		{
			return nullptr;
		}
		Pin* pinPtr = pin.get();
		myPins[pinPtr->GetId()] = std::move(pin);
		return pinPtr;
	}
	bool ScriptGraph::RemovePin(Pin* aPin)
	{
		return myPins.erase(aPin->GetId()) != 0;
	}
	bool ScriptGraph::RemovePin(PinId aPinId)
	{
		return myPins.erase(aPinId) != 0;
	}
	void ScriptGraph::PushStack(const StackContext& aStack) const
	{
		if (myStackCallback != nullptr)
		{
			StackCallbackData data = {
				.Operation = STACK_PUSH,
				.Context = &aStack,
				.UserData = myStackCallbackUserData
			};
			myStackCallback(data);
		}
	}
	void ScriptGraph::PopStack() const
	{
		if (myStackCallback != nullptr)
		{
			StackCallbackData data = {
				.Operation = STACK_POP,
				.Context = nullptr,
				.UserData = myStackCallbackUserData
			};
			myStackCallback(data);
		}
	}
	Pin* ScriptGraph::GetPin(PinId aPinId) noexcept
	{
		auto it = myPins.find(aPinId);
		if (it != myPins.end())
		{
			return it->second.get();
		}
		return nullptr;
	}

	Context* ScriptGraph::GetContext() const noexcept
	{
		return myContext;
	}
	CommonUtilities::Blackboard& ScriptGraph::GetBlackboard() noexcept
	{
		return myBlackboard;
	}
}

#undef FILE_CATEGORY
#undef CLASS_CATEGORY