#include "RemovePlayerCommandNode.h"

#include <Implementations/CardGame/Game.h>

#include <Implementations/Shared/Resources/CardResource.h>
#include <core/Engine/Resources/ScriptGraphResource.h>

namespace nodes
{
	RemovePlayerCommandNode::RemovePlayerCommandNode() :
		myPlayerIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	RemovePlayerCommandNode::~RemovePlayerCommandNode()
	{
	}
	void RemovePlayerCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
	}
	void RemovePlayerCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);

		cardgame::Game* game = GetGame();
		if (game == nullptr)
		{
			return;
		}

		cardgame::PlayerID playerId;
		if (not myPlayerIn->Evaluate(&playerId))
		{
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_REMOVE_PLAYER,
			.Command = {
				.RemovePlayer = {
					.Player = playerId
				}
			}
		};

		if (game->PushCommand(command))
		{
			mySucceededOut->SetDefaultValue(true);
		}
	}
}
