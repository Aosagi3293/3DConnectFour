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

struct Board
{
	Vec3 pos;	//位置
	double size;	//サイズ
	Color color;	//色
};

struct BoardData
{
	Array<Board> finalBoard;	//ボードデータ
};

struct Cell
{
	Vec3 pos;	//位置
	double size;	//サイズ
	Color color;	//色
};

struct CellData
{
	Array<Cell> finalCells;	//最終盤面データ
};

using App = SceneManager<SceneID, GameData>;
