#pragma once
# include <Siv3D.hpp>
# include "Config.hpp"


class Result : public App::Scene
{
private:
	String judgeText;

public:
	Result(const InitData& init);
	void update() override;
	void draw() const override;
};
