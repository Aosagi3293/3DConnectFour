#pragma once
# include <Siv3D.hpp>
# include "Config.hpp"
# include "../Player/CameraController.hpp"

class Title : public App::Scene
{
private:
	MSRenderTexture m_renderTexture;
	DebugCamera3D m_cam;

	PixelShader m_ps;
	Texture m_tex;

	void InitLighting() const;

	RoundRect m_startButton{ Arg::center(1080, 650), 300, 60, 8 };
	RoundRect m_TitleText{ Arg::center(650, 50), 300, 60, 8 };

	Transition m_startTransition{ 0.4s, 0.2s };

	std::vector<double> xs = { -4.5, -1.5, 1.5, 4.5, };
	std::vector<double> ys = { -0.25, 1.5, 4.5, 7.5, 10.5 };
	std::vector<double> zs = { -4.5, -1.5, 1.5, 4.5 };

	std::vector<std::vector<std::vector<Vec3>>> boxSizes;
	std::vector<std::vector<std::vector<Color>>> boxColors;

	const Vec3 target{ 0 ,1.5 , 0 };
	const double radius = 28;
	double angle = 0.0;

public:
	Title(const InitData& init);
	void update() override;
	void draw() const override;
};
