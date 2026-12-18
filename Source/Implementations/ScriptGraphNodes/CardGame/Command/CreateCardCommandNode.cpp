#include "CreateCardCommandNode.h"

#include <Implementations/CardGame/Game.h>

#include <Implementations/Shared/Resources/CardResource.h>
#include <core/Engine/Resources/ScriptGraphResource.h>

namespace nodes
{
	CreateCardCommandNode::CreateCardCommandNode() : 
		myResourceIn(nullptr),
		myPlayerIn(nullptr),
		myLocationIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	CreateCardCommandNode::~CreateCardCommandNode()
	{
	}
	void CreateCardCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myResourceIn = AddPin<scriptgraph::ValueInputPin<std::string>>("Resource");
		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");
		myLocationIn = AddPin<scriptgraph::ValueInputPin<cardgame::LocationID>>("Location");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
	}
	void CreateCardCommandNode::OnExec()
	{
		mySucceededOut->SetDefaultValue(false);

		cardgame::Game* game = GetGame();
		if (game == nullptr)
		{
			return;
		}

		std::string resource;
		if (not myResourceIn->Evaluate(&resource))
		{
			return;
		}

		cardgame::PlayerID playerId;
		if (not myPlayerIn->Evaluate(&playerId))
		{
			return;
		}

		cardgame::LocationID locationId;
		if (not myLocationIn->Evaluate(&locationId))
		{
			return;
		}

		const cardgame::Command command = {
			.Type = cardgame::COMMAND_CREATE_CARD,
			.Command = {
				.CreateCard = {
					.Owner = playerId,
					.Location = locationId,
					.FactoryID = CommonUtilities::StringHash(resource)
				}
			}
		};

		mySucceededOut->SetDefaultValue(game->PushCommand(command));
	}
}
