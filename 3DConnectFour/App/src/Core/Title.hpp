#pragma once
# include <Siv3D.hpp>
# include "Config.hpp"

using App = SceneManager<String>;

class Title : public App::Scene
{
private:
	MSRenderTexture m_renderTexture;
	DebugCamera3D m_cam;
	PixelShader m_ps;
	Texture m_tex;

	void InitLighting() const;

	RoundRect m_startButton{ Arg::center(400, 300), 300, 60, 8 };
	//RoundRect m_exitButton{ Arg::center(400, 500), 300, 60, 8 };

	Transition m_startTransition{ 0.4s, 0.2s };
	//Transition m_exitTransition{ 0.4s, 0.2s };

public:
	Title(const InitData& init);
	void update() override;
	void draw() const override;
};
