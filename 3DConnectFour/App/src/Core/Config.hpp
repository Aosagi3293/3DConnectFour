# pragma once
# include <Siv3D.hpp>
#include "GameData.hpp"

namespace Config
{
	inline constexpr double CamMoveSpeed{ 10.0 };
	inline constexpr double CamRotateSpeed{ 0.005 };
	inline constexpr double CamFOV{ 30_deg };
	inline constexpr Vec3 CamInitialPostion{ 10, 16, -32 };
}

enum class SceneID {
	Title,
	Game,
	Result
};

using App = SceneManager<SceneID, GameData>;
