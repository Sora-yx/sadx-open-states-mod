#include "pch.h"
#include "savestate.h"

#include <cstdlib>
#include <string>
#include "FunctionHook.h"

NJS_VECTOR PositionLockTEST = {88,0,1500};

static SaveState SaveStates[10] = { SaveState() };
static int CurrentSaveState = 0;

int savestateMessageTimer = 0;
std::string savestateMessage = "";
bool shouldLoad = false;

void DeserialiseStates(std::string filepath, SaveState* states);
void SerialiseStates(SaveState* states);

FunctionHook<void, task*> TimedMusicChange_h((intptr_t)TimedMusicChange);

// the game force music to re load
// we don't need that so delete task when that happens
void TimedMusicChange_r(task* tp)
{
	if (shouldLoad)
	{
		DestroyTask(tp);
		return;
	}

	TimedMusicChange_h.Original(tp);
}

extern "C"
{
	// Executed at startup, contains helperFunctions and the path to your mod (useful for getting the config file.)
	// This is where we override functions, replace static data, etc.
	__declspec(dllexport) void __cdecl Init(const char* path, const HelperFunctions& helperFunctions)
	{
		//DeserialiseStates(std::string(path) + "\\save.states", SaveStates);

		PrintDebug("Current save slot: %d\n",CurrentSaveState);
		TimedMusicChange_h.Hook(TimedMusicChange_r);
	}

	// Executed every running frame of SADX
	__declspec(dllexport) void __cdecl OnFrame()
	{

		if (shouldLoad)
		{
			// make sure camera reached mode 2 so we don't overwrite its settings
			if (playertwp[0] && playertwp[0]->cwp && camera_twp && camera_twp->mode > 1)
			{
				SaveStates[CurrentSaveState].Load();
				shouldLoad = false;
			}


		}
	}

	// Executed before the game processes input
	__declspec(dllexport) void __cdecl OnInput()
	{

		if (ControllerPointers[0]->PressedButtons & Buttons_Left && IsIngame() && GameState == 15)
		{
			SaveStates[CurrentSaveState].initialised = true;
			SaveStates[CurrentSaveState].Save();

		}
		else if (ControllerPointers[0]->PressedButtons & Buttons_Right && !shouldLoad)
		{
			if (SaveStates[CurrentSaveState].data.CURRENT_LEVEL != CurrentLevel || SaveStates[CurrentSaveState].data.CURRENT_ACT != CurrentAct)
				return;

			if (SaveStates[CurrentSaveState].initialised && IsIngame() && GameState == 15)
			{
				SaveStates[CurrentSaveState].ResetGameInfo();
				shouldLoad = true;
			}
		}
		else if (ControllerPointers[0]->PressedButtons & Buttons_Up)
		{
			CurrentSaveState++;

		}
		else if (ControllerPointers[0]->PressedButtons & Buttons_Down)
		{
			CurrentSaveState--;
		}

		CurrentSaveState %= 10;
	}

	// Executed when the game processes input
	__declspec(dllexport) void __cdecl OnControl()
	{
		if (FrameCounter == 90)
		{
			//copything = EntityData1Ptrs[0]->CollisionInfo[0];
			//copything = _nj_camera_;
		}

		if (FrameCounter > 120)
		{
			//PrintDebug("%f, %f, %f\n", EntityData2Ptrs[0]->VelocityDirection.x, EntityData2Ptrs[0]->VelocityDirection.y, EntityData2Ptrs[0]->VelocityDirection.z);
			//PrintDebug("%d\n", EntityData2Ptrs[0]->SomeCollisionVector);
			//EntityData1Ptrs[0]->CollisionInfo[0] = copything;
			//njSetCamera(&copything);
		}
	}



	// Executed when the game is about to terminate
	__declspec(dllexport) void __cdecl OnExit()
	{
	}

	__declspec(dllexport) ModInfo SADXModInfo = { ModLoaderVer }; // This is needed for the Mod Loader to recognize the DLL.
}