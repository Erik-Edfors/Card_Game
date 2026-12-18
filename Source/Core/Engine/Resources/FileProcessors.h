#pragma once
#include <Core/Assets/Iteration.h>

class Engine;

void ProcessTextFile(const assets::FileProcessorData<Engine>& aData);
void ProcessFontFile(const assets::FileProcessorData<Engine>& aData);
void ProcessTextureFile(const assets::FileProcessorData<Engine>& aData);
void ProcessShaderFile(const assets::FileProcessorData<Engine>& aData);
void ProcessScriptFile(const assets::FileProcessorData<Engine>& aData);
void ProcessScriptGraphFile(const assets::FileProcessorData<Engine>& aData);
