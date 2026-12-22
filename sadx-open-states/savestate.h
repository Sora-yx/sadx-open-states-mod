#pragma once

#pragma pack(push, 1)
struct PartialAnimThing
{
	short State;
	short field_2;
	short Index;
	short LastIndex;
	short LastIndex2;
	short field_A;
	short field_C;
	short field_E;
	float Frame;
	int dword14;
};

struct SetData
{
	int8_t count;
	int8_t userFlag;
	int16_t condition;
};

struct EmeraldState
{
	int32_t onGame;
	KnFragmSetStr set[3];
	int32_t found;
	NJS_POINT3 kimepose;
};

struct CartData
{
	bool WasOnACart;
	ENEMY_CART_DATA data;
	NJS_POINT3 pos;
	Angle3 ang;
	Uint8 mode;
	Sint32 colliFlag;
	Sint16 setIndex;
};

struct SaveStateData
{
	uint8_t PARTIAL_PLAYER_TASKWK[0x2C]; // pos, rot, timer etc.

	int16_t RINGS;
	char LIVES;

	char TIME_FRAMES;
	char TIME_SECONDS;
	char TIME_MINUTES;

	short PAUSE_ENABLED;

	uint8_t PARTIAL_PLAYER_WORKER[0x60];
	PartialAnimThing ANIMATION_DATA;
	uint8_t PLAYER_MTNWK2[sizeof(motionwk2) - offsetof(motionwk2, spd)]; // we don't want to copy the union which has dead pointer

	char PLAYER_FRAME;
	uint8_t POS_HISTORY[0x6000];
	uint8_t ANG_HISTORY[0x6000];

	uint8_t CAMERA_TWP[sizeof(taskwk)];
	uint8_t CAMERA_STRUCT_THING[sizeof(taskwk)];
	uint8_t CAMERA_CONTROL_WORK[sizeof(_camcontwk)];
	uint8_t CAMERA_SYSTEM_WORK[sizeof(_CameraSystemWork)];
	uint8_t CAMERA_PARAM[0x24];
	uint8_t EXTERN_CAMERA_PARAM[0x24];
	uint8_t OBJ_ADJUST_PARAM[0x18];
	int32_t CAMERA_TIMER;
	int32_t EVENT_RELEASE_TIMER;
	uint8_t CAMERA_LAST_POSITION[0xC];
	uint8_t CAMERA_POSITION_DELTA[0xC];
	uint8_t PLAYER_STATUS_LAST_POS[0xC];
	int32_t VIEW_ANGLE;
	int32_t PERSPECTIVE_VALUE;
	uint32_t FREE_CAMERA_MODE;
	uint8_t FREE_CAM_WORK[0x6C];
	int32_t CAMERA_MODE;
	uint8_t CHASE_BUFFER[0x258];
	uint8_t CAMERA_MODE_WORK[0x25C];

	int CURRENT_ACT;
	int16_t CURRENT_LEVEL;
	short CURRENT_CHARACTER;

	int16_t NUM_STATUS_ENTRY;
	SetData SET_STATUS[1024];

	EmeraldState KNUX_EMERALD;
	CartData CART_DATA;
};
#pragma pack(pop)

class SaveState
{
public:
	SaveStateData data;
	bool initialised;

	SaveState();

	void Save();
	void Load();
	void ResetGameInfo();
	void LoadSetFlags();
	void LoadEmeraldData();
	void LoadCartData();
	
};

