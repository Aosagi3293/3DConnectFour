# include "Game.hpp"

Game::Game(const InitData& init)
	: IScene{ init }
	, m_renderTexture{ Scene::Size(), TextureFormat::R8G8B8A8_Unorm_SRGB, HasDepth::Yes }	// レンダーテクスチャの初期化
	, m_cam{ m_renderTexture.size(), Config::CamFOV, Config::CamInitialPostion }	// カメラの初期化
	, m_cameraController{ m_cam }	// カメラコントローラーの初期化
	, m_ps{ HLSL{ U"example/shader/hlsl/forward_triplanar.hlsl", U"PS" } }	// ピクセルシェーダーの初期化
	, m_tex{ U"example/textureuv.png" }	// テクスチャの初期化
{
	// boxSizes, boxColors, cellTypesの初期化
	boxSizes.resize(xs.size());
	boxColors.resize(xs.size());
	cellTypes.resize(xs.size());
	for(size_t x = 0; x < xs.size(); ++x)
	{
		boxSizes[x].resize(ys.size());
		boxColors[x].resize(ys.size());
		cellTypes[x].resize(ys.size());
		for (size_t y = 0; y < ys.size(); ++y)
		{
			boxSizes[x][y].resize(zs.size(), Vec3{ 0.5, 0.5, 0.5 });
			boxColors[x][y].resize(zs.size(), Color(0, 0, 0));
			cellTypes[x][y].resize(zs.size(), CellType::EmptyCell);
			for (size_t z = 0; z < zs.size(); ++z)
			{
				if (y == 0)
				{
					cellTypes[x][y][z] = CellType::GameBoardCell;
				}
				
				if (y == 1)
				{
					cellTypes[x][y][z] = CellType::PreviewBlockCell;
				}

				if (y >= 2)
				{
					cellTypes[x][y][z] = CellType::EmptyCell;	// 空白のセルに設定
				}
			}
		}
	}

	if (!m_ps)
	{
		throw Error{ U"Falied to load Pixel Shader." };
	}
	InitLighting();	// ライティングの初期化

	getData().cells.finalCells.clear();
}

void Game::InitLighting() const
{
	Graphics3D::SetGlobalAmbientColor(ColorF{ 0.1 });	// 環境光
	Graphics3D::SetSunColor(ColorF{ 1.0 }); // 平方光
	Graphics3D::SetSunDirection(Vec3{ 0.3, 1, 0.2 }.normalized());	// 平方光の方向
}

void Game::update()
{
	m_cameraController.update(Scene::DeltaTime());	// カメラの更新
	Graphics3D::SetCameraTransform(m_cam);	// カメラの設定
	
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
			for (size_t y = 1; y < ys.size(); y++)
				for (size_t z = 0; z < zs.size(); z++)
				{
					Box box{ Vec3{ xs[x], ys[y], zs[z] }, 0.5 };

					// レイとボックスの交差判定
					Optional<float> hit = box.intersects(ray);

					// 最初のヒット、または今までで最も近いなら記録

					if (hit && (!closestHit || hit.value() < closestHit.value()))
					{
						closestHit = hit.value();
						closestIndex = Point3D{ x, y, z };
					}

					if (cellTypes[x][y][z] == CellType::PlayerCell) continue;
					
					CellType below = CellType::EmptyCell;
					if (y > 0) {
						below = cellTypes[x][y - 1][z];
					}

					CellType current;	// 現在のセルのタイプを決定
					if (below == CellType::GameBoardCell || below == CellType::PlayerCell) {
						// ゲームボードセルまたはプレイヤーセルの下にある場合
						current = CellType::PreviewBlockCell;
						boxColors[x][y][z] = Color(0, 255, 0);	// プレビュー用のブロックセルの色を緑に設定
					}
					else if (below == CellType::PreviewBlockCell || below == CellType::EmptyCell) {
						// プレビュー用のブロックセルまたは空白セルの下にある場合
						current = CellType::EmptyCell;
					}

					cellTypes[x][y][z] = current;
				}

		// 最短のBoxだけに処理を適用
		if (closestHit)
		{
			const auto [x, y, z] = closestIndex;

			if (cellTypes[x][y][z] == CellType::PreviewBlockCell)
			{
				// クリックされたボックスの処理
				cellTypes[x][y][z] = CellType::PlayerCell;	// プレイヤーのセルに変更

				// ターンのカウントを更新
				turnCount += 1;

				// プレイヤーの色を交互に変更
				boxColors[x][y][z] = turnCount % 2 == 0 ? Color(255, 0, 0) : Color(0, 0, 255); // プレイヤーの色を交互に変更

				if (y < ys.size() - 1)
				{
					cellTypes[x][y + 1][z] = CellType::PreviewBlockCell;	// プレビューのセルに変更
				}

				Cell cell;
				cell.pos = Vec3{ xs[x], ys[y], zs[z] };
				cell.size = 3;
				cell.color = boxColors[x][y][z];
				cell.type = cellTypes[x][y][z];

				getData().cells.finalCells.push_back(cell);
			}
		}
	}

	if (KeyTab.up()) meneFlag = !meneFlag;	// メニューの表示切り替え

	// 勝利判定
	if (checkWin())
	{
		getData().win = turnCount % 2 == 0 ? false : true;	//自分のターン（奇数ターン）ならtrue
		// 勝利時にResultシーンへ遷移
		changeScene(SceneID::Result, 0s);
	}
}

void Game::draw() const
{
	const Color bg{ 240, 216, 152 }; // クリーム色

	// 3D描画
	{
		const ScopedRenderTarget3D target{ m_renderTexture.clear(bg) };
		const ScopedCustomShader3D shader{ m_ps };
		Graphics3D::SetPSTexture(0, m_tex);
		/*
		for (size_t x = 0; x < xs.size(); x++) //4x4の位置にゲームボードを配置
			for (size_t z = 0; z < zs.size(); z++)
			{
				Color color = (x + z) % 2 == 0 ? ColorF(1.0) : ColorF(0.0);
				Box{ Vec3{ xs[x], ys[0], zs[z] }, 3, 0.5, 3 }.draw(color);
			}
		*/

		for (const auto& cell : getData().board.finalBoard)
		{
			Box(cell.pos, cell.size).draw(cell.color);
		}

		for (size_t x = 0; x < xs.size(); x++) //4x4の位置にブロックが置ける位置を可視化
			for (size_t y = 1; y < ys.size(); y++)
				for (size_t z = 0; z < zs.size(); z++)
				{
					CellType type = cellTypes[x][y][z];
					const Vec3 pos{ xs[x], ys[y], zs[z] };

					switch (type)
					{
					case CellType::PreviewBlockCell: // プレビュー用のブロックセル
						Box{ pos, 0.5 }.draw(Color(0, 255, 0));
						break;
					case CellType::PlayerCell: // プレイヤーのセル
						Box{ pos, 3, 3, 3 }.draw(boxColors[x][y][z]);
						break;
					case CellType::EmptyCell:
						// 空白セルは描画しない
						break;
					}
				}
	}

	// 2D転送
	{
		Graphics3D::Flush();
		m_renderTexture.resolve();
		Shader::LinearToScreen(m_renderTexture);

		ColorF color = ColorF(0.5, 0.65);

		// メニューの表示
		if (meneFlag == true)
		{
			Rect{ wStartPoint, wStartPoint, windowWidth - wStartPoint * 2, windowHeight - wStartPoint * 2 }.draw(color);
		}
	}
}

bool Game::checkWin() const
{
	for (size_t x = 0; x < xs.size(); ++x)
		for (size_t y = 0; y < ys.size(); ++y)
			for (size_t z = 0; z < zs.size(); ++z)
			{
				// プレイヤーの駒でなければスキップ
				if (cellTypes[x][y][z] != CellType::PlayerCell)
					continue;
				Color color = boxColors[x][y][z];

				// 13方向すべて調べる
				for (const auto& [dx, dy, dz] : directions)
				{
					bool win = true;
					// 1つ目は(x, y, z)自身なので、2～4つ目を調べる
					for (int step = 1; step < 4; ++step)
					{
						int nx = static_cast<int>(x) + dx * step;
						int ny = static_cast<int>(y) + dy * step;
						int nz = static_cast<int>(z) + dz * step;
						// 盤面外なら負け
						if (nx < 0 || ny < 0 || nz < 0 ||
							nx >= static_cast<int>(xs.size()) ||
							ny >= static_cast<int>(ys.size()) ||
							nz >= static_cast<int>(zs.size()))
						{
							win = false;
							break;
						}

						// PlayerCellかつ色が同じか
						if (cellTypes[nx][ny][nz] != CellType::PlayerCell ||
							boxColors[nx][ny][nz] != color)
						{
							win = false;
							break;
						}
					}

					if (win == true) return true; // 4つ並び発見
				}
			}

	return false; // どこにも4つ並びがない
}
