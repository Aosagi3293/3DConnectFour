#pragma once
# include <Siv3D.hpp>
# include "Config.hpp"


class Result : public App::Scene
{
private:
	MSRenderTexture m_renderTexture;
	DebugCamera3D m_cam;
	PixelShader m_ps;
	Texture m_tex;

	void InitLighting() const;

	RoundRect m_startButton{ Arg::center(650, 600), 300, 60, 8 };
	RoundRect m_judgeText{ Arg::center(650, 300), 300, 60, 8 };

	Transition m_startTransition{ 0.4s, 0.2s };

	String judgeText;

public:
	Result(const InitData& init);
	void update() override;
	void draw() const override;
};
