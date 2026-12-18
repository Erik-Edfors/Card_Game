#pragma once
#include <Core/ScriptGraph/ScriptGraph.h>
#include <Core/ScriptGraph/Node.h>
#include <Core/ScriptGraph/Pins/FlowPin.hpp>

#include <Implementations/CardGame/Game.h>

namespace nodes
{
	template<CommonUtilities::StringHash _EventId, class _EventDataTy>
	class EventNode : public scriptgraph::Node
	{
	public:
		EventNode();
		~EventNode();

	protected:
		virtual void OnInit() override;
		virtual void OnEvent(const _EventDataTy& aData) = 0;

	private:
		static void EventCallack(const scriptgraph::ScriptGraph::EventCallbackData& aData);

		scriptgraph::ScriptGraph::CallbackId myCallbackId;

		scriptgraph::FlowOutputPin* myFlowOut;
	};

	template<CommonUtilities::StringHash _EventId, class _EventDataTy>
	EventNode<_EventId, _EventDataTy>::EventNode() : 
		myCallbackId(0),
		myFlowOut(nullptr)
	{
	}
	template<CommonUtilities::StringHash _EventId, class _EventDataTy>
	EventNode<_EventId, _EventDataTy>::~EventNode()
	{
		GetScriptGraph()->RemoveEvent(myCallbackId);
	}

	template<CommonUtilities::StringHash _EventId, class _EventDataTy>
	inline void EventNode<_EventId, _EventDataTy>::OnInit()
	{
		myFlowOut = AddPin<scriptgraph::FlowOutputPin>("Out");

		myCallbackId = GetScriptGraph()->AddEvent(_EventId, &EventCallack, this);
	}

	template<CommonUtilities::StringHash _EventId, class _EventDataTy>
	inline void EventNode<_EventId, _EventDataTy>::EventCallack(const scriptgraph::ScriptGraph::EventCallbackData& aData)
	{
		EventNode<_EventId, _EventDataTy>& node = *reinterpret_cast<EventNode<_EventId, _EventDataTy>*>(aData.UserData);

		const _EventDataTy* event = aData.Value.Get<_EventDataTy>();
		if (event == nullptr)
		{
			//TODO: Log error.
			return;
		}

		node.OnEvent(*event);

		node.myFlowOut->Invoke();
	}
}