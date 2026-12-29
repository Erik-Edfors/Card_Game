#include "SetPlayerNameCommandNode.h"

#include <Implementations/CardGame/Game.h>

#include <Implementations/Shared/Resources/CardResource.h>
#include <core/Engine/Resources/ScriptGraphResource.h>

namespace nodes
{
	SetPlayerNameCommandNode::SetPlayerNameCommandNode() :
		myPlayerIn(nullptr),
		myNameIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	SetPlayerNameCommandNode::~SetPlayerNameCommandNode()
	{
	}
	void SetPlayerNameCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");
		myNameIn = AddPin<scriptgraph::ValueInputPin<std::string>>("Name");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
	}
	void SetPlayerNameCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);

		cardgame::Game* game = GetGame();
		if (game == nullptr)
		{
			return;
		}

		std::string name;
		if (not myNameIn->Evaluate(&name))
		{
			return;
		}

		// Must be lower than MAX_PLAYER_NAME_SIZE to make space for null character.
		if (name.size() >= cardgame::MAX_PLAYER_NAME_SIZE)
		{
			return;
		}

		cardgame::PlayerID playerId;
		if (not myPlayerIn->Evaluate(&playerId))
		{
			return;
		}

		cardgame::Command command = {
			.Type = cardgame::COMMAND_SET_PLAYER_NAME,
			.Command = {
				.SetPlayerName = {
					.Player = playerId,
					.Name = {}
				}
			}
		};

		name.copy(command.Command.SetPlayerName.Name, name.size(), 0);
		command.Command.SetPlayerName.Name[name.size()] = '\0';

		mySucceededOut->SetDefaultValue(game->PushCommand(command));
	}
}
