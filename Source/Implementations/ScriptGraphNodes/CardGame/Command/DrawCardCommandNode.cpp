#include "DrawCardCommandNode.h"
#include <Implementations/CardGame/Game.h>

namespace nodes
{
	DrawCardCommandNode::DrawCardCommandNode() :
		myPlayerIn(nullptr),
		mySucceededOut(nullptr)
	{
	}
	DrawCardCommandNode::~DrawCardCommandNode()
	{
	}

	void DrawCardCommandNode::OnInit()
	{
		CommandNode::OnInit();

		myPlayerIn = AddPin<scriptgraph::ValueInputPin<cardgame::PlayerID>>("Player");

		mySucceededOut = AddPin<scriptgraph::ValueOutputPin<bool>>("Succeeded");
	}
	void DrawCardCommandNode::OnExec()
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

		const cardgame::Player* player = game->GetPlayer(playerId);
		if (player == nullptr)
		{
			return;
		}

		const cardgame::LocationID deckId = player->GetDeckLocation();

		const cardgame::Location* deck = game->GetLocation(deckId);
		if (deck == nullptr)
		{
			return;
		}

		const size_t numCards = deck->GetNumCards();
		if (numCards == 0)
		{
			return;
		}

		const cardgame::Command rngCommand = {
			.Type = cardgame::COMMAND_GENERATE_RANDOM_UNIFORM_INTEGER,
			.Command = {
				.GenerateUniformRandomInteger = {
					.Min = 0,
					.Max = static_cast<int>(numCards) - 1
				}
			}
		};
		cardgame::Command::Result rngResult = {};

		if (not game->PushCommand(rngCommand, &rngResult))
		{
			return;
		}

		int cardIndex = rngResult.GenerateUniformRandomInteger.Number;

		cardgame::CardID card;
		if (deck->GetCards(&card, cardIndex, 1) != 1)
		{
			return;
		}

		const cardgame::Command drawCommand = {
			.Type = cardgame::COMMAND_MOVE_CARD,
			.Command = {
				.MoveCard = {
					.Card = card,
					.Location = player->GetHandLocation()
				}
			}
		};

		mySucceededOut->SetDefaultValue(game->PushCommand(drawCommand));
	}
}
