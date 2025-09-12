#include "Result.hpp"
#include "Config.hpp"

Result::Result()
{

}

void Result::update(SceneID& current)
{
	if (SimpleGUI::Button(U"リザルト画面", Vec2{ 400, 300 }))
	{
		current = SceneID::Title;	// シーンをTitleに変更
	}
}

void Result::draw() const
{
	FontAsset(U"TitleFont")(U"リザルト画面").drawAt(Scene::Center(), Palette::White);
}
