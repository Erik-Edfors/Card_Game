#include "Editor.pch.h"
#include "EditorApp.h"
#include "Scenes/CardEditorScene.h"

#include <Implementations/Shared/Shared.h>
#include <Implementations/ScriptGraphEditor/ScriptGraphEditor.h>

#include <Core/Engine/Engine.h>
#include <Core/Engine/Console.h>
#include <Core/Engine/CommandParser.h>

//TEMPORARY:
#include <Core/Assets/Iteration.h>
#include <Implementations/ScriptGraphEditor/Resources/FileProcessors.h>
#include <Implementations/ScriptGraphEditor/Resources/NodeCategoryResource.h>
#include <Implementations/ScriptGraphEditor/Resources/NodeInfoResource.h>

#include <Core/GraphicsEngine/GraphicsEngine.h>
#include <Core/GraphicsEngine/Projection.h>
#include <Core/GraphicsEngine/RenderLayers/SpriteRenderLayer.h>
#include <Core/GraphicsEngine/RenderLayers/TextRenderLayer.h>

#include <Core/RenderHardwareInterface/Graphics.h>
#include <Core/RenderHardwareInterface/Device.h>
#include <Core/RenderHardwareInterface/Objects/ImmediateDeviceContext.h>
#include <Core/RenderHardwareInterface/Objects/Texture2D.h>
#include <Core/RenderHardwareInterface/Objects/RenderTarget.h>
#include <Core/RenderHardwareInterface/Objects/DepthStencil.h>
#include <Core/RenderHardwareInterface/DDSLoad.h>
#include <Core/RenderHardwareInterface/DX11/Window_DX11Impl.h>

#include <Core/ComponentSystem/ComponentSystem.h>

#include <Core/Engine/Components/TransformComponent.h>
#include <Core/Engine/Components/SpriteComponent.h>
#include <Core/Engine/Components/TextComponent.h>

#include <Core/imgui/imgui.h>

#include <Core/CommonUtilities/ArgsParser.hpp>

#define FILE_CATEGORY "EditorApp.cpp"
#define CLASS_CATEGORY FILE_CATEGORY"->EditorApp"

namespace editor
{
	EditorApp::EditorApp() :
		myExiting(false),
		myWindow(NULL)
	{
	}

	EditorApp::~EditorApp()
	{
	}

	bool EditorApp::ProcessWindowsMessage(_In_ HWND hWnd, _In_ UINT uMsg, _In_ WPARAM wParam, _In_ LPARAM lParam)
	{
		if (myEngine && myEngine->ProcessWindowsMessage(hWnd, uMsg, wParam, lParam))
		{
			return true;
		}

		switch (uMsg)
		{
		case WM_CLOSE: case WM_DESTROY:
		{
			PostQuitMessage(0);
		}
		break;
		case WM_SIZE:
		{
			myEngine->GetGraphicsEngine().GetDevice()->UpdateBackbufferSize(LOWORD(lParam), HIWORD(lParam));
		}
		break;
		}

		return false;
	}

	bool EditorApp::Initialize(HWND aWindow, const wchar_t* const* aArgs, size_t aNumArgs)
	{
#define LOG_CATEGORY CLASS_CATEGORY"::Initialize"

		aArgs;
		aNumArgs;

		myWindow = aWindow;
		myEngine = std::make_unique<Engine>();

#ifdef _RETAIL
		constexpr const wchar_t* AssetPath = L"Assets/";
#else
		constexpr const wchar_t* AssetPath = L"../../../Assets/";
#endif

		// Initializing Engine
		if (not myEngine->Initialize(myWindow, AssetPath))	//TODO: Get asset path from config file.
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to initialize Engine!");
			return false;
		}

		if (not shared::Initialize(*this))
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to initialize Shared library!");
			return false;
		}

		if (not scriptgrapheditor::Initialize(*this))
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to initialize ScriptGraphEditor library!");
			return false;
		}

		static const char* const iniFilename = "editor_imgui.ini";
		ImGui::GetIO().IniFilename = iniFilename;

		myEngine->GetGraphicsEngine().SetVSyncEnabled(true);

#ifdef _DEBUG
		myEngine->SetConsoleEnabled(true);
#endif

		// Setting up graphics layers
		SpriteRenderLayer* spriteRenderLayer = myEngine->GetGraphicsEngine().AddRenderLayer<SpriteRenderLayer>();
		TextRenderLayer* renderLayer = myEngine->GetGraphicsEngine().AddRenderLayer<TextRenderLayer>();

		graphics::PImpl<graphics::RenderTarget> renderTarget;
		myEngine->GetGraphicsEngine().GetDevice()->GetBufferRenderTarget(&renderTarget);
		graphics::PImpl<graphics::DepthStencil> depthStencil;
		myEngine->GetGraphicsEngine().GetDevice()->GetBufferDepthStencil(&depthStencil);

		renderLayer->SetRenderTarget(renderTarget.Get());
		spriteRenderLayer->SetRenderTarget(renderTarget.Get());

		renderLayer->SetDepthStencil(depthStencil.Get());
		spriteRenderLayer->SetDepthStencil(depthStencil.Get());

		renderLayer->SetProjection(CreateOrthographicProjection(0.f, 1.f, 0.f, 1.f, 0.f, 1.f));
		spriteRenderLayer->SetProjection(CreateOrthographicProjection(0.f, 1.f, 0.f, 1.f, 0.f, 1.f));

		myEngine->PushScene<CardEditorScene>(this);

		return true;

#undef LOG_CATEGORY
	}

	bool EditorApp::Shutdown()
	{
#define LOG_CATEGORY CLASS_CATEGORY"::Shutdown"

		bool result = true;
		if (not myEngine->Shutdown())
		{
			LOG_ERROR(LOG_CATEGORY, "Failed to shutdown Engine.");
			result = false;
		}
		myEngine.reset();
		myExiting = false;

		return result;

#undef LOG_CATEGORY
	}

	void EditorApp::Run()
	{
		while (myExiting == false)
		{
			MSG msg = {};
			while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);

				switch (msg.message)
				{
				case WM_QUIT:
					myExiting = true;
					break;
				}
			}

			if (myEngine->BeginFrame())
			{
				ImGui::DockSpaceOverViewport(0, NULL, ImGuiDockNodeFlags_PassthruCentralNode, NULL);

				myEngine->Update();

				myEngine->EndFrame();
			}
			else
			{
				Exit();
			}
		}
	}

	void EditorApp::Exit()
	{
		myExiting = true;
	}

	Engine& EditorApp::GetEngine() const noexcept
	{
		return *myEngine;
	}
}

#undef FILE_CATEGORY 
#undef CLASS_CATEGORY