#include "pch.h"

std::string debugText = "";
int DebugMessageTimer = 0;
int DebugMessageColor = 0;

void DisplayTimed_DebugMessage_OnFrames(const int currentSaveState)
{
	if (DebugMessageTimer && debugText != "")
	{
		auto backup = DebugFontColor;
		auto size = DebugFontSize;
		SetDebugFontSize(22);
		SetDebugFontColor(DebugMessageColor);
		DisplayDebugStringFormatted(NJM_LOCATION(10, 7), debugText.c_str(), currentSaveState);
		SetDebugFontColor(backup.color);
		SetDebugFontSize(size);
		DebugMessageTimer--;
	}
}

void SendTimedDebugMessage(std::string msg, const int timer, const int color)
{
	DebugMessageTimer = timer;
	debugText = msg;
	DebugMessageColor = color;
}