#include "CreatePlayerCommandNode.h"

#include <Implementations/CardGame/Game.h>

#include <Implementations/Shared/Resources/CardResource.h>
#include <core/Engine/Resources/ScriptGraphResource.h>

namespace nodes
{
	CreatePlayerCommandNode::CreatePlayerCommandNode() :
		mySucceededOut(nullptr),
		myPlayerOut(nullptr)
	{
	}
	CreatePlayerCommandNode::~CreatePlayerCommandNode()
	{
	}
	void CreatePlayerCommandNode::OnInit()
	{
		CommandNode::OnInit();

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
		myPlayerOut = AddPin<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("Player");
	}
	void CreatePlayerCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);
		myPlayerOut->SetDefaultValue(cardgame::INVALID_PLAYER_ID);

		cardgame::Game* game = GetGame();
		if (game == nullptr)
		{
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_CREATE_PLAYER,
			.Command = {
				.CreatePlayer = {
				}
			}
		};

		cardgame::Command::Result result;
		if (game->PushCommand(command, &result))
		{
			mySucceededOut->SetDefaultValue(true);
			myPlayerOut->SetDefaultValue(result.CreatePlayer.Player);
		}
	}
}
