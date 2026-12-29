#define NOMINMAX
#include <Windows.h>

#include "ScriptGraphEditor.h"
#include "Resources/FileProcessors.h"
#include "Resources/NodeCategoryResource.h"
#include "Resources/NodeInfoResource.h"

#include <Core/CommonUtilities/Serialization/Serialization.hpp>
#include <Core/CommonUtilities/IO/StreamWrapper.hpp>

#include <Core/ScriptGraph/ScriptGraph.h>

#include <Core/Assets/AssetManager.h>
#include <Core/Assets/Iteration.h>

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

#include <Implementations/ScriptGraphNodes/String/StringFormatNode.h>

#include <Implementations/ScriptGraphNodes/List/ConstructListNode.hpp>

// TEMPORARY:
#include <Core/Logger/Logger.h>

namespace scriptgrapheditor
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

	template<class _Func>
	static void IteratePins(scriptgraph::ScriptGraph& aScriptGraph, size_t aStart, _Func aFunc)
	{
		scriptgraph::Pin* pins[16];
		size_t pinCursor = aStart;
		size_t numPins = 0;

		do
		{
			numPins = aScriptGraph.GetPins(pins, pinCursor, 16);

			for (size_t j = 0; j < numPins; j++)
			{
				scriptgraph::Pin& pin = *pins[j];

				aFunc(pinCursor + j, pin);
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

	void ScriptGraphEditor::OnStackCallback(const scriptgraph::ScriptGraph::StackCallbackData& aData)
	{
		ScriptGraphEditor* const* editorPtr = aData.UserData.Get<ScriptGraphEditor*>();
		if (editorPtr == nullptr || *editorPtr == nullptr)
		{
			return;
		}
		ScriptGraphEditor& editor = **editorPtr;
		ax::NodeEditor::EditorContext* oldContext = ax::NodeEditor::GetCurrentEditor();
		ax::NodeEditor::SetCurrentEditor(editor.myEditorContext);

		if (aData.Operation == scriptgraph::ScriptGraph::STACK_PUSH)
		{
			const scriptgraph::StackContext& context = *aData.Context;
			if (context.InputPin != nullptr && context.OutputPin != nullptr)
			{
				scriptgraph::PinId inputId = context.InputPin->GetId();
				scriptgraph::PinId outputId = context.OutputPin->GetId();

				for (const _Link& link : editor.myLinks)
				{
					if (link.First == inputId && link.Second == outputId)
					{
						ax::NodeEditor::Flow(link.Id, ax::NodeEditor::FlowDirection::Backward);
					}
					else if (link.First == outputId && link.Second == inputId)
					{
						ax::NodeEditor::Flow(link.Id, ax::NodeEditor::FlowDirection::Forward);
					}
				}
			}
		}

		ax::NodeEditor::SetCurrentEditor(oldContext);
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

	template<class _ValueTy>
	static void ConstructListEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData)
	{
		nodes::ConstructListNode<_ValueTy>& node = *static_cast<nodes::ConstructListNode<_ValueTy>*>(aData.Node);

		ImGui::PushStyleVarX(ImGuiStyleVar_ItemSpacing, 0.f);
		if (ImGui::Button("+"))
		{
			node.AddInput();
		}
		ImGui::SameLine();
		if (ImGui::Button("-"))
		{
			node.RemoveInput();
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

	bool Initialize(shared::App& aApp)
	{
		aApp;

		assets::IterateAssets("editor/scriptgraph/category", ProcessScriptGraphCaretegoryFile);
		assets::IterateAssets("editor/scriptgraph/node", ProcessScriptGraphNodeInfoFile);

		return true;
	}

	ScriptGraphEditor::ScriptGraphEditor() :
		myEditorContext(nullptr),
		myAllowEdit(false),
		myScriptGraph(nullptr),
		myInvalidNodeData({}),
		myInvalidPinData({})
	{
	}
	ScriptGraphEditor::~ScriptGraphEditor()
	{
	}

	void ScriptGraphEditor::LoadEditorData()
	{
		myNodeEditorDataMap.clear();
		myPinEditorDataMap.clear();

		//#############################################
		// Loading Node Categories
		//#############################################

		assets::AssetManager::GetRegistry<NodeCategoryResource>().ForEach(
			[&](const assets::ResourceID& aId, const NodeCategoryResource& aResource) {
				aId;
				AddCategory(aResource);
			}
		);

		//#############################################
		// Loading Node Info
		//#############################################

		assets::AssetManager::GetRegistry<NodeInfoResource>().ForEach(
			[&](const assets::ResourceID& aId, const NodeInfoResource& aResource) {
				aId;

				CommonUtilities::Vector4f color = { 1.f, 0.f, 1.f, 1.f };

				const NodeCategoryResource* category = assets::AssetManager::GetRegistry<NodeCategoryResource>().Get(aResource.Category);
				if (category != nullptr)
				{
					const NodeCategoryResource* currentCategory = category;
					while (currentCategory != nullptr)
					{
						if (currentCategory->Color.w == 0.f)
						{
							currentCategory = assets::AssetManager::GetRegistry<NodeCategoryResource>().Get(currentCategory->Parent);
						}
						else
						{
							color = currentCategory->Color;
							break;
						}
					}
				}


				myNodeEditorDataMap[aResource.ID] = _NodeEditorData{
					.Name = aResource.Name,
					.Description = aResource.Description,
					.Color = color,
					.EditorCallback = nullptr
				};

				_ContextMenu* menu = GetCategoryMenu(category);
				if (menu != nullptr)
				{
					menu->NodeItems.push_back(
						_ContextNodeItem{
							.Type = aResource.ID
						}
					);
				}
			}
		);

		if (myScriptGraph == nullptr)
		{
			return;
		}

		scriptgraph::Context* context = myScriptGraph->GetContext();

		constexpr CommonUtilities::Vector4f invalidColor = { 1.f, 0.f, 1.f, 16.f };
		constexpr CommonUtilities::Vector4f eventColor = { 0.8f, 0.8f, 0.8f, 1.f };
		constexpr CommonUtilities::Vector4f constantColor = { 1.f, 0.25f, 0.25f, 1.f };
		constexpr CommonUtilities::Vector4f mathColor = { 1.f, 0.25f, 0.25f, 1.f };
		constexpr CommonUtilities::Vector4f listColor = { 1.f, 1.0f, 0.15f, 1.f };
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
		constexpr CommonUtilities::Vector4f listPinColorFactor = { .75f, .75f, .75f, 1.f };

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
SetPinData(context->GetPinType<scriptgraph::ValueInputPin<aValueType>>(), _PinEditorData{ .UnlinkedIcon = valueInputPinIconSet.UnlinkedIcon, .LinkedIcon = valueInputPinIconSet.LinkedIcon, .IconAttachmentPoint = valueInputPinIconSet.AttachmentPoint, .Color = aColor }); \
SetPinData(context->GetPinType<scriptgraph::ValueOutputPin<aValueType>>(), _PinEditorData{ .UnlinkedIcon = valueOutputPinIconSet.UnlinkedIcon, .LinkedIcon = valueOutputPinIconSet.LinkedIcon, .IconAttachmentPoint = valueOutputPinIconSet.AttachmentPoint, .Color = aColor })

		REGISTER_VALUE_PIN(std::string, "STRING", stringPinColor);
		REGISTER_VALUE_PIN(char, "CHAR", charPinColor);
		REGISTER_VALUE_PIN(int, "INT", intPinColor);
		REGISTER_VALUE_PIN(float, "FLOAT", floatPinColor);
		REGISTER_VALUE_PIN(bool, "BOOL", boolPinColor);

		REGISTER_VALUE_PIN(cardgame::CardID, "CARD_ID", cardIdPinColor);
		REGISTER_VALUE_PIN(cardgame::PlayerID, "PLAYER_ID", playerIdPinColor);
		REGISTER_VALUE_PIN(cardgame::LocationID, "LOCATION_ID", locationIdPinColor);


		REGISTER_VALUE_PIN(std::vector<std::string>, "STRING_LIST", stringPinColor * listPinColorFactor);
		REGISTER_VALUE_PIN(std::vector<char>, "CHAR_LIST", charPinColor * listPinColorFactor);
		REGISTER_VALUE_PIN(std::vector<int>, "INT_LIST", intPinColor * listPinColorFactor);
		REGISTER_VALUE_PIN(std::vector<float>, "FLOAT_LIST", floatPinColor * listPinColorFactor);
		REGISTER_VALUE_PIN(std::vector<bool>, "BOOL_LIST", boolPinColor * listPinColorFactor);

		REGISTER_VALUE_PIN(std::vector<cardgame::CardID>, "CARD_ID_LIST", cardIdPinColor * listPinColorFactor);
		REGISTER_VALUE_PIN(std::vector<cardgame::PlayerID>, "PLAYER_ID_LIST", playerIdPinColor * listPinColorFactor);
		REGISTER_VALUE_PIN(std::vector<cardgame::LocationID>, "LOCATION_ID_LIST", locationIdPinColor * listPinColorFactor);

#undef REGISTER_VALUE_PIN

		SetPinData(
			context->GetPinType<scriptgraph::FlowInputPin>(),
			_PinEditorData{
				.UnlinkedIcon = flowInputPinIconSet.UnlinkedIcon,
				.LinkedIcon = flowInputPinIconSet.LinkedIcon,
				.IconAttachmentPoint = flowInputPinIconSet.AttachmentPoint,
				.Color = flowPinColor
			}
		);
		SetPinData(
			context->GetPinType<scriptgraph::FlowOutputPin>(),
			_PinEditorData{
				.UnlinkedIcon = flowOutputPinIconSet.UnlinkedIcon,
				.LinkedIcon = flowOutputPinIconSet.LinkedIcon,
				.IconAttachmentPoint = flowOutputPinIconSet.AttachmentPoint,
				.Color = flowPinColor
			}
		);


		//#############################################
		// Setting editor callbacks
		//#############################################

		myNodeEditorDataMap[context->GetNodeType<scriptgraph::EventNode>()].EditorCallback = EventNodeEditorCallback;

		myNodeEditorDataMap[context->GetNodeType<nodes::ConstantNode<std::string>>()].EditorCallback = ConstantStringNodeEditorCallback;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstantNode<char>>()].EditorCallback = ConstantCharNodeEditorCallback;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstantNode<int>>()].EditorCallback = ConstantIntNodeEditorCallback;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstantNode<float>>()].EditorCallback = ConstantFloatNodeEditorCallback;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstantNode<bool>>()].EditorCallback = ConstantBoolNodeEditorCallback;

		myNodeEditorDataMap[context->GetNodeType<nodes::StringFormatNode>()].EditorCallback = FormatNodeEditorCallback;

		myNodeEditorDataMap[context->GetNodeType<nodes::ConstructListNode<std::string>>()].EditorCallback = ConstructListEditorCallback<std::string>;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstructListNode<char>>()].EditorCallback = ConstructListEditorCallback<char>;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstructListNode<int>>()].EditorCallback = ConstructListEditorCallback<int>;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstructListNode<float>>()].EditorCallback = ConstructListEditorCallback<float>;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstructListNode<bool>>()].EditorCallback = ConstructListEditorCallback<bool>;

		myNodeEditorDataMap[context->GetNodeType<nodes::ConstructListNode<cardgame::PlayerID>>()].EditorCallback = ConstructListEditorCallback<cardgame::PlayerID>;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstructListNode<cardgame::CardID>>()].EditorCallback = ConstructListEditorCallback<cardgame::CardID>;
		myNodeEditorDataMap[context->GetNodeType<nodes::ConstructListNode<cardgame::LocationID>>()].EditorCallback = ConstructListEditorCallback<cardgame::LocationID>;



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


	}

	void ScriptGraphEditor::SetScriptGraph(scriptgraph::ScriptGraph* aScriptGraph, bool aAllowEdit)
	{
		if (myScriptGraph != nullptr)
		{
			myScriptGraph->SetStackCallback(nullptr, nullptr);
			ax::NodeEditor::DestroyEditor(myEditorContext);
		}

		constexpr const char* settingsPath = "node_editor_settings.json";
		ax::NodeEditor::Config config = {};
		config.SettingsFile = settingsPath;
		myEditorContext = ax::NodeEditor::CreateEditor(&config);

		myScriptGraph = aScriptGraph;
		if (myScriptGraph != nullptr)
		{
			myScriptGraph->SetStackCallback(OnStackCallback, this);
		}

		myAllowEdit = aAllowEdit;

		LoadEditorData();
	}
	scriptgraph::ScriptGraph* ScriptGraphEditor::GetScriptGraph() const noexcept
	{
		return myScriptGraph;
	}

	void ScriptGraphEditor::Update()
	{
		if (myScriptGraph == nullptr)
		{
			return;
		}

		ax::NodeEditor::EditorContext* oldEditor = ax::NodeEditor::GetCurrentEditor();
		ax::NodeEditor::SetCurrentEditor(myEditorContext);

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

					ImGui::BeginDisabled(not myAllowEdit);

					nodeData.EditorCallback(
						NodeEditorCallbackData{
							.Node = &aNode,
							.Editor = this,
							.AllowEdit = myAllowEdit
						}
					);

					ImGui::EndDisabled();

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

						if (myAllowEdit && ImGui::IsItemClicked(ImGuiMouseButton_Right))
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

						if (myAllowEdit && ImGui::IsItemClicked(ImGuiMouseButton_Right))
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

		// Update links
		myLinks.clear();
		IteratePins(
			*myScriptGraph,
			0,
			[&](size_t aFirstIndex, const scriptgraph::Pin& aFirstPin) {

				IteratePins(
					*myScriptGraph,
					aFirstIndex + 1,
					[&](size_t aSecondIndex, const scriptgraph::Pin& aSecondPin) {

						aSecondIndex;

						if (aFirstPin.IsLinked(&aSecondPin))
						{
							const size_t linkIndex = myLinks.size();
							_Link& link = myLinks.emplace_back();
							link.Id = ax::NodeEditor::LinkId(linkIndex);

							const _PinEditorData& firstData = GetPinData(aFirstPin.GetType());
							const _PinEditorData& secondData = GetPinData(aSecondPin.GetType());
							CommonUtilities::Vector4f color = 0.5f * (firstData.Color + secondData.Color);

							if (aFirstPin.GetKind() == scriptgraph::PIN_KIND_INPUT)
							{
								link.First = aFirstPin.GetId();
								link.Second = aSecondPin.GetId();

								ax::NodeEditor::Link(
									link.Id,
									ax::NodeEditor::PinId(&aFirstPin),
									ax::NodeEditor::PinId(&aSecondPin),
									ImVec4(color)
								);
							}
							else
							{
								link.First = aSecondPin.GetId();
								link.Second = aFirstPin.GetId();

								ax::NodeEditor::Link(
									link.Id,
									ax::NodeEditor::PinId(&aSecondPin),
									ax::NodeEditor::PinId(&aFirstPin),
									ImVec4(color)
								);
							}
						}
					}
				);
			}
		);

		if (myAllowEdit)
		{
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
							firstPin->Link(secondPin);
						}
					}
				}
			}
			ax::NodeEditor::EndCreate();


			if (ax::NodeEditor::BeginDelete())
			{
				ax::NodeEditor::LinkId linkId;
				while (ax::NodeEditor::QueryDeletedLink(&linkId))
				{
					auto it = std::find_if(
						myLinks.begin(),
						myLinks.end(),
						[&linkId](const _Link& aLink) {
							return aLink.Id == linkId;
						}
					);

					if (it != myLinks.end())
					{
						const _Link& link = *it;

						scriptgraph::Pin* first = myScriptGraph->GetPin(link.First);
						scriptgraph::Pin* second = myScriptGraph->GetPin(link.Second);

						if (first == nullptr || second == nullptr)
						{
							continue;
						}

						if (not first->Unlink(second))
						{
							//TODO: Log error if unlinking fails.
						}
					}
				}

				ax::NodeEditor::NodeId nodeId;
				while (ax::NodeEditor::QueryDeletedNode(&nodeId))
				{
					scriptgraph::Node* node = nodeId.AsPointer<scriptgraph::Node>();
					myScriptGraph->RemoveNode(node);
				}
			}
			ax::NodeEditor::EndDelete();
		}


		// Display node description in tooltip when hovered.
		const ax::NodeEditor::NodeId hoveredNode = ax::NodeEditor::GetHoveredNode();
		if (hoveredNode)
		{
			scriptgraph::Node* node = hoveredNode.AsPointer<scriptgraph::Node>();
			auto it = myNodeEditorDataMap.find(node->GetType());
			if (it != myNodeEditorDataMap.end())
			{
				const _NodeEditorData& data = it->second;

				ax::NodeEditor::Suspend();

				const float tooltipTextWrapWidth = ImGui::GetFontSize() * 24.f;

				ImGui::BeginTooltip();
				ImGui::PushTextWrapPos(tooltipTextWrapWidth);
				ImGui::TextWrapped(data.Description.c_str());
				ImGui::PopTextWrapPos();
				ImGui::EndTooltip();

				ax::NodeEditor::Resume();
			}
		}

		if (ImGui::IsKeyDown(ImGuiKey_LeftCtrl))
		{
			const ImVec2 canvasPos = ax::NodeEditor::ScreenToCanvas(ImGui::GetMousePos());
			ImGui::SetCursorScreenPos(ImGui::GetMousePos());
			ImGui::Text(std::format("({:.0f}, {:.0f})", canvasPos.x, canvasPos.y).c_str());
		}

		ax::NodeEditor::End();
		const ImGuiMouseButton backgroundButtonClicked = ax::NodeEditor::GetBackgroundClickButtonIndex();

		constexpr const char* contextPopupId = "Context##NODE_EDITOR_CONTEXT";
		ImGui::SetNextWindowSize({ 0, 0 });
		if (ImGui::BeginPopup(contextPopupId))
		{
			if (myAllowEdit)
			{
				OpenContextMenu(&myContextMenu);
			}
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

		ax::NodeEditor::SetCurrentEditor(oldEditor);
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
		const float tooltipTextWrapWidth = ImGui::GetFontSize() * 24.f;

		for (const auto& entry : aMenu->SubMenues)
		{
			if (ImGui::BeginMenu(entry.first.c_str()))
			{
				OpenContextMenu(&entry.second);
				ImGui::EndMenu();

				if (ImGui::BeginItemTooltip())
				{
					ImGui::PushTextWrapPos(tooltipTextWrapWidth);
					ImGui::TextWrapped(entry.second.Description.c_str());
					ImGui::PopTextWrapPos();
					ImGui::EndTooltip();
				}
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
			if (ImGui::BeginItemTooltip())
			{
				ImGui::PushTextWrapPos(tooltipTextWrapWidth);
				ImGui::TextWrapped(data.Description.c_str());
				ImGui::PopTextWrapPos();
				ImGui::EndTooltip();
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

		ax::NodeEditor::EditorContext* oldEditor = ax::NodeEditor::GetCurrentEditor();
		ax::NodeEditor::SetCurrentEditor(myEditorContext);

		CommonUtilities::Vector2f min = { INFINITY, INFINITY }, max = { -INFINITY, -INFINITY };
		IterateNodes(
			*myScriptGraph,
			[&](scriptgraph::Node& aNode) {
				ax::NodeEditor::NodeId id(&aNode);
				ImVec2 position = ax::NodeEditor::GetNodePosition(id);

				ScriptGraphEditorMetaData::NodeData& nodeData = data.Nodes.emplace_back();
				nodeData.Id = aNode.GetId();
				nodeData.Position = CommonUtilities::Vector2f(position);

				if (nodeData.Position.x < min.x)
				{
					min.x = nodeData.Position.x;
				}
				else if (nodeData.Position.x > max.x)
				{
					max.x = nodeData.Position.x;
				}
				if (nodeData.Position.y < min.y)
				{
					min.y = nodeData.Position.y;
				}
				else if (nodeData.Position.y > max.y)
				{
					max.y = nodeData.Position.y;
				}
			}
		);

		ax::NodeEditor::SetCurrentEditor(oldEditor);

		// Re-centering nodes so they are allways centered around (0, 0).
		CommonUtilities::Vector2f center = 0.5f * (max + min);
		for (ScriptGraphEditorMetaData::NodeData& node : data.Nodes)
		{
			node.Position -= center;
		}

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

		ax::NodeEditor::EditorContext* oldEditor = ax::NodeEditor::GetCurrentEditor();
		ax::NodeEditor::SetCurrentEditor(myEditorContext);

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

		ax::NodeEditor::SetCurrentEditor(oldEditor);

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

	ScriptGraphEditor::_ContextMenu& ScriptGraphEditor::AddCategory(const NodeCategoryResource& aCategory) noexcept
	{
		_ContextMenu* menu = GetCategoryMenu(&aCategory);
		if (menu == nullptr)
		{
			const NodeCategoryResource* parent = assets::AssetManager::GetRegistry<NodeCategoryResource>().Get(aCategory.Parent);
			if (parent == nullptr)
			{
				menu = &myContextMenu;
			}
			else
			{
				menu = &AddCategory(*parent);
			}
			menu = &menu->SubMenues.emplace(
				aCategory.Name,
				_ContextMenu{
					.Description = aCategory.Description,
					.SubMenues = {},
					.NodeItems = {}
				}
			).first->second;
		}

		return *menu;
	}
	ScriptGraphEditor::_ContextMenu* ScriptGraphEditor::GetCategoryMenu(const NodeCategoryResource* aCategory) noexcept
	{
		if (aCategory == nullptr)
		{
			return &myContextMenu;
		}

		_ContextMenu* parentMenu = GetCategoryMenu(assets::AssetManager::GetRegistry<NodeCategoryResource>().Get(aCategory->Parent));
		if (parentMenu == nullptr)
		{
			return nullptr;
		}
		else
		{
			auto it = parentMenu->SubMenues.find(aCategory->Name);
			if (it != parentMenu->SubMenues.end())
			{
				return &it->second;
			}
		}

		return nullptr;
	}
}
