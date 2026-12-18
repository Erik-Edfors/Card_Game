#include "ScriptGraph.pch.h"
#include "EventNode.h"
#include "../ScriptGraph.h"

#include <Core/CommonUtilities/Serialization/Serializer.hpp>

namespace scriptgraph
{
	EventNode::EventNode() : 
		myFlowOutput(nullptr),
		myCallbackId()
	{
	}
	EventNode::~EventNode()
	{
		if (not myEvent.empty())
		{
			GetScriptGraph()->RemoveEvent(myCallbackId);
			myEvent.clear();
		}
	}

	void EventNode::Run()
	{
		myFlowOutput->Invoke();
	}

	void EventNode::SetEvent(std::string_view aEvent)
	{
		if (aEvent.length() >= MAX_LENGTH_EVENT_NAME)
		{
			throw std::exception("aEvent is not allowed to be longer than 255 characters!");
		}
		if (not myEvent.empty())
		{
			GetScriptGraph()->RemoveEvent(myCallbackId);
		}
		myEvent = aEvent;
		if (not myEvent.empty())
		{
			myCallbackId = GetScriptGraph()->AddEvent(myEvent, &OnEvent, this);
		}
	}

	const char* EventNode::GetEvent() const noexcept
	{
		return myEvent.c_str();
	}

	void EventNode::OnInit()
	{
		myFlowOutput = AddPin<FlowOutputPin>("Out");
	}
	void EventNode::OnSerialize(CommonUtilities::Writer& aWriter, Context* aContext)
	{
		aContext;

		CommonUtilities::Serializer serializer;
		if (not serializer.Write(myEvent, aWriter))
		{
			//TODO: Log error.
		}
	}
	void EventNode::OnDeserialize(CommonUtilities::Reader& aReader, Context* aContext)
	{
		aContext;

		CommonUtilities::Serializer serializer;
		std::string event;
		if (not serializer.Read(event, aReader, MAX_LENGTH_EVENT_NAME + 1))
		{
			//TODO: Log error.
		}
		SetEvent(event);
	}
	void EventNode::OnEvent(const ScriptGraph::EventCallbackData& aData)
	{
		EventNode& node = *reinterpret_cast<EventNode*>(aData.UserData);

		node.Run();
	}
}