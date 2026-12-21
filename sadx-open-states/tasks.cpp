#include "pch.h"
#include "FunctionHook.h"

extern bool shouldLoad;
extern int timerLastSave;

#define TaskHook FunctionHook<void, task*>

TaskHook TimedMusicChange_h((intptr_t)TimedMusicChange);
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

void Init_TaskPatches()
{
	TimedMusicChange_h.Hook(TimedMusicChange_r);
	ADX_Close_h.Hook(ADX_Close_r);

}