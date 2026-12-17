#pragma once

#include "GameObject.h"
#include "Camera.h"


class Scene
{
public:
	Scene(Player* pPlayer);
	virtual ~Scene();

private: //게임 오브젝트의 배열로 구성되어있다.
	int							m_nObjects = 0;		//n개 오브젝트를 갖는다.
	//GameObject** m_ppObjects = NULL;		//이중 포인터.
	int					m_nrows = 8;	//우선 1단계 행 블록 갯수
	int					m_ncols = 12;	//우선 1단계 열 블록 개수
	GameObject** m_ppBlack = NULL;	//장애물들을 저장할 친구.
	GameObject* m_pWall = NULL;

	Player* m_pPlayer = NULL;

	int	m_nEnemys = 20;	//적 생성 숫자 제한.
	CEnemy** m_ppEnmy = NULL;

	AmmoItem** m_ppAmmo = NULL; //탄알 아이템.
	int m_nAmmos = 10;

	HPItem** m_ppHP = NULL; //회복 아이템.
	int m_nHP = 10;

	float		m_fElapsedTime = 0.0f;			//특정 이벤트가 발생할때 시간을 재는 역할.
	float		m_fSpawnTime = 5.0f;			//쉬움 난이도 몹 스폰 시간

	float		m_fFeverTime = 0.0f;				//콤보가 다 쌓이면 시작.
	
	int		m_nViveStart = 0;
	float m_fViveTime = 0;

	bool m_bStop = false; //이거는 우선 모든 씬 내의 Animate를 정지
	int m_nStopCount = 0;
	
public:
	virtual void BuildObjects();
	virtual void ReleaseObjects();

	virtual void Animate(float fElapsedTime);
	virtual void UI_Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, Camera* pCamera);	//게임 오브젝트를 그릴려면 카메라가 필요해서 카메라를 받아온다.
	virtual void UI_Render(HDC hDCFrameBuffer);
	virtual void OnProcessingMouseMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam);
	virtual void OnProcessingKeyboardMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam);

	void EnemySpawn(float fElapseTime);		//적 스폰

	void CheckPlayerByBlock();	
	void CheckBulletByBlock();
	void CheckBulletByWall();
	void CheckPlayerByWall();
	void CheckEnemyByBullet();
	void CheckEnemyByPlayer();
	void CheckEnemyByBlock();
	void CheckPlayerByAmmoItem();
	void CheckEnemyByAmmoItem();
	void CheckPlayerByHPItem();
	void CheckEnemyByHPItem();
	void ViveView(float fElapsedTime, Camera* pCamemra);
	void CheckExplosion(CEnemy* pEnemy);
	void ItemSpawn(Point2D spawnPostion);	//적이 죽었을때 어떤 아이템을 떨굴지 선택지.
	void feverTime(float fElapsedTime);

public:	//UI를 관련 멤버 변수들 저장할 공간.
	POINT MousePoint = { 0,0 };	//UI 선택 이벤트를 위해서.
	DWORD m_dlevelDefaultColor = RGB(128, 128, 128);
	bool m_bLevel = false;
	RECT m_rCombobarDefalut = {870,200,1020,230};
	RECT m_rCombobar = { 870,200,1020,230 };
	float m_test = 870;	//이거 fElapsedTime과 제대로 계산할려면 float로만 해야함.
	float m_fTime = 0;	//게임 클리어 시간
	float m_fScoreTime = 0; //실제 게임 클리어하는데 들어간 시간.
	int m_nLevelCount = 0;
	int m_nSelectLevel = 0; // 1 이지, 2보통, 3하드 
	DWORD m_dEazyColor = RGB(128, 128, 128);
	DWORD m_dNomalColor = RGB(128, 128, 128);
	DWORD m_dHardColor = RGB(128, 128, 128);
	HFONT hFont = CreateFont(
		30,                  // 폰트의 높이
		0,                   // 폰트의 너비
		0,                   // 텍스트의 각도
		0,                   // 기준선 각도
		FW_BOLD,           // 폰트의 굵기
		FALSE,               // 기울임 여부
		FALSE,               // 밑줄 여부
		FALSE,               // 취소선 여부
		DEFAULT_CHARSET,     // 문자세트
		OUT_DEFAULT_PRECIS,  // 출력 정확도
		CLIP_DEFAULT_PRECIS, // 클리핑 정확도
		DEFAULT_QUALITY,     // 출력 품질
		DEFAULT_PITCH | FF_DONTCARE, // 글꼴속성
		L"Arial"             // 글꼴 이름
	);
	HFONT levelFont = CreateFont(
		60,                  // 폰트의 높이
		0,                   // 폰트의 너비
		0,                   // 텍스트의 각도
		0,                   // 기준선 각도
		FW_BOLD,           // 폰트의 굵기
		FALSE,               // 기울임 여부
		FALSE,               // 밑줄 여부
		FALSE,               // 취소선 여부
		DEFAULT_CHARSET,     // 문자세트
		OUT_DEFAULT_PRECIS,  // 출력 정확도
		CLIP_DEFAULT_PRECIS, // 클리핑 정확도
		DEFAULT_QUALITY,     // 출력 품질
		DEFAULT_PITCH | FF_DONTCARE, // 글꼴속성
		L"Arial"             // 글꼴 이름
	);
};

