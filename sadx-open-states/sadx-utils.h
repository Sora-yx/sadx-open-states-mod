#pragma once


VoidFunc(GameInit, 0x4159A0);
VoidFunc(sub_401590, 0x401590);

FunctionPointer(void, CharColliOn, (taskwk* twp), 0x4BD180); // Enable character collisions
FunctionPointer(void, CharColliOff, (taskwk* twp), 0x4BD1B0); // Disable character collisions

DataPointer(taskwk*, camera_twp, 0x3B2CBB0);
DataArray(uint8_t, cameraParam, 0x3B2CB7C, 0x24);
DataArray(uint8_t, externCameraParam, 0x3B2C6CC, 0x24);
DataArray(uint8_t, objAdjustParam, 0x3B2CA20, 0x18);
DataPointer(Sint32, cameraTimer, 0x3B2CAD0);
DataPointer(Sint32, eventReleaseTimer, 0x3B2CA18);
DataPointer(NJS_POINT3, ___PlayerStatus_last_pos, 0x3B2CAB0);
DataArray(uint8_t, freeCamWork, 0x3B2C958, 0x6C);
DataPointer(Sint32, view_angle, 0x3B2CA98);
DataPointer(Sint32, perspective_value, 0x3B2CBB4);
DataPointer(Sint32, free_camera_mode, 0x3B2CBA8);
DataArray(uint8_t, chase_buffer, 0x3B2C6F8, 0x258);

DataArray(uint8_t, camModeWork, 0x3C4AB94, 0x25C); // stage of each cam mod and adjust (camsonic, path etc.)
DataPointer(taskwk*, ccsi_camera_twp, 0x3C4AC90);

DataArray(char, playerFrame, 0x3B36D80, 0x8);
DataArray(uint8_t, pos_history, 0x3B3CE10, 0x6000);
DataArray(uint8_t, ang_history, 0x3B36DF0, 0x6000);
