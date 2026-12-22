#pragma once

#include "pch.h"
#include "savestate.h"
#include <iostream>
#include <fstream>

constexpr char STATEFILEVERSION = 4;

std::string FilePath;

void DeserialiseStates(std::string filepath, SaveState* states)
{
	FilePath = filepath;

	std::ifstream File;
	File.open(filepath, std::ios::in | std::ios::binary);
	
	if (File)
	{
		char version;
		char stateCount;

		File.read(&version, sizeof(char));
		File.read(&stateCount, sizeof(char));

		for (char i = 0; i < stateCount; i++)
		{
			char index;
			File.read(&index, sizeof(char));

			states[index].initialised = true;
			
			File.read((char*) &(states[index].data), sizeof(SaveStateData));
		}
	}
	else
	{
		PrintDebug("No states file exists or couldn't be loaded.\n");
	}

}

void SerialiseStates(SaveState* states)
{
	std::ofstream File;
	File.open(FilePath, std::ios::out | std::ios::binary);

	if (File)
	{
		char stateCount = 0;

		File.write(&STATEFILEVERSION, sizeof(char)); // Version number (4 at the point of mod creation)
		File.seekp(2 * sizeof(char)); // Skip the next byte for number of initialised states

		for (char i = 0; i < 10; i++)
		{
			if (!states[i].initialised)
			{
				continue;
			}

			File.write(&i, sizeof(char)); // Write current index
			File.write((char*) &states[i].data, sizeof(SaveStateData));
			
			stateCount++;
		}

		File.seekp(sizeof(char)); // Go back to 2nd byte
		File.write(&stateCount, sizeof(char)); // and write state count
	}
	else
	{
		PrintDebug("States file could not be created or opened.\n");
	}
}