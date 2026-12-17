#pragma once
#include "Mesh.h"
#include "Camera.h"
#include "MainH.h"
class GameObject
{
public:
	GameObject() { }
	~GameObject();

public:
	float					m_fxPosition = 0.0f;		//위치 ====> 월드변환에 필요한 정보들.
	float					m_fyPosition = 0.0f;		//

	float					m_fRotation = 0.0f;		//회전 정보
	
	Point2D				m_f2MovingDirection = Point2D(0.0f,0.0f);
	float					m_fMovingSpeed = 0.0f;		//움직이는 속도
	Mesh*				m_pMesh = NULL;        //메쉬에 대한 포인터
	DWORD					m_dwColor = RGB(255, 0, 0);		//메쉬를 그리기 위한 색깔.
	DWORD				m_dpColor = RGB(255, 255, 255);

	float					m_fRotationSpeed = 0.0f;	//z축 방향 회전 속도인데 2D니까 앞에 가상의 축이 있다 생각하는거.

	bool					SetDrawType = TRUE;			//TRUE == 내부가 차있는 형태의 폴리곤을 그린다. FALSE == 내부가 비어 있는 형태의 폴리곤을 그린다.
	bool					m_bActive = true;
	AABB					m_gAABB = AABB();

	int		m_nInandOut = 0; //적이 장애물에 들어갔다 나오는 경우.

	bool					m_bNob = false; //파괴가 되지않는 놈은 이걸 true갖을거다.

public:
	void SetMesh(Mesh* pMesh) { m_pMesh = pMesh; if (pMesh) pMesh->AddRef(); }
	void SetActive(bool active) { m_bActive = active; }
	void SetColor(DWORD dwColor) { m_dwColor = dwColor; }
	void SetPColor(DWORD dpColor) { m_dpColor = dpColor; }
	void SetPosition(float x, float y) { m_fxPosition = x; m_fyPosition = y; }
	void SetRotation(float r) { m_fRotation = r; }
	void SetRotationSpeed( float f) {  m_fRotationSpeed = f; }
	void SetMovingSpeed(float fSpeed) { m_fMovingSpeed = fSpeed; }	//움직이는 속도
	void SetMovingDirection(Point2D& f2MovingDirection) { m_f2MovingDirection = Vector2::normalize(f2MovingDirection); }	// 방향지정
	Point2D GetPosition() { return Point2D(m_fxPosition, m_fyPosition); }
	virtual void Move(float x, float y) { m_fxPosition += x; m_fyPosition += y;}	//평행이동
	virtual void Rotate(float r) {  m_fRotation += r; }	//회전

public:
	Point2D WorldTransform(Point2D& f3Model);

	void UpdateBoundingBox();
	virtual void Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, Camera* pCamera);
};

class CBullet : public GameObject	//여기서 총알에 대한 애니메이션을 따로 만들기 위해서 구현해둔 것.
{
public:
	CBullet();
	virtual ~CBullet() {}
	void Reset();
	virtual void Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, Camera* pCamera);
public:	//그라데이션 효과를 위한 부분.
	GameObject* m_pBulletSh[4];
	float m_nwidthSize = 0;
	float m_nheightSize = 0;
	float m_nwidthPosition = 0;
	float m_nheightPosition = 0;
	float m_fGraLe = 0;
	//////////////////////////////////////////////
	bool m_bSpcial = false; //특수 탄환 판별.
	float startGr = 0;
};
class CAmmo : public GameObject
{
public:
	CAmmo() {}
	virtual ~CAmmo() {}
	virtual void Animate(float fElapsedTime);
};

/// ////////////////////////////////////////////////////////////////////////////////////////player

class Player : public GameObject
{
public:
	Player();
	virtual ~Player();

public:
	CBullet* m_bullets[20];	//최대 총알 갯수 이 이상 생성되진 않는다.
	CAmmo* m_ammo[8];	//최대 탄창
	GameObject* m_pDead[12]; //죽었을때 8 방향으로 네모난 박스들이 날아갈 거다.
	int			m_nbullets = 8; //최대 8발 장전할꺼니까.
	bool			m_bSpcialbullet = false;//스페셜 탄환 갯수 저장.
	float			m_fSpcialTime = 0.0f;
	float		m_ngraColornum = 255;	 //이걸로 시간 지남에 따라서 색깔 변동 값 을 줄껀데 초반엔
	//색깔이 칠해져있을꺼니까 255으로 해둔다.
	float		m_nPaintSpeed = 100;	//장전 속도 값이다.
	float		m_nammoturnAngle = 0.0f; //ammo의 회전 효과를 구현할 친구.
	float		m_nAmmoturnSpeedC = 1;
	
	bool		m_bAlive = true;				//오브젝트의 Active상태 이외에 죽고 애니메이션효과 판정.
	float		m_fElapsedTime = 0.0f;			//Spanw 이벤트가 발생할때 시간을 재는 역할.
	float		m_fSpawnTime = 3.0f;			//3초 뒤에 부활
	bool		m_bSpawnKill = false;	//스폰했을때 적들 전부 죽이기위한 판정.
	float		m_fDeadTime = 0.0f; //죽는 효과 타이머
	bool		m_bGodMod = false;	//무적효과

	int			m_nHP = 5;						//기본 HP 5
private:
	Camera* m_pCamera = NULL;

public:
	virtual void SetPosition(float x, float y);		//위치
	void SetRotation(float r);		//방향

	void Move(float x, float y);		//이동
	void Rotate(float r);	//회전
	virtual void Render(HDC hDCFrameBuffer, Camera* pCamera);
	virtual void Animate(float fElapsedTime);
	void	Spawn(float fElapsedTime);
	void Rerold(float fElapsedTime);
	void Fire(Point2D D);	//발사	
	void Dead(float fElapsedTime);
	void SpcialFire(float fElapsedTime);

	void SetCamera(Camera* pCamera) { m_pCamera = pCamera; }
	Camera* GetCamera() { return(m_pCamera); }
};

/// //////////////////////////////////////////////////////////////////////////////////////

class CEnemy : public GameObject
{
public:
	CEnemy(Player* player);
	virtual ~CEnemy() {}
public:

	virtual void Render(HDC hDCFrameBuffer, Camera* pCamera);
	virtual void Animate(float fElapsedTime);
	void Dath(float fElapsedTime);	//죽었을때 Animation효과를 넣어둘꺼임.
	void Spawn(float fElapsedTime); //스폰 됬을때 Animation효과

public:
	GameObject* m_pDead[12];
	GameObject* m_pextend = NULL;	 //적의 연쇄 반경.
	Player* m_pTarget = NULL;	//플레이어 추적을 위해서.

	bool m_bAlive = false;	//살아있는지
	bool m_bSpawn = false; //스폰되어있던건지 아닌건지 판단.
	float m_fDethtime = 0.0f;	//죽는 애니메이션 시간
	float m_fSpawnSize = 0.0f; //스폰될때 스폰 애니메이션 효과


};

class AmmoItem : public GameObject
{
public:
	AmmoItem();
	virtual ~AmmoItem() {}
public:
	GameObject* m_pAmmos = NULL;	//몇 발 짜리인지는 
	int m_nAmmos = 0; //몇 발 짜리 아이템이야? 1 ~ 3까지
	bool m_bSpacial = false; //특수탄 장애물 또한 부셔줄 수있다.
public:
	void Setting();
	virtual void Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, Camera* pCamera);
private:
};

class HPItem : public GameObject
{
public:
	HPItem();
	virtual ~HPItem();
	/*virtual void Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, Camera* pCamera);*/

};