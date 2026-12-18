#include "CardPlayedEventNode.h"

namespace nodes
{
	CardPlayedEventNode::CardPlayedEventNode() : 
		myFlowOut(nullptr),
		myCardOut(nullptr),
		myPlayerOut(nullptr),
		myPayedOut(nullptr),
		myCallbackId(0)
	{
	}
	CardPlayedEventNode::~CardPlayedEventNode()
	{
		GetScriptGraph()->RemoveEvent(myCallbackId);
	}

	void CardPlayedEventNode::OnInit()
	{
		myFlowOut = AddPin<scriptgraph::FlowOutputPin>("Out");
		myCardOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Card");
		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");
		myPayedOut = AddPin<scriptgraph::ValueOutputPin<int>>("Payed");

		myCallbackId = GetScriptGraph()->AddEvent(cardgame::Game::EVENT_CARD_PLAYED, &OnEvent, this);
	}

	void CardPlayedEventNode::OnEvent(const scriptgraph::ScriptGraph::EventCallbackData& aData)
	{
		CardPlayedEventNode& node = *reinterpret_cast<CardPlayedEventNode*>(aData.UserData);

		const cardgame::Game::EventCardPlayed* event = aData.Value.Get<cardgame::Game::EventCardPlayed>();
		if (event == nullptr)
		{
			//TODO: Log error.
			return;
		}

		node.myCardOut->SetDefaultValue(event->Card);
		node.myPlayerOut->SetDefaultValue(event->Player);
		node.myPayedOut->SetDefaultValue(static_cast<int>(event->Payed));

		node.myFlowOut->Invoke();
	}
}
