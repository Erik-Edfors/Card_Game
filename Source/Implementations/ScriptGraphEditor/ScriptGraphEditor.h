#pragma once
#include "Resources/NodeCategoryResource.h"
#include <Core/ScriptGraph/ScriptGraph.h>
#include <Core/CommonUtilities/Math/Vector.h>
#include <Core/imgui-node-editor/imgui_node_editor.h>

#include <unordered_map>
#include <map>
#include <filesystem>

struct TextureAsset;
struct ImFont;

namespace shared
{
	class App;
}

namespace ax
{
	namespace NodeEditor
	{
		struct EditorContext;
	}
}

namespace scriptgraph
{
	class Context;
	class ScriptGraph;
	class Pin;
	class Node;
}

namespace scriptgrapheditor
{
	bool Initialize(shared::App& aApp);

	class ScriptGraphEditor
	{
	public:
		struct NodeEditorCallbackData
		{
			scriptgraph::Node* Node;
			ScriptGraphEditor* Editor;
			bool AllowEdit;
		};
		using NodeEditorCallback = void(*)(const NodeEditorCallbackData& aData);

		ScriptGraphEditor();
		~ScriptGraphEditor();

		void SetScriptGraph(scriptgraph::ScriptGraph* aScriptGraph, bool aAllowEdit);
		scriptgraph::ScriptGraph* GetScriptGraph() const noexcept;

		bool SaveMetaData(const std::filesystem::path& aPath) const;
		bool LoadMetaData(const std::filesystem::path& aPath) const;

		void Update();

		void InvokeEvent(scriptgraph::Event aEvent);

	private:
		struct _PinEditorData
		{
			const TextureAsset* UnlinkedIcon;
			const TextureAsset* LinkedIcon;
			CommonUtilities::Vector2f IconAttachmentPoint;
			CommonUtilities::Vector4f Color;
		};
		struct _NodeEditorData
		{
			std::string Name;
			std::string Description;
			CommonUtilities::Vector4f Color;
			NodeEditorCallback EditorCallback;
		};
		struct _Link
		{
			ax::NodeEditor::LinkId Id;
			scriptgraph::PinId First;
			scriptgraph::PinId Second;
		};

		struct _ContextNodeItem
		{
			scriptgraph::NodeType Type;
		};
		struct _ContextMenu
		{
			std::string Description;
			std::map<std::string, _ContextMenu> SubMenues;
			std::vector<_ContextNodeItem> NodeItems;
		};

		void LoadEditorData();

		static void EventNodeEditorCallback(const ScriptGraphEditor::NodeEditorCallbackData& aData);

		static void OnStackCallback(const scriptgraph::ScriptGraph::StackCallbackData& aData);

		void SetPinData(scriptgraph::PinType aPinType, _PinEditorData&& aData) noexcept;
		const _PinEditorData& GetPinData(scriptgraph::PinType aPinType) const noexcept;

		void SetNodeData(scriptgraph::NodeType aNodeType, _NodeEditorData&& aData) noexcept;
		const _NodeEditorData& GetNodeData(scriptgraph::NodeType aNodeType) const noexcept;

		void SetNodeContextMenuLocation(_ContextMenu* aContextMenu, scriptgraph::NodeType aType, const char* aPath);

		void OpenContextMenu(const _ContextMenu* aMenu);

		//void SaveDialog();
		//void OpenDialog();
		//void ReloadLinks();


		void AddEvent(std::string_view aEvent) noexcept;
		void RemoveEvent(std::string_view aEvent) noexcept;

		_ContextMenu& AddCategory(const NodeCategoryResource& aCategory) noexcept;
		_ContextMenu* GetCategoryMenu(const NodeCategoryResource* aCategory) noexcept;

		ax::NodeEditor::EditorContext* myEditorContext;
		scriptgraph::ScriptGraph* myScriptGraph;

		bool myAllowEdit;

		std::unordered_map<scriptgraph::PinType, _PinEditorData> myPinEditorDataMap;
		_PinEditorData myInvalidPinData;

		std::unordered_map<scriptgraph::NodeType, _NodeEditorData> myNodeEditorDataMap;
		_NodeEditorData myInvalidNodeData;

		std::map<std::string, size_t> myEvents;

		std::vector<_Link> myLinks;

		CommonUtilities::Vector2f myContextPosition;

		_ContextMenu myContextMenu;
	};
}