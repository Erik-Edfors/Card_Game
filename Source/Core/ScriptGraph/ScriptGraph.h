#pragma once
#include "Defines.h"
#include "Context.h"
#include "Stack.h"

#include <map>
#include <istream>
#include <filesystem>
#include <ranges>

#include <Core/CommonUtilities/PImpl.hpp>
#include <Core/CommonUtilities/Something.hpp>
#include <Core/CommonUtilities/Blackboard.hpp>
#include <Core/CommonUtilities/IO/Reader.hpp>
#include <Core/CommonUtilities/IO/Writer.hpp>

/*
* Requirements:
* 1. Should be saved and loaded from a file.
*	Should be fast.
*	Information for how to load should be available inside a context object.
*	Context object should contain constructors for Nodes and id generation.
*	When saving nodes/pins/links every Id should be converted to a UUID.
* 2. User can implement own nodes
*	Need to be registered in context object before it can be added to ScriptGraph.
* 3. Nodes have input/output data and flow pins.
*	Flow pins show ScriptGraph which node to execute next.
* 4. Nodes should be able to work over multiple update cycles.
*	Allowing a yield result which makes node run again could work.
* 5. Entry nodes.
*	Only has a flow output pin. Invoked by user.
* 6. Loading Scriptgraph creates nodes and links them if pins exists.
*	Should log an error if a pin does not exist.
* 7. ScriptGraph should not contain positon data or other editor specific data.
*	Editor will have to have its own fileformat which can be converted to a scriptgraph binary file.
* 8. Should have loop detection for if a ScriptGraph has looping flow.
*	User should be able to choose if loop detection should cause a yield or not.
* 
* ScriptGraph function
* 1. Event nodes are executed manually by user. From them, the flow pin 
*	will show which node to execute next.
* 2. When a node is executed, each input pin will be assigned a value. 
*	When assigned a value, links are checked, if no link exists, a constant 
*	should be available for setting in the node.
* 3. When a link is evaluated for a pin value, it will travel 
*	backwards into previous nodes and either feth their existing 
*	values if flow control is available, or run the node and then fetch the value if not.
* 4. When creating an input flow pin, a callback is assigned that is called.
* 5. When creating an output value pin, a callback for assigning a value can be given.
*/

namespace scriptgraph
{
	class Node;
	class Pin;
	class Link;

	class ScriptGraph
	{
		friend class Node;
		friend class Pin;
	public:
		using CallbackId = unsigned int;
		struct EventCallbackData
		{
			ScriptGraph& ScriptGraph;
			const CommonUtilities::Something& Value;
			void* UserData;
		};
		using EventCallback = void(*)(const EventCallbackData& aData);

		enum : unsigned char
		{
			STACK_PUSH,
			STACK_POP
		};
		using STACK_OPERATION = unsigned char;
		struct StackCallbackData
		{
			STACK_OPERATION Operation;
			const StackContext* Context;
			const CommonUtilities::Something& UserData;
		};
		using StackCallback = void(*)(const StackCallbackData& aData);

		ScriptGraph(Context* aContext);
		~ScriptGraph();

		ScriptGraph(const ScriptGraph&) = delete;
		ScriptGraph(ScriptGraph&& aScriptGraph) noexcept;

		bool Load(CommonUtilities::Reader& aReader);
		bool Load(const std::filesystem::path& aFile);

		bool Save(CommonUtilities::Writer& aWriter);
		bool Save(const std::filesystem::path& aFile);

		void Reset();

		void SetStackCallback(StackCallback aCallback, const CommonUtilities::Something& aUserData);

		void InvokeEvent(Event aEvent, const CommonUtilities::Something& aValue = nullptr);
		CallbackId AddEvent(Event aEvent, EventCallback aCallback, void* aUserData);
		void RemoveEvent(CallbackId aId);

		// Return the number of Nodes.
		size_t GetNumNodes() const noexcept;
		// Fetches a number of Nodes into a buffer.
		//   Returns how many Nodes were writter to the buffer.
		size_t GetNodes(Node** outNodes, size_t aStart, size_t aCount);

		// Return the number of Pins.
		size_t GetNumPins() const noexcept;
		// Fetches a number of Pins into a buffer.
		//   Returns how many Pins were writter to the buffer.
		size_t GetPins(Pin** outPins, size_t aStart, size_t aCount);

		// Adds a Node.
		Node* AddNode(NodeType aType);
		// Removes a Node.
		bool RemoveNode(Node* aNode);
		// Removes a Node.
		bool RemoveNode(NodeId aNodeId);
		// Gets a Node.
		Node* GetNode(NodeId aNodeId) noexcept;

		// Gets a Pin.
		Pin* GetPin(PinId aPinId) noexcept;

		Context* GetContext() const noexcept;
		CommonUtilities::Blackboard& GetBlackboard() noexcept;

		template<class _NodeTy>
		_NodeTy* AddNode();

	private:
		struct _EventCallbackInfo
		{
			EventCallback Callback;
			void* UserData;
		};

		// Adds a node with a given Id.
		Node* AddNode(NodeType aType, NodeId aId);

		// Adds a Pin.
		Pin* AddPin(Node* aNode, PinType aType, std::string_view aName);
		// Removes a Pin.
		bool RemovePin(Pin* aPin);
		// Removes a Pin.
		bool RemovePin(PinId aPinId);

		void PushStack(const StackContext& aStack) const;
		void PopStack() const;

		CallbackId myNextCallbackId;

		CommonUtilities::Blackboard myBlackboard;

		StackCallback myStackCallback;
		CommonUtilities::Something myStackCallbackUserData;
		StackContext myStackContext;

		Context* myContext;
		std::map<NodeId, std::unique_ptr<Node>> myNodes;
		std::map<PinId, std::unique_ptr<Pin>> myPins;
		std::unordered_map<CommonUtilities::StringHash, std::map<CallbackId, _EventCallbackInfo>> myEvents;
	};

	template<class _NodeTy>
	inline _NodeTy* ScriptGraph::AddNode()
	{
		return static_cast<_NodeTy*>(AddNode(myContext->GetNodeType<_NodeTy>()));
	}
}