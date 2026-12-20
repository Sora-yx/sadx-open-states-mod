#include "pch.h"
#include "savestate.h"

#include <cstdlib>
#include <string>
#include "FunctionHook.h"
#include "message.h"

NJS_VECTOR PositionLockTEST = {88,0,1500};

const static uint8_t slotMax = 10;
static SaveState SaveStates[slotMax] = { SaveState() };
static int CurrentSaveState = 0;

bool shouldLoad = false;
static int timerLastSave = 0;

void DeserialiseStates(std::string filepath, SaveState* states);
void SerialiseStates(SaveState* states);

FunctionHook<void, task*> TimedMusicChange_h((intptr_t)TimedMusicChange);
FunctionHook<void> ADX_Close_h(ADX_Close);

// the game force music to re load
// we don't need that so delete task when that happens
void TimedMusicChange_r(task* tp)
{
	if (shouldLoad || timerLastSave)
	{
		DestroyTask(tp);
		return;
	}

	TimedMusicChange_h.Original(tp);
}

void ADX_Close_r()
{
	if (shouldLoad || timerLastSave)
	{
		return;
	}

	ADX_Close_h.Original();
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
		ADX_Close_h.Hook(ADX_Close_r);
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

		DisplayTimed_DebugMessage_OnFrames(CurrentSaveState);
	}

	// Executed before the game processes input
	__declspec(dllexport) void __cdecl OnInput()
	{

		if (timerLastSave)
			timerLastSave--;

		if (!IsIngame() || GameState != 15)
			return;

		bool wasSlotChanged = false;


		if (ControllerPointers[0]->PressedButtons & Buttons_Left)
		{
			SaveStates[CurrentSaveState].initialised = true;
			SaveStates[CurrentSaveState].Save();
			SendTimedDebugMessage("Saved on slot: %d", 60, 0xFF1dcf01);
		}
		else if (ControllerPointers[0]->PressedButtons & Buttons_Right && !shouldLoad)
		{

			if (SaveStates[CurrentSaveState].data.CURRENT_LEVEL != CurrentLevel || SaveStates[CurrentSaveState].data.CURRENT_ACT != CurrentAct)
			{
				SendTimedDebugMessage("ERROR, FAILED TO LOAD SAVE ON SLOT: %d, LEVEL OR ACT DON'T MATCH!", 60, 0xFFFF0000);
				return;
			}

			if (found_feme_nmb == 3 && CurrentCharacter == Characters_Knuckles)
			{
				SendTimedDebugMessage("ERROR, FAILED TO LOAD SAVE ON SLOT: %d, ALL EMERALDS FOUND!", 60, 0xFFFF0000);
				return;
			}

			if (SaveStates[CurrentSaveState].initialised && IsIngame() && GameState == 15)
			{
				SaveStates[CurrentSaveState].ResetGameInfo();
				timerLastSave = 60;
				shouldLoad = true;
			}
			else
			{
				SendTimedDebugMessage("ERROR, FAILED TO LOAD SAVE ON SLOT: %d, GAMESTATE ISN'T READY YET!", 60, 0xFFFF0000);
				return;
			}

			SendTimedDebugMessage("Loaded Save State on slot %d", 60, 0xFF29c8e1);
		}
		else if (ControllerPointers[0]->PressedButtons & Buttons_Up)
		{
			CurrentSaveState++;
			wasSlotChanged = true;
		}
		else if (ControllerPointers[0]->PressedButtons & Buttons_Down)
		{
			CurrentSaveState--;
			wasSlotChanged = true;
		}

		if (CurrentSaveState < 0)
			CurrentSaveState = slotMax - 1;
		else
			CurrentSaveState %= slotMax;

		if (wasSlotChanged)
		{
			SendTimedDebugMessage("Current Slot %d", 60, 0xFF29c8e1);
			wasSlotChanged = false;
		}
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