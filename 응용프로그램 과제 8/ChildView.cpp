// ChildView.cpp: CChildView 클래스의 구현
//

#include "pch.h"
#include "framework.h"
#include "응용프로그램 과제 8.h" 
#include "ChildView.h"

// STL 및 이미지 처리를 위한 헤더 파일 추가
#include <vector>
#include <cmath>        
#include <queue>        
#include <limits>       
#include <algorithm>    
#include <atlimage.h>   

// [수정 1] max 매크로 충돌 방지를 위해 기존 매크로 해제
#ifdef max
#undef max
#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CChildView

CChildView::CChildView()
{
    // 멤버 변수 초기화 (경고 방지)
    m_nSelectedNode = -1;
}

CChildView::~CChildView()
{
}

// -------------------------------------------------------------------
// 헬퍼 함수 1: GetHitNode - 클릭 위치 근처의 노드 인덱스를 찾습니다.
// -------------------------------------------------------------------
int CChildView::GetHitNode(CPoint pt) {
    for (int i = 0; i < m_nodes.size(); ++i) {
        // 두 점 사이의 거리 제곱이 100(반지름 10픽셀의 제곱)보다 작으면 히트
        if (pow(pt.x - m_nodes[i].pt.x, 2) + pow(pt.y - m_nodes[i].pt.y, 2) < 100) {
            return i;
        }
    }
    return -1;
}

// -------------------------------------------------------------------
// 헬퍼 함수 2: RunDijkstra - 다익스트라 알고리즘을 실행하여 최단 경로를 찾습니다.
// -------------------------------------------------------------------
void CChildView::RunDijkstra(int startNode, int endNode)
{
    if (m_nodes.empty() || startNode < 0 || endNode < 0) return;

    int n = (int)m_nodes.size();
    const double INF = std::numeric_limits<double>::max();

    std::vector<double> dist(n, INF);
    std::vector<int> parent(n, -1);

    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<>> pq;

    dist[startNode] = 0;
    pq.push({ 0, startNode });

    while (!pq.empty()) {
        double d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;
        if (u == endNode) break;

        for (const auto& edge : m_edges) {
            if (edge.from == u) {
                int v = edge.to;
                double weight = edge.weight;
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({ dist[v], v });
                }
            }
        }
    }

    // 경로 역추적 및 저장
    m_shortestPath.clear();
    if (dist[endNode] != INF) {
        for (int v = endNode; v != -1; v = parent[v]) {
            m_shortestPath.push_back(v);
        }
        std::reverse(m_shortestPath.begin(), m_shortestPath.end()); // 정순으로 뒤집기

        // [수정 3] 최단 거리 찾기 완료 시 팝업(AfxMessageBox) 제거
        // (팝업 메시지 대신 그냥 경로만 빨간색으로 화면에 표시됩니다.)
    }
    else {
        AfxMessageBox(_T("경로를 찾을 수 없습니다. (연결되지 않았습니다.)"));
    }
}


// -------------------------------------------------------------------
// 메시지 핸들러: OnCreate (초기화)
// -------------------------------------------------------------------
int CChildView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    HRESULT hr = m_mapImage.Load(_T("학교 약도.png"));

    if (FAILED(hr)) {
        AfxMessageBox(_T("이미지 로드 실패! '학교 약도.png' 파일이 실행 파일 경로에 있는지 확인하세요."));
    }

    m_nSelectedNode = -1;
    return 0;
}


// -------------------------------------------------------------------
// 메시지 핸들러: OnDraw (화면 출력)
// -------------------------------------------------------------------
void CChildView::OnDraw(CDC* pDC)
{
    // 1. 배경 지도 그리기
    if (!m_mapImage.IsNull()) {
        m_mapImage.Draw(pDC->GetSafeHdc(), 0, 0);
    }

    // 2. 엣지(선) 그리기 (요청대로 파란색에서 검은색으로 변경)
    CPen edgePen(PS_SOLID, 2, RGB(0, 0, 0)); // [수정 2] 색상을 검은색(RGB(0, 0, 0))으로 변경
    CPen* pOldPen = pDC->SelectObject(&edgePen);

    for (const auto& edge : m_edges) {
        pDC->MoveTo(m_nodes[edge.from].pt);
        pDC->LineTo(m_nodes[edge.to].pt);
    }
    pDC->SelectObject(pOldPen);

    // 3. 최단 경로 강조 (빨간색, 5픽셀)
    if (!m_shortestPath.empty()) {
        CPen pathPen(PS_SOLID, 5, RGB(255, 0, 0));
        pOldPen = pDC->SelectObject(&pathPen);

        for (size_t i = 0; i < m_shortestPath.size() - 1; ++i) {
            int u = m_shortestPath[i];
            int v = m_shortestPath[i + 1];
            pDC->MoveTo(m_nodes[u].pt);
            pDC->LineTo(m_nodes[v].pt);
        }
        pDC->SelectObject(pOldPen);
    }

    // 4. 노드(점) 그리기 (노란색 원)
    CBrush nodeBrush(RGB(255, 255, 0));

    pOldPen = (CPen*)pDC->SelectStockObject(BLACK_PEN);
    CBrush* pOldBrush = pDC->SelectObject(&nodeBrush);

    for (const auto& node : m_nodes) {
        // 반지름 5인 원 (Ellipse) 그리기
        pDC->Ellipse(node.pt.x - 5, node.pt.y - 5, node.pt.x + 5, node.pt.y + 5);

        // [수정 4] 노드 ID(숫자) 출력 코드 제거
        /*
        CString str;
        str.Format(_T("%d"), node.id);
        pDC->TextOut(node.pt.x + 8, node.pt.y - 8, str);
        */
    }

    pDC->SelectObject(pOldBrush);
    pDC->SelectObject(pOldPen);
}


// -------------------------------------------------------------------
// 메시지 핸들러: OnLButtonDown (마우스 입력)
// -------------------------------------------------------------------
void CChildView::OnLButtonDown(UINT nFlags, CPoint point)
{
    int clickedNodeIndex = GetHitNode(point);

    bool bAltPressed = (GetKeyState(VK_MENU) < 0);

    // 1. Ctrl + 좌클릭: 엣지(선) 연결 모드
    if (nFlags & MK_CONTROL) {
        if (clickedNodeIndex != -1) {
            if (m_nSelectedNode == -1) {
                m_nSelectedNode = clickedNodeIndex;
            }
            else {
                if (m_nSelectedNode != clickedNodeIndex) {
                    double dist = sqrt(pow(m_nodes[clickedNodeIndex].pt.x - m_nodes[m_nSelectedNode].pt.x, 2) +
                        pow(m_nodes[clickedNodeIndex].pt.y - m_nodes[m_nSelectedNode].pt.y, 2));

                    m_edges.push_back({ m_nSelectedNode, clickedNodeIndex, dist });
                    m_edges.push_back({ clickedNodeIndex, m_nSelectedNode, dist });

                    m_nSelectedNode = -1;
                    Invalidate();
                }
            }
        }
    }
    // 2. Alt + 좌클릭: 최단 거리 찾기 모드 (다익스트라)
    else if (bAltPressed) {
        if (clickedNodeIndex != -1) {
            if (m_nSelectedNode == -1) {
                m_nSelectedNode = clickedNodeIndex;
                m_shortestPath.clear();
                Invalidate();
            }
            else {
                RunDijkstra(m_nSelectedNode, clickedNodeIndex);
                m_nSelectedNode = -1;
                Invalidate();
            }
        }
    }
    // 3. 그냥 좌클릭: 점(노드) 생성 모드
    else {
        if (clickedNodeIndex == -1) {
            Node newNode;
            newNode.pt = point;
            newNode.id = (int)m_nodes.size();
            m_nodes.push_back(newNode);
            Invalidate();
        }
        m_nSelectedNode = -1;
    }

    CWnd::OnLButtonDown(nFlags, point);
}


// CChildView 메시지 맵
BEGIN_MESSAGE_MAP(CChildView, CWnd)
    ON_WM_PAINT()
    ON_WM_CREATE()
    ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()


// CChildView 메시지 처리기 (기존 코드)

BOOL CChildView::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CWnd::PreCreateWindow(cs))
        return FALSE;

    cs.dwExStyle |= WS_EX_CLIENTEDGE;
    cs.style &= ~WS_BORDER;
    cs.lpszClass = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
        ::LoadCursor(nullptr, IDC_ARROW), reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1), nullptr);

    return TRUE;
}

void CChildView::OnPaint()
{
    CPaintDC dc(this);
    OnDraw(&dc);
}