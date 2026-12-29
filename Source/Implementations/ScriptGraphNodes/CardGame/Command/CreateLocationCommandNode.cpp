#include "CreateLocationCommandNode.h"

#include <Implementations/CardGame/Game.h>

#include <Implementations/Shared/Resources/CardResource.h>
#include <core/Engine/Resources/ScriptGraphResource.h>

namespace nodes
{
	CreateLocationCommandNode::CreateLocationCommandNode() :
		mySucceededOut(nullptr),
		myLocationOut(nullptr)
	{
	}
	CreateLocationCommandNode::~CreateLocationCommandNode()
	{
	}
	void CreateLocationCommandNode::OnInit()
	{
		CommandNode::OnInit();

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
		myLocationOut = AddPin<scriptgraph::ValueOutputPin<cardgame::LocationID>>("Location");
	}
	void CreateLocationCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);
		myLocationOut->SetDefaultValue(cardgame::INVALID_LOCATION_ID);

		cardgame::Game* game = GetGame();
		if (game == nullptr)
		{
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_CREATE_LOCATION,
			.Command = {
				.CreateLocation = {
				}
			}
		};

		cardgame::Command::Result result;
		if (game->PushCommand(command, &result))
		{
			mySucceededOut->SetDefaultValue(true);
			myLocationOut->SetDefaultValue(result.CreateLocation.Location);
		}
	}
}
