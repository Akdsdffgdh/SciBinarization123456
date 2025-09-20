#ifndef SCI_DLL_CLASS_INNER
#define SCI_DLL_CLASS_INNER
#pragma once
#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif


#include "cv.h"
#include "highgui.h"
#include "SciData.h"
using namespace cv;
using namespace std;

struct SciVec4i
{
	int vec0;
	int vec1;
	int vec2;
	int vec3;
};

struct OverlayData
{
	int type;
	vector<long> address;	
	bool penFlag;
	bool brushFlag;
};

struct OverlayPen
{
	long 	penColor;
	int	lineWidth;
};

class __declspec(dllimport) ISciRegionArrayPara
{
public:
	ISciRegionArrayPara(void);
	~ISciRegionArrayPara(void);

public:
	int Length();
	void Append(SciRegion &region, bool asWholePart);
	void Append(std::vector<std::vector<Point>> &boundary, std::vector<Vec4i> &hierarchy, bool isWhole);
	
	void Append(SciRegion &region);
	void Append(int width, int height, std::vector<int> &row, std::vector<int> &colBegin, std::vector<int> &colEnd);
	void Remove(int index);
	void Select(int index, SciRegion &region);
	void Replace(int index, SciRegion &region);
	void Insert(int index, SciRegion &region);
	void Clear();
	void Swap(int i, int j);
	void Union(SciRegion &region);

public:
	ISciRegionArrayPara &operator = (const ISciRegionArrayPara &regionAPara);

public:
	vector<int> m_width; //每个SciRegion的宽度
	vector<int> m_height;//每个SciRegion的高度

	std::vector<std::vector<std::vector<Point>>> m_boundary;
	std::vector<std::vector<Vec4i>> m_hierarchy;

	std::vector<std::vector<int>> m_row;
	std::vector<std::vector<int>> m_colBegin;
	std::vector<std::vector<int>> m_colEnd;
};

class __declspec(dllimport) ISciOverlay
{
public:
	ISciOverlay(void);
	ISciOverlay(const ISciOverlay &overlay);
	~ISciOverlay(void);

public:
	void FromROI(const SciROI &ROI);
	void FromContour(const SciContour &Contour);

	//输出参数
	bool GetPoint(SciPoint *point) const;
	bool GetLine(SciPoint *startPoint, SciPoint *endPoint) const;
	bool GetRect1(SciPoint *topLeftPoint, SciPoint *bottonRight) const;
	bool GetCircle(SciPoint *centerPoint, double *radius) const;
	bool GetEllipse(SciPoint *centerPoint, double *ra, double *rb, double *angle) const;
	bool GetArc(SciPoint *centerPoint, double *radius, double *startAngle, double *spanAngle) const;
	bool GetPolygon(SciPointArray *pointArray) const;
	bool GetPolyLine(SciPointArray *pointArray) const;
	bool GetIrregular(SciPointArray *pointArray) const;
	bool GetTorus(SciPoint *centerPoint, double *innerRadius, double *outerRadius, 
		double *startAngle, double *spanAngle) const;
	bool GetRect2(SciPoint *centerPoint,  double *width, double *height, double *angle) const;
	bool GetText(SciPoint *topLeftPoint, SciVarArray *text, SciFont *font) const;
	bool GetArrowLine(SciPoint *startPoint, SciPoint *endPoint) const;
	bool GetRect1(SciPoint *topLeftPoint, SciPoint *bottomRightPoint, int *direction, int *count) const;
	bool GetTorus(SciPoint *centerPoint, double *innerRadius, double *outerRadius, double *startAngle,
		double *spanAngle, int *direction, int *count) const;
	bool GetRect2(SciPoint *centerPoint, double *width, double *height, double *angle, int *direction, int *count) const;
	bool GetRegion(SciRegion *region);
	bool GetImage(SciPoint *topLeftPoint, SciImage *image) const;
	SciOverlayType	 OverlayType() const;
	long GetPen(long *red, long *green, long *blue, long *lineWidth);
	long GetBrush(long *red, long *green, long *blue, long *alpha);

	//输入参数
	void SetPoint(const SciPoint &point);
	void SetLine(const SciPoint &startPoint, const SciPoint &endPoint);
	void SetCircle(const SciPoint &centerPoint, double radius);
	void SetRect1(const SciPoint &topleftPoint, const SciPoint &bottomRightPoint);
	void SetEllipse(const SciPoint &centerPoint, double ra, double rb, double angle);
	void SetArc(const SciPoint &centerPoint, double radius, double startAngle, double spanAngle);
	void SetPolygon(const SciPointArray &pointArray);
	void SetPolyLine(const SciPointArray &pointArray);
	void SetIrregular(const SciPointArray &pointArray);
	void SetTorus(const SciPoint &centerPoint, double innerRadius, double outerRadius, 
		double startAngle, double spanAngle);
	void SetRect2(const SciPoint &centerPoint, double width, double height, double angle);
	void SetText(SciPoint &topLeftPoint, const char *text, SciFont &font);
	void SetText(SciPoint &topLeftPoint, const wchar_t *text, SciFont &font);
	void SetImage(SciPoint &topLeftPoint, SciImage &image);
	void SetArrowLine(const SciPoint &startPoint, const SciPoint &endPoint);
	void SetRect1(const SciPoint &topLeftPoint, const SciPoint &bottomRightPoint, int direction, int count);
	void SetTorus(const SciPoint &centerPoint, double innerRadius, double outerRadius, 
		double startAngle, double spanAngle, int direction, int count);
	void SetRect2(const SciPoint &centerPoint, double width, double height, double angle, int direction, int count);
	void SetRegion(SciRegion &region);
	void SetPen(long red, long green, long blue, long lineWidth);
	void SetBrush(long red, long green, long blue, long alpha);
    void Reset(void);
public:
	ISciOverlay &operator = (const ISciOverlay &overlay);
	bool isRedrawPen();
	bool isRedrawBrush();

private:
	SciOverlayType	m_overlayType;
	SciVarArray m_overlayData;
	Mat	m_mat;
	
	int m_width;
	int m_height;
	SciVarArray m_rowArray;
	SciVarArray m_colBeginArray;
	SciVarArray m_colEndArray;
	SciColorRGBA m_penColor;
	SciColorRGBA m_brushColor;
	int		m_lineWidth;
	bool m_bRedrawPen;
	bool m_bRedrawBrush;
};

class __declspec(dllimport) ISciROIArrayPara
{
public:
	ISciROIArrayPara(void);
	ISciROIArrayPara(const ISciROIArrayPara &ROIPara);
	~ISciROIArrayPara(void);

public:
	bool IsMask() const;

public:
	ISciROIArrayPara &operator = (const ISciROIArrayPara &ROIAPara);

public:
	SciVarArray m_ROIData;
	int m_width;
	int m_height;
	SciVarArray m_row;
	SciVarArray m_colBegin;
	SciVarArray m_colEnd;
	int m_type;
};

class __declspec(dllexport) ISciROIPara
{
public:
	ISciROIPara(void);
	ISciROIPara(const ISciROIPara &ROIPara);
	~ISciROIPara(void);

public:
	void ReleaseMat();
	void GenPoint(SciPoint &point);
	void GenRect1(SciPoint &topLeftPoint, SciPoint &bottomRightPoint);
	void GenCircle(SciPoint &centerPoint, double radius);
	void GenTorus(SciPoint &centerPoint, double innerRadius, double outerRadius, 
		double startAngle, double spanAngle);
	void GenRect2(SciPoint &centerPoint, double width, double height, double angle);
	void GenLine(SciPoint &startPoint, SciPoint &endPoint);
	void GenEllipse(SciPoint &centerPoint, double ra, double rb, double angle);
	void GenArc(SciPoint &centerPoint, double radius, double startAngle, double spanAngle);
	void GenPolygon(SciVarArray &arrayY, SciVarArray &arrayX);
	void GenPolygon(SciPointArray &pointArray);
	void GenIrregular(SciPointArray &pointArray);
	void GenMask(SciContourArray &contourArray, int width, int height);
	void GenMask(SciVarArray &rowArray, SciVarArray &colBeginArray, SciVarArray &colEndArray, int width, int height);
	

	bool GetPoint(SciPoint *point);
	bool GetRect1(SciPoint *topLeftPoint, SciPoint *bottomRightPoint) const;
	bool GetCircle(SciPoint *centerPoint, double *radius) const;
	bool GetTorus(SciPoint *centerPoint, double *innerRadius, double *outerRadius, 
		double *startAngle, double *spanAngle) const;
	bool GetRect2(SciPoint *centerPoint, double *width, double *height, double *angle) const;
	bool GetLine(SciPoint *startPoint, SciPoint *endPoint) const;
	bool GetEllipse(SciPoint *centerPoint, double *ra, double *rb, double *angle) const;
	bool GetArc(SciPoint *centerPoint, double *radius, double *startAngle, double *spanAngle) const;
	bool GetPolygon(SciVarArray *arrayY, SciVarArray *arrayX) const;
	bool GetPolygon(SciPointArray *pointArray) const;
	bool GetIrregular(SciPointArray *pointArray) const;
	bool GetMask(SciContourArray *contourArray, int *width, int *height);
	bool GetMask(SciVarArray *rowArray, SciVarArray *colBeginArray, SciVarArray *colEndArray, int *width, int *height)const;
	
	void MatToMask(Mat &image, SciContourArray *contourArray, int *width, int *height);
	void MatToMask(Mat &image, SciVarArray *rowArray, SciVarArray *colBeginArray, SciVarArray *colEndArray, int *width, int *height);
	Mat ToMAT(SciContourArray &contourArray, int width, int height);
	Mat ToMAT(SciVarArray &rowArray, SciVarArray &colBeginArray, SciVarArray &colEndArray, int width, int height);
	
	bool IsRect1() const;
	bool IsMask() const;
	SciROIType ROIType() const;
    void Reset(void);
public:
	ISciROIPara &operator = (const ISciROIPara &ROIPara);

public:
	SciVarArray m_ROIData;
	SciROIType m_type;
	
	int m_width;
	int m_height;
	
	SciVarArray m_row;
	SciVarArray m_colBegin;
	SciVarArray m_colEnd;
};

class __declspec(dllimport) ISciOverlayPath
{
public:
	ISciOverlayPath(void);
	ISciOverlayPath(const ISciOverlayPath& path);
	~ISciOverlayPath(void);

public:
 	void AddPoint(SciPoint &point);
 	void AddLine(SciPoint &startPoint, SciPoint &endPoint);
 	void AddArrowLine(SciPoint &startPoint, SciPoint &endPoint);
 	void AddCircle(SciPoint &centerPoint, double radius);
 	void AddRect1(SciPoint &topLeftPoint, SciPoint &bottomRightPoint);
 	void AddRakeRect1(SciPoint &topLeftPoint, SciPoint &bottomRightPoint, int direction, int count);
 	void AddEllipse(SciPoint &centerPoint, double ra, double rb, double angle);
 	void AddArc(SciPoint &centerPoint, double radius, double startAngle, double spanAngle);
 	void AddPolygon(const SciPointArray &pointArray);
	void AddPolyLine(const SciPointArray &pointArray);
 	void AddIrregular(const SciPointArray &pointArray);
 	void AddTorus(SciPoint &centerPoint, double innerRadius, double outerRadius, 
 		double startAngle, double spanAngle);
 	void AddSpokeTorus(SciPoint &centerPoint, double innerRadius, double outerRadius, 
 		double startAngle, double spanAngle, int direction, int count);
 	void AddRect2(SciPoint &centerPoint, double width, double height, double angle);
 	void AddRakeRect2(SciPoint &centerPoint, double width, double height, double angle, int direction, int count);
	void AddText(SciPoint &topLeftPoint, const char *text, SciFont &font);
 	void AddText(SciPoint &topLeftPoint, const wchar_t *text, SciFont &font);
 	void AddImage(SciPoint &topLeftPoint, SciImage &image);
 	void AddRegion(SciRegion &region);
 	void AddOverlay(SciOverlay &overlay);
	void AddPath(SciOverlayPath &overlayPath);

	void Insert(int index, SciOverlay overlay);
	void Remove(int index);
	void Replace(int index, SciOverlay overlay);
 	int   Length() const;
 	SciOverlay operator [] (int index) const;
 	SciOverlay &operator [] (int index);
 	ISciOverlayPath operator = (const ISciOverlayPath &pointArray);
 
 	void Clear();
 	void Reserve(const int size);

private:
	SciOverlay overlay;
	vector<SciOverlay> overlayVec;
};


#endif