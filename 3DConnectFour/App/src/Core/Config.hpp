# pragma once
# include <Siv3D.hpp>

namespace Config
{
	inline constexpr double CamMoveSpeed{ 10.0 };
	inline constexpr double CamRotateSpeed{ 0.005 };
	inline constexpr double CamFOV{ 30_deg };
	inline constexpr Vec3 CamInitialPostion{ 10, 20, -32 };
}

enum class SceneID {
	Title,
	Game,
	Result
};

enum class CellType {
	GameBoardCell,	// ゲームボードのセル
	PreviewBlockCell,	// プレビュー用のブロック
	PlayerCell,		// プレイヤーのセル
	EmptyCell		// 空白のセル
};

struct Board
{
	Vec3 pos;	//位置
	Vec3 size;	//サイズ
	Color color;	//色
};

struct Cell
{
	Vec3 pos;	//位置
	double size;	//サイズ
	Color color;	//色
	CellType type;
};

struct BoardState
{
	Array<Board> finalBoard;	//ボードデータ
};

struct CellState
{
	Array<Cell> finalCells;	//最終盤面データ
};

struct GameData
{
	bool win = false;	//勝利したかを判定する
	BoardState board;
	CellState cells;
};

using App = SceneManager<SceneID, GameData>;
