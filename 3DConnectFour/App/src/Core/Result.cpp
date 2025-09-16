#include "Result.hpp"
#include "Config.hpp"

Result::Result(const InitData& init)
	: IScene{ init }
{

}

void Result::update()
{
	if (getData().win == true)
	{
		judgeText = U"勝ち";
	}
	else
	{
		judgeText = U"負け";
	}

	if (SimpleGUI::Button(U"タイトルへ", Vec2{ 400, 300 }))
	{
		changeScene(SceneID::Title);
	}
}

void Result::draw() const
{
	FontAsset(U"TitleFont")(U"貴方は : " + judgeText).drawAt(Scene::Center(), Palette::White);
}
