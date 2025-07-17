# pragma once
# include <Siv3D.hpp>
# include "Config.hpp"
# include "../Player/CameraController.hpp"

class Game
{
private:
	MSRenderTexture m_renderTexture;
	DebugCamera3D m_cam;
	CameraController m_cameraController;

	PixelShader m_ps;
	Texture m_tex;
	Box m_gameBoard;

	std::vector<double> xs = {
		-4.5, -1.5, 1.5, 4.5,
	};

	std::vector<double> ys = {
		-0.25, 1.5, 3.0, 4.5, 6.0
	};

	std::vector<double> zs = {
		-4.5, -1.5, 1.5, 4.5
	};

	std::vector<std::vector<Vec3>> boxSizes;

	bool meneFlag = false;	// メニューの表示切り替え

	int wStartPoint = 50;
	int windowWidth = Scene::Width();
	int windowHeight = Scene::Height();

	void InitLighting() const;
public:
	Game();
	bool update();
	void draw() const;
};
