#include "Result.hpp"
#include "Config.hpp"

Result::Result(const InitData& init)
	: IScene{ init }
{

}

void Result::update()
{
	if (SimpleGUI::Button(U"リザルト画面", Vec2{ 400, 300 }))
	{
		changeScene(SceneID::Title);

		//current = SceneID::Title;	// シーンをTitleに変更
	}
}

void Result::draw() const
{
	FontAsset(U"TitleFont")(U"リザルト画面").drawAt(Scene::Center(), Palette::White);
}
