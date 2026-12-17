#include "MainH.h"
#include "Gameframework.h"


void GameFramework::OnCreate(HINSTANCE hInstance, HWND hMainWnd)			//메인 윈도우 함수가 만들어진 이후	
{
	m_hInstance = hInstance;
	m_hWnd = hMainWnd;

	BuildFrameBuffer();		//프레임 버퍼 만들기.

	BuildObjects();				//오브젝트 만들기.

	::srand(timeGetTime());
}

void GameFramework::OnDestroy()
{
	ReleaseObjects();

	if (m_hBitmapFrameBuffer) ::DeleteObject(m_hBitmapFrameBuffer);
	if (m_hDCFrameBuffer) ::DeleteDC(m_hDCFrameBuffer);
}

void GameFramework::BuildFrameBuffer()
{
	::GetClientRect(m_hWnd, &m_rcClient);		//클라이언트의 크기 가져오기.

	HDC hDC = ::GetDC(m_hWnd);		//클라이언트 DC 가져오기.

	m_hDCFrameBuffer = ::CreateCompatibleDC(hDC);		//HDC와 컨팩터블한 DC, 메모리 DC를 만든다.
	m_hBitmapFrameBuffer = ::CreateCompatibleBitmap(hDC, m_rcClient.right - m_rcClient.left, m_rcClient.bottom - m_rcClient.top);		//클라이언트 영역의 사이즈와 같은 빔맵을 만든다.
	::SelectObject(m_hDCFrameBuffer, m_hBitmapFrameBuffer);		//m_hDCFrameBuffer가지고 빔맵에 그림을 그릴 수 있게 된다.

	::ReleaseDC(m_hWnd, hDC);
	::SetBkMode(m_hDCFrameBuffer, TRANSPARENT);
}

void GameFramework::ClearFrameBuffer(DWORD dwColor)		//m_hDCFrameBuffer이라는 컨팩터블 DC를 통해서 빔맵을 내가 원하는 색깔로 덮어서 지운다.
{
	HPEN hPen = ::CreatePen(PS_SOLID, 0, dwColor);
	HPEN hOldPen = (HPEN)::SelectObject(m_hDCFrameBuffer, hPen);
	HBRUSH hBrush = ::CreateSolidBrush(dwColor);
	HBRUSH hOldBrush = (HBRUSH)::SelectObject(m_hDCFrameBuffer, hBrush);
	::Rectangle(m_hDCFrameBuffer, m_rcClient.left, m_rcClient.top, m_rcClient.right, m_rcClient.bottom);		//받아들인 색깔로 빔맵을 지우기 위해서 전체 크기를 받아오고 있다.
	::SelectObject(m_hDCFrameBuffer, hOldBrush);
	::SelectObject(m_hDCFrameBuffer, hOldPen);
	::DeleteObject(hPen);
	::DeleteObject(hBrush);
}

void GameFramework::PresentFrameBuffer()
{
	HDC hDC = ::GetDC(m_hWnd);
	::BitBlt(hDC, m_rcClient.left, m_rcClient.top, m_rcClient.right - m_rcClient.left, m_rcClient.bottom - m_rcClient.top, m_hDCFrameBuffer, m_rcClient.left, m_rcClient.top, SRCCOPY);		//메모리 DC 이미지를 클라이언트 DC의 보이게 출력.
	::ReleaseDC(m_hWnd, hDC);
}

void GameFramework::BuildObjects()		//카메라, 플레이어
{
	m_ViewportRect.left = 20;
	m_ViewportRect.top = 20;
	m_ViewportRect.right = m_rcClient.right-180;
	m_ViewportRect.bottom = m_rcClient.bottom-20;
	Camera* pCamera = new Camera();
	pCamera->SetViewport(m_ViewportRect.left, m_ViewportRect.top, m_ViewportRect.right - m_ViewportRect.left, m_ViewportRect.bottom - m_ViewportRect.top);
	cubeB* playerMesh = new cubeB(50.0f,50.0f);
	m_pPlayer = new Player();
	m_pPlayer->SetCamera(pCamera);
	m_pPlayer->SetPosition(0.0f, 0.0f);
	m_pPlayer->SetMesh(playerMesh);
	m_pPlayer->SetColor(RGB(0, 0, 255));


	m_pScene = new Scene(m_pPlayer);
	m_pScene->BuildObjects();
}

void GameFramework::ReleaseObjects()
{
	if (m_pScene) m_pScene->ReleaseObjects();

	if (m_pScene) delete m_pScene;

}

void GameFramework::OnProcessingMouseMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam)
{
	if (m_pScene) m_pScene->OnProcessingMouseMessage(hWnd, nMessageID, wParam, lParam);

	switch (nMessageID)
	{
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
		::SetCapture(hWnd);
		::GetCursorPos(&m_ptOldCursorPos);
		break;
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:
		::ReleaseCapture();
		break;
	case WM_MOUSEMOVE:
		break;
	default:
		break;
	}
}

void GameFramework::OnProcessingKeyboardMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam)
{
	if (m_pScene) m_pScene->OnProcessingKeyboardMessage(hWnd, nMessageID, wParam, lParam);

	switch (nMessageID)
	{
	case WM_KEYDOWN:
		switch (wParam)
		{
		case VK_ESCAPE:
			::PostQuitMessage(0);
			break;
		case VK_RETURN:
			break;
		
		default:
			break;
		}
		break;
	default:
		break;
	}
}

LRESULT CALLBACK GameFramework::OnProcessingWindowMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam)
{
	switch (nMessageID)
	{
	case WM_ACTIVATE:
	{
		if (LOWORD(wParam) == WA_INACTIVE)
			m_GameTimer.Stop();
		else
			m_GameTimer.Start();
		break;
	}
	case WM_SIZE:
		break;
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:
	case WM_MOUSEMOVE:
		OnProcessingMouseMessage(hWnd, nMessageID, wParam, lParam);
		break;
	case WM_KEYDOWN:
	case WM_KEYUP:
		OnProcessingKeyboardMessage(hWnd, nMessageID, wParam, lParam);
		break;
	}
	return(0);
}

void GameFramework::ProcessInput()	// 입력 관련 처리 보통 플레이어의 움직임
{
	static UCHAR pKeyBuffer[256];
	if (::GetKeyboardState(pKeyBuffer))
	{
		float cxKeyDelta = 0.0f, cyKeyDelta = 0.0f;
	
		if (pKeyBuffer[VK_LEFT] & 0xF0) cxKeyDelta = -0.1f;
		if (pKeyBuffer[VK_RIGHT] & 0xF0) cxKeyDelta = +0.1f;
		if (pKeyBuffer[VK_UP] & 0xF0) cyKeyDelta = +0.1f;
		if (pKeyBuffer[VK_DOWN] & 0xF0) cyKeyDelta = -0.1f;

		if ((cxKeyDelta != 0.0f) || (cyKeyDelta != 0.0f) ) 
			if(m_pPlayer->m_bAlive)m_pPlayer->Move(cxKeyDelta*3, cyKeyDelta*3);
	}
	
}

void GameFramework::AnimateObjects()	//모든 움직임에 대한 계산을 여기서 시작
{
	float fTimeElapsed = m_GameTimer.GetTimeElapsed();
	if (m_pScene)
	{
		if(m_pScene->m_nSelectLevel !=0)
			m_pScene->Animate(fTimeElapsed);		//Scene에 있는 Animate를 호출
		m_pScene->UI_Animate(fTimeElapsed);
	}
	
}

void ViewportDraw(HDC hDCFrameBuffer, RECT viewRect)	//게임 뷰포트 범위 보여주는거
{
	HBRUSH hBrush, oldBrush;
	HPEN hPen, oldPen;
	hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	SelectObject(hDCFrameBuffer, hPen);
	hBrush = CreateSolidBrush(RGB(255, 255, 255));
	SelectObject(hDCFrameBuffer, hBrush);
	Rectangle(hDCFrameBuffer, viewRect.left, viewRect.top, viewRect.right, viewRect.bottom);
	DeleteObject(hPen);
	DeleteObject(hBrush);
}

void FillViewportBoundary(HDC hDCFrameBuffer, RECT viewRect, RECT rcRECT)	//게임 뷰포트 경계를 벗어난걸 보여주지 않기 위해서// Mesh렌더에서 정점이 모두 나가면 더 이상 그려지지 않게 처리는 했지만 그건 정점이 모두 나가해서.
{
	HBRUSH hBrush, oldBrush;
	HPEN hPen, oldPen;
	hBrush = CreateSolidBrush(RGB(255, 255, 255));
	hPen = CreatePen(PS_SOLID, 0, RGB(255, 255, 255));
	SelectObject(hDCFrameBuffer, hPen);
	SelectObject(hDCFrameBuffer, hBrush);
	Rectangle(hDCFrameBuffer, 0, 0, viewRect.left, rcRECT.bottom);	//왼쪽부분.
	Rectangle(hDCFrameBuffer, viewRect.left, 0, viewRect.right, viewRect.top);//위쪽 부분.
	Rectangle(hDCFrameBuffer, viewRect.right, 0, rcRECT.right, rcRECT.bottom);//오른쪽 부분.
	Rectangle(hDCFrameBuffer, viewRect.left, viewRect.bottom, viewRect.right, rcRECT.bottom);//아래쪽 부분.
	DeleteObject(hPen);
	DeleteObject(hBrush);
}


void GameFramework::FrameAdvance()		//처리해야할 윈도우 메시지가 없을때 매번 호출하는 함수. 하나의 프레임을 처리한다.
{
	m_GameTimer.Tick(0.0f);

	ProcessInput();	//먼저 입력을 처리하고

	AnimateObjects();	//움직임 여기선 애니메이션, 이동, 회전, 충돌판정 등등 전부 계산

	ClearFrameBuffer(RGB(255, 255, 255));		//메모리DC 화면 클리어.
	Camera* pCamera = m_pPlayer->GetCamera();

	ViewportDraw(m_hDCFrameBuffer,m_ViewportRect);	//게임 플레이 화면 그리기.


	if (m_pScene)if (m_pScene->m_nSelectLevel != 0) m_pScene->Render(m_hDCFrameBuffer, pCamera);

	FillViewportBoundary(m_hDCFrameBuffer, m_ViewportRect, m_rcClient);
	// 나중에 여기 밑에다가 Scene에 UI_Render을 따로 만들어서 처리하도록 해야겠다.
	if (m_pScene) m_pScene->UI_Render(m_hDCFrameBuffer);

	PresentFrameBuffer();		//메모리 영역에 그려진 이미지를 클라이언트 DC에 Bitblt처리.

	
}


