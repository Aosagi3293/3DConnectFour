# include "Title.hpp"

Title::Title(const InitData& init)
	: IScene{ init }
	, m_renderTexture{ Scene::Size(), TextureFormat::R8G8B8A8_Unorm_SRGB, HasDepth::Yes }
	, m_cam{ m_renderTexture.size(), Config::CamFOV, Config::CamInitialPostion }
	, m_ps{ HLSL{ U"example/shader/hlsl/forward_triplanar.hlsl", U"PS" } }
	, m_tex{ U"example/textureuv.png" }
{
	// boxSizes, boxColors, cellTypesの初期化
	boxSizes.resize(xs.size());
	boxColors.resize(xs.size());
	for (size_t x = 0; x < xs.size(); ++x)
	{
		boxSizes[x].resize(ys.size());
		boxColors[x].resize(ys.size());
		for (size_t y = 0; y < ys.size(); ++y)
		{
			boxSizes[x][y].resize(zs.size(), Vec3{ 0.5, 0.5, 0.5 });
			boxColors[x][y].resize(zs.size(), Color(137, 226, 225));

			for (size_t z = 0; z < zs.size(); ++z)
			{
			}
		}
	}

	InitLighting();

	getData().board.finalBoard.clear();
}

void Title::InitLighting() const
{
	Graphics3D::SetGlobalAmbientColor(ColorF{ 0.1 });
	Graphics3D::SetSunColor(ColorF{ 1.0 }); // 平行光
	Graphics3D::SetSunDirection(Vec3{ 0.3, 1, 0.2 }.normalized());
}

void Title::update()
{
	Graphics3D::SetCameraTransform(m_cam);	// カメラの設定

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
		changeScene(SceneID::Game, 0s);
	}

	angle += Scene::DeltaTime() * 0.1;

	Vec3 eye{
		target.x + radius * Cos(angle),
		target.y + Config::CamInitialPostion.y,
		target.z + radius * Sin(angle)
	};

	//カメラが一点を見続ける
	m_cam.setView(eye, target);

	for (size_t x = 0; x < xs.size(); x++) //4x4の位置にゲームボードを配置
		for (size_t z = 0; z < zs.size(); z++)
		{
			Color color = (x + z) % 2 == 0 ? ColorF(1.0) : ColorF(0.0);

			Board cell;
			cell.pos = Vec3{ xs[x], ys[0], zs[z] };
			cell.size = Vec3(3, 0.5, 3);
			cell.color = color;

			getData().board.finalBoard.push_back(cell);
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

		for (const auto& cell : getData().board.finalBoard)
		{
			Box(cell.pos, cell.size).draw(cell.color);
		}

		for (const auto& cell : getData().cells.finalCells)
		{
			if (cell.type != CellType::PreviewBlockCell || cell.type != CellType::EmptyCell)
				Box(cell.pos, cell.size).draw(cell.color);
		}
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
			boldFont(U"GameStart").drawAt(36, m_startButton.center(), ColorF{ 0.1 });
		}
	}
	
	// 2D描画（フォントなど）
	m_TitleText.draw(Color{ 255, 255, 255, 128 });
	FontAsset(U"TitleFont")(U"3DConnectFour").drawAt(36, m_TitleText.center(), ColorF{ 0.1 });
	Scene::Rect().drawFrame(0, 0, ColorF(0, 0, 0, 0)); // 透明なフレーム

}
