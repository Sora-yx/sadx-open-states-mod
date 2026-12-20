#include "pch.h"
#include "savestate.h"

SaveState::SaveState()
{
	initialised = false;
}

static void DestroyMostTasks()
{
	for (int i = 0; i < 7; i++)
	{
		task* tp = (task*)ObjectListThing[i];

		while (tp)
		{
			task* next = tp->next;

			if (tp->exec && (ObjectMaster*)tp != SoundManager_ptr) // we want to keep music
			{
				DestroyTask(tp);
			}

			tp = next;
		}
	}
}

void ActionEnd()
{
	dsStop_all();
	sub_401590();
	DestroyMostTasks();
	ClearSpriteTable();
	pdVibMxStop(0);
}

void SaveState::LoadEmeraldData()
{
	if (found_feme_nmb != 3 && CurrentCharacter == Characters_Knuckles)
	{
		ke_ongame_flg = data.KNUX_EMERALD.onGame;
		found_feme_nmb = data.KNUX_EMERALD.found;
		kimepose_pos = data.KNUX_EMERALD.kimepose;
		memcpy(fragmset_tbl, data.KNUX_EMERALD.set, sizeof(data.KNUX_EMERALD.set));
	}
}

// for better load state, we can call what the game does when you restart a level
// this allows objects to reset properly 
void SaveState::ResetGameInfo()
{
	ActionEnd();
	GameInit();
	LoadSetFlags();
	SaveState::LoadEmeraldData();

}


void SaveState::LoadSetFlags()
{
	for (int i = 0; i < numStatusEntry; i++)
	{
		objStatusEntry[i].scCount = data.SET_STATUS[i].count;
		objStatusEntry[i].scUserFlag = data.SET_STATUS[i].userFlag;
		objStatusEntry[i].ssCondition = data.SET_STATUS[i].condition;
	}
}

void SaveState::Save()
{
	data.POSITION = EntityData1Ptrs[0]->Position;
	data.ROTATION = EntityData1Ptrs[0]->Rotation;

	data.LIVES = Lives;
	data.RINGS = Rings;

	data.TIME_FRAMES = TimeFrames;
	data.TIME_SECONDS = TimeSeconds;
	data.TIME_MINUTES = TimeMinutes;
	memcpy(data.PARTIAL_PLAYER_WORKER, CharObj2Ptrs[0], 0x60);

	data.ACTION = EntityData1Ptrs[0]->Action;
	data.NEXT_ACTION = EntityData1Ptrs[0]->NextAction;
	data.UNKNOWN_ENTITY_DATA1 = EntityData1Ptrs[0]->Unknown;
	data.STATUS = EntityData1Ptrs[0]->Status;
	data.INVULNERABLE_TIME = EntityData1Ptrs[0]->InvulnerableTime;

	data.PLAYER_FRAME = playerFrame[0];
	memcpy(data.POS_HISTORY, pos_history, 0x6000);
	memcpy(data.ANG_HISTORY, ang_history, 0x6000);

	memcpy(data.CAMERA_TWP, camera_twp, sizeof(taskwk));
	memcpy(data.CAMERA_STRUCT_THING, &CameraStructThing, sizeof(taskwk));
	memcpy(data.CAMERA_CONTROL_WORK, &cameraControlWork, sizeof(_camcontwk));
	memcpy(data.CAMERA_SYSTEM_WORK, &cameraSystemWork, sizeof(_CameraSystemWork));
	memcpy(data.CAMERA_PARAM, cameraParam,  0x24);
	memcpy(data.EXTERN_CAMERA_PARAM, externCameraParam,  0x24);
	memcpy(data.OBJ_ADJUST_PARAM, objAdjustParam,  0x18);
	data.CAMERA_TIMER = cameraTimer;
	data.EVENT_RELEASE_TIMER = eventReleaseTimer;
	memcpy(data.CAMERA_LAST_POSITION, &CameraLastPosition, sizeof(NJS_POINT3));
	memcpy(data.CAMERA_POSITION_DELTA, &CameraPositionDelta,  sizeof(NJS_POINT3));
	memcpy(data.PLAYER_STATUS_LAST_POS, &___PlayerStatus_last_pos,  sizeof(NJS_POINT3));
	data.VIEW_ANGLE = view_angle;
	data.PERSPECTIVE_VALUE = perspective_value;
	data.FREE_CAMERA_MODE = free_camera_mode;
	memcpy(data.FREE_CAM_WORK, freeCamWork,  0x6C);
	data.CAMERA_MODE = Camera_Mode;
	memcpy(data.CHASE_BUFFER, chase_buffer, 0x258);
	memcpy(data.CAMERA_MODE_WORK, camModeWork, 0x25C);

	data.CURRENT_LEVEL = CurrentLevel;
	data.CURRENT_ACT = CurrentAct;
	data.CURRENT_CHARACTER = CurrentCharacter;
	data.PAUSE_ENABLED = PauseEnabled;

	AnimThing tempAnimData = CharObj2Ptrs[0]->AnimationThing;
	memcpy(&(data.ANIMATION_DATA), &tempAnimData, sizeof(PartialAnimThing));


	data.NUM_STATUS_ENTRY = numStatusEntry;

	for (int i = 0; i < numStatusEntry; i++)
	{
		data.SET_STATUS[i].count = objStatusEntry[i].scCount;
		data.SET_STATUS[i].userFlag = objStatusEntry[i].scUserFlag;
		data.SET_STATUS[i].condition = objStatusEntry[i].ssCondition & ~(0x1 | 0x2 | 0x4000);
	}

	if (found_feme_nmb != 3 && CurrentCharacter == Characters_Knuckles)
	{
		data.KNUX_EMERALD.found = found_feme_nmb;
		data.KNUX_EMERALD.kimepose = kimepose_pos;
		data.KNUX_EMERALD.onGame = ke_ongame_flg;
		memcpy(data.KNUX_EMERALD.set, fragmset_tbl, sizeof(data.KNUX_EMERALD.set));
	}

	PrintDebug("%f\n", data.POSITION.x);
	PrintDebug("%d\n", data.ROTATION.y);
	PrintDebug("%d\n", data.LIVES);
	PrintDebug("%d\n", data.RINGS);
	PrintDebug("%d\n", data.ACTION);
	PrintDebug("%d\n", data.NEXT_ACTION);
	PrintDebug("%d\n", data.STATUS);
	PrintDebug("%d\n", data.INVULNERABLE_TIME);

	PrintDebug("%d\n", data.CURRENT_LEVEL);
	PrintDebug("%d\n", data.CURRENT_ACT);
	PrintDebug("%d\n", data.CURRENT_CHARACTER);
}

void SaveState::Load()
{
	auto p = playertwp[0];

	CharColliOff(p);

	PositionPlayer(0, data.POSITION.x, data.POSITION.y, data.POSITION.z);
	EntityData1Ptrs[0]->Rotation = data.ROTATION;

	Lives = data.LIVES;
	Rings = data.RINGS;

	TimeFrames = data.TIME_FRAMES;
	TimeSeconds = data.TIME_SECONDS;
	TimeMinutes = data.TIME_MINUTES;

	PauseEnabled = data.PAUSE_ENABLED;

	EntityData1Ptrs[0]->Action = data.ACTION;
	EntityData1Ptrs[0]->NextAction = data.NEXT_ACTION;
	EntityData1Ptrs[0]->Unknown = data.UNKNOWN_ENTITY_DATA1;
	EntityData1Ptrs[0]->Status = data.STATUS;
	EntityData1Ptrs[0]->InvulnerableTime = data.INVULNERABLE_TIME;

	playerFrame[0] = data.PLAYER_FRAME;
	memcpy(pos_history, data.POS_HISTORY, 0x6000);
	memcpy(ang_history, data.ANG_HISTORY, 0x6000);
	
	memcpy(camera_twp, data.CAMERA_TWP, sizeof(taskwk));
	memcpy(&CameraStructThing, data.CAMERA_STRUCT_THING, sizeof(taskwk));
	memcpy(&cameraControlWork, data.CAMERA_CONTROL_WORK, sizeof(_camcontwk));
	memcpy(&cameraSystemWork, data.CAMERA_SYSTEM_WORK, sizeof(_CameraSystemWork));
	memcpy(cameraParam, data.CAMERA_PARAM, 0x24);
	memcpy(externCameraParam, data.EXTERN_CAMERA_PARAM, 0x24);
	memcpy(objAdjustParam, data.OBJ_ADJUST_PARAM, 0x18);
	cameraTimer = data.CAMERA_TIMER;
	eventReleaseTimer = data.EVENT_RELEASE_TIMER;
	memcpy(&CameraLastPosition, data.CAMERA_LAST_POSITION, sizeof(NJS_POINT3));
	memcpy(&CameraPositionDelta, data.CAMERA_POSITION_DELTA, sizeof(NJS_POINT3));
	memcpy(&___PlayerStatus_last_pos, data.PLAYER_STATUS_LAST_POS, sizeof(NJS_POINT3));
	view_angle = data.VIEW_ANGLE;
	perspective_value = data.PERSPECTIVE_VALUE;
	free_camera_mode = data.FREE_CAMERA_MODE;
	memcpy(freeCamWork, data.FREE_CAM_WORK, 0x6C);
	Camera_Mode = data.CAMERA_MODE;
	memcpy(chase_buffer, data.CHASE_BUFFER, 0x258);
	taskwk* ccsi = ccsi_camera_twp;
	memcpy(camModeWork, data.CAMERA_MODE_WORK, 0x25C);
	ccsi_camera_twp = ccsi;

	memcpy(&(CharObj2Ptrs[0]->AnimationThing), &(data.ANIMATION_DATA), sizeof(PartialAnimThing));
	memcpy(CharObj2Ptrs[0], data.PARTIAL_PLAYER_WORKER, 0x60);

	CharColliOn(p);
}