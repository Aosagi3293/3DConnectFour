# include "Title.hpp"

Title::Title(const InitData& init)
	: IScene{ init }
	, m_renderTexture{ Scene::Size(), TextureFormat::R8G8B8A8_Unorm_SRGB, HasDepth::Yes }
	, m_cam{ m_renderTexture.size(), Config::CamFOV, Config::CamInitialPostion }
	, m_ps{ HLSL{ U"example/shader/hlsl/forward_triplanar.hlsl", U"PS" } }
	, m_tex{ U"example/textureuv.png" }
{
	InitLighting();
}

void Title::InitLighting() const
{
	Graphics3D::SetGlobalAmbientColor(ColorF{ 0.1 });
	Graphics3D::SetSunColor(ColorF{ 1.0 }); // 平行光
	Graphics3D::SetSunDirection(Vec3{ 0.3, 1, 0.2 }.normalized());
}

void Title::update()
{
	/*if (SimpleGUI::Button(U"ゲームスタート", Vec2{200, 250}, 200))
	{
		changeScene(U"Game");
	}*/
	// ボタンの更新
	{
		m_startTransition.update(m_startButton.mouseOver());

		if (m_startButton.mouseOver())
		{
			Cursor::RequestStyle(CursorStyle::Hand);
		}
	}

	// ボタンのクリック処理
	if (m_startButton.leftClicked()) // ゲームへ
	{
		changeScene(U"Game");
	}
	
}

void Title::draw() const
{
	const Color bg{ 240, 216, 152 }; // クリーム色;

	// 3D描画
	{
		const ScopedRenderTarget3D target{ m_renderTexture.clear(bg) };
		const ScopedCustomShader3D shader{ m_ps };
		Graphics3D::SetPSTexture(0, m_tex);
	}
	
	// 2D転送
	{
		Graphics3D::Flush();
		m_renderTexture.resolve();
		Shader::LinearToScreen(m_renderTexture);
		// ボタン描画
		{
			m_startButton.draw(ColorF{ 1.0, m_startTransition.value() }).drawFrame(2);

			const Font& boldFont = FontAsset(U"TitleFont");
			boldFont(U"ゲームスタート").drawAt(36, m_startButton.center(), ColorF{ 0.1 });
		}
	}
	
	// 2D描画（フォントなど）
	FontAsset(U"TitleFont")(U"タイトル画面").drawAt(Scene::Center(), Palette::White);
	Scene::Rect().drawFrame(0, 0, ColorF(0, 0, 0, 0)); // 透明なフレーム

}
