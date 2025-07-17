# include "Game.hpp"

Game::Game()
	: m_renderTexture{ Scene::Size(), TextureFormat::R8G8B8A8_Unorm_SRGB, HasDepth::Yes }
	, m_cam{ m_renderTexture.size(), Config::CamFOV, Config::CamInitialPostion }
	, m_cameraController{ m_cam }
	, m_ps{ HLSL{ U"example/shader/hlsl/forward_triplanar.hlsl", U"PS" } }
	, m_tex{ U"example/textureuv.png" }
	, m_gameBoard{ Vec3(0, 1, 0), 3, 0.5, 3}
{
	boxSizes.resize(xs.size(), std::vector<Vec3>(xs.size(), Vec3{ 0.5, 0.5, 0.5 }));

	if (!m_ps)
	{
		throw Error{ U"Falied to load Pixel Shader." };
	}
	InitLighting();
}

void Game::InitLighting() const
{
	Graphics3D::SetGlobalAmbientColor(ColorF{ 0.1 });
	Graphics3D::SetSunColor(ColorF{ 1.0 }); // 平方光
	Graphics3D::SetSunDirection(Vec3{ 0.3, 1, 0.2 }.normalized());
}

bool Game::update()
{
	m_cameraController.update(Scene::DeltaTime());
	Graphics3D::SetCameraTransform(m_cam);
	
	// マウス左クリック時
	if (MouseL.down())
	{
		// マウス座標からレイを生成
		Ray ray = m_cam.screenToRay(Cursor::PosF());

		// 4x4のボックスに対して判定
		for (size_t i = 0; i < xs.size(); i++)
			for (size_t j = 0; j < zs.size(); j++)
			{
				Box box{ Vec3{ xs[i], ys[1], zs[j] }, 0.5 };

				// レイとボックスの交差判定
				Optional<float> hit = box.intersects(ray);
				if (hit)
				{
					// クリックされたボックスの処理
					boxSizes[i][j] = Vec3{3.0, 3.0, 3.0}; // ブロックのサイズを変更
				}
			}
	}

	if (KeyTab.up()) meneFlag = !meneFlag;	// メニューの表示切り替え

	return true;
}

void Game::draw() const
{
	const ColorF bg{ 0.2, 0.5, 0.8 }; // 水色
	double BC = 0;

	// 3D描画
	{
		const ScopedRenderTarget3D target{ m_renderTexture.clear(bg) };
		const ScopedCustomShader3D shader{ m_ps };
		Graphics3D::SetPSTexture(0, m_tex);

		for (size_t i = 0; i < xs.size(); i++) //4x4の位置にゲームボードを配置
			for (size_t j = 0; j < zs.size(); j++)
			{
				Color ccolor = (i + j) % 2 == 0 ? ColorF(1.0) : ColorF(0.0);
				Box{ Vec3{ xs[i], ys[0], zs[j] }, 3, 0.5, 3 }.draw(ccolor);
			}
		
		for (size_t i = 0; i < xs.size(); i++) //4x4の位置にブロックが置ける位置を可視化
			for (size_t j = 0; j < zs.size(); j++)
			{
				Color ccolor = Color(137, 226, 225, 128);
				Box{ Vec3{ xs[i], ys[1], zs[j] }, boxSizes[i][j] }.draw(ccolor);
			}

	//	m_gameBoard.draw(ColorF(0));
	}

	// 2D転送
	{
		Graphics3D::Flush();
		m_renderTexture.resolve();
		Shader::LinearToScreen(m_renderTexture);

		ColorF color = ColorF(0.5, 0.65);

		if (meneFlag == true)
		{
			Rect{ wStartPoint, wStartPoint, windowWidth - wStartPoint * 2, windowHeight - wStartPoint * 2 }.draw(color);
		}
	}
}
