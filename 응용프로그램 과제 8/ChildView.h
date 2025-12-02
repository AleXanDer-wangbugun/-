
#pragma once
#include <vector>
#include <cmath>
#include <atlimage.h>
#include <algorithm> 

struct Node {
	CPoint pt; 
	int id;    
};

struct Edge {
	int from;   
	int to;    
	double weight; 
};

// CChildView 창

class CChildView : public CWnd
{
	// 생성입니다.
public:
	CChildView();
	std::vector<Node> m_nodes;
	std::vector<Edge> m_edges;
	CImage m_mapImage;
	int m_nSelectedNode;    
	std::vector<int> m_shortestPath; 

	// 특성입니다.
public:
	int GetHitNode(CPoint pt);     
	void RunDijkstra(int startNode, int endNode); 

	// 재정의입니다.
protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

	// 구현입니다.
public:
	virtual ~CChildView();

	// 생성된 메시지 맵 함수
protected:
	afx_msg void OnPaint(); 
	virtual void OnDraw(CDC* pDC); 
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point); 
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct); 
	DECLARE_MESSAGE_MAP()
};