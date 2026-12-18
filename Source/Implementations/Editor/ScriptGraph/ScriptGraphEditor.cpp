#include "Editor.pch.h"
#include "ScriptGraphEditor.h"

#include <Core/CommonUtilities/Serialization/Serialization.hpp>
#include <Core/CommonUtilities/Serialization/StreamWrapper.hpp>

#include <Core/ScriptGraph/ScriptGraph.h>

#include <Core/Assets/AssetManager.h>

#include <Core/GraphicsEngine/Assets/TextureAsset.h>

#include <Core/RenderHardwareInterface/imgui.h>

#include <Core/imgui/imgui.h>
#include <Core/imgui/misc/cpp/imgui_stdlib.h>

#include <Core/imgui-node-editor/imgui_node_editor.h>

#include <ranges>

#include <Implementations/ScriptGraphNodes/Nodes.h>

#include <Implementations/CardGame/Game.h>

// Nodes
#include <Core/ScriptGraph/Nodes/EventNode.h>

#include <Implementations/ScriptGraphNodes/ConstantNode.hpp>

#include <Implementations/ScriptGraphNodes/Math/AdditionNode.hpp>
#include <Implementations/ScriptGraphNodes/Math/SubtractionNode.h>
#include <Implementations/ScriptGraphNodes/Math/MultiplicationNode.hpp>
#include <Implementations/ScriptGraphNodes/Math/DivisionNode.hpp>
#include <Implementations/ScriptGraphNodes/Math/ModulusNodeInt.hpp>
#include <Implementations/ScriptGraphNodes/Math/ModulusNodeFloat.hpp>
#include <Implementations/ScriptGraphNodes/Math/NotNode.hpp>

#include <Implementations/ScriptGraphNodes/Math/Comparison/EqualsNode.hpp>
#include <Implementations/ScriptGraphNodes/Math/Comparison/NotEqualsNode.hpp>
#include <Implementations/ScriptGraphNodes/Math/Comparison/GreaterThanNode.hpp>
#include <Implementations/ScriptGraphNodes/Math/Comparison/LessThanNode.hpp>

#include <Implementations/ScriptGraphNodes/Debug/PrintNode.hpp>

#include <Implementations/ScriptGraphNodes/Flow/IfNode.h>
#include <Implementations/ScriptGraphNodes/Flow/ForNode.h>
#include <Implementations/ScriptGraphNodes/Flow/WhileNode.h>

#include <Implementations/ScriptGraphNodes/String/StringFormatNode.h>
#include <Implementations/ScriptGraphNodes/String/ToStringNode.hpp>

#include <Implementations/ScriptGraphNodes/Conversion/CastNode.hpp>

// Card Game nodes.
#include <Implementations/ScriptGraphNodes/CardGame/Event/CardEnteredEventNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Event/CardLeftEventNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Event/CardMovedEventNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Event/CardPlayedEventNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Event/TaskFinishedEventNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Event/TurnBeginEventNode.h>

#include <Implementations/ScriptGraphNodes/CardGame/Command/AddPlayerResourcesCommandNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Command/CreateCardCommandNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Command/DamagePlayerCommandNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Command/DrawCardCommandNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Command/HealPlayerCommandNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Command/MoveCardCommandNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Command/RemoveCardCommandNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Command/RemovePlayerResourcesCommandNode.h>

#include <Implementations/ScriptGraphNodes/CardGame/Constant/CardConstantNode.h>

#include <Implementations/ScriptGraphNodes/CardGame/Player/GetPlayerDeckNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Player/GetPlayerDiscardNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Player/GetPlayerHandNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Player/GetPlayerplayNode.h>

#include <Implementations/ScriptGraphNodes/CardGame/Card/DiscardCardNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Card/GetCardOwnerNode.h>
#include <Implementations/ScriptGraphNodes/CardGame/Card/GetCardLocationNode.h>

#include <Implementations/ScriptGraphNodes/CardGame/Task/SelectCardsTaskNode.h>

namespace editor
{
	template<class _Func>
	static void IterateNodes(scriptgraph::ScriptGraph& aScriptGraph, _Func aFunc)
	{
		scriptgraph::Node* nodes[16];
		size_t nodeCursor = 0;
		size_t numNodes = 0;

		do
		{
			numNodes = aScriptGraph.GetNodes(nodes, nodeCursor, 16);

			for (size_t j = 0; j < numNodes; j++)
			{
				scriptgraph::Node& node = *nodes[j];

				aFunc(node);
			}

			nodeCursor += numNodes;
		} while (numNodes == 16);
	}

	template<class _Func>
	static void IteratePins(scriptgraph::Node& aNode, _Func aFunc)
	{
		scriptgraph::Pin* pins[16];
		size_t pinCursor = 0;
		size_t numPins = 0;

		do
		{
			numPins = aNode.GetPins(pins, pinCursor, 16);

			for (size_t j = 0; j < numPins; j++)
			{
				scriptgraph::Pin& pin = *pins[j];

				aFunc(pin);
			}

			pinCursor += numPins;
		} while (numPins == 16);
	}

	void ScriptGraphEditor::EventNodeEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData)
	{
		scriptgraph::EventNode* node = static_cast<scriptgraph::EventNode*>(aData.Node);

		if (ImGui::Button("Run"))
		{
			node->Run();
		}
		ImGui::SameLine();

		std::string string = node->GetEvent();

		const float inputWidth = std::max(ImGui::CalcTextSize(string.c_str()).x + ImGui::GetFontSize(), ImGui::GetFontSize() * 5.f);
		ImGui::SetNextItemWidth(inputWidth);
		if (ImGui::InputText("##Value", &string))
		{
			if (string.length() >= scriptgraph::EventNode::MAX_LENGTH_EVENT_NAME)
			{
				string.resize(scriptgraph::EventNode::MAX_LENGTH_EVENT_NAME);
			}
			aData.Editor->RemoveEvent(node->GetEvent());
			node->SetEvent(string);
			aData.Editor->AddEvent(string);
		}
	}

	static void ConstantStringNodeEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData)
	{
		nodes::ConstantNode<std::string>* node = static_cast<nodes::ConstantNode<std::string>*>(aData.Node);

		std::string string = node->GetValue();

		const float inputWidth = std::max(ImGui::CalcTextSize(string.c_str()).x + ImGui::GetFontSize(), ImGui::GetFontSize() * 5.f);
		ImGui::SetNextItemWidth(inputWidth);
		if (ImGui::InputText("##Value", &string))
		{
			node->SetValue(std::move(string));
		}
	}

	static void ConstantCharNodeEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData)
	{
		nodes::ConstantNode<char>* node = static_cast<nodes::ConstantNode<char>*>(aData.Node);

		char c = node->GetValue();

		const float inputWidth = ImGui::GetFontSize();
		ImGui::SetNextItemWidth(inputWidth);
		if (ImGui::InputText("##Value", &c, 1))
		{
			node->SetValue(c);
		}
	}

	static void ConstantIntNodeEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData)
	{
		nodes::ConstantNode<int>* node = static_cast<nodes::ConstantNode<int>*>(aData.Node);

		int number = node->GetValue();

		const float inputWidth = 10.f * ImGui::GetFontSize();
		ImGui::SetNextItemWidth(inputWidth);
		if (ImGui::InputInt("##Value", &number))
		{
			node->SetValue(number);
		}
	}

	static void ConstantFloatNodeEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData)
	{
		nodes::ConstantNode<float>* node = static_cast<nodes::ConstantNode<float>*>(aData.Node);

		float number = node->GetValue();

		const float inputWidth = 10.f * ImGui::GetFontSize();
		ImGui::SetNextItemWidth(inputWidth);
		if (ImGui::InputFloat("##Value", &number))
		{
			node->SetValue(number);
		}
	}

	static void ConstantBoolNodeEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData)
	{
		nodes::ConstantNode<bool>* node = static_cast<nodes::ConstantNode<bool>*>(aData.Node);

		bool value = node->GetValue();

		if (ImGui::Checkbox("##Value", &value))
		{
			node->SetValue(value);
		}
		ImGui::SameLine();
		ImGui::Text(value ? "True" : "False");
	}

	static void FormatNodeEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData)
	{
		nodes::StringFormatNode* node = static_cast<nodes::StringFormatNode*>(aData.Node);

		ImGui::PushStyleVarX(ImGuiStyleVar_ItemSpacing, 0.f);
		if (ImGui::Button("+"))
		{
			node->AddArgument();
		}
		ImGui::SameLine();
		if (ImGui::Button("-"))
		{
			node->RemoveArgument();
		}
		ImGui::PopStyleVar();
	}


	struct ScriptGraphEditorMetaData
	{
		struct NodeData
		{
			scriptgraph::NodeId Id;
			CommonUtilities::Vector2f Position;
		};

		std::vector<NodeData> Nodes;
	};

	NBS_DEFINE_TYPE(
		ScriptGraphEditorMetaData::NodeData,
		Id,
		Position
	);

	NBS_DEFINE_TYPE(
		ScriptGraphEditorMetaData,
		Nodes
	);

	ScriptGraphEditor::ScriptGraphEditor() :
		myEditorContext(nullptr),
		myInvalidNodeData({}),
		myInvalidPinData({})
	{
	}
	ScriptGraphEditor::~ScriptGraphEditor()
	{
	}

	void ScriptGraphEditor::Initialize()
	{
		constexpr CommonUtilities::Vector4f invalidColor = { 1.f, 0.f, 1.f, 16.f };
		constexpr CommonUtilities::Vector4f eventColor = { 0.8f, 0.8f, 0.8f, 1.f };
		constexpr CommonUtilities::Vector4f constantColor = { 1.f, 0.25f, 0.25f, 1.f };
		constexpr CommonUtilities::Vector4f mathColor = { 1.f, 0.25f, 0.25f, 1.f };
		constexpr CommonUtilities::Vector4f debugColor = { 0.25f, 1.f, 0.25f, 1.f };
		constexpr CommonUtilities::Vector4f flowColor = { 0.25f, 0.25f, 1.f, 1.f };
		constexpr CommonUtilities::Vector4f stringColor = { 0.75f, 0.f, 0.5f, 1.f };
		constexpr CommonUtilities::Vector4f conversionColor = { 0.f, 0.75f, 0.5f, 1.f };
		constexpr CommonUtilities::Vector4f commandColor = { 0.f, 0.5f, 0.75f, 1.f };
		constexpr CommonUtilities::Vector4f cardColor = { 0.75f, 0.75f, 0.f, 1.f };
		constexpr CommonUtilities::Vector4f playerColor = { 0.75f, 0.0f, 0.75f, 1.f };
		constexpr CommonUtilities::Vector4f locationColor = { 0.f, 0.75f, 0.75f, 1.f };

		constexpr CommonUtilities::Vector4f flowPinColor = { 1.f, 1.f, 1.f, 1.f };

		constexpr CommonUtilities::Vector4f stringPinColor = { 0.75f, 0.f, 0.5f, 1.f };
		constexpr CommonUtilities::Vector4f charPinColor = { 1.f, 0.5f, 0.f, 1.f };
		constexpr CommonUtilities::Vector4f intPinColor = { 0.f, 0.25f, 1.f, 1.f };
		constexpr CommonUtilities::Vector4f floatPinColor = { 0.2f, 0.75f, 0.1f, 1.f };
		constexpr CommonUtilities::Vector4f boolPinColor = { 0.75f, 0.0f, 0.f, 1.f };
		constexpr CommonUtilities::Vector4f cardIdPinColor = { 0.75f, 0.75f, 0.f, 1.f };
		constexpr CommonUtilities::Vector4f playerIdPinColor = { 0.75f, 0.0f, 0.75f, 1.f };
		constexpr CommonUtilities::Vector4f locationIdPinColor = { 0.f, 0.75f, 0.75f, 1.f };

		myContext = std::make_unique<scriptgraph::Context>();

		// Registering node type in context.
		nodes::RegisterTypes(myContext.get());

		//#############################################
		// Initializing ScriptGraph Pins
		//#############################################

		struct __PinIconSet
		{
			const TextureAsset* LinkedIcon;
			const TextureAsset* UnlinkedIcon;
			CommonUtilities::Vector2f AttachmentPoint;
		};

		const __PinIconSet valueInputPinIconSet = {
			.LinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/value_input_linked_pin"),
			.UnlinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/value_input_unlinked_pin"),
			.AttachmentPoint = { 0.4f, 0.5f }
		};

		const __PinIconSet valueOutputPinIconSet = {
			.LinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/value_output_linked_pin"),
			.UnlinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/value_output_unlinked_pin"),
			.AttachmentPoint = { 0.6f, 0.5f }
		};

		const __PinIconSet flowInputPinIconSet = {
			.LinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/flow_linked_pin"),
			.UnlinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/flow_unlinked_pin"),
			.AttachmentPoint = { 0.45f, 0.5f }
		};

		const __PinIconSet flowOutputPinIconSet = {
			.LinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/flow_linked_pin"),
			.UnlinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/flow_unlinked_pin"),
			.AttachmentPoint = { 0.45f, 0.5f }
		};

#define REGISTER_VALUE_PIN(aValueType, aValueId, aColor) \
SetPinData(myContext->GetPinType<scriptgraph::ValueInputPin<aValueType>>(), _PinEditorData{ .UnlinkedIcon = valueInputPinIconSet.UnlinkedIcon, .LinkedIcon = valueInputPinIconSet.LinkedIcon, .IconAttachmentPoint = valueInputPinIconSet.AttachmentPoint, .Color = aColor }); \
SetPinData(myContext->GetPinType<scriptgraph::ValueOutputPin<aValueType>>(), _PinEditorData{ .UnlinkedIcon = valueOutputPinIconSet.UnlinkedIcon, .LinkedIcon = valueOutputPinIconSet.LinkedIcon, .IconAttachmentPoint = valueOutputPinIconSet.AttachmentPoint, .Color = aColor })

		REGISTER_VALUE_PIN(std::string, "STRING", stringPinColor);
		REGISTER_VALUE_PIN(char, "CHAR", charPinColor);
		REGISTER_VALUE_PIN(int, "INT", intPinColor);
		REGISTER_VALUE_PIN(float, "FLOAT", floatPinColor);
		REGISTER_VALUE_PIN(bool, "BOOL", boolPinColor);

		REGISTER_VALUE_PIN(cardgame::CardID, "CARD_ID", cardIdPinColor);
		REGISTER_VALUE_PIN(cardgame::PlayerID, "PLAYER_ID", playerIdPinColor);
		REGISTER_VALUE_PIN(cardgame::LocationID, "LOCATION_ID", locationIdPinColor);

#undef REGISTER_VALUE_PIN

		SetPinData(
			myContext->GetPinType<scriptgraph::FlowInputPin>(),
			_PinEditorData{
				.UnlinkedIcon = flowInputPinIconSet.UnlinkedIcon,
				.LinkedIcon = flowInputPinIconSet.LinkedIcon,
				.IconAttachmentPoint = flowInputPinIconSet.AttachmentPoint,
				.Color = flowPinColor
			}
		);
		SetPinData(
			myContext->GetPinType<scriptgraph::FlowOutputPin>(),
			_PinEditorData{
				.UnlinkedIcon = flowOutputPinIconSet.UnlinkedIcon,
				.LinkedIcon = flowOutputPinIconSet.LinkedIcon,
				.IconAttachmentPoint = flowOutputPinIconSet.AttachmentPoint,
				.Color = flowPinColor
			}
		);



		//#############################################
		// Initializing ScriptGraph Nodes
		//#############################################

#define REGISTER_NODE_TYPE(NodeIdentity, NodeName, Path, NodeColor, Callback) \
SetNodeData(myContext->GetNodeType<NodeIdentity>(), _NodeEditorData{ .Name = NodeName, .Color = NodeColor, .EditorCallback = Callback }); \
SetNodeContextMenuLocation(&myContextMenu, myContext->GetNodeType<NodeIdentity>(), Path)

#define PACK1(a1) a1
#define PACK2(a1, a2) a1, a2
#define PACK3(a1, a2, a3) a1, a2, a3

		REGISTER_NODE_TYPE(scriptgraph::EventNode, "Event", "Event", eventColor, &EventNodeEditorCallback);


		REGISTER_NODE_TYPE(nodes::ConstantNode<std::string>, "String Constant", "Constants", constantColor, &ConstantStringNodeEditorCallback);
		REGISTER_NODE_TYPE(nodes::ConstantNode<char>, "Char Constant", "Constants", constantColor, &ConstantCharNodeEditorCallback);
		REGISTER_NODE_TYPE(nodes::ConstantNode<int>, "Int Constant", "Constants", constantColor, &ConstantIntNodeEditorCallback);
		REGISTER_NODE_TYPE(nodes::ConstantNode<float>, "Float Constant", "Constants", constantColor, &ConstantFloatNodeEditorCallback);
		REGISTER_NODE_TYPE(nodes::ConstantNode<bool>, "Bool Constant", "Constants", constantColor, &ConstantBoolNodeEditorCallback);


		REGISTER_NODE_TYPE(nodes::AdditionNode<int>, "Int Add", "Math/Operations/Int", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::SubtractionNode<int>, "Int Subtract", "Math/Operations/Int", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::MultiplicationNode<int>, "Int Multiply", "Math/Operations/Int", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::DivisionNode<int>, "Int Divide", "Math/Operations/Int", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::ModulusNodeInt<int>, "Int Mod", "Math/Operations/Int", mathColor, nullptr);

		REGISTER_NODE_TYPE(nodes::AdditionNode<float>, "Float Add", "Math/Operations/Float", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::SubtractionNode<float>, "Float Subtract", "Math/Operations/Float", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::MultiplicationNode<float>, "Float Multiply", "Math/Operations/Float", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::DivisionNode<float>, "Float Divide", "Math/Operations/Float", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::ModulusNodeFloat<float>, "Float Mod", "Math/Operations/Float", mathColor, nullptr);


		REGISTER_NODE_TYPE(nodes::EqualsNode<std::string>, "String Equals", "Math/Comparison/String", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::NotEqualsNode<std::string>, "String Not Equals", "Math/Comparison/String", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::LessThanNode<std::string>, "String Less Than", "Math/Comparison/String", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GreaterThanNode<std::string>, "String Greater Than", "Math/Comparison/String", mathColor, nullptr);

		REGISTER_NODE_TYPE(nodes::EqualsNode<char>, "Char Equals", "Math/Comparison/Char", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::NotEqualsNode<char>, "Char Not Equals", "Math/Comparison/Char", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::LessThanNode<char>, "Char Less Than", "Math/Comparison/Char", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GreaterThanNode<char>, "Char Greater Than", "Math/Comparison/Char", mathColor, nullptr);

		REGISTER_NODE_TYPE(nodes::EqualsNode<int>, "Int Equals", "Math/Comparison/Int", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::NotEqualsNode<int>, "Int Not Equals", "Math/Comparison/Int", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::LessThanNode<int>, "Int Less Than", "Math/Comparison/Int", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GreaterThanNode<int>, "Int Greater Than", "Math/Comparison/Int", mathColor, nullptr);

		REGISTER_NODE_TYPE(nodes::EqualsNode<float>, "Float Equals", "Math/Comparison/Float", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::NotEqualsNode<float>, "Float Not Equals", "Math/Comparison/Float", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::LessThanNode<float>, "Float Less Than", "Math/Comparison/Float", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GreaterThanNode<float>, "Float Greater Than", "Math/Comparison/Float", mathColor, nullptr);

		REGISTER_NODE_TYPE(nodes::EqualsNode<bool>, "Bool Equals", "Math/Comparison/Bool", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::NotEqualsNode<bool>, "Float Not Equals", "Math/Comparison/Bool", mathColor, nullptr);


		REGISTER_NODE_TYPE(nodes::PrintNode, "Print", "Debug", debugColor, nullptr);


		REGISTER_NODE_TYPE(nodes::IfNode, "If", "Flow", flowColor, nullptr);
		REGISTER_NODE_TYPE(nodes::ForNode, "For", "Flow", flowColor, nullptr);
		REGISTER_NODE_TYPE(nodes::WhileNode, "While", "Flow", flowColor, nullptr);


		REGISTER_NODE_TYPE(nodes::StringFormatNode, "Format", "String", stringColor, &FormatNodeEditorCallback);


		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<std::string, char>), "String to Char", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<std::string, int>), "String to Int", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<std::string, float>), "String to Float", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<std::string, bool>), "String to Bool", "Conversion", conversionColor, nullptr);

		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<char, std::string>), "Char to String", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<char, int>), "Char to Int", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<char, float>), "Char to Float", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<char, bool>), "Char to Bool", "Conversion", conversionColor, nullptr);

		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<int, std::string>), "Int to String", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<int, char>), "Int to Char", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<int, float>), "Int to Float", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<int, bool>), "Int to Bool", "Conversion", conversionColor, nullptr);

		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<float, std::string>), "Float to String", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<float, char>), "Float to Char", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<float, int>), "Float to Int", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<float, bool>), "Float to Bool", "Conversion", conversionColor, nullptr);

		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<bool, std::string>), "Bool to String", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<bool, char>), "Bool to Char", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<bool, int>), "Bool to Int", "Conversion", conversionColor, nullptr);
		REGISTER_NODE_TYPE(PACK2(nodes::CastNode<bool, float>), "Bool to Float", "Conversion", conversionColor, nullptr);


		// Card Game Nodes
		REGISTER_NODE_TYPE(nodes::EqualsNode<cardgame::PlayerID>, "Player Equals", "Game/Comparison/Player", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::NotEqualsNode<cardgame::PlayerID>, "Player Not Equals", "Game/Comparison/Player", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::LessThanNode<cardgame::PlayerID>, "Player Less Than", "Game/Comparison/Player", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GreaterThanNode<cardgame::PlayerID>, "Player Greater Than", "Game/Comparison/Player", mathColor, nullptr);

		REGISTER_NODE_TYPE(nodes::EqualsNode<cardgame::CardID>, "Card Equals", "Game/Comparison/Card", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::NotEqualsNode<cardgame::CardID>, "Card Not Equals", "Game/Comparison/Card", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::LessThanNode<cardgame::CardID>, "Card Less Than", "Game/Comparison/Card", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GreaterThanNode<cardgame::CardID>, "Card Greater Than", "Game/Comparison/Card", mathColor, nullptr);

		REGISTER_NODE_TYPE(nodes::EqualsNode<cardgame::LocationID>, "Location Equals", "Game/Comparison/Location", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::NotEqualsNode<cardgame::LocationID>, "Location Not Equals", "Game/Comparison/Location", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::LessThanNode<cardgame::LocationID>, "Location Less Than", "Game/Comparison/Location", mathColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GreaterThanNode<cardgame::LocationID>, "Location Greater Than", "Game/Comparison/Location", mathColor, nullptr);



		REGISTER_NODE_TYPE(nodes::CardEnteredEventNode, "Card Entered Event", "Game/Event", eventColor, nullptr);
		REGISTER_NODE_TYPE(nodes::CardLeftEventNode, "Card Left Event", "Game/Event", eventColor, nullptr);
		REGISTER_NODE_TYPE(nodes::CardMovedEventNode, "Card Moved Event", "Game/Event", eventColor, nullptr);
		REGISTER_NODE_TYPE(nodes::CardPlayedEventNode, "Card Played Event", "Game/Event", eventColor, nullptr);
		REGISTER_NODE_TYPE(nodes::TaskFinishedEventNode, "Task Finished Event", "Game/Event", eventColor, nullptr);
		REGISTER_NODE_TYPE(nodes::TurnBeginEventNode, "Turn Begin Event", "Game/Event", eventColor, nullptr);

		REGISTER_NODE_TYPE(nodes::CardConstantNode, "Card Constant", "Game/Constant", constantColor, nullptr);

		REGISTER_NODE_TYPE(nodes::AddPlayerResourcesCommandNode, "Add Player Resources Command", "Game/Command", commandColor, nullptr);
		REGISTER_NODE_TYPE(nodes::CreateCardCommandNode, "Create Card Command", "Game/Command", commandColor, nullptr);
		REGISTER_NODE_TYPE(nodes::DamagePlayerCommandNode, "Damage Player Command", "Game/Command", commandColor, nullptr);
		REGISTER_NODE_TYPE(nodes::DrawCardCommandNode, "Draw Card Command", "Game/Command", commandColor, nullptr);
		REGISTER_NODE_TYPE(nodes::HealPlayerCommandNode, "Heal Player Command", "Game/Command", commandColor, nullptr);
		REGISTER_NODE_TYPE(nodes::MoveCardCommandNode, "Move Card Command", "Game/Command", commandColor, nullptr);
		REGISTER_NODE_TYPE(nodes::RemoveCardCommandNode, "Remove Card Command", "Game/Command", commandColor, nullptr);
		REGISTER_NODE_TYPE(nodes::RemovePlayerResourcesCommandNode, "Remove Player Resources Command", "Game/Command", commandColor, nullptr);

		REGISTER_NODE_TYPE(nodes::GetPlayerDeckNode, "Get Player Deck", "Game/Player", playerColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GetPlayerDiscardNode, "Get Player Discard", "Game/Player", playerColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GetPlayerHandNode, "Get Player Hand", "Game/Player", playerColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GetPlayerPlayNode, "Get Player Play", "Game/Player", playerColor, nullptr);

		REGISTER_NODE_TYPE(nodes::DiscardCardNode, "Destroy Card", "Game/Card", cardColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GetCardOwnerNode, "Get Card Owner", "Game/Card", cardColor, nullptr);
		REGISTER_NODE_TYPE(nodes::GetCardLocationNode, "Get Card Location", "Game/Card", cardColor, nullptr);

		REGISTER_NODE_TYPE(nodes::SelectCardsTaskNode, "Select Cards Task", "Game/Task", commandColor, nullptr);

		myScriptGraph = std::make_unique<scriptgraph::ScriptGraph>(myContext.get());

#undef REGISTER_NODE_TYPE

#undef PACK1
#undef PACK2
#undef PACK3



		//#############################################
		// Initializing invalid editor data
		//#############################################

		myInvalidNodeData = _NodeEditorData{
			.Name = "UNKNOWN",
			.Color = invalidColor
		};

		myInvalidPinData = _PinEditorData{
			.UnlinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/invalid_pin"),
			.LinkedIcon = assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/invalid_pin"),
			.IconAttachmentPoint = { 0.5f, 0.5f },
			.Color = invalidColor
		};



		//#############################################
		// Initializing NodeEditor
		//#############################################

		constexpr const char* settingsPath = "node_editor_settings.json";

		ax::NodeEditor::Config config = {};
		config.SettingsFile = settingsPath;
		myEditorContext = ax::NodeEditor::CreateEditor(&config);
	}

	bool ScriptGraphEditor::Begin()
	{
		ax::NodeEditor::EditorContext* oldEditor = ax::NodeEditor::GetCurrentEditor();
		ax::NodeEditor::SetCurrentEditor(myEditorContext);

		const bool result = ImGui::Begin("ScriptGraph Editor", NULL, ImGuiWindowFlags_MenuBar);

		if (result)
		{
			if (ImGui::BeginMenuBar())
			{
				if (ImGui::BeginMenu("File"))
				{
					if (ImGui::MenuItem("Open"))
					{
						OpenDialog();
					}
					if (ImGui::MenuItem("Save"))
					{
						SaveDialog();
					}
					ImGui::EndMenu();
				}

				if (ImGui::BeginMenu("ScriptGraph"))
				{
					if (ImGui::BeginMenu("Events", not myEvents.empty()))
					{
						for (const std::string& event : std::views::keys(myEvents))
						{
							if (ImGui::MenuItem(event.c_str()))
							{
								InvokeEvent(event);
							}
						}

						ImGui::EndMenu();
					}
					ImGui::EndMenu();
				}

				ImGui::EndMenuBar();
			}

			ax::NodeEditor::Begin("Node Editor");

			IterateNodes(
				*myScriptGraph,
				[&](scriptgraph::Node& aNode) {

					ImGui::PushID(&aNode);

					const _NodeEditorData& nodeData = GetNodeData(aNode.GetType());
					const float itemSpacingX = ImGui::GetStyle().ItemSpacing.x;

					float nodeMinRight = -INFINITY;

					//ax::NodeEditor::PushStyleColor(ax::NodeEditor::StyleColor_NodeBg, { nodeData.Color.x, nodeData.Color.y, nodeData.Color.z, nodeData.Color.w });
					const ax::NodeEditor::NodeId nodeId = ax::NodeEditor::NodeId(&aNode);
					ax::NodeEditor::BeginNode(nodeId);

					ImGui::TextUnformatted(nodeData.Name.c_str());
					nodeMinRight = std::max(nodeMinRight, ImGui::GetItemRectMax().x + itemSpacingX);

					const float headerBottom = ImGui::GetItemRectMax().y + 0.5f * ImGui::GetStyle().ItemSpacing.y;

					if (nodeData.EditorCallback != nullptr)
					{
						ImGui::BeginGroup();

						nodeData.EditorCallback(
							NodeEditorCallbackData{
								.Node = &aNode,
								.Editor = this
							}
						);

						ImGui::EndGroup();
						nodeMinRight = std::max(nodeMinRight, ImGui::GetItemRectMax().x + itemSpacingX);
					}

					// Input pins group
					ImGui::BeginGroup();

					{
						// This is to make sure group is not empty.
						// An empty group gets sized wrong.
						ImVec2 cursorPos = ImGui::GetCursorPos();
						ImGui::Dummy({ 0, 0 });
						ImGui::SetCursorPos(cursorPos);
					}

					IteratePins(
						aNode,
						[&](scriptgraph::Pin& aPin) {

							if (aPin.GetKind() != scriptgraph::PIN_KIND_INPUT)
							{
								return;
							}

							const _PinEditorData& pinData = GetPinData(aPin.GetType());

							const ax::NodeEditor::PinId pinId = ax::NodeEditor::PinId(&aPin);
							ax::NodeEditor::BeginPin(pinId, ax::NodeEditor::PinKind::Input);

							const TextureAsset* icon = nullptr;
							if (aPin.IsLinked())
							{
								icon = pinData.LinkedIcon;
							}
							else
							{
								icon = pinData.UnlinkedIcon;
							}

							ImTextureRef imIcon = {};
							if (icon != nullptr && graphics::ImGuiGetTextureRef(icon->ShaderResource.Get(), &imIcon))
							{
								const float fontSize = ImGui::GetFontSize();

								const ImVec4 color(pinData.Color);

								ImGui::ImageWithBg(imIcon, { fontSize, fontSize }, { 0.f, 0.f }, { 1.f, 1.f }, { 0.f, 0.f, 0.f, 0.f }, color);

								ImVec2 pinMin = ImGui::GetItemRectMin();
								pinMin.x -= 2.f;
								pinMin.y -= 2.f;

								ImVec2 pinMax = ImGui::GetItemRectMax();
								pinMax.x += 2.f;
								pinMax.y += 2.f;

								ax::NodeEditor::PinRect(pinMin, pinMax);
								ax::NodeEditor::PinPivotAlignment({ pinData.IconAttachmentPoint.x, pinData.IconAttachmentPoint.y });

								ImGui::SameLine();
							}

							ImGui::TextUnformatted(aPin.GetName());

							ax::NodeEditor::EndPin();

							if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
							{
								aPin.Unlink();
							}
						}
					);

					ImGui::EndGroup();
					nodeMinRight = std::max(nodeMinRight, ImGui::GetItemRectMax().x + itemSpacingX);

					ImGui::SameLine();

					// Output pins group
					ImGui::BeginGroup();

					const float fontSize = ImGui::GetFontSize();
					float maxOutputPinWidth = 0.f;
					// Measure longest pin name
					IteratePins(
						aNode,
						[&](scriptgraph::Pin& aPin) {
							if (aPin.GetKind() != scriptgraph::PIN_KIND_OUTPUT)
							{
								return;
							}
							maxOutputPinWidth = std::max(maxOutputPinWidth, ImGui::CalcTextSize(aPin.GetName()).x + itemSpacingX + fontSize);
						}
					);

					const float outputOffset = fontSize + std::max(ImGui::GetCursorPosX(), nodeMinRight - maxOutputPinWidth);

					IteratePins(
						aNode,
						[&](scriptgraph::Pin& aPin) {

							if (aPin.GetKind() != scriptgraph::PIN_KIND_OUTPUT)
							{
								return;
							}

							const _PinEditorData& pinData = GetPinData(aPin.GetType());

							const ax::NodeEditor::PinId pinId = ax::NodeEditor::PinId(&aPin);
							ax::NodeEditor::BeginPin(pinId, ax::NodeEditor::PinKind::Output);

							ImGui::SetCursorPosX(outputOffset + maxOutputPinWidth - ImGui::CalcTextSize(aPin.GetName()).x - itemSpacingX - fontSize);
							ImGui::TextUnformatted(aPin.GetName());

							const TextureAsset* icon = nullptr;
							if (aPin.IsLinked())
							{
								icon = pinData.LinkedIcon;
							}
							else
							{
								icon = pinData.UnlinkedIcon;
							}

							ImTextureRef imIcon = {};
							if (icon != nullptr && graphics::ImGuiGetTextureRef(icon->ShaderResource.Get(), &imIcon))
							{
								ImGui::SameLine();

								const ImVec4 color(pinData.Color);

								ImGui::ImageWithBg(imIcon, { fontSize, fontSize }, { 0.f, 0.f }, { 1.f, 1.f }, { 0.f, 0.f, 0.f, 0.f }, color);

								ImVec2 pinMin = ImGui::GetItemRectMin();
								pinMin.x -= 2.f;
								pinMin.y -= 2.f;

								ImVec2 pinMax = ImGui::GetItemRectMax();
								pinMax.x += 2.f;
								pinMax.y += 2.f;

								ax::NodeEditor::PinRect(pinMin, pinMax);
								ax::NodeEditor::PinPivotAlignment({ pinData.IconAttachmentPoint.x, pinData.IconAttachmentPoint.y });
							}

							ax::NodeEditor::EndPin();

							if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
							{
								aPin.Unlink();
							}
						}
					);

					ImGui::EndGroup();

					ax::NodeEditor::EndNode();
					//ax::NodeEditor::PopStyleColor();

					if (ImGui::IsItemVisible())
					{
						const ax::NodeEditor::Style& style = ax::NodeEditor::GetStyle();

						const float nodeBorderWidth = style.NodeBorderWidth;
						const float opacity = 0.25f;

						const ImVec2 nodePosition = ax::NodeEditor::GetNodePosition(nodeId);
						const ImVec2 nodeSize = ax::NodeEditor::GetNodeSize(nodeId);

						const ImVec2 min = { nodePosition.x + nodeBorderWidth, nodePosition.y + nodeBorderWidth };
						const ImVec2 max = { min.x + nodeSize.x - 2.f * nodeBorderWidth, headerBottom };

						ImDrawList* nodeBgDrawList = ax::NodeEditor::GetNodeBackgroundDrawList(nodeId);
						const ImU32 color = ImGui::ColorConvertFloat4ToU32(ImVec4(nodeData.Color * CommonUtilities::Vector4f(1.f, 1.f, 1.f, opacity)));
						nodeBgDrawList->AddRectFilled(min, max, color, ax::NodeEditor::GetStyle().NodeRounding, ImDrawFlags_RoundCornersTop);
					}

					ImGui::PopID();
				}
			);

			if (ax::NodeEditor::BeginCreate())
			{
				ax::NodeEditor::PinId start, end;
				if (ax::NodeEditor::QueryNewLink(&start, &end))
				{
					scriptgraph::Pin* firstPin = start.AsPointer<scriptgraph::Pin>();
					scriptgraph::Pin* secondPin = end.AsPointer<scriptgraph::Pin>();

					if (firstPin->CanLink(secondPin) && secondPin->CanLink(firstPin))
					{
						if (ax::NodeEditor::AcceptNewItem())
						{
							if (firstPin->Link(secondPin))
							{
								std::unique_ptr<_Link> link = std::make_unique<_Link>();
								link->First = firstPin->GetId();
								link->Second = secondPin->GetId();
								myLinks.push_back(std::move(link));
							}
						}
					}
				}

				//ax::NodeEditor::PinId pin;
				//if (ax::NodeEditor::QueryNewNode(&pin))
				//{

				//}
			}
			ax::NodeEditor::EndCreate();



			if (ax::NodeEditor::BeginDelete())
			{
				ax::NodeEditor::LinkId linkId;
				while (ax::NodeEditor::QueryDeletedLink(&linkId))
				{
					_Link* link = linkId.AsPointer<_Link>();

					scriptgraph::Pin* first = myScriptGraph->GetPin(link->First);
					scriptgraph::Pin* second = myScriptGraph->GetPin(link->Second);

					if (first == nullptr || second == nullptr)
					{
						continue;
					}

					if (not first->Unlink(second))
					{
						//TODO: Log error if unlinking fails.
					}

					std::erase_if(
						myLinks,
						[&link](const std::unique_ptr<_Link>& aOtherLink)
						{
							return aOtherLink.get() == link;
						}
					);
				}

				ax::NodeEditor::NodeId nodeId;
				while (ax::NodeEditor::QueryDeletedNode(&nodeId))
				{
					//TODO: Check if links attached to node are deleted first.
					scriptgraph::Node* node = nodeId.AsPointer<scriptgraph::Node>();

					// Erase all links to pins on this node.
					//IteratePins(
					//	*node,
					//	[&](scriptgraph::Pin& aPin)
					//	{
					//		if (aPin.IsLinked())
					//		{
					//			auto it = myLinks.begin();
					//			while (it != myLinks.end())
					//			{
					//				_Link& link = **it;
					//				scriptgraph::Pin* first = myScriptGraph->GetPin(link.First);
					//				scriptgraph::Pin* second = myScriptGraph->GetPin(link.Second);

					//				if (&aPin == first || &aPin == second)
					//				{
					//					if (not first->Unlink(second))
					//					{
					//						//TODO: Log error.
					//					}
					//					it = myLinks.erase(it);
					//				}
					//				else
					//				{
					//					it = std::next(it);
					//				}
					//			}
					//		}
					//	}
					//);

					myScriptGraph->RemoveNode(node);
				}
			}
			ax::NodeEditor::EndDelete();

			{
				auto it = myLinks.begin();
				while (it != myLinks.end())
				{
					_Link& link = *it->get();
					scriptgraph::Pin* first = myScriptGraph->GetPin(link.First);
					scriptgraph::Pin* second = myScriptGraph->GetPin(link.Second);

					if (first == nullptr || second == nullptr || not first->IsLinked(second))
					{
						it = myLinks.erase(it);
					}
					else
					{
						const _PinEditorData& firstData = GetPinData(first->GetType());
						const _PinEditorData& secondData = GetPinData(second->GetType());
						CommonUtilities::Vector4f color = 0.5f * (firstData.Color + secondData.Color);

						ax::NodeEditor::Link(
							ax::NodeEditor::LinkId(&link),
							ax::NodeEditor::PinId(first),
							ax::NodeEditor::PinId(second),
							ImVec4(color)
						);
						it = std::next(it);
					}
				}
			}

			ax::NodeEditor::End();
			const ImGuiMouseButton backgroundButtonClicked = ax::NodeEditor::GetBackgroundClickButtonIndex();

			constexpr const char* contextPopupId = "Context##NODE_EDITOR_CONTEXT";
			ImGui::SetNextWindowSize({ 0, 0 });
			if (ImGui::BeginPopup(contextPopupId))
			{
				OpenContextMenu(&myContextMenu);
				ImGui::EndPopup();
			}

			constexpr ImVec2 nullPos = { std::numeric_limits<float>::min(), std::numeric_limits<float>::min() };
			static ImVec2 heldPos = nullPos;
			static ImVec2 backgroundPos = nullPos;
			if (heldPos.x != nullPos.x && heldPos.y != nullPos.y)
			{
				if (std::abs(ImGui::GetMousePos().x - heldPos.x) > 2.f
					|| std::abs(ImGui::GetMousePos().y - heldPos.y) > 2.f)
				{
					heldPos = nullPos;
				}
				else if (backgroundButtonClicked == ImGuiMouseButton_Right)
				{
					ImGui::OpenPopup(contextPopupId);
					myContextPosition = { backgroundPos.x, backgroundPos.y };
					heldPos = nullPos;
				}
			}
			else if (ImGui::IsMouseClicked(ImGuiMouseButton_Right))
			{
				heldPos = ImGui::GetMousePos();
				backgroundPos = ax::NodeEditor::ScreenToCanvas(heldPos);
			}
		}

		ax::NodeEditor::SetCurrentEditor(oldEditor);
		return result;
	}

	void ScriptGraphEditor::End()
	{
		ImGui::End();
	}

	void ScriptGraphEditor::InvokeEvent(scriptgraph::Event aEvent)
	{
		myScriptGraph->InvokeEvent(aEvent);
	}


	void ScriptGraphEditor::SetPinData(scriptgraph::PinType aPinType, _PinEditorData&& aData) noexcept
	{
		myPinEditorDataMap[aPinType] = std::move(aData);
	}
	const ScriptGraphEditor::_PinEditorData& ScriptGraphEditor::GetPinData(scriptgraph::PinType aPinType) const noexcept
	{
		auto it = myPinEditorDataMap.find(aPinType);
		if (it != myPinEditorDataMap.end())
		{
			return it->second;
		}
		return myInvalidPinData;
	}
	void ScriptGraphEditor::SetNodeData(scriptgraph::NodeType aNodeType, _NodeEditorData&& aData) noexcept
	{
		if (aNodeType == 0)
		{
			return;
		}
		myNodeEditorDataMap[aNodeType] = std::move(aData);
	}
	const ScriptGraphEditor::_NodeEditorData& ScriptGraphEditor::GetNodeData(scriptgraph::NodeType aNodeType) const noexcept
	{
		auto it = myNodeEditorDataMap.find(aNodeType);
		if (it != myNodeEditorDataMap.end())
		{
			return it->second;
		}
		return myInvalidNodeData;
	}
	void ScriptGraphEditor::SetNodeContextMenuLocation(_ContextMenu* aContextMenu, scriptgraph::NodeType aType, const char* aPath)
	{
		if (aType == 0)
		{
			return;
		}

		size_t entryEnd = 0;
		size_t nextBegin = 0;
		const char* cursor = aPath;
		while (*cursor != '\0' && *cursor != '/')
		{
			entryEnd++;
			++cursor;
		}

		nextBegin = entryEnd;
		if (*cursor == '/')
		{
			++nextBegin;
		}

		if (entryEnd == 0)
		{
			aContextMenu->NodeItems.push_back(
				_ContextNodeItem{
					.Type = aType
				}
			);

			std::sort(
				aContextMenu->NodeItems.begin(),
				aContextMenu->NodeItems.end(),
				[&](const _ContextNodeItem& aFirst, const _ContextNodeItem& aSecond) {
					return GetNodeData(aFirst.Type).Name < GetNodeData(aSecond.Type).Name;
				}
			);
		}
		else
		{
			std::string entry(aPath, entryEnd);
			SetNodeContextMenuLocation(&aContextMenu->SubMenues[entry], aType, aPath + nextBegin);
		}
	}
	void ScriptGraphEditor::OpenContextMenu(const _ContextMenu* aMenu)
	{
		for (const auto& entry : aMenu->SubMenues)
		{
			if (ImGui::BeginMenu(entry.first.c_str()))
			{
				OpenContextMenu(&entry.second);
				ImGui::EndMenu();
			}
		}

		for (const _ContextNodeItem& nodeItem : aMenu->NodeItems)
		{
			const _NodeEditorData& data = GetNodeData(nodeItem.Type);
			if (ImGui::MenuItem(data.Name.c_str()))
			{
				scriptgraph::Node* node = myScriptGraph->AddNode(nodeItem.Type);
				ax::NodeEditor::NodeId nodeId(node);
				ax::NodeEditor::SetNodePosition(nodeId, { myContextPosition.x, myContextPosition.y });
			}
		}
	}
	void ScriptGraphEditor::SaveDialog()
	{
		wchar_t filenameBuffer[MAX_PATH] = {};

		OPENFILENAMEW openFileName = {};
		openFileName.lStructSize = sizeof(openFileName);
		openFileName.hwndOwner = NULL;
		openFileName.hInstance = NULL;
		openFileName.lpstrFilter =
			L"ScriptGraph Files (.sgf)\0*.sgf\0"
			L"All Files (*.*)\0*.*\0";
		openFileName.lpstrCustomFilter = NULL;
		openFileName.nMaxCustFilter = 0;
		openFileName.nFilterIndex = 0;
		openFileName.lpstrFile = filenameBuffer;
		openFileName.nMaxFile = MAX_PATH;
		openFileName.lpstrFileTitle = NULL;
		openFileName.nMaxFileTitle = 0;
		openFileName.lpstrInitialDir = NULL;
		openFileName.lpstrTitle = L"Save As";
		openFileName.Flags = OFN_NOCHANGEDIR | OFN_OVERWRITEPROMPT;
		openFileName.nFileOffset = 0;
		openFileName.nFileExtension = 0;
		openFileName.lpstrDefExt = L"sgf";
		openFileName.lCustData = NULL;
		openFileName.lpfnHook = NULL;
		openFileName.lpTemplateName = NULL;

		if (GetSaveFileNameW(&openFileName))
		{
			std::filesystem::path path = openFileName.lpstrFile;
			myScriptGraph->Save(path);

			path.replace_extension(".meta");

			SaveMetaData(path);
		}
	}
	void ScriptGraphEditor::OpenDialog()
	{
		wchar_t filenameBuffer[MAX_PATH] = {};

		OPENFILENAMEW openFileName = {};
		openFileName.lStructSize = sizeof(openFileName);
		openFileName.hwndOwner = NULL;
		openFileName.hInstance = NULL;
		openFileName.lpstrFilter =
			L"ScriptGraph Files (.sgf)\0*.sgf\0"
			L"All Files (*.*)\0*.*\0";
		openFileName.lpstrCustomFilter = NULL;
		openFileName.nMaxCustFilter = 0;
		openFileName.nFilterIndex = 0;
		openFileName.lpstrFile = filenameBuffer;
		openFileName.nMaxFile = MAX_PATH;
		openFileName.lpstrFileTitle = NULL;
		openFileName.nMaxFileTitle = 0;
		openFileName.lpstrInitialDir = NULL;
		openFileName.lpstrTitle = L"Open File";
		openFileName.Flags = OFN_NOCHANGEDIR | OFN_OVERWRITEPROMPT;
		openFileName.nFileOffset = 0;
		openFileName.nFileExtension = 0;
		openFileName.lpstrDefExt = L"sgf";
		openFileName.lCustData = NULL;
		openFileName.lpfnHook = NULL;
		openFileName.lpTemplateName = NULL;

		if (GetOpenFileNameW(&openFileName))
		{
			std::filesystem::path path = openFileName.lpstrFile;
			myScriptGraph->Load(path);
			ReloadLinks();

			path.replace_extension(".meta");
			LoadMetaData(path);
		}
	}
	void ScriptGraphEditor::ReloadLinks()
	{
		myLinks.clear();

		std::vector<scriptgraph::Pin*> pins;

		scriptgraph::Node* nodesBuffer[16];
		size_t nodeCursor = 0;
		size_t numNodes = 0;
		do
		{
			numNodes = myScriptGraph->GetNodes(nodesBuffer, nodeCursor, 16);

			for (size_t i = 0; i < numNodes; i++)
			{
				scriptgraph::Node& node = *nodesBuffer[i];

				scriptgraph::Pin* pinsBuffer[16];
				size_t numPins = 0;
				size_t pinCursor = 0;
				do
				{
					numPins = node.GetPins(pinsBuffer, pinCursor, 16);

					for (size_t j = 0; j < numPins; j++)
					{
						pins.push_back(pinsBuffer[j]);
					}

					pinCursor += numPins;
				} while (numPins == 16);
			}

			nodeCursor += numNodes;
		} while (numNodes == 16);

		for (size_t i = 0; i < pins.size(); i++)
		{
			scriptgraph::Pin& firstPin = *pins[i];
			for (size_t j = i + 1; j < pins.size(); j++)
			{
				scriptgraph::Pin& secondPin = *pins[j];

				if (firstPin.IsLinked(&secondPin))
				{
					std::unique_ptr<_Link> link = std::make_unique<_Link>();

					switch (firstPin.GetKind())
					{
					case scriptgraph::PIN_KIND_INPUT:
						link->First = secondPin.GetId();
						link->Second = firstPin.GetId();
						break;
					case scriptgraph::PIN_KIND_OUTPUT:
						link->First = firstPin.GetId();
						link->Second = secondPin.GetId();
						break;
					default:
						//TODO: Log error.
						break;
					}

					myLinks.push_back(std::move(link));
				}
			}
		}
	}
	bool ScriptGraphEditor::SaveMetaData(const std::filesystem::path& aPath) const
	{
		std::ofstream file(aPath, std::ofstream::binary);
		if (not file.is_open())
		{
			//TODO: Log failure to open file.
			return false;
		}

		ScriptGraphEditorMetaData data;

		IterateNodes(
			*myScriptGraph,
			[&](scriptgraph::Node& aNode) {
				ax::NodeEditor::NodeId id(&aNode);
				ImVec2 position = ax::NodeEditor::GetNodePosition(id);

				ScriptGraphEditorMetaData::NodeData& nodeData = data.Nodes.emplace_back();
				nodeData.Id = aNode.GetId();
				nodeData.Position = CommonUtilities::Vector2f(position);
			}
		);

		CommonUtilities::Serializer serializer;
		CommonUtilities::StreamWriter writer(file);

		if (not serializer.Write(data, writer))
		{
			return false;
		}

		return true;
	}
	bool ScriptGraphEditor::LoadMetaData(const std::filesystem::path& aPath) const
	{
		std::ifstream file(aPath, std::ifstream::binary);
		if (not file.is_open())
		{
			//TODO: Log failure to open file.
			return false;
		}

		CommonUtilities::Serializer serializer;
		CommonUtilities::StreamReader reader(file);

		ScriptGraphEditorMetaData data;
		if (not serializer.Read(data, reader, 10'485'760))	// 10MB max allocation limit.
		{
			return false;
		}

		for (const ScriptGraphEditorMetaData::NodeData& nodeData : data.Nodes)
		{
			scriptgraph::Node* node = myScriptGraph->GetNode(nodeData.Id);
			if (node == nullptr)
			{
				//TODO: Log failure to find node.
				continue;
			}

			ax::NodeEditor::NodeId nodeId(node);
			ax::NodeEditor::SetNodePosition(nodeId, ImVec2(nodeData.Position));
		}

		return true;
	}
	void ScriptGraphEditor::AddEvent(std::string_view aEvent) noexcept
	{
		auto it = myEvents.find(aEvent.data());
		if (it != myEvents.end())
		{
			it->second += 1;
		}
		else
		{
			myEvents[aEvent.data()] = 1;
		}
	}
	void ScriptGraphEditor::RemoveEvent(std::string_view aEvent) noexcept
	{
		auto it = myEvents.find(aEvent.data());
		if (it != myEvents.end())
		{
			it->second -= 1;
			if (it->second == 0)
			{
				myEvents.erase(it);
			}
		}
	}
}
