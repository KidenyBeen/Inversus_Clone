#include "MainH.h"
#include "Scene.h"
#include "GraphicsPipeline.h"
Scene::Scene(Player* pPlayer)
{
	m_pPlayer = pPlayer;
}

Scene::~Scene()
{
}

void Scene::OnProcessingMouseMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam)
{
	switch (nMessageID)
	{
	case WM_LBUTTONDOWN:
	{
		MousePoint.x = LOWORD(lParam);
		MousePoint.y = HIWORD(lParam);
		if (MousePoint.x > 880 && MousePoint.x < 1000 && MousePoint.y >500 && MousePoint.y < 550)	//난이도 선택 버튼 관련
		{
			if (m_nLevelCount % 2 == 0) // 난이도 선택 창 띄우기
			{
				m_bLevel = true;
				m_bStop = true;
			}   
			else
			{
				m_bLevel = false;
				m_bStop = false;
			}	
			m_nLevelCount++;
		}
		if (m_bLevel)
		{
			if (MousePoint.x > 140 && MousePoint.x < 330 && MousePoint.y >260 && MousePoint.y < 320)	
			{
				ReleaseObjects();
				m_pPlayer->m_nbullets = 8;
				for (int i = 0; i < 8; i++)
				{
					m_pPlayer->m_ammo[i]->SetActive(true);
					m_pPlayer->m_ammo[i]->SetColor(RGB(255, 255, 255));
				}
				for (int i = 0; i < 20; i++)
				{
					m_pPlayer->m_bullets[i]->Reset();
				}
				m_pPlayer->m_nHP = 5;
				m_pPlayer->SetPosition(0, 0);
				m_pPlayer->m_ngraColornum = 255;
				m_pPlayer->m_fElapsedTime = 0.0f;
				m_pPlayer->m_bSpawnKill = false;
				m_pPlayer->m_fDeadTime = 0.0f;
				m_pPlayer->m_bAlive = true;
				m_pPlayer->SetActive(true);
				m_pPlayer->m_bGodMod = false;
				m_nSelectLevel = 1;
				m_nEnemys = 20;
				m_nrows = 8;	//우선 1단계 행 블록 갯수
				m_ncols = 12;	//우선 1단계 열 블록 개수
				m_bLevel = false;
				m_bStop = false;
				m_fTime = 60;
				m_fScoreTime = 0;
				BuildObjects();
			}
			else if (MousePoint.x > 345 && MousePoint.x < 535 && MousePoint.y >260 && MousePoint.y < 320)
			{
				ReleaseObjects();
				m_pPlayer->m_nbullets = 8;
				for (int i = 0; i < 8; i++)
				{
					m_pPlayer->m_ammo[i]->SetActive(true);
					m_pPlayer->m_ammo[i]->SetColor(RGB(255, 255, 255));
				}
				for (int i = 0; i < 20; i++)
				{
					m_pPlayer->m_bullets[i]->Reset();
				}
				m_pPlayer->m_nHP = 5;
				m_pPlayer->SetPosition(0, 0);
				m_pPlayer->m_ngraColornum = 255;
				m_pPlayer->m_fElapsedTime = 0.0f;
				m_pPlayer->m_bSpawnKill = false;
				m_pPlayer->m_fDeadTime = 0.0f;
				m_pPlayer->m_bAlive = true;
				m_pPlayer->SetActive(true);
				m_pPlayer->m_bGodMod = false;
				m_nSelectLevel = 2;
				m_nEnemys = 20;
				m_nrows = 10;	
				m_ncols = 14;	
				m_bLevel = false;
				m_bStop = false;
				m_fTime = 200;
				m_fScoreTime = 0;
				BuildObjects();
			}
			else if (MousePoint.x > 550 && MousePoint.x < 740 && MousePoint.y >260 && MousePoint.y < 320)
			{
				ReleaseObjects();
				m_pPlayer->m_nbullets = 8;
				for (int i = 0; i < 8; i++)
				{
					m_pPlayer->m_ammo[i]->SetActive(true);
					m_pPlayer->m_ammo[i]->SetColor(RGB(255, 255, 255));
				}
				for (int i = 0; i < 20; i++)
				{
					m_pPlayer->m_bullets[i]->Reset();
				}
				m_pPlayer->m_nHP = 5;
				m_pPlayer->SetPosition(0, 0);
				m_pPlayer->m_ngraColornum = 255;
				m_pPlayer->m_fElapsedTime = 0.0f;
				m_pPlayer->m_bSpawnKill = false;
				m_pPlayer->m_fDeadTime = 0.0f;
				m_pPlayer->m_bAlive = true;
				m_pPlayer->SetActive(true);
				m_pPlayer->m_bGodMod = false;
				m_nSelectLevel = 3;
				m_nEnemys = 32;
				m_nrows = 10;	
				m_ncols = 14;	
				m_bLevel = false;
				m_bStop = false;
				m_fTime = 400;
				m_fScoreTime = 0;
				BuildObjects();
			}
		}
		break;
	}
	case WM_MOUSEMOVE:
	{
		MousePoint.x = LOWORD(lParam);
		MousePoint.y = HIWORD(lParam);
		if (MousePoint.x > 880 && MousePoint.x < 1000 && MousePoint.y >500 && MousePoint.y < 550)
		{
			m_dlevelDefaultColor = RGB(150, 150, 150);
		}
		else
		{
			m_dlevelDefaultColor = RGB(128, 128, 128);
		}
		if (m_bLevel)
		{
			if (MousePoint.x > 140 && MousePoint.x < 330 && MousePoint.y >260 && MousePoint.y < 320)
			{
				m_dEazyColor = RGB(150, 150, 150);
			}
			else if (MousePoint.x > 345 && MousePoint.x < 535 && MousePoint.y >260 && MousePoint.y < 320)
			{
				m_dNomalColor = RGB(150, 150, 150);
			}
		
			else if (MousePoint.x > 550 && MousePoint.x < 740 && MousePoint.y >260 && MousePoint.y < 320)
			{
				m_dHardColor = RGB(150, 150, 150);
			}
			else
			{
				m_dEazyColor = RGB(128, 128, 128);
				m_dNomalColor = RGB(128, 128, 128);
				m_dHardColor = RGB(128, 128, 128);
			}
		}
		break;
	}
	}
}

void Scene::OnProcessingKeyboardMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam)	//게임 내 작동하는 키보드 이벤트를 게임 프레임 워크에 게임 설정보다 먼저 처리해준다.
{
	switch (nMessageID)
	{
	case WM_KEYDOWN:	//우선 총알 공격 입력 받고 있어
		switch (wParam) // wParam은 키 입력 코드입니다.
		{
		case 'W':
			m_pPlayer->Fire(Point2D(0, 1));
			break;
		case 'A':
			m_pPlayer->Fire(Point2D(-1, 0));
			break;
		case 'S':
			m_pPlayer->Fire(Point2D(0, -1));
			break;
		case 'D':
			m_pPlayer->Fire(Point2D(1, 0));
			break;
		case 'P':
			if (m_nStopCount % 2 == 0)
				m_bStop = true;
			else
				m_bStop = false;
			m_nStopCount++;
			break;
		case 'O':
			if (!m_pPlayer->m_bGodMod)
			{
				m_pPlayer->m_bGodMod = true;
				m_pPlayer->SetColor(RGB(255, 192, 203));
			}
			else
			{
				m_pPlayer->m_bGodMod = false;
				m_pPlayer->SetColor(RGB(0, 0, 255));
			}

		default:
			// 처리하지 않을 키 입력에 대한 기본 동작
			break;
		}
		break;
	default:
		break;
	}
}

void Scene::BuildObjects()
{
	////////////////////////////////////////////////////////////1단계 게임 스테이지 설계
	if (m_nSelectLevel == 1)
	{
		cubeB* pCubeWallMesh = new cubeB(840, 560);
		m_pWall = new GameObject();

		m_pWall->SetMesh(pCubeWallMesh);
		m_pWall->SetPosition(0, 0);
		m_pWall->SetPColor(RGB(0, 0, 0));
		m_pWall->SetColor(RGB(255, 255, 255));
		m_pWall->SetDrawType = false;
		m_pWall->UpdateBoundingBox();

		cubeB* pCubeMesh = new cubeB(70, 70);
		m_ppBlack = new GameObject * [m_nrows];

		float xc = -455, yc = 245;
		for (int i = 0; i < m_nrows; i++)
		{
			m_ppBlack[i] = new GameObject[m_ncols];
			for (int j = 0; j < m_ncols; j++)
			{
				m_ppBlack[i][j].SetMesh(pCubeMesh);
				m_ppBlack[i][j].SetColor(RGB(0, 0, 0));
				m_ppBlack[i][j].SetPosition(xc += 70, yc);
				m_ppBlack[i][j].SetPColor(RGB(128, 128, 128));
				m_ppBlack[i][j].UpdateBoundingBox();

				if (i == 2 || i == 5)
				{
					if (j == 5 || j == 6)
					{
						m_ppBlack[i][j].SetDrawType = false;
					}
				}
				else if (i == 3 || i == 4)
				{
					if (j >= 4 && j <= 7)
					{
						m_ppBlack[i][j].SetDrawType = false;
					}
				}
			}
			xc = -455;
			yc -= 70;
		}

		cubeB* pEnemyMesh = new cubeB(50, 50);
		m_ppEnmy = new CEnemy * [m_nEnemys];

		for (int i = 0; i < m_nEnemys; i++)
		{
			m_ppEnmy[i] = new CEnemy(m_pPlayer);
			m_ppEnmy[i]->SetMesh(pEnemyMesh);
			m_ppEnmy[i]->SetActive(false);
			m_ppEnmy[i]->m_bSpawn = false;
			m_ppEnmy[i]->m_bAlive = false;
			m_ppEnmy[i]->SetMovingSpeed(80);
			m_ppEnmy[i]->SetColor(RGB(255, 0, 0));
			m_ppEnmy[i]->SetPosition(10000, 10000);
			m_ppEnmy[i]->UpdateBoundingBox();
		}

		cubeB* pAmmoMesh = new cubeB(30, 30);
		m_ppAmmo = new AmmoItem * [m_nAmmos];
		for (int i = 0; i < m_nAmmos; i++)
		{
			m_ppAmmo[i] = new AmmoItem();
			m_ppAmmo[i]->SetActive(false);
			m_ppAmmo[i]->SetMesh(pAmmoMesh);
		}

		CHart* HartMesh = new CHart(15, 15);
		m_ppHP = new HPItem*[m_nHP];
		for (int i = 0; i < m_nHP; i++)
		{
			m_ppHP[i] = new HPItem();
			m_ppHP[i]->SetActive(false);
			m_ppHP[i]->SetMesh(HartMesh);
			m_ppHP[i]->SetColor(RGB(255, 192, 203));
		}

	}
	//////////////////////////////////////////////////////////보통 모드
	else if (m_nSelectLevel == 2)
	{
		cubeB* pCubeWallMesh = new cubeB(980,700);
		m_pWall = new GameObject();

		m_pWall->SetMesh(pCubeWallMesh);
		m_pWall->SetPosition(0, 0);
		m_pWall->SetPColor(RGB(0, 0, 0));
		m_pWall->SetColor(RGB(255, 255, 255));
		m_pWall->SetDrawType = false;
		m_pWall->UpdateBoundingBox();

		cubeB* pCubeMesh = new cubeB(70, 70);
		m_ppBlack = new GameObject * [m_nrows];

		float xc = -515, yc = 315;
		for (int i = 0; i < m_nrows; i++)
		{
			m_ppBlack[i] = new GameObject[m_ncols];
			for (int j = 0; j < m_ncols; j++)
			{
			
				m_ppBlack[i][j].SetMesh(pCubeMesh);
				m_ppBlack[i][j].SetColor(RGB(0, 0, 0));
				m_ppBlack[i][j].SetPosition(xc += 70, yc);
				m_ppBlack[i][j].SetPColor(RGB(128, 128, 128));
				m_ppBlack[i][j].UpdateBoundingBox();

				if (i == 2 || i == 5)
				{
					if (j == 5 || j == 6)
					{
						m_ppBlack[i][j].SetDrawType = false;
					}
				}
				else if (i == 3 || i == 4)
				{
					if (j >= 4 && j <= 7)
					{
						m_ppBlack[i][j].SetDrawType = false;
					}
				}
			}
			xc = -515;
			yc -= 70;
		}

		cubeB* pEnemyMesh = new cubeB(50, 50);
		m_ppEnmy = new CEnemy * [m_nEnemys];

		for (int i = 0; i < m_nEnemys; i++)
		{
			m_ppEnmy[i] = new CEnemy(m_pPlayer);
			m_ppEnmy[i]->SetMesh(pEnemyMesh);
			m_ppEnmy[i]->SetActive(false);
			m_ppEnmy[i]->m_bSpawn = false;
			m_ppEnmy[i]->m_bAlive = false;
			m_ppEnmy[i]->SetMovingSpeed(80);
			m_ppEnmy[i]->SetColor(RGB(255, 0, 0));
			m_ppEnmy[i]->SetPosition(10000, 10000);
			m_ppEnmy[i]->UpdateBoundingBox();
		}

		cubeB* pAmmoMesh = new cubeB(30, 30);
		m_ppAmmo = new AmmoItem * [m_nAmmos];
		for (int i = 0; i < m_nAmmos; i++)
		{
			m_ppAmmo[i] = new AmmoItem();
			m_ppAmmo[i]->SetActive(false);
			m_ppAmmo[i]->SetMesh(pAmmoMesh);

		}
		CHart* HartMesh = new CHart(15, 15);
		m_ppHP = new HPItem * [m_nHP];
		for (int i = 0; i < m_nHP; i++)
		{
			m_ppHP[i] = new HPItem();
			m_ppHP[i]->SetActive(false);
			m_ppHP[i]->SetMesh(HartMesh);
			m_ppHP[i]->SetColor(RGB(255, 192, 203));
		}
	}
	
	//////////////////////////////////////////////////////////하드 모드
	else if (m_nSelectLevel == 3)
	{
		cubeB* pCubeWallMesh = new cubeB(980, 700);
		m_pWall = new GameObject();

		m_pWall->SetMesh(pCubeWallMesh);
		m_pWall->SetPosition(0, 0);
		m_pWall->SetPColor(RGB(0, 0, 0));
		m_pWall->SetColor(RGB(255, 255, 255));
		m_pWall->SetDrawType = false;
		m_pWall->UpdateBoundingBox();

		cubeB* pCubeMesh = new cubeB(70, 70);
		m_ppBlack = new GameObject * [m_nrows];

		float xc = -515, yc = 315;
		for (int i = 0; i < m_nrows; i++)
		{
			m_ppBlack[i] = new GameObject[m_ncols];
			for (int j = 0; j < m_ncols; j++)
			{
				m_ppBlack[i][j].SetMesh(pCubeMesh);
				if (i == 7 && j >= 10 && j<=11)
				{
					m_ppBlack[i][j].SetColor(RGB(0, 255, 0));
					m_ppBlack[i][j].m_bNob = true;
				}
				else if (i >= 8 && j == 5 && i <= 9)
				{
					m_ppBlack[i][j].SetColor(RGB(0, 255, 0));
					m_ppBlack[i][j].m_bNob = true;
				}
				else if ((i == 3 && j >= 9 && j <= 10) || (i == 4 && j >= 9 && j <= 10))
				{
					m_ppBlack[i][j].SetColor(RGB(0, 255, 0));
					m_ppBlack[i][j].m_bNob = true;
				}
				else
				{
					m_ppBlack[i][j].SetColor(RGB(0, 0, 0));
				}
				m_ppBlack[i][j].SetPosition(xc += 70, yc);
				m_ppBlack[i][j].SetPColor(RGB(128, 128, 128));
				m_ppBlack[i][j].UpdateBoundingBox();

				if (i == 2 || i == 5)
				{
					if (j == 5 || j == 6)
					{
						m_ppBlack[i][j].SetDrawType = false;
					}
				}
				else if (i == 3 || i == 4)
				{
					if (j >= 4 && j <= 7)
					{
						m_ppBlack[i][j].SetDrawType = false;
					}
				}
			}
			xc = -515;
			yc -= 70;
		}

		cubeB* pEnemyMesh = new cubeB(50, 50);
		m_ppEnmy = new CEnemy * [m_nEnemys];

		for (int i = 0; i < m_nEnemys; i++)
		{
			m_ppEnmy[i] = new CEnemy(m_pPlayer);
			m_ppEnmy[i]->SetMesh(pEnemyMesh);
			m_ppEnmy[i]->SetActive(false);
			m_ppEnmy[i]->m_bSpawn = false;
			m_ppEnmy[i]->m_bAlive = false;
			m_ppEnmy[i]->SetMovingSpeed(150);
			m_ppEnmy[i]->SetColor(RGB(255, 0, 0));
			m_ppEnmy[i]->SetPosition(10000, 10000);
			m_ppEnmy[i]->UpdateBoundingBox();
		}

		cubeB* pAmmoMesh = new cubeB(30, 30);
		m_ppAmmo = new AmmoItem * [m_nAmmos];
		for (int i = 0; i < m_nAmmos; i++)
		{
			m_ppAmmo[i] = new AmmoItem();
			m_ppAmmo[i]->SetActive(false);
			m_ppAmmo[i]->SetMesh(pAmmoMesh);

		}
		CHart* HartMesh = new CHart(15, 15);
		m_ppHP = new HPItem * [m_nHP];
		for (int i = 0; i < m_nHP; i++)
		{
			m_ppHP[i] = new HPItem();
			m_ppHP[i]->SetActive(false);
			m_ppHP[i]->SetMesh(HartMesh);
			m_ppHP[i]->SetColor(RGB(255, 192, 203));
		}
	}

	
	////////////////////////////////////////////////////////////////////////////////////////////

}

void Scene::ReleaseObjects()
{
	if (m_ppBlack)
	{
		for (int i = 0; i < m_nrows; i++) if (m_ppBlack[i]) delete[] m_ppBlack[i];//장애물 제거
		delete[] m_ppBlack;
	}
	if (m_ppEnmy)
	{
		for (int i = 0; i < m_nEnemys; i++) if (m_ppEnmy[i]) delete m_ppEnmy[i];	//적제거
		delete[] m_ppEnmy;
	}
	if(m_pWall)delete m_pWall;	//벽제거
	if (m_ppAmmo)
	{
		for (int i = 0; i < m_nAmmos; i++) if (m_ppAmmo[i]) delete m_ppAmmo[i];	//탄알아이템 제거
		delete[] m_ppAmmo;
	}
	if (m_ppHP)
	{
		for (int i = 0; i < m_nHP; i++) if (m_ppHP[i]) delete m_ppHP[i];
		delete[] m_ppHP;
	}
	m_ppBlack = NULL;
	m_pWall = NULL;
	m_ppEnmy = NULL;
	m_ppAmmo = NULL;
	m_ppHP = NULL;
}

void Scene::EnemySpawn(float fElapseTime)
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int>prow(0, m_nrows-1);
	std::uniform_int_distribution<int>pcol(0, m_ncols-1);
	m_fElapsedTime += fElapseTime;
	if (m_nSelectLevel == 1)
	{
		if (m_fElapsedTime >= m_fSpawnTime)
		{
			for (int i = 0; i < m_nEnemys; i++)
			{
				if (!m_ppEnmy[i]->m_bActive)
				{
					m_ppEnmy[i]->SetPosition(m_ppBlack[prow(gen)][pcol(gen)].GetPosition().x,
						m_ppBlack[prow(gen)][pcol(gen)].GetPosition().y);
					m_ppEnmy[i]->SetActive(true);
					break;
				}
			}
			m_fElapsedTime = 0.0f;
		}
	}
	else if (m_nSelectLevel == 2)
	{
		static int mob_Count = 0;
		if (m_fElapsedTime >= m_fSpawnTime)
		{
			for (int i = 0; i < m_nEnemys; i++)
			{
				if (!m_ppEnmy[i]->m_bActive)
				{
					m_ppEnmy[i]->SetPosition(m_ppBlack[prow(gen)][pcol(gen)].GetPosition().x,
						m_ppBlack[prow(gen)][pcol(gen)].GetPosition().y);
					m_ppEnmy[i]->SetActive(true);
					mob_Count++;
					if(mob_Count==2)break;
				}
			}
			mob_Count = 0;
			m_fElapsedTime = 0.0f;
		}
	}
	else if (m_nSelectLevel == 3)
	{
		static int mob_Count = 0;
		if (m_fElapsedTime >= m_fSpawnTime)
		{
			for (int i = 0; i < m_nEnemys; i++)
			{
				if (!m_ppEnmy[i]->m_bActive)
				{
					m_ppEnmy[i]->SetPosition(m_ppBlack[prow(gen)][pcol(gen)].GetPosition().x,
						m_ppBlack[prow(gen)][pcol(gen)].GetPosition().y);
					m_ppEnmy[i]->SetActive(true);
					mob_Count++;
					if (mob_Count == 4)break;
				}
			}
			mob_Count = 0;
			m_fElapsedTime = 0.0f;
		}
	}
}

void Scene::CheckPlayerByBlock()
{
	for (int i = 0; i < m_nrows; i++)	//1단계 게임 스테이지 설계
	{
		for (int j = 0; j < m_ncols; j++)
		{
			if (m_ppBlack[i][j].SetDrawType && m_pPlayer->m_gAABB.Intersects(m_ppBlack[i][j].m_gAABB))
			{
				Point2D direct = Vector2::Subtract(m_ppBlack[i][j].GetPosition(), m_pPlayer->GetPosition());
				direct = Vector2::normalize(direct);
				
				m_pPlayer->Move(-direct.x, -direct.y);
			
			}
		}
	}
}
void Scene::CheckBulletByBlock()	//탄과 블럭 사이의 충돌 처리.
{
	for (int i = 0; i < 20; i++)	//현재 발사된 총알 들.
	{
		if (m_pPlayer->m_bullets[i]->m_bActive)	//총알이 현재 Active 상태면
		{
			for (int k = 0; k < m_nrows; k++)	
			{
				for (int j = 0; j < m_ncols; j++)
				{
					if (m_ppBlack[k][j].SetDrawType && m_pPlayer->m_bullets[i]->m_gAABB.Intersects(m_ppBlack[k][j].m_gAABB) && !m_ppBlack[k][j].m_bNob)
					{
						m_ppBlack[k][j].SetDrawType = false;
					}
					else if(m_ppBlack[k][j].SetDrawType && m_pPlayer->m_bullets[i]->m_gAABB.Intersects(m_ppBlack[k][j].m_gAABB) && m_ppBlack[k][j].m_bNob)
					{
						if(m_pPlayer->m_bullets[i]->m_bSpcial)
							m_ppBlack[k][j].SetDrawType = false;
						else
							m_pPlayer->m_bullets[i]->Reset();
					}
				}
			}
		}
	}
}
void Scene::CheckBulletByWall()
{
	for (int i = 0; i < 20; i++)	//현재 발사된 총알 들.
	{
		if (m_pPlayer->m_bullets[i]->m_bActive)	//총알이 현재 Active 상태면
		{
			ContainmentType GetContain = m_pWall->m_gAABB.Contains(m_pPlayer->m_bullets[i]->m_gAABB);
			switch (GetContain)
			{
			case ContainmentType::Intersects:
			case ContainmentType::Outside:
				m_pPlayer->m_bullets[i]->Reset();
				break;
			case ContainmentType::Inside:
					break;
			default:
				break;
			}
		}
	}

}
void Scene::CheckPlayerByWall()
{
	ContainmentType GetContain = m_pWall->m_gAABB.Contains(m_pPlayer->m_gAABB);
	Point2D direct;
	switch (GetContain)
	{
	case ContainmentType::Intersects:
	case ContainmentType::Outside:
		direct = Vector2::Subtract(m_pWall->GetPosition(), m_pPlayer->GetPosition());
		direct = Vector2::normalize(direct);
		m_pPlayer->Move(direct.x, direct.y);
		break;
	case ContainmentType::Inside:
		break;
	default:
		break;
	}
	
}
void Scene::CheckEnemyByBullet()	//총알이랑 충돌할 경우 적이.
{
	for (int i = 0; i < 20; i++)	//총알 갯수.
	{
		if (m_pPlayer->m_bullets[i]->m_bActive)	//총알이 현재 움직일 때만
		{
			for (int j = 0; j < m_nEnemys; j++) //적 갯수
			{
				if (m_ppEnmy[j]->m_bAlive && m_ppEnmy[j]->m_bActive)	 //생성된 적 개체 기준.
				{
					if (m_pPlayer->m_bullets[i]->m_gAABB.Intersects(m_ppEnmy[j]->m_gAABB))	//총알이랑 부딪친경우.
					{
						printf("총알이랑 부딪쳤다고??");
						m_fTime -= 2;
						if (m_test < 1020)
							m_test += 30;
						ItemSpawn(m_ppEnmy[j]->GetPosition());
						for (int a = 0; a < 12; a++)	//죽는 애니메이션 발생
						{
							m_ppEnmy[j]->m_pDead[a]->SetPosition(m_ppEnmy[j]->GetPosition().x, m_ppEnmy[j]->GetPosition().y);
						}
						m_ppEnmy[j]->m_bAlive = false;	//우선 맞은 녀석 죽어.
						m_nViveStart++;	//화면 진동 효과를 만들어 낼 친구고.
						for (int a = 0; a < m_nEnemys; a++)//다른 친구랑
						{
							if (a != j)	//부딪친 놈 제외하고
							{
								if (m_ppEnmy[a]->m_bActive && m_ppEnmy[a]->m_bAlive)
								{
									if (m_ppEnmy[j]->m_pextend->m_gAABB.Intersects(m_ppEnmy[a]->m_gAABB))
									{
										m_ppEnmy[a]->m_bAlive = false;
										for (int b = 0; b < 12; b++)	//죽는 모션
										{
											m_ppEnmy[a]->m_pDead[b]->SetPosition(m_ppEnmy[a]->GetPosition().x, m_ppEnmy[a]->GetPosition().y);
										}
										CheckExplosion(m_ppEnmy[a]);
									}
								}
							}
							for (int k = 0; k < m_nrows; k++)	//장애물이랑
							{
								for (int c = 0; c < m_ncols; c++)
								{
									if (m_ppEnmy[j]->m_pextend->m_gAABB.Intersects(m_ppBlack[k][c].m_gAABB))
									{
										m_ppBlack[k][c].SetDrawType = false;
									}
								}
							}
						}
						m_pPlayer->m_bullets[i]->Reset();
					
					}
				}
			}
		}
	}
}
void Scene::CheckEnemyByPlayer()
{
	for (int i = 0; i < m_nEnemys; i++)
	{
		if (m_ppEnmy[i]->m_bActive && m_ppEnmy[i]->m_bAlive)
		{
			if (m_ppEnmy[i]->m_gAABB.Intersects(m_pPlayer->m_gAABB) && m_pPlayer->m_bAlive && !m_pPlayer->m_bGodMod)
			{
				for (int a = 0; a < 12; a++)
				{
					m_pPlayer->m_pDead[a]->SetPosition(m_pPlayer->GetPosition().x, m_pPlayer->GetPosition().y);
				}
				m_nViveStart++;
				m_pPlayer->m_nHP--;
				m_pPlayer->m_bAlive = false;
			}
		}
	}
}
void Scene::CheckEnemyByBlock()
{
	for (int i = 0; i < m_nEnemys; i++)
	{
		if (m_ppEnmy[i]->m_bActive && m_ppEnmy[i]->m_bAlive)
		{
			for (int k = 0; k < m_nrows; k++)
			{
				for (int j = 0; j < m_ncols; j++)
				{
					Point2D aa = Vector2::Subtract(m_ppEnmy[i]->GetPosition(), m_ppBlack[k][j].GetPosition());
					float range = Vector2::Magnitude(aa);
					if (range < 30)	
					{
						m_ppBlack[k][j].SetDrawType = true;
						m_ppEnmy[i]->m_pextend->SetPosition(m_ppBlack[k][j].GetPosition().x, m_ppBlack[k][j].GetPosition().y);
					}


				}
			}
		}
	}
}
void Scene::CheckPlayerByAmmoItem()
{
	for (int i = 0; i < m_nAmmos; i++)
	{
		if (m_ppAmmo[i]->m_bActive)
		{
			if (m_ppAmmo[i]->m_gAABB.Intersects(m_pPlayer->m_gAABB))
			{
				m_ppAmmo[i]->SetActive(false);
				for (int j = 0; j < m_ppAmmo[i]->m_nAmmos; j++)
				{
					if(m_pPlayer->m_nbullets < 8 && !m_ppAmmo[i]->m_bSpacial)
						m_pPlayer->m_ammo[m_pPlayer->m_nbullets]->SetColor(RGB(255, 255, 255));	//이전에 칠하고 있던 것 부터 활성화를 완료할꺼니까.
					else if(m_pPlayer->m_nbullets < 8 && m_ppAmmo[i]->m_bSpacial)
					{
						m_pPlayer->m_ammo[m_pPlayer->m_nbullets]->SetColor(RGB(0, 255, 0));
						m_pPlayer->m_bSpcialbullet = true;
					}
					for (int k = m_pPlayer->m_nbullets; k< 8; k++)
					{
						if (!m_pPlayer->m_ammo[k]->m_bActive )
						{
							m_pPlayer->m_ammo[k]->SetActive(true);
							break;
						}
					}
					if(m_pPlayer->m_nbullets<8)
						m_pPlayer->m_nbullets++;	
					else
					{
						m_pPlayer->m_ngraColornum = 255;
					}
				}
			}
		}
	}
}
void Scene::CheckEnemyByAmmoItem()
{
	for (int i = 0; i < m_nAmmos; i++)	//아이템 갯수.
	{
		for (int j = 0; j < m_nEnemys; j++)
		{
			if (m_ppAmmo[i]->m_bActive && m_ppEnmy[j]->m_bActive && m_ppEnmy[j]->m_bAlive)
			{
				if (m_ppAmmo[i]->m_gAABB.Intersects(m_ppEnmy[j]->m_gAABB))
				{
					m_ppAmmo[i]->SetActive(false);
				}
			}
		}
	}
}
void Scene::CheckExplosion(CEnemy* pEnemy)
{
	for (int a = 0; a < m_nEnemys; a++)//다른 친구랑
	{
			if (m_ppEnmy[a]->m_bActive && m_ppEnmy[a]->m_bAlive)
			{
				if (pEnemy->m_pextend->m_gAABB.Intersects(m_ppEnmy[a]->m_gAABB))
				{
					m_ppEnmy[a]->m_bAlive = false;
					for (int b = 0; b < 12; b++)
					{
						m_ppEnmy[a]->m_pDead[b]->SetPosition(m_ppEnmy[a]->GetPosition().x, m_ppEnmy[a]->GetPosition().y);
					}
					m_ppEnmy[a]->SetPosition(-1000, -10000);
					if (m_test <= 1020)
						m_test += 30;
					m_fTime -= 2;
					ItemSpawn(m_ppEnmy[a]->GetPosition());
					CheckExplosion(m_ppEnmy[a]);
				}
			}

		for (int k = 0; k < m_nrows; k++)	//장애물이랑
		{
			for (int c = 0; c < m_ncols; c++)
			{
				if (pEnemy->m_pextend->m_gAABB.Intersects(m_ppBlack[k][c].m_gAABB))
				{
					m_ppBlack[k][c].SetDrawType = false;
				}
			}
		}
	}
}
void Scene::CheckPlayerByHPItem() 
{
	for (int i = 0; i < m_nHP; i++)
	{
		if (m_ppHP[i]->m_bActive)
		{
			if (m_ppHP[i]->m_gAABB.Intersects(m_pPlayer->m_gAABB))
			{
				m_ppHP[i]->SetActive(false);
				if(m_pPlayer->m_nHP <5)
					m_pPlayer->m_nHP++;	
			}
		}
	}
}
void Scene::CheckEnemyByHPItem() 
{
	for (int i = 0; i < m_nHP; i++)	//아이템 갯수.
	{
		for (int j = 0; j < m_nEnemys; j++)
		{
			if (m_ppHP[i]->m_bActive && m_ppEnmy[j]->m_bActive && m_ppEnmy[j]->m_bAlive)
			{
				if (m_ppHP[i]->m_gAABB.Intersects(m_ppEnmy[j]->m_gAABB))
				{
					m_ppHP[i]->SetActive(false);
				}
			}
		}
	}
}
void Scene::ViveView(float fElapsedTime, Camera* pCamemra )
{
	m_fViveTime += fElapsedTime;
	static float a = 2;
	a = a * -1,
	pCamemra->Move(a, 0);
	if (m_fViveTime > 0.2)
	{
		m_fViveTime = 0;
		m_nViveStart = 0;
	}
}
void Scene::ItemSpawn(Point2D spawnPostion)
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int>items(0, 9);	//5분의 1 확률로 ammo아이템 드랍.

	switch(items(gen))
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
		printf("아이템 스폰했어.");
		for (int i = 0; i < m_nAmmos; i++)
		{
			if (!m_ppAmmo[i]->m_bActive)
			{
				m_ppAmmo[i]->Setting();
				m_ppAmmo[i]->SetPosition(spawnPostion.x, spawnPostion.y);
				m_ppAmmo[i]->SetActive(true);
				break;
			}
		}
		break;
	case 8:
	case 9:
		for (int i = 0; i < m_nHP; i++)
		{
			if (!m_ppHP[i]->m_bActive)
			{
				m_ppHP[i]->SetPosition(spawnPostion.x, spawnPostion.y);
				m_ppHP[i]->SetActive(true);
				break;
			}
		}
		break;
	default:
		break;
	}

}
void Scene::feverTime(float fElapsedTime)
{
	m_fFeverTime += fElapsedTime;
	m_pPlayer->m_nPaintSpeed = 1000;
	m_pPlayer->m_nAmmoturnSpeedC = 10;
	for (int i = 0; i < 20; i++)
	{
		m_pPlayer->m_bullets[i]->SetMovingSpeed(600);
	}
	if (m_fFeverTime >= 5)
	{
		m_pPlayer->m_nPaintSpeed = 100;
		m_pPlayer->m_nAmmoturnSpeedC = 1;
		m_test = 870;
		for (int i = 0; i < 20; i++)
		{
			m_pPlayer->m_bullets[i]->SetMovingSpeed(200);
		}
		m_fFeverTime = 0;
	}
}
void Scene::Animate(float fElapsedTime)
{
	if (!m_bStop)
	{
		if (m_pPlayer->m_bAlive)
		{
			EnemySpawn(fElapsedTime);
			for (int i = 0; i < m_nEnemys; i++)
			{
				m_ppEnmy[i]->Animate(fElapsedTime);
			}
			for (int i = 0; i < m_nAmmos; i++)
			{
				if (m_ppAmmo[i]->m_bActive)
					m_ppAmmo[i]->Animate(fElapsedTime);
			}
			for (int i = 0; i < m_nHP; i++)
			{
				if (m_ppHP[i]->m_bActive)
					m_ppHP[i]->Animate(fElapsedTime);
			}
			if(m_test>=1020)
				feverTime(fElapsedTime);
		}
		if (m_pPlayer->m_bSpawnKill)
		{
			m_pPlayer->m_bSpawnKill = false;
			for (int i = 0; i < 20; i++)
			{
				if (m_ppEnmy[i]->m_bActive && m_ppEnmy[i]->m_bAlive)
				{
					m_ppEnmy[i]->m_bAlive = false;
					for (int a = 0; a < 12; a++)	//애니메이션 효과를 그때 위치에 맞춰서 업데이트
					{
						m_ppEnmy[i]->m_pDead[a]->SetPosition(m_ppEnmy[i]->GetPosition().x, m_ppEnmy[i]->GetPosition().y);
					}
					for (int k = 0; k < m_nrows; k++)	// 장애물 블럭이 포함되어있는지.
					{
						for (int c = 0; c < m_ncols; c++)
						{
							if (m_ppEnmy[i]->m_pextend->m_gAABB.Intersects(m_ppBlack[k][c].m_gAABB))
							{
								m_ppBlack[k][c].SetDrawType = false;
							}

						}
					}
				}
			}
			m_nViveStart++;
		}//전부 죽여버려
		m_pPlayer->Animate(fElapsedTime);

		CheckPlayerByBlock();	//플레이어와 장애물
		CheckBulletByBlock();//총알이랑 장애물
		CheckBulletByWall();//총알이랑 벽
		CheckPlayerByWall();//플레이어랑 벽
		CheckEnemyByBullet();
		CheckEnemyByPlayer();
		CheckEnemyByBlock();
		CheckPlayerByAmmoItem();
		CheckEnemyByAmmoItem();
		CheckPlayerByHPItem();
		CheckEnemyByHPItem();

		if (m_nViveStart != 0)	//이거 화면 흔들리는 효과 m_nViveStart가 값이 변동된다. 그럴 경우 화면이 일정시간동안 흔들린다.
		{
			ViveView(fElapsedTime, m_pPlayer->GetCamera());
		}
	}

}

void Scene::Render(HDC hDCFrameBuffer, Camera* pCamera)
{
	
	if (pCamera) GraphicsPipeline::SetCamera(pCamera);	//카메라가 존재하면 그래픽스파이프라인에 카메라를 set해라.
	
	for (int i = 0; i < m_nrows; i++)
	{
		for (int j = 0; j < m_ncols; j++)
		{
			m_ppBlack[i][j].Render(hDCFrameBuffer, pCamera);
		}
	}
	for (int i = 0; i < m_nAmmos; i++)
	{
		if (m_ppAmmo[i]->m_bActive)
			m_ppAmmo[i]->Render(hDCFrameBuffer, pCamera);
	}
	for (int i = 0; i < m_nHP; i++)
	{
		if (m_ppHP[i]->m_bActive)
			m_ppHP[i]->Render(hDCFrameBuffer, pCamera);
	}
	for (int i = 0; i < m_nEnemys; i++)
	{
		if(m_ppEnmy[i]->m_bActive)
			m_ppEnmy[i]->Render(hDCFrameBuffer, pCamera);
	}
	m_pPlayer->Render(hDCFrameBuffer, pCamera);
	//for (int i = 0; i < m_nObjects; i++)
	//{
	//	m_ppObjects[i]->Render(hDCFrameBuffer);		//GameObject를 Render하라
	//}
}

void Scene::UI_Animate(float fElapsedTime)
{
	if (m_fTime > 0 && m_pPlayer->m_bAlive && !m_bLevel && !m_bStop)
	{
		m_fTime -= fElapsedTime;
		m_fScoreTime += fElapsedTime;
	}
	if (m_test >= 870 && m_fFeverTime ==0.0f)
	{
		m_test -= fElapsedTime*5;
	}
}

void Scene::UI_Render(HDC hDCframeBuffer)	//이 친구는 Mesh갖는 놈이 아니라 그냥 내가 마음대로 짤꺼라서 여기서 그냥 바로 선언해서 그림을 그리면 된다. 
{
	HBRUSH hBrush;
	HPEN hPen;
	

	SelectObject(hDCframeBuffer, hFont); // 생성한 폰트를 선택
	SetTextColor(hDCframeBuffer, RGB(255, 255, 255));
	SetBkMode(hDCframeBuffer, OPAQUE);
	SetBkColor(hDCframeBuffer, m_dlevelDefaultColor);
	RECT rect = { 880, 500, 1000, 550 };  // 텍스트 상자의 위치와 크기

	hBrush = CreateSolidBrush(m_dlevelDefaultColor);
	SelectObject(hDCframeBuffer, hBrush);
	Rectangle(hDCframeBuffer, rect.left, rect.top, rect.right, rect.bottom);
	DeleteObject(hBrush);
	DrawText(hDCframeBuffer, L"난이도 선택", -1, &rect, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	
	char szTime[64];
	sprintf_s(szTime, "시간: %f", m_fTime);
	TextOutA(hDCframeBuffer, 880, 50, szTime, strlen(szTime) - 4);
	char HP[64];
	sprintf_s(HP, "체력: %d", m_pPlayer->m_nHP);
	TextOutA(hDCframeBuffer, 880, 100, HP, strlen(HP) );
	RECT combo = { 880, 150, 930, 180 };
	DrawText(hDCframeBuffer, L"콤보", -1, &combo, DT_SINGLELINE | DT_LEFT | DT_VCENTER);
	hBrush = CreateSolidBrush(RGB(255,255,255));
	hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	SelectObject(hDCframeBuffer, hBrush);
	SelectObject(hDCframeBuffer, hPen);
	Rectangle(hDCframeBuffer, m_rCombobarDefalut.left, m_rCombobarDefalut.top, m_rCombobarDefalut.right, m_rCombobarDefalut.bottom);
	DeleteObject(hBrush);
	DeleteObject(hPen);
	hBrush = CreateSolidBrush(RGB(0,255,0));
	SelectObject(hDCframeBuffer, hBrush);
	Rectangle(hDCframeBuffer, m_rCombobar.left, m_rCombobar.top, m_test, m_rCombobar.bottom);
	DeleteObject(hBrush);

	if (m_fTime < 0 && !m_bLevel)
	{
		m_bStop = true;
		SelectObject(hDCframeBuffer, levelFont);
		hBrush = CreateSolidBrush(RGB(128, 128, 128));
		SelectObject(hDCframeBuffer, hBrush);
		Rectangle(hDCframeBuffer, 120, 70, 760, 510);
		DeleteObject(hBrush);
		RECT Clear = { 250,260,535,320 };
		DrawText(hDCframeBuffer, L"Game Clear", -1, &Clear, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	
		char record[64];
		sprintf_s(record, "기록: %f", m_fScoreTime);
		TextOutA(hDCframeBuffer,300, 400, record, strlen(record)-4);
	}
	if (m_pPlayer->m_nHP <= 0)
	{
		m_bStop = true;
		SelectObject(hDCframeBuffer, levelFont);
		hBrush = CreateSolidBrush(RGB(128, 128, 128));
		SelectObject(hDCframeBuffer, hBrush);
		Rectangle(hDCframeBuffer, 120, 70, 760, 510);
		DeleteObject(hBrush);
		RECT Clear = { 250,260,535,320 };
		DrawText(hDCframeBuffer, L"Game Over", -1, &Clear, DT_SINGLELINE | DT_CENTER | DT_VCENTER);

		char record[64];
		sprintf_s(record, "기록: %f", m_fScoreTime);
		TextOutA(hDCframeBuffer, 300, 400, record, strlen(record) - 4);
	}
	if (m_bLevel)	//레벨 선택.
	{
		SelectObject(hDCframeBuffer, levelFont);
		hBrush = CreateSolidBrush(RGB(128, 128, 128));
		SelectObject(hDCframeBuffer, hBrush);
		Rectangle(hDCframeBuffer, 120, 70, 760, 510);
		DeleteObject(hBrush);
		//////////////////////////이지
		RECT Eazy = { 140,260,330,320 };
		hBrush = CreateSolidBrush(m_dEazyColor);
		SelectObject(hDCframeBuffer, hBrush);
		Rectangle(hDCframeBuffer, Eazy.left, Eazy.top, Eazy.right, Eazy.bottom);
		DeleteObject(hBrush);
		SetBkColor(hDCframeBuffer, m_dEazyColor);
		DrawText(hDCframeBuffer, L"이지", -1, &Eazy, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
		///////////////////////노말
		RECT Nomal = { 345,260,535,320 };
		hBrush = CreateSolidBrush(m_dNomalColor);
		SelectObject(hDCframeBuffer, hBrush);
		Rectangle(hDCframeBuffer, Nomal.left, Nomal.top, Nomal.right, Nomal.bottom);
		DeleteObject(hBrush);
		SetBkColor(hDCframeBuffer, m_dNomalColor);
		DrawText(hDCframeBuffer, L"노말", -1, &Nomal, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
		//////////////////////////하드
		RECT Hard = { 550,260,740,320 };
		hBrush = CreateSolidBrush(m_dHardColor);
		SelectObject(hDCframeBuffer, hBrush);
		Rectangle(hDCframeBuffer, Hard.left, Hard.top, Hard.right, Hard.bottom);
		DeleteObject(hBrush);
		SetBkColor(hDCframeBuffer, m_dHardColor);
		DrawText(hDCframeBuffer, L"하드", -1, &Hard, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
	}
	SelectObject(hDCframeBuffer, hFont);
}
