// ColorSpaceMap.h : main header file for the ColorSpaceMap DLL
//
#pragma once
#include <opencv2\opencv.hpp>
#include <qcolor.h>

using namespace cv;
#define PI 3.1415926
class CCube
{
public:
	CCube() { m_state = -1; m_angle = 45; };
	~CCube(){ };
public:
	int m_state;           // 视角状态，范围1-11,9为平面，10为点带，11为点.
	int m_rmax, m_rmin;    // R分量最大值和最小值
	int m_gmax, m_gmin;    // G分量最大值和最小值
	int m_bmax, m_bmin;    // B分量最大值和最小值
	int m_angle;           // 视觉角度, 此处固定为45度
	Mat m_View;            // 立体图像
	inline int  GetVscalar();       // 获得缩放比例
	void GetSize(int size[4]);      // 获得尺寸
	void GetColorCube();            // 获取当前state指示的视角下的颜色立方体
	void TurnAround();              // 翻转图像
	void TurnRight();               // 向右转
	void TurnLeft();                // 向左转 
	void SetRange(int rmin, int rmax, int gmin, int gmax, int bmin, int bmax);   // 设置阈值范围	
};

// HS+(V,L,I) 颜色空间类
class CHST
{
public:
	CHST() { m_state = -1; circledirection = 0; };
	~CHST(){ };
public:
	int    m_type;           // 颜色空间类型  
	int    m_state;          // 视角状态，范围1-4.
	int    circledirection;  // H旋转方向，如果为0则表示显示在阈值范围内的圈，若为1则显示阈值范围外的圈。
	double m_hmax, m_hmin;   // H分量最大值和最小值
	double m_smax, m_smin;   // S分量最大值和最小值
	double m_tmax, m_tmin;   // I分量最大值和最小值

	Mat    m_View;           // 立体图像
	void   GetCone();              // 获取调节后颜色空间
	void   GetCone(double ivalue);  // 获取当前state指示的视觉下的颜色立方体
	void   SetRange(int type, double hmin, double hmax, double smin, double smax, double imin, double imax, int direction);  // 设置阈值范围	
};

class _declspec(dllexport) CColorSpace
{
public:
	CColorSpace() { m_Tspace = -1; };
	~CColorSpace(){ };
public:
	CCube m_RGB;
	CHST  m_HST;
	int   m_Tspace; // 颜色空间
	Mat   GetColorMap(int spaceindex, int fmin, int fmax, int smin, int smax, int tmin, int tmax, int direction,int imageType);  // 设置阈值范围
	Mat   ChangeView(QColor clr);
	bool  IsChangeable();   // 判断当前状态是否能够转换视角
};


