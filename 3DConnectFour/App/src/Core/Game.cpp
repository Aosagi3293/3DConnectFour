# include "Game.hpp"

Game::Game()
	: m_renderTexture{ Scene::Size(), TextureFormat::R8G8B8A8_Unorm_SRGB, HasDepth::Yes }
	, m_cam{ m_renderTexture.size(), Config::CamFOV, Config::CamInitialPostion }
	, m_cameraController{ m_cam }
	, m_ps{ HLSL{ U"example/shader/hlsl/forward_triplanar.hlsl", U"PS" } }
	, m_tex{ U"example/textureuv.png" }
	, m_gameBoard{ Vec3(0, 1, 0), 3, 0.5, 3}
{
	boxSizes.resize(xs.size());
	boxColors.resize(xs.size());
	for(size_t i = 0; i < xs.size(); ++i)
	{
		boxSizes[i].resize(ys.size());
		boxColors[i].resize(ys.size());
		for (size_t j = 0; j < ys.size(); ++j)
		{
			boxSizes[i][j].resize(zs.size(), Vec3{ 0.5, 0.5, 0.5 });
			boxColors[i][j].resize(zs.size(), Color(137, 226, 225));
		}
	}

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

		// 最も近い交差を記録する変数
		Optional<float> closestHit; // 最短距離
		Point3D closestIndex;       // 最短ヒットの[x, y, z]

		// 4x4のボックスに対して判定
		for (size_t x = 0; x < xs.size(); x++)
			for (size_t y = 0; y < ys.size(); y++)
				for (size_t z = 0; z < zs.size(); z++)
				{
					Box box{ Vec3{ xs[x], ys[y], zs[z] }, 0.5 };

					// レイとボックスの交差判a定
					Optional<float> hit = box.intersects(ray);

					// 最初のヒット、または今までで最も近いなら記録

					if (hit && (!closestHit || hit.value() < closestHit.value()))
					{
						closestHit = hit.value();
						closestIndex = Point3D{ x, y, z };
					}
				}

		// 最短のBoxだけに処理を適用
		if (closestHit)
		{
			const auto [x, y, z] = closestIndex;
			// クリックされたボックスの処理
			boxSizes[x][y][z] = Vec3{ 3.0, 3.0, 3.0 }; // ブロックのサイズを変更
			boxColors[x][y][z] = Color(255, 0, 0); // ブロックの色を赤に変更
		}
	}

	if (KeyTab.up()) meneFlag = !meneFlag;	// メニューの表示切り替え

	return true;
}

void Game::draw() const
{
	const Color bg{ 240, 216, 152 }; // クリーム色
	double BC = 0;

	// 3D描画
	{
		const ScopedRenderTarget3D target{ m_renderTexture.clear(bg) };
		const ScopedCustomShader3D shader{ m_ps };
		Graphics3D::SetPSTexture(0, m_tex);

		for (size_t x = 0; x < xs.size(); x++) //4x4の位置にゲームボードを配置
			for (size_t z = 0; z < zs.size(); z++)
			{
				Color color = (x + z) % 2 == 0 ? ColorF(1.0) : ColorF(0.0);
				Box{ Vec3{ xs[x], ys[0], zs[z] }, 3, 0.5, 3 }.draw(color);
			}
		
		for (size_t x = 0; x < xs.size(); x++) //4x4の位置にブロックが置ける位置を可視化
			for (size_t y = 1; y < ys.size(); y++)
				for (size_t z = 0; z < zs.size(); z++)
				{
					Box{ Vec3{ xs[x], ys[y], zs[z] }, 0.5 }.draw(boxColors[x][y][z]);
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
