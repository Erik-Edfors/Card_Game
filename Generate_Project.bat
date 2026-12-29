@ECHO OFF


ECHO Copying Dependencies...

MKDIR Bin\
MKDIR Bin\Debug\
MKDIR Bin\Release\
MKDIR Bin\Retail\

XCOPY Dependencies\* Bin\ /dys

ECHO Finished Copying Dependencies!
ECHO:

CALL Build_Assets.bat
ECHO:

ECHO Generating Project Files...

CALL "Premake/premake5.exe" --file=Premake/workspace.lua vs2022 --unity

ECHO Finished Generating Project Files!
ECHO:


PAUSE
