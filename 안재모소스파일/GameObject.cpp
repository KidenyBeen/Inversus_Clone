#include "MainH.h"
#include "GameObject.h"
#include "GraphicsPipeline.h"

GameObject::~GameObject(void)
{
	if (m_pMesh) m_pMesh->Release();
}

Point2D GameObject::WorldTransform(Point2D& f2Model)	//월드 변환 순서=> 회전->위치옮기기 (자전 방식)
{
	float fRoll = DegreeToRadian(m_fRotation);

	Point2D f2World = f2Model;
	Point2D f2Rotated = f2Model;

	if (fRoll != 0.0f)
	{
		f2Rotated.x = float(f2World.x * cos(fRoll) - f2World.y * sin(fRoll));
		f2Rotated.y = float(f2World.x * sin(fRoll) + f2World.y * cos(fRoll));
		f2World.x = f2Rotated.x;
		f2World.y = f2Rotated.y;
	}
	f2World.x += m_fxPosition;
	f2World.y += m_fyPosition;
	return(f2World);
}

void GameObject::UpdateBoundingBox()
{

	m_pMesh->m_mAABB.m_Center = GetPosition();
	m_gAABB.Transform(m_gAABB, m_pMesh->m_mAABB);
}

void GameObject::Animate(float fElapsedTime)	//전진, 회전, 바운딩박스 업데이트
{
	Rotate( m_fRotationSpeed * fElapsedTime);
	Move(fElapsedTime * m_fMovingSpeed * m_f2MovingDirection.x, fElapsedTime * m_fMovingSpeed * m_f2MovingDirection.y);
	UpdateBoundingBox();
}

void GameObject::Render(HDC hDCFrameBuffer, Camera* pCamera)	//Scene에서 호출 했다.
{
	GraphicsPipeline::SetGameObject(this);		//그래픽스파이프라인에 SetGameObject를 호출
	HBRUSH hBrush, oldBrush;
	HPEN hPen, oldPen;
	

	if (SetDrawType)	//True일 경우 내부가 채워진 폴리곤
	{
		hPen = CreatePen(PS_SOLID, 1, m_dpColor);
		SelectObject(hDCFrameBuffer, hPen);
		hBrush = CreateSolidBrush(m_dwColor);
		SelectObject(hDCFrameBuffer, hBrush);
		if (m_pMesh) m_pMesh->Render(hDCFrameBuffer);		//Mesh를 렌더하라
		DeleteObject(hBrush);
		DeleteObject(hPen);
	}
	else
	{
		hPen = CreatePen(PS_SOLID, 1, m_dpColor);
		oldPen = (HPEN)SelectObject(hDCFrameBuffer, hPen);
		hBrush = CreateSolidBrush(RGB(255,255,255));
		oldBrush = (HBRUSH)SelectObject(hDCFrameBuffer, hBrush);
		if (m_pMesh) m_pMesh->Render(hDCFrameBuffer);		//Mesh를 렌더하라
		SelectObject(hDCFrameBuffer, oldBrush);
		SelectObject(hDCFrameBuffer, oldPen);
		DeleteObject(hPen);
		DeleteObject(hBrush);

	}
}
/// <summary>
/// ///////////////////////////////////////////////////////////////////////////////////////////////////
/// </summary>
Player::Player()
{
	cubeB* DeadMesh = new cubeB(10, 10);
	for (int i = 0; i < 12; i++)
	{
	
		float angle = 2 * PI * i / 12;
		m_pDead[i] = new GameObject();
		m_pDead[i]->SetMesh(DeadMesh);
		m_pDead[i]->SetPosition(0, 0);
		m_pDead[i]->SetMovingDirection(Point2D((GetPosition().x + (1 * cos(angle))), (GetPosition().y - (1 * sin(angle)))));
		m_pDead[i]->SetMovingSpeed(15);
		m_pDead[i]->SetColor(RGB(255, 0, 0));
	}
	cubeB* bullmesh = new cubeB(20,20);
	for (int i = 0; i < 20; i++)	//총알 할당.
	{
		m_bullets[i] = new CBullet();
		m_bullets[i]->SetMesh(bullmesh);
		m_bullets[i]->SetColor(RGB(0, 0, 0));
		m_bullets[i]->SetPColor(RGB(0, 0, 0));
		m_bullets[i]->SetMovingSpeed(200);
		m_bullets[i]->SetActive(false);
	}

	cubeB* ammomesh = new cubeB(8, 8);
	
	for (int i = 0; i < 8; i++)
	{
		float angle = 2 * PI * i / 8;
		m_ammo[i] = new CAmmo();
		m_ammo[i]->SetMesh(ammomesh);
		m_ammo[i]->SetColor(RGB(255, 255, 255));	
		m_ammo[i]->SetPosition((GetPosition().x + (15 * cos(angle))), (GetPosition().y - (15 * sin(angle))));
	}
}
Player::~Player()
{

}

void Player::SetPosition(float x, float y)
{
	GameObject::SetPosition(x, y);
	if (m_pCamera) m_pCamera->SetPosition(x, y);
}

void Player::SetRotation(float r)
{
	GameObject::SetRotation(r);
}

void Player::Move(float x, float y)
{
	GameObject::Move(x, y);
	Point2D CameraPO = GetPosition();	//현재 플레이어의 중심점을 Point2D로 변환 ==> 월드 변환을 해줄 필요 없는 이유는 이미 월드 상의 좌표임으로.
	Point2D CameraTP = m_pCamera->CameraTransform(CameraPO);
	if (CameraTP.x <-120 || CameraTP.x >120)
	{
		m_pCamera->Move(x, 0);
	}
	if (CameraTP.y < -100 || CameraTP.y >100)
	{
		m_pCamera->Move(0, y);
	}
}

void Player::Rerold(float fElapsedTime)	//재장전. 아이템을 먹어도 이상 없을 예정.
{
	if (m_nbullets < 8 && m_ngraColornum >= 255)
	{
		m_ngraColornum = 0;
		for (int i = 0; i < 8; i++)
		{
			if (!m_ammo[i]->m_bActive)
			{
				m_ammo[i]->SetActive(true);
				m_ammo[i]->SetColor(RGB(m_ngraColornum, m_ngraColornum, m_ngraColornum));
				break;
			}
		}
	}
	else if (m_nbullets < 8) //어쩌피 가장 마지막 탄창에 색깔만 칠 하고 있어.
	{
		m_ngraColornum += m_nPaintSpeed * fElapsedTime;
		m_ammo[m_nbullets]->SetColor(RGB(m_ngraColornum, m_ngraColornum, m_ngraColornum));
		if (m_ngraColornum >= 255)
			m_nbullets++;
	}
}
void Player::SpcialFire(float fElapsedTime)
{
	m_fSpcialTime += fElapsedTime;
	for (int i = 0; i < m_nbullets; i++)
	{
		m_ammo[i]->SetColor(RGB(0, 255, 0));
	}
	if (m_fSpcialTime > 2.0f)
	{
		m_bSpcialbullet = false;
		m_fSpcialTime = 0.0f;
		for (int i = 0; i < m_nbullets; i++)
		{
			m_ammo[i]->SetColor(RGB(255, 255, 255));
		}
	}
}

void Player::Animate(float fElapsedTime)
{
	if (m_bAlive)
	{
		m_nammoturnAngle += fElapsedTime * m_nAmmoturnSpeedC;	//회전각을 계속 변경하여 ammo가 돌게 만든다.
		for (int i = 0; i < 20; i++)	//총알 움직임 Animate
		{
			if (m_bullets[i]->m_bActive)
			{
				m_bullets[i]->Animate(fElapsedTime);
			}
		}
		for (int i = 0; i < 8; i++)	//장탄 움직임
		{
			if (m_ammo[i]->m_bActive)
			{
				float angle = 2 * PI * i / 8 + m_nammoturnAngle;
				m_ammo[i]->SetPosition((GetPosition().x + (15 * cos(angle))), (GetPosition().y - (15 * sin(angle))));
			}
		}
		if(m_bSpcialbullet)
			SpcialFire(fElapsedTime);
		Rerold(fElapsedTime);	//장전
	}
	else if (!m_bAlive && m_nHP >0)
	{
		Dead(fElapsedTime);
		Spawn(fElapsedTime);
	}
	GameObject::Animate(fElapsedTime);
}

void Player::Render(HDC hDCFrameBuffer, Camera* pCamera)
{
	if (m_bAlive)
	{
		for (int i = 0; i < 20; i++)
		{
			if (m_bullets[i]->m_bActive)
				m_bullets[i]->Render(hDCFrameBuffer, pCamera);
		}

		GameObject::Render(hDCFrameBuffer, pCamera);
		for (int i = 0; i < 8; i++)
		{
			if (m_ammo[i]->m_bActive)
				m_ammo[i]->Render(hDCFrameBuffer, pCamera);
		}
	}
	else
	{
		for (int i= 0; i < 12; i++)
		{
			m_pDead[i]->Render(hDCFrameBuffer, pCamera);
		}
	}
}
void Player::Rotate(float r)
{
	GameObject::Rotate(r);
}
void Player::Fire(Point2D D)	//플레이어가 발사할 경우 실행할 명령어.
{
	if (m_nbullets > 0)
	{
		CBullet* bullet = NULL;
		for (int i = 0; i < 20; i++)
		{
			if (!m_bullets[i]->m_bActive)
			{
				bullet = m_bullets[i];
				break;
			}
		}
		if (bullet)
		{
			bullet->SetActive(true);
			bullet->SetMovingDirection(D);
			bullet->SetPosition(GetPosition().x, GetPosition().y);
			if(m_bSpcialbullet)
			{
				printf("실행했어");
				bullet->SetColor(RGB(0, 255, 0));
				bullet->m_bSpcial = true;
			}
			else
			{
				bullet->SetColor(RGB(0, 0, 0));
				bullet->m_bSpcial = false;
			}
		}
		m_nbullets--;
		for (int i = 7; i > -1; i--)
		{
			if (m_ammo[i]->m_bActive)
			{
				m_ammo[i]->SetActive(false);
				break;
			}
		}
		
	}
}
void Player::Spawn(float fElapsedTime)
{
	m_fElapsedTime += fElapsedTime;
	if (m_fElapsedTime > m_fSpawnTime)
	{
		m_bSpawnKill = true;
		SetPosition(0, 0);
		m_bAlive = true;
		
		m_fElapsedTime = 0.0f;
	}
}
void Player::Dead(float fElapsedTime)
{
	m_fDeadTime += fElapsedTime;
	for (int i = 0; i < 12; i++)
	{
		m_pDead[i]->Animate(fElapsedTime);
	}
	if (m_fDeadTime > 1)
	{
		m_fDeadTime = 0.0f;
	}
}

void CAmmo::Animate(float fElapsedTime)	//색깔 그라데이션 효과를 넣어준다.
{
	
}

CBullet::CBullet()
{

	cubeB* bulletShMesh = new cubeB();
	for (int i = 0; i < 4; i++)
	{
		startGr += 255 / 6;
		m_pBulletSh[i] = new GameObject();
		m_pBulletSh[i]->SetColor(RGB(startGr , startGr , startGr ));
		m_pBulletSh[i]->SetPColor(RGB(startGr, startGr, startGr));
	}
	startGr = 0;
}
void CBullet::Reset()
{
	SetActive(false);
	m_fGraLe = 0;
	m_bSpcial = false;
}
void CBullet::Animate(float fElapsedTime)	
{
	if (!m_bSpcial)
	{
		for (int i = 0; i < 4; i++)
		{
			startGr += 255 / 6;
			m_pBulletSh[i]->SetColor(RGB(startGr, startGr, startGr));
			m_pBulletSh[i]->SetPColor(RGB(startGr, startGr, startGr));
		}
		startGr = 0;
	}
	else
	{
		startGr = 255;
		for (int i = 0; i < 4; i++)
		{
			startGr -= 255 / 6;
			m_pBulletSh[i]->SetColor(RGB(0, startGr, 0));
			m_pBulletSh[i]->SetPColor(RGB(0, startGr, 0));
		}
		startGr = 0;
	}
	if (m_fGraLe < 20)
	{
		m_fGraLe += fElapsedTime * 10;
	}
	for (int i = 0; i < 4; i++)
	{
		if (m_f2MovingDirection.x > 0)	//오른쪽으로 이동
		{
			m_pBulletSh[i]->SetPosition(GetPosition().x - m_fGraLe*(i+1), GetPosition().y);
			m_nwidthSize = 30;
			m_nheightSize = 20;
		}
		else if (m_f2MovingDirection.x < 0)	// 왼쪽으로 이동
		{
			m_pBulletSh[i]->SetPosition(GetPosition().x + m_fGraLe * (i + 1), GetPosition().y);
			m_nwidthSize = 30;
			m_nheightSize = 20;
		}
		else if (m_f2MovingDirection.y > 0)	//위로 이동
		{
			m_pBulletSh[i]->SetPosition(GetPosition().x , GetPosition().y  - m_fGraLe * (i + 1));
			m_nwidthSize = 20;
			m_nheightSize = 30;
		}
		else if (m_f2MovingDirection.y < 0)	//아래로 이동
		{
			m_pBulletSh[i]->SetPosition(GetPosition().x, GetPosition().y + m_fGraLe * (i + 1));
			m_nwidthSize = 20;
			m_nheightSize = 30;
		}
	}
	GameObject::Animate(fElapsedTime);
}
void CBullet::Render(HDC hDCFrameBuffer, Camera* pCamera)
{
	GameObject::Render(hDCFrameBuffer, pCamera);
	for (int i = 3; i > -1; i--)
	{
		m_pBulletSh[i]->m_pMesh = new cubeB(m_nwidthSize, m_nheightSize);
		m_pBulletSh[i]->Render(hDCFrameBuffer, pCamera);
		delete[] m_pBulletSh[i]->m_pMesh;
	}
}

CEnemy::CEnemy(Player* player)
{
	cubeB* DeadMesh = new cubeB(10, 10);
	for (int i = 0; i < 12; i++)
	{
		float angle = 2 * PI * i / 12;
		m_pDead[i] = new GameObject();
		m_pDead[i]->SetMesh(DeadMesh);
		m_pDead[i]->SetPosition(0, 0);
		m_pDead[i]->SetMovingDirection(Point2D((GetPosition().x + (1 * cos(angle))), (GetPosition().y - (1 * sin(angle)))));
		m_pDead[i]->SetMovingSpeed(15);
		m_pDead[i]->SetColor(RGB(255, 0, 0));
	}

	m_pTarget = player;
	CExpoleRange* ExMesh = new CExpoleRange(210.0f,210.0f);
	m_pextend = new GameObject();
	m_pextend->SetColor(RGB(0, 0, 255));
	m_pextend->SetPColor(RGB(0, 0, 255));
	m_pextend->SetMesh(ExMesh);
	m_pextend->SetDrawType = false;
}

void CEnemy::Render(HDC hDCFrameBuffer, Camera* pCamera)
{
	if (m_pextend->m_bActive && m_bAlive)
		m_pextend->Render(hDCFrameBuffer, pCamera);
	if (m_fDethtime ==0.0f)
	{
		GameObject::Render(hDCFrameBuffer, pCamera);
	}
	else if(!m_bAlive)
	{
		for (int i = 0; i < 12; i++)
		{
			m_pDead[i]->Render(hDCFrameBuffer, pCamera);
		}
	}
}

void CEnemy::Animate(float fElapsedTime)
{
	if (m_bActive && m_bAlive && m_pTarget->m_bAlive && m_bSpawn)
	{
		GameObject::Animate(fElapsedTime);
		m_pextend->UpdateBoundingBox();
		Point2D targetDirection = Vector2::normalize(Vector2::Subtract(m_pTarget->GetPosition(), GetPosition()));
		SetMovingDirection(targetDirection);	//실시간으로 계속 플레이어의 향한 방향
	}
	else if (!m_bAlive && m_bActive && m_bSpawn)
	{
		Dath(fElapsedTime);
	}
	else if (!m_bSpawn && m_bActive && !m_bAlive)
	{
		Spawn(fElapsedTime);
	}
}

void CEnemy::Spawn(float fElapseTime)	// 우선 좀 있다 오류 생기거나 메모리 오류 나면 확인.
{
	m_fSpawnSize += fElapseTime*100;
	SetColor(RGB(m_fSpawnSize, 0, 0));

	if (m_fSpawnSize >= 255)
	{
		m_bAlive = true;
		m_bSpawn = true;
		m_fSpawnSize = 0.0f;
		m_pextend->SetActive(true);
		printf("살아났어");
	}

}
void CEnemy::Dath(float fElapsedTime)	
{
	m_fDethtime += fElapsedTime;
	m_pextend->SetActive(false);
	
	for (int i = 0; i < 12; i++)
	{
		m_pDead[i]->Animate(fElapsedTime);
	}
	
	if (m_fDethtime >= 2)	//2초 지나면 더 이상 애니메이션 하지 않고 액티브 상태를 지운다.
	{
		SetPosition(10000, 10000);	//이건 죽었던 애가 다시 스폰할때 이전 위치값을
		UpdateBoundingBox();	//가지고서 보이지 않는데 죽이는 경우 가 있어. 방지하기위해.
		printf("사라졌어");
		m_bActive = false;		//이제는 더이상 움직이도 살아있지도 않다. 객체 비활성.
		m_bSpawn = false;	//스폰상태 해제

		m_fDethtime = 0.0f;
	}
}

AmmoItem::AmmoItem()
{
	cubeB* ammoMesh = new cubeB(8, 8);
	m_pAmmos = new GameObject[3];
	for (int i = 0; i < 3; i++)
	{
		m_pAmmos[i].SetMesh(ammoMesh);
		m_pAmmos[i].SetColor(RGB(255, 255, 255));
		m_pAmmos[i].SetPColor(RGB(0, 0, 0));
		m_pAmmos[i].SetActive(false);
		float angle = 2 * PI * i / 3;
		m_pAmmos[i].SetPosition((GetPosition().x + (15 * cos(angle))), (GetPosition().y - (15 * sin(angle))));
	}
}

void AmmoItem::Setting()	//적이 죽었을때 선언. 2대 1 확률 선언을 
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int>ammo(1, 3);
	std::uniform_int_distribution<int>Spcial(1, 5);
	if (Spcial(gen) == 1)
	{
		m_bSpacial = true;
		m_nAmmos = 1;
		m_pAmmos[0].SetColor(RGB(0, 255, 0));
	}
	else
	{
		m_bSpacial = false;
		m_nAmmos = ammo(gen);
		m_pAmmos[0].SetColor(RGB(255, 255, 255));
	}
	printf("  m_nAmmos:%d", m_nAmmos);
}

void AmmoItem::Animate(float fElapsedTime)
{
	static float m_nammoturnAngle = 0.0f;
	m_nammoturnAngle += fElapsedTime;
	for (int i = 0; i < m_nAmmos; i++)
	{
		m_pAmmos[i].SetActive(true);
		float angle = 2 * PI * i / m_nAmmos + m_nammoturnAngle;
		m_pAmmos[i].SetPosition((GetPosition().x + (10 * cos(angle))), (GetPosition().y - (10 * sin(angle))));	
	}
	GameObject::Animate(fElapsedTime);
}
void AmmoItem::Render(HDC hDCFrameBuffer, Camera* pCamera)
{
	for (int i = 0; i < m_nAmmos; i++)	
	{
		if(m_pAmmos[i].m_bActive)
			m_pAmmos[i].Render(hDCFrameBuffer, pCamera);
	}
}

HPItem::HPItem()
{

}
HPItem::~HPItem()
{

}