# pragma once
# include <Siv3D.hpp>
# include "Config.hpp"
# include "../Player/CameraController.hpp"

using App = SceneManager<String>;

class Game : public App::Scene
{
private:
	MSRenderTexture m_renderTexture;
	DebugCamera3D m_cam;
	CameraController m_cameraController;

	PixelShader m_ps;
	Texture m_tex;
	Box m_gameBoard;

	enum class CellType {
		GameBoardCell,	// ゲームボードのセル
		PreviewBlockCell,	// プレビュー用のブロック
		PlayerCell,		// プレイヤーのセル
		EmptyCell		// 空白のセル
	};

	std::vector<std::tuple<float, float, float>> cellSizes = {
		{3, 0.5, 3},// ゲームボードのセル
		{1, 1, 1},	// プレビュー用のブロック
		{3, 3, 3},	// プレイヤーのセル
		{0, 0, 0},	//空白のセル
	};

	std::vector<Color> cellColors = {
		Color(255, 255, 255),	// 白のセルの色
		Color(0, 0, 0),			// 黒のセルの色
		Color(137, 226, 225),	// プレビュー用のブロックの色
		Color(255, 0, 0),	// プレイヤー1のセルの色
		Color(0, 0, 255),	// プレイヤー2のセルの色
	};

	Color PlayerColor = Color (137, 226, 225, 128);

	std::vector<double> xs = {
		-4.5, -1.5, 1.5, 4.5,
	};

	std::vector<double> ys = {
		-0.25, 1.5, 4.5, 7.5, 10.5
	};

	std::vector<double> zs = {
		-4.5, -1.5, 1.5, 4.5
	};

	const std::vector<std::tuple<int, int, int>> directions = {
		{1, 0, 0},  {0, 1, 0},  {0, 0, 1},
		{1, 1, 0},  {1, 0, 1},  {0, 1, 1},
		{1, -1, 0}, {1, 0, -1}, {0, 1, -1},
		{1, 1, 1},  {1, -1, 1}, {1, 1, -1}, {1, -1, -1}
	};

	std::vector<std::vector<std::vector<Vec3>>> boxSizes;
	std::vector<std::vector<std::vector<Color>>> boxColors;
	std::vector<std::vector<std::vector<CellType>>> cellTypes;

	struct Cell {
		Vec3 pos;	// セルの位置
		CellType type;	// セルのタイプ
	};

	Array<Cell> cells;

	bool meneFlag = false;	// メニューの表示切り替え

	int turnCount = 0; // ターンカウントの初期化

	int wStartPoint = 50;
	int windowWidth = Scene::Width();
	int windowHeight = Scene::Height();

	void InitLighting() const;
public:
	Game(const InitData& init);
	void update() override;
	void draw() const override;
	bool checkWin() const;
};
