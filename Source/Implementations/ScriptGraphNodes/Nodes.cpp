#include "Nodes.h"

#include <Implementations/CardGame/Defines.h>

#include <Core/ScriptGraph/Pins/FlowPin.hpp>
#include <Core/ScriptGraph/Pins/ValuePin.hpp>

#include <Core/ScriptGraph/Nodes/EventNode.h>

#include "ConstantNode.hpp"

#include "Math/AdditionNode.hpp"
#include "Math/SubtractionNode.h"
#include "Math/MultiplicationNode.hpp"
#include "Math/DivisionNode.hpp"
#include "Math/ModulusNodeInt.hpp"
#include "Math/ModulusNodeFloat.hpp"
#include "Math/NotNode.hpp"
#include "Math/AndNode.hpp"
#include "Math/OrNode.hpp"

#include "Math/Comparison/EqualsNode.hpp"
#include "Math/Comparison/NotEqualsNode.hpp"
#include "Math/Comparison/GreaterThanNode.hpp"
#include "Math/Comparison/LessThanNode.hpp"

#include "Debug/PrintNode.hpp"

#include "Flow/IfNode.h"
#include "Flow/ForNode.h"
#include "Flow/WhileNode.h"

#include "String/StringFormatNode.h"
#include "String/ToStringNode.hpp"

#include "Conversion/CastNode.hpp"

#include "List/ConstructListNode.hpp"
#include "List/EmptyListNode.hpp"
#include "List/IndexListNode.hpp"
#include "List/SizeListNode.hpp"
#include "List/PushListNode.hpp"
#include "List/PopListNode.hpp"


#include "CardGame/Event/CardCreatedEventNode.h"
#include "CardGame/Event/CardEnteredEventNode.h"
#include "CardGame/Event/CardLeftEventNode.h"
#include "CardGame/Event/CardMovedEventNode.h"
#include "CardGame/Event/CardPlayedEventNode.h"
#include "CardGame/Event/CardRemovedEventNode.h"
#include "CardGame/Event/LocationCreatedEventNode.h"
#include "CardGame/Event/LocationRemovedEventNode.h"
#include "CardGame/Event/PlayerCreatedEventNode.h"
#include "CardGame/Event/PlayerDamagedEventNode.h"
#include "CardGame/Event/PlayerGainedResourcesEventNode.h"
#include "CardGame/Event/PlayerHealedEventNode.h"
#include "CardGame/Event/PlayerHealthChangedEventNode.h"
#include "CardGame/Event/PlayerLostResourcesEventNode.h"
#include "CardGame/Event/PlayerNameChangedEventNode.h"
#include "CardGame/Event/PlayerRemovedEventNode.h"
#include "CardGame/Event/PlayerResourcesChangedEventNode.h"
#include "CardGame/Event/TaskFinishedEventNode.h"
#include "CardGame/Event/TurnBeginEventNode.h"
#include "CardGame/Event/TurnEndEventNode.h"

#include "CardGame/Constant/CardConstantNode.h"

#include "CardGame/Command/AddPlayerResourcesCommandNode.h"
#include "CardGame/Command/CreateCardCommandNode.h"
#include "CardGame/Command/CreateLocationCommandNode.h"
#include "CardGame/Command/CreatePlayerCommandNode.h"
#include "CardGame/Command/DamagePlayerCommandNode.h"
#include "CardGame/Command/DrawCardCommandNode.h"
#include "CardGame/Command/EndTurnCommandNode.h"
#include "CardGame/Command/GenerateUniformRandomIntegerCommandNode.h"
#include "CardGame/Command/HealPlayerCommandNode.h"
#include "CardGame/Command/MoveCardCommandNode.h"
#include "CardGame/Command/PlayCardCommandNode.h"
#include "CardGame/Command/RemoveCardCommandNode.h"
#include "CardGame/Command/RemoveLocationCommandNode.h"
#include "CardGame/Command/RemovePlayerCommandNode.h"
#include "CardGame/Command/RemovePlayerResourcesCommandNode.h"
#include "CardGame/Command/SetPlayerNameCommandNode.h"

#include "CardGame/Card/DiscardCardNode.h"
#include "CardGame/Card/GetCardOwnerNode.h"
#include "CardGame/Card/GetCardLocationNode.h"
#include "CardGame/Card/IsCardInDeckNode.h"
#include "CardGame/Card/IsCardInDiscardNode.h"
#include "CardGame/Card/IsCardInHandNode.h"
#include "CardGame/Card/IsCardInPlayNode.h"

#include "CardGame/Player/GetPlayerDeckNode.h"
#include "CardGame/Player/GetPlayerDiscardNode.h"
#include "CardGame/Player/GetPlayerHandNode.h"
#include "CardGame/Player/GetPlayerPlayNode.h"

#include "CardGame/Task/SelectCardsTaskNode.h"

namespace nodes
{
	void RegisterTypes(scriptgraph::Context* aContext)
	{
		aContext->RegisterPinType<scriptgraph::ValueInputPin<std::string>>("VALUE_INPUT_PIN_STRING");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<char>>("VALUE_INPUT_PIN_CHAR");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<int>>("VALUE_INPUT_PIN_INT");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<float>>("VALUE_INPUT_PIN_FLOAT");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<bool>>("VALUE_INPUT_PIN_BOOL");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<cardgame::CardID>>("VALUE_INPUT_PIN_CARD_ID");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<cardgame::PlayerID>>("VALUE_INPUT_PIN_PLAYER_ID");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<cardgame::LocationID>>("VALUE_INPUT_PIN_LOCATION_ID");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<std::vector<std::string>>>("VALUE_INPUT_PIN_STRING_LIST");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<std::vector<char>>>("VALUE_INPUT_PIN_CHAR_LIST");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<std::vector<int>>>("VALUE_INPUT_PIN_INT_LIST");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<std::vector<float>>>("VALUE_INPUT_PIN_FLOAT_LIST");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<std::vector<bool>>>("VALUE_INPUT_PIN_BOOL_LIST");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<std::vector<cardgame::CardID>>>("VALUE_INPUT_PIN_CARD_ID_LIST");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<std::vector<cardgame::PlayerID>>>("VALUE_INPUT_PIN_PLAYER_ID_LIST");
		aContext->RegisterPinType<scriptgraph::ValueInputPin<std::vector<cardgame::LocationID>>>("VALUE_INPUT_PIN_LOCATION_ID_LIST");

		aContext->RegisterPinType<scriptgraph::ValueOutputPin<std::string>>("VALUE_OUTPUT_PIN_STRING");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<char>>("VALUE_OUTPUT_PIN_CHAR");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<int>>("VALUE_OUTPUT_PIN_INT");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<float>>("VALUE_OUTPUT_PIN_FLOAT");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<bool>>("VALUE_OUTPUT_PIN_BOOL");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<cardgame::CardID>>("VALUE_OUTPUT_PIN_CARD_ID");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<cardgame::PlayerID>>("VALUE_OUTPUT_PIN_PLAYER_ID");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<cardgame::LocationID>>("VALUE_OUTPUT_PIN_LOCATION_ID");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<std::vector<std::string>>>("VALUE_OUTPUT_PIN_STRING_LIST");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<std::vector<char>>>("VALUE_OUTPUT_PIN_CHAR_LIST");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<std::vector<int>>>("VALUE_OUTPUT_PIN_INT_LIST");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<std::vector<float>>>("VALUE_OUTPUT_PIN_FLOAT_LIST");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<std::vector<bool>>>("VALUE_OUTPUT_PIN_BOOL_LIST");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<std::vector<cardgame::CardID>>>("VALUE_OUTPUT_PIN_CARD_ID_LIST");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<std::vector<cardgame::PlayerID>>>("VALUE_OUTPUT_PIN_PLAYER_ID_LIST");
		aContext->RegisterPinType<scriptgraph::ValueOutputPin<std::vector<cardgame::LocationID>>>("VALUE_OUTPUT_PIN_LOCATION_ID_LIST");


		aContext->RegisterPinType<scriptgraph::FlowInputPin>("FLOW_INPUT_PIN");
		aContext->RegisterPinType<scriptgraph::FlowOutputPin>("FLOW_OUTPUT_PIN");



		aContext->RegisterNodeType<scriptgraph::EventNode>("EVENT_NODE");


		aContext->RegisterNodeType<ConstantNode<std::string>>("CONSTANT_NODE_STRING");
		aContext->RegisterNodeType<ConstantNode<char>>("CONSTANT_NODE_CHAR");
		aContext->RegisterNodeType<ConstantNode<int>>("CONSTANT_NODE_INT");
		aContext->RegisterNodeType<ConstantNode<float>>("CONSTANT_NODE_FLOAT");
		aContext->RegisterNodeType<ConstantNode<bool>>("CONSTANT_NODE_BOOL");


		aContext->RegisterNodeType<AdditionNode<int>>("ADDITION_NODE_INT");
		aContext->RegisterNodeType<AdditionNode<float>>("ADDITION_NODE_FLOAT");

		aContext->RegisterNodeType<SubtractionNode<int>>("SUBTRACTION_NODE_INT");
		aContext->RegisterNodeType<SubtractionNode<float>>("SUBTRACTION_NODE_FLOAT");

		aContext->RegisterNodeType<MultiplicationNode<int>>("MULTIPLICATION_NODE_INT");
		aContext->RegisterNodeType<MultiplicationNode<float>>("MULTIPLICATION_NODE_FLOAT");

		aContext->RegisterNodeType<DivisionNode<int>>("DIVISION_NODE_INT");
		aContext->RegisterNodeType<DivisionNode<float>>("DIVISION_NODE_FLOAT");

		aContext->RegisterNodeType<ModulusNodeInt<int>>("MODULUS_NODE_INT");
		aContext->RegisterNodeType<ModulusNodeFloat<float>>("MODULUS_NODE_FLOAT");

		aContext->RegisterNodeType<NotNode>("NOT_NODE_BOOL");
		aContext->RegisterNodeType<AndNode<bool, bool, bool>>("AND_NODE_BOOL");
		aContext->RegisterNodeType<OrNode<bool, bool, bool>>("OR_NODE_BOOL");


		aContext->RegisterNodeType<EqualsNode<std::string>>("EQUALS_NODE_STRING");
		aContext->RegisterNodeType<NotEqualsNode<std::string>>("NOT_EQUALS_NODE_STRING");
		aContext->RegisterNodeType<LessThanNode<std::string>>("LESSER_THAN_NODE_STRING");
		aContext->RegisterNodeType<GreaterThanNode<std::string>>("GREATER_THAN_NODE_STRING");
		
		aContext->RegisterNodeType<EqualsNode<char>>("EQUALS_NODE_CHAR");
		aContext->RegisterNodeType<LessThanNode<char>>("LESSER_THAN_NODE_CHAR");
		aContext->RegisterNodeType<NotEqualsNode<char>>("NOT_EQUALS_NODE_CHAR");
		aContext->RegisterNodeType<GreaterThanNode<char>>("GREATER_THAN_NODE_CHAR");

		aContext->RegisterNodeType<EqualsNode<int>>("EQUALS_NODE_INT");
		aContext->RegisterNodeType<NotEqualsNode<int>>("NOT_EQUALS_NODE_INT");
		aContext->RegisterNodeType<LessThanNode<int>>("LESSER_THAN_NODE_INT");
		aContext->RegisterNodeType<GreaterThanNode<int>>("GREATER_THAN_NODE_INT");

		aContext->RegisterNodeType<EqualsNode<float>>("EQUALS_NODE_FLOAT");
		aContext->RegisterNodeType<NotEqualsNode<float>>("NOT_EQUALS_NODE_FLOAT");
		aContext->RegisterNodeType<LessThanNode<float>>("LESSER_THAN_NODE_FLOAT");
		aContext->RegisterNodeType<GreaterThanNode<float>>("GREATER_THAN_NODE_FLOAT");

		aContext->RegisterNodeType<EqualsNode<bool>>("EQUALS_NODE_BOOL");
		aContext->RegisterNodeType<NotEqualsNode<bool>>("NOT_EQUALS_NODE_BOOL");

		aContext->RegisterNodeType<EqualsNode<cardgame::PlayerID>>("EQUALS_NODE_PLAYER");
		aContext->RegisterNodeType<NotEqualsNode<cardgame::PlayerID>>("NOT_EQUALS_NODE_PLAYER");
		aContext->RegisterNodeType<LessThanNode<cardgame::PlayerID>>("LESSER_THAN_NODE_PLAYER");
		aContext->RegisterNodeType<GreaterThanNode<cardgame::PlayerID>>("GREATER_THAN_NODE_PLAYER");

		aContext->RegisterNodeType<EqualsNode<cardgame::CardID>>("EQUALS_NODE_CARD");
		aContext->RegisterNodeType<NotEqualsNode<cardgame::CardID>>("NOT_EQUALS_NODE_CARD");
		aContext->RegisterNodeType<LessThanNode<cardgame::CardID>>("LESSER_THAN_NODE_CARD");
		aContext->RegisterNodeType<GreaterThanNode<cardgame::CardID>>("GREATER_THAN_NODE_CARD");

		aContext->RegisterNodeType<EqualsNode<cardgame::LocationID>>("EQUALS_NODE_LOCATION");
		aContext->RegisterNodeType<NotEqualsNode<cardgame::LocationID>>("NOT_EQUALS_NODE_LOCATION");
		aContext->RegisterNodeType<LessThanNode<cardgame::LocationID>>("LESSER_THAN_NODE_LOCATION");
		aContext->RegisterNodeType<GreaterThanNode<cardgame::LocationID>>("GREATER_THAN_NODE_LOCATION");


		aContext->RegisterNodeType<PrintNode>("PRINT_NODE");


		aContext->RegisterNodeType<IfNode>("IF_NODE");
		aContext->RegisterNodeType<ForNode>("FOR_NODE");
		aContext->RegisterNodeType<WhileNode>("WHILE_NODE");


		aContext->RegisterNodeType<StringFormatNode>("FORMAT_NODE");


		aContext->RegisterNodeType<CastNode<std::string, char>>("CAST_NODE_STRING_TO_CHAR");
		aContext->RegisterNodeType<CastNode<std::string, int>>("CAST_NODE_STRING_TO_INT");
		aContext->RegisterNodeType<CastNode<std::string, float>>("CAST_NODE_STRING_TO_FLOAT");
		aContext->RegisterNodeType<CastNode<std::string, bool>>("CAST_NODE_STRING_TO_BOOL");

		aContext->RegisterNodeType<CastNode<char, std::string>>("CAST_NODE_CHAR_TO_STRING");
		aContext->RegisterNodeType<CastNode<char, int>>("CAST_NODE_CHAR_TO_INT");
		aContext->RegisterNodeType<CastNode<char, float>>("CAST_NODE_CHAR_TO_FLOAT");
		aContext->RegisterNodeType<CastNode<char, bool>>("CAST_NODE_CHAR_TO_BOOL");

		aContext->RegisterNodeType<CastNode<int, std::string>>("CAST_NODE_INT_TO_STRING");
		aContext->RegisterNodeType<CastNode<int, char>>("CAST_NODE_INT_TO_CHAR");
		aContext->RegisterNodeType<CastNode<int, float>>("CAST_NODE_INT_TO_FLOAT");
		aContext->RegisterNodeType<CastNode<int, bool>>("CAST_NODE_INT_TO_BOOL");

		aContext->RegisterNodeType<CastNode<float, std::string>>("CAST_NODE_FLOAT_TO_STRING");
		aContext->RegisterNodeType<CastNode<float, char>>("CAST_NODE_FLOAT_TO_CHAR");
		aContext->RegisterNodeType<CastNode<float, int>>("CAST_NODE_FLOAT_TO_INT");
		aContext->RegisterNodeType<CastNode<float, bool>>("CAST_NODE_FLOAT_TO_BOOL");

		aContext->RegisterNodeType<CastNode<bool, std::string>>("CAST_NODE_BOOL_TO_STRING");
		aContext->RegisterNodeType<CastNode<bool, char>>("CAST_NODE_BOOL_TO_CHAR");
		aContext->RegisterNodeType<CastNode<bool, int>>("CAST_NODE_BOOL_TO_INT");
		aContext->RegisterNodeType<CastNode<bool, float>>("CAST_NODE_BOOL_TO_FLOAT");


		aContext->RegisterNodeType<ConstructListNode<std::string>>("CONSTRUCT_LIST_NODE_STRING");
		aContext->RegisterNodeType<ConstructListNode<char>>("CONSTRUCT_LIST_NODE_CHAR");
		aContext->RegisterNodeType<ConstructListNode<int>>("CONSTRUCT_LIST_NODE_INT");
		aContext->RegisterNodeType<ConstructListNode<float>>("CONSTRUCT_LIST_NODE_FLOAT");
		aContext->RegisterNodeType<ConstructListNode<bool>>("CONSTRUCT_LIST_NODE_BOOL");

		aContext->RegisterNodeType<EmptyListNode<std::string>>("IS_EMPTY_LIST_NODE_STRING");
		aContext->RegisterNodeType<EmptyListNode<char>>("IS_EMPTY_LIST_NODE_CHAR");
		aContext->RegisterNodeType<EmptyListNode<int>>("IS_EMPTY_LIST_NODE_INT");
		aContext->RegisterNodeType<EmptyListNode<float>>("IS_EMPTY_LIST_NODE_FLOAT");
		aContext->RegisterNodeType<EmptyListNode<bool>>("IS_EMPTY_LIST_NODE_BOOL");

		aContext->RegisterNodeType<IndexListNode<std::string>>("INDEX_LIST_NODE_STRING");
		aContext->RegisterNodeType<IndexListNode<char>>("INDEX_LIST_NODE_CHAR");
		aContext->RegisterNodeType<IndexListNode<int>>("INDEX_LIST_NODE_INT");
		aContext->RegisterNodeType<IndexListNode<float>>("INDEX_LIST_NODE_FLOAT");
		aContext->RegisterNodeType<IndexListNode<bool>>("INDEX_LIST_NODE_BOOL");

		aContext->RegisterNodeType<SizeListNode<std::string>>("SIZE_LIST_NODE_STRING");
		aContext->RegisterNodeType<SizeListNode<char>>("SIZE_LIST_NODE_CHAR");
		aContext->RegisterNodeType<SizeListNode<int>>("SIZE_LIST_NODE_INT");
		aContext->RegisterNodeType<SizeListNode<float>>("SIZE_LIST_NODE_FLOAT");
		aContext->RegisterNodeType<SizeListNode<bool>>("SIZE_LIST_NODE_BOOL");

		aContext->RegisterNodeType<PushListNode<std::string>>("PUSH_LIST_NODE_STRING");
		aContext->RegisterNodeType<PushListNode<char>>("PUSH_LIST_NODE_CHAR");
		aContext->RegisterNodeType<PushListNode<int>>("PUSH_LIST_NODE_INT");
		aContext->RegisterNodeType<PushListNode<float>>("PUSH_LIST_NODE_FLOAT");
		aContext->RegisterNodeType<PushListNode<bool>>("PUSH_LIST_NODE_BOOL");

		aContext->RegisterNodeType<PopListNode<std::string>>("POP_LIST_NODE_STRING");
		aContext->RegisterNodeType<PopListNode<char>>("POP_LIST_NODE_CHAR");
		aContext->RegisterNodeType<PopListNode<int>>("POP_LIST_NODE_INT");
		aContext->RegisterNodeType<PopListNode<float>>("POP_LIST_NODE_FLOAT");
		aContext->RegisterNodeType<PopListNode<bool>>("POP_LIST_NODE_BOOL");


		aContext->RegisterNodeType<CardCreatedEventNode>("CARD_CREATED_EVENT_NODE");
		aContext->RegisterNodeType<CardEnteredEventNode>("CARD_ENTERED_EVENT_NODE");
		aContext->RegisterNodeType<CardLeftEventNode>("CARD_LEFT_EVENT_NODE");
		aContext->RegisterNodeType<CardMovedEventNode>("CARD_MOVED_EVENT_NODE");
		aContext->RegisterNodeType<CardPlayedEventNode>("CARD_PLAYED_EVENT_NODE");
		aContext->RegisterNodeType<CardRemovedEventNode>("CARD_REMOVED_EVENT_NODE");
		aContext->RegisterNodeType<LocationCreatedEventNode>("LOCATION_CREATED_EVENT_NODE");
		aContext->RegisterNodeType<LocationRemovedEventNode>("LOCATION_REMOVED_EVENT_NODE");
		aContext->RegisterNodeType<PlayerCreatedEventNode>("PLAYER_CREATED_EVENT_NODE");
		aContext->RegisterNodeType<PlayerDamagedEventNode>("PLAYER_DAMAGED_EVENT_NODE");
		aContext->RegisterNodeType<PlayerGainedResourcesEventNode>("PLAYER_GAINED_RESOURCES_EVENT_NODE");
		aContext->RegisterNodeType<PlayerHealedEventNode>("PLAYER_HEALED_EVENT_NODE");
		aContext->RegisterNodeType<PlayerHealthChangedEventNode>("PLAYER_HEALTH_CHANGED_EVENT_NODE");
		aContext->RegisterNodeType<PlayerLostResourcesEventNode>("PLAYER_LOST_RESOURCES_EVENT_NODE");
		aContext->RegisterNodeType<PlayerNameChangedEventNode>("PLAYER_NAME_CHANGED_EVENT_NODE");
		aContext->RegisterNodeType<PlayerRemovedEventNode>("PLAYER_REMOVED_EVENT_NODE");
		aContext->RegisterNodeType<PlayerResourcesChangedEventNode>("PLAYER_RESOURCES_CHANGED_EVENT_NODE");
		aContext->RegisterNodeType<TaskFinishedEventNode>("TASK_FINISHED_EVENT_NODE");
		aContext->RegisterNodeType<TurnBeginEventNode>("TURN_BEGIN_EVENT_NODE");
		aContext->RegisterNodeType<TurnEndEventNode>("TURN_END_EVENT_NODE");

		aContext->RegisterNodeType<CardConstantNode>("CARD_CONSTANT_NODE");

		aContext->RegisterNodeType<AddPlayerResourcesCommandNode>("ADD_PLAYER_RESOURCES_COMMAND_NODE");
		aContext->RegisterNodeType<CreateCardCommandNode>("CREATE_CARD_COMMAND_NODE");
		aContext->RegisterNodeType<CreateLocationCommandNode>("CREATE_LOCATION_COMMAND_NODE");
		aContext->RegisterNodeType<CreatePlayerCommandNode>("CREATE_PLAYER_COMMAND_NODE");
		aContext->RegisterNodeType<DamagePlayerCommandNode>("DAMAGE_PLAYER_COMMAND_NODE");
		aContext->RegisterNodeType<DrawCardCommandNode>("DRAW_CARD_COMMAND_NODE");
		aContext->RegisterNodeType<EndTurnCommandNode>("END_TURN_COMMAND_NODE");
		aContext->RegisterNodeType<GenerateUniformRandomIntegerCommandNode>("GENERATE_UNIFORM_RANDOM_INTEGER_COMMAND_NODE");
		aContext->RegisterNodeType<HealPlayerCommandNode>("HEAL_PLAYER_COMMAND_NODE");
		aContext->RegisterNodeType<MoveCardCommandNode>("MOVE_CARD_COMMAND_NODE");
		aContext->RegisterNodeType<PlayCardCommandNode>("PLAY_CARD_COMMAND_NODE");
		aContext->RegisterNodeType<RemoveCardCommandNode>("REMOVE_CARD_COMMAND_NODE");
		aContext->RegisterNodeType<RemoveLocationCommandNode>("REMOVE_LOCATION_COMMAND_NODE");
		aContext->RegisterNodeType<RemovePlayerCommandNode>("REMOVE_PLAYER_COMMAND_NODE");
		aContext->RegisterNodeType<RemovePlayerResourcesCommandNode>("REMOVE_PLAYER_RESOURCES_COMMAND_NODE");
		aContext->RegisterNodeType<SetPlayerNameCommandNode>("SET_PLAYER_NAME_COMMAND_NODE");

		//aContext->RegisterNodeType<DiscardCardNode>("DISCARD_CARD_COMMAND_NODE");
		aContext->RegisterNodeType<GetCardOwnerNode>("GET_CARD_OWNER_NODE");
		aContext->RegisterNodeType<GetCardLocationNode>("GET_CARD_LOCATION_NODE");
		aContext->RegisterNodeType<IsCardInDeckNode>("IS_CARD_IN_DECK_NODE");
		aContext->RegisterNodeType<IsCardInDiscardNode>("IS_CARD_IN_DISCARD_NODE");
		aContext->RegisterNodeType<IsCardInHandNode>("IS_CARD_IN_HAND_NODE");
		aContext->RegisterNodeType<IsCardInPlayNode>("IS_CARD_IN_PLAY_NODE");

		aContext->RegisterNodeType<GetPlayerDeckNode>("GET_PLAYER_DECK_NODE");
		aContext->RegisterNodeType<GetPlayerDiscardNode>("GET_PLAYER_DISCARD_NODE");
		aContext->RegisterNodeType<GetPlayerHandNode>("GET_PLAYER_HAND_NODE");
		aContext->RegisterNodeType<GetPlayerPlayNode>("GET_PLAYER_PLAY_NODE");

		aContext->RegisterNodeType<SelectCardsTaskNode>("SELECT_CARDS_TASK_NODE");
	}
}
