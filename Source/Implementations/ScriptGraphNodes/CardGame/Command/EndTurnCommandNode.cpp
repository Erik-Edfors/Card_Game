#include "EndTurnCommandNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	EndTurnCommandNode::EndTurnCommandNode() :
		mySucceededOut(nullptr)
	{
	}
	EndTurnCommandNode::~EndTurnCommandNode()
	{
	}

	void EndTurnCommandNode::OnInit()
	{
		CommandNode::OnInit();

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
	}
	void EndTurnCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);

		cardgame::Game* game = GetGame();

		if (game == nullptr)
		{
			//TODO: Log invalid state
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_END_TURN,
			.Command = {
				.EndTurn = {
				}
			}
		};

		mySucceededOut->SetDefaultValue(game->PushCommand(command));
	}
}
