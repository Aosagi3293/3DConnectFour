# include <Siv3D.hpp> // Siv3D v0.6.15
# include "App/src/Core/Config.hpp"
# include "App/src/Core/Game.hpp"
# include "App/src/Core/Title.hpp"
# include "App/src/Core/Result.hpp"

void Main()
{
	Window::Resize(1280, 720);
//	Game game;
	FontAsset::Register(U"TitleFont", 25, Typeface::Bold);

	SceneID current = SceneID::Title;

	Title title;
	Game game;
	Result result;

	/*
	App manager;
	manager.add<Title>(U"Title");
	manager.add<Game>(U"Game");
	manager.add<Result>(U"Result");
	manager.init(U"Title");
*/

	while (System::Update())
	{
		ClearPrint();	// コンソールのクリア

		/*
		if (!game.update()) break;
		game.draw();
		*/

		//if (!manager.update()) break;

		switch (current) {
		case SceneID::Title:
			title.update(current);
			title.draw();
			break;
		case SceneID::Game:
			game.update(current);
			game.draw();
			break;
		case SceneID::Result:
			result.update(current);
			result.draw();
			break;
		}
	}
}
