#pragma once
#include "Window.h"
#include "Device.h"

struct ImTextureRef;

namespace graphics
{
	class ShaderResource;

	bool ImGuiInitialize(Device* aDevice);
	bool ImGuiShutdown();

	bool ImGuiNewFrame();
	bool ImGuiRender();

	bool ImGuiGetTextureRef(ShaderResource* aShaderResource, ImTextureRef* outTextureRef);
}