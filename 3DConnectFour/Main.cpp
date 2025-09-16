# include <Siv3D.hpp> // Siv3D v0.6.15
# include "App/src/Core/Config.hpp"
# include "App/src/Core/Game.hpp"
# include "App/src/Core/Title.hpp"
# include "App/src/Core/Result.hpp"

void Main()
{
	Window::Resize(1280, 720);
	FontAsset::Register(U"TitleFont", 25, Typeface::Bold);

	App manager;
	manager.add<Title>(SceneID::Title);
	manager.add<Game>(SceneID::Game);
	manager.add<Result>(SceneID::Result);
	manager.init(SceneID::Title, 0s);

	while (System::Update())
	{
		ClearPrint();	// コンソールのクリア

		if (!manager.update()) break;
	}
}
