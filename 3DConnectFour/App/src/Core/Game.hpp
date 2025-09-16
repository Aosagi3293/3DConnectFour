# pragma once
# include <Siv3D.hpp>
# include "Config.hpp"
# include "../Player/CameraController.hpp"


class Game : public App::Scene
{
private:
	MSRenderTexture m_renderTexture;
	DebugCamera3D m_cam;
	CameraController m_cameraController;

	PixelShader m_ps;
	Texture m_tex;
	Box m_gameBoard;

	Array<Cell> m_cells;	//盤面情報

	enum class CellType {
		GameBoardCell,	// ゲームボードのセル
		PreviewBlockCell,	// プレビュー用のブロック
		PlayerCell,		// プレイヤーのセル
		EmptyCell		// 空白のセル
	};

	std::vector<double> xs = { -4.5, -1.5, 1.5, 4.5, };
	std::vector<double> ys = { -0.25, 1.5, 4.5, 7.5, 10.5 };
	std::vector<double> zs = { -4.5, -1.5, 1.5, 4.5 };

	const std::vector<std::tuple<int, int, int>> directions = {
		{1, 0, 0},  {0, 1, 0},  {0, 0, 1},
		{1, 1, 0},  {1, 0, 1},  {0, 1, 1},
		{1, -1, 0}, {1, 0, -1}, {0, 1, -1},
		{1, 1, 1},  {1, -1, 1}, {1, 1, -1}, {1, -1, -1}
	};

	std::vector<std::vector<std::vector<Vec3>>> boxSizes;
	std::vector<std::vector<std::vector<Color>>> boxColors;
	std::vector<std::vector<std::vector<CellType>>> cellTypes;

	Color PlayerColor = Color (137, 226, 225, 128);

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
