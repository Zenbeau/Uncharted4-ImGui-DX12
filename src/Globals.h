#pragma once

#include <filesystem>

#include "../ext/assets/pch.h"


inline std::filesystem::path DLL_PATH;

inline bool g_ShutdownRequested = false;
inline HMODULE dll_handle = nullptr;

inline bool InfHealth_Flag = false;
inline bool ammo_Flag = false;
inline bool player_speed = false;


