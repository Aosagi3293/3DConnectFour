#include "Result.hpp"

Result::Result(const InitData& init) : IScene{ init } {}

void Result::update()
{
	if (SimpleGUI::Button(U"リザルト画面", Vec2{ 400, 300 }))
	{
		changeScene(U"Title");
	}
}

void Result::draw() const
{
	FontAsset(U"TitleFont")(U"リザルト画面").drawAt(Scene::Center(), Palette::White);
}
