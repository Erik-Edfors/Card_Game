#include "SelectCardsTaskNode.h"
#include <Implementations/Shared/Tasks/TargetPlayCardsTask.h>

namespace nodes
{
	SelectCardsTaskNode::SelectCardsTaskNode() :
		myEventId(0),
		myTaskFinishedOut(nullptr),
		myFlowIn(nullptr),
		myPlayerIn(nullptr),
		myFlowOut(nullptr),
		myCardOut(nullptr)
	{
	}
	SelectCardsTaskNode::~SelectCardsTaskNode()
	{
		if (myTask != nullptr)
		{
			cardgame::Game* game = GetGame();
			if (game != nullptr)
			{
				game->RetractTask(myTask.get());
			}
			myTask = nullptr;
		}
		GetScriptGraph()->RemoveEvent(myEventId);
	}

	void SelectCardsTaskNode::OnInit()
	{
		myFlowIn = AddPin<scriptgraph::FlowInputPin>("In");
		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");
		myPromptIn = AddPin<scriptgraph::ValueInputPin<std::string>>("Prompt");

		myFlowOut = AddPin<scriptgraph::FlowOutputPin>("Out");
		myTaskFinishedOut = AddPin<scriptgraph::FlowOutputPin>("Task Finished");
		myCardOut = AddPin<scriptgraph::ValueOutputPin<cardgame::CardID>>("Card");

		myCardOut->SetDefaultValue(cardgame::INVALID_CARD_ID);
		myPlayerIn->SetDefaultValue(cardgame::INVALID_PLAYER_ID);

		myFlowIn->SetCallback(&Executor, this);

		myEventId = GetScriptGraph()->AddEvent(cardgame::Game::EVENT_TASK_FINISHED, &OnTaskFinished, this);
	}

	void SelectCardsTaskNode::Executor(const scriptgraph::FlowInputPin::CallbackData& aData)
	{
		SelectCardsTaskNode& node = *reinterpret_cast<SelectCardsTaskNode*>(aData.UserData);

		cardgame::Game* game = node.GetGame();
		if (game == nullptr)
		{
			//TODO: Log error.
			return;
		}

		if (node.myTask != nullptr)
		{
			// Task is already pushed.
			//TODO: Log error.
			return;
		}

		cardgame::PlayerID playerId = cardgame::INVALID_PLAYER_ID;
		if (not node.myPlayerIn->Evaluate(&playerId))
		{
			//TODO: Log error.
			return;
		}

		std::string prompt;
		if (not node.myPromptIn->Evaluate(&prompt))
		{
			//TODO: Log error.
			return;
		}

		node.myTask = std::make_unique<shared::TargetPlayCardsTask>();
		node.myTask->Initialize(game, prompt, playerId, 1, 1);

		game->PushTask(node.myTask.get());

		node.myFlowOut->Invoke();
	}

	void SelectCardsTaskNode::OnTaskFinished(const scriptgraph::ScriptGraph::EventCallbackData& aData)
	{
		SelectCardsTaskNode& node = *reinterpret_cast<SelectCardsTaskNode*>(aData.UserData);

		if (node.myTask == nullptr)
		{
			return;
		}

		if (node.myTask->IsFinished())
		{
			if (not node.myTask->GetTargets().empty())
			{
				node.myCardOut->SetDefaultValue(node.myTask->GetTargets().front());
				node.myTaskFinishedOut->Invoke();
			}
			node.myTask = nullptr;
		}
	}
}
