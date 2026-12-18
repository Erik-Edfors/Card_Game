#include "Editor.pch.h"
#include "CardEditorScene.h"
#include "ScriptGraph/ScriptGraphEditor.h"

#include <Core/Assets/AssetManager.h>
#include <Core/GraphicsEngine/Assets/TextureAsset.h>
#include <Core/RenderHardwareInterface/DX11/Objects/ShaderResource_DX11Impl.h>

#include <Core/imgui/imgui.h>
#include <Core/imgui-node-editor/imgui_node_editor.h>

namespace nodes = ax::NodeEditor;

namespace editor
{
	CardEditorScene::CardEditorScene(EditorApp* aApp) :
		myApp(aApp)
	{
		std::string settingsPath = "node_editor_settings.json";

		nodes::Config config = {};
		config.SettingsFile = settingsPath.c_str();
		myEditorContext = nodes::CreateEditor(&config);
	}
	CardEditorScene::~CardEditorScene()
	{
		nodes::DestroyEditor(myEditorContext);
	}

	EditorApp& CardEditorScene::GetApp() const noexcept
	{
		return *myApp;
	}

	void CardEditorScene::OnInit()
	{
		myScriptGraphEditor = std::make_unique<ScriptGraphEditor>();
		myScriptGraphEditor->Initialize();
	}

	void CardEditorScene::OnUpdate(float aDeltaTime)
	{
		aDeltaTime;

		myScriptGraphEditor->Begin();

		myScriptGraphEditor->End();

		//if (ImGui::Begin("Card Editor"))
		//{
		//	if (ImGui::BeginMenuBar())
		//	{
		//		if (ImGui::BeginMenu("File"))
		//		{
		//			if (ImGui::MenuItem("Save"))
		//			{

		//			}
		//			ImGui::EndMenu();
		//		}

		//		ImGui::EndMenuBar();
		//	}

		//	ImGui::SeparatorText("Node Editor");

		//	{
		//		nodes::SetCurrentEditor(myEditorContext);
		//		nodes::Begin("Node Editor");

		//		int nextID = 1;
		//		{
		//			nodes::BeginNode(nextID++);

		//			ImGui::Text("Node!");

		//			{
		//				nodes::BeginPin(nextID++, nodes::PinKind::Input);
		//				ImGui::Text("In");
		//				nodes::EndPin();
		//			}

		//			{
		//				nodes::BeginPin(nextID++, nodes::PinKind::Output);
		//				ImGui::Text("Out");
		//				nodes::EndPin();
		//			}

		//			nodes::EndNode();
		//		}

		//		{
		//			nodes::BeginNode(nextID++);

		//			ImGui::Text("Node 2!");

		//			float top = ImGui::GetCursorPosY();
		//			ImGui::BeginGroup();
		//			{
		//				//nodes::PushStyleVar(nodes::StyleVar_SnapLinkToPinDir, 1.f);
		//				nodes::BeginPin(nextID++, nodes::PinKind::Input);



		//				ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 2.f, 2.f });

		//				const float fontSize = ImGui::GetFontSize();

		//				graphics::PImpl<graphics::ShaderResource_DX11Impl> texture;
		//				assets::AssetManager::GetRegistry<TextureAsset>().Get("core:icon/node_pin")->ShaderResource.As(&texture);

		//				ImGui::Image(texture->GetShaderResourceView(), { fontSize, fontSize });

		//				const ImVec2 min = { ImGui::GetItemRectMin().x - 2.f, ImGui::GetItemRectMin().y - 2.f };
		//				const ImVec2 max = { ImGui::GetItemRectMax().x + 2.f, ImGui::GetItemRectMax().y + 2.f };

		//				nodes::PinRect(min, max);
		//				nodes::PinPivotAlignment({ 0.4f, 0.5f });
		//				ImGui::SameLine();
		//				ImGui::Text("In");

		//				ImGui::PopStyleVar();

		//				nodes::EndPin();

		//				//nodes::PopStyleVar(1);
		//			}
		//			ImGui::EndGroup();
		//			ImGui::SetCursorPos({ ImGui::GetItemRectMax().x + 16.f, top });

		//			{
		//				nodes::BeginPin(nextID++, nodes::PinKind::Output);
		//				ImGui::Text("Out");
		//				nodes::EndPin();
		//			}

		//			nodes::EndNode();
		//		}



		//		if (nodes::BeginCreate())
		//		{
		//			nodes::PinId start, end;
		//			if (nodes::QueryNewLink(&start, &end))
		//			{
		//				if (nodes::AcceptNewItem())
		//				{
		//					nodes::Link(1, start, end);
		//				}
		//			}
		//		}
		//		nodes::EndCreate();



		//		if (nodes::BeginDelete())
		//		{
		//			nodes::LinkId linkId;
		//			while (nodes::QueryDeletedLink(&linkId))
		//			{

		//			}

		//			nodes::NodeId nodeId;
		//			while (nodes::QueryDeletedNode(&nodeId))
		//			{

		//			}
		//		}
		//		nodes::EndDelete();

		//		nodes::End();
		//		nodes::SetCurrentEditor(nullptr);
		//	}
		//}
		//ImGui::End();
	}
}