#pragma once
#include "Sci3DData.h"

#ifdef SCI_DLL_EXPORTS
#undef SCI_DLL_EXPORTS
#endif

#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllimport)
#else
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif

#ifdef __linux__
#undef SCI_DLL_EXPORTS
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#endif



namespace SCIMV
{
#define SCI_ERR_CAD_FILEOPENFAILED				11606101	 //文件打开失败
#define SCI_ERR_CAD_FILEFORMATABNORMAL			11606102	 //文件格式异常
#define SCI_ERR_CAD_DATAABNORMAL				11606103	 //数据异常
#define SCI_ERR_CAD_FILESAVEFAILED				11606104	 //文件保存失败
#define SCI_ERR_CAD_TEXTERROR					11606105	 //文字数据异常
#define SCI_ERR_CAD_ContourPropsError			11606106	 //属性数据异常
#define SCI_ERR_CAD_GetDataCountIsZero			11606107	//获取数据数量为0
#define SCI_ERR_CAD_UNDEF3DSHAPE				11606108	//保存未定义的3DShape



enum SciCadDataType
{
	SCI_CAD_POINT = 1,      //point
	SCI_CAD_LINE = 2,		//line
	SCI_CAD_CIRCLE = 4,     //circle
	SCI_CAD_ARC = 8,		//arc
	SCI_CAD_ELLIPSE = 32,   //ellipse
	SCI_CAD_LWPOLYLINE = 64,//lwpolyline
	SCI_CAD_SPLINE = 256,   //spline
	SCI_CAD_ALLSHAPE = 511  //all
};

class SCI_DLL_EXPORTS SciCad
{

public:
	SciCad();
	~SciCad();
	/**********************************************************************************************************
	函数功能：
	读取dxf文件，获取dxf文件中指定图形类型数据及其属性
	return:
	成功返回 0，其他返回错误码
	input：
	path				:输入文件完整路径
	scale				:缩放系数
	accuracy			:离散取样精度
	output：
	contoursArray		:输出Contour集合，contoursArray、colorArr长度不相等返回错误码。
	colorArr			:输出对应Contour的颜色，0图层颜色，1红色，2黄色，3绿色，4青色，5蓝色，6洋红，其他未知
	textColorArr		:输出文字的颜色，textColorArr，textPosArr，textSizeArr，textArr长度不相等返回错误码。
	textPosArr			:输出文字的位置
	textSizeArr		:输出文字的大小
	textArr			:输出文字的内容
	**********************************************************************************************************/
	long GetPoints2DWithProps(const wchar_t* path, double scale, double accuracy,
		SciContourArray *contoursArray, Sci3DIntArray *colorArr,
		Sci3DIntArray *textColorArr, SciPointArray *textPosArr, Sci3DIntArray *textSizeArr, SciVarArray *textArr
	);
	/**********************************************************************************************************
	函数功能：
	写入dxf文件，写入contourArray中的数据及属性到dxf文件
	return:
	成功返回 0，其他返回错误码
	input：
	path				:输入文件完整路径
	contoursArray		:输入Contour集合，contoursArray、colorArr和layerArr长度不相等返回错误码。
	colorArr			:输入对应Contour的颜色号，范围[0256]，0随块颜色，1红色，2黄色，3绿色，4青色，5蓝色，6洋红，256图层颜色
	textColorArr		:输入文字的颜色，textColorArr，textPosArr，textSizeArr，textArr长度不相等返回错误码。
	textPosArr			:输入文字的位置
	textSizeArr		:输入文字的大小
	textArr			:输入文字的内容
	output：
	**********************************************************************************************************/
	long SetPoints2DWithProps(const wchar_t* path,
		SciContourArray &contoursArray, Sci3DIntArray &colorArr,
		Sci3DIntArray &textColorArr, SciPointArray &textPosArr, Sci3DIntArray &textSizeArr, SciVarArray &textArr
	);
	/**********************************************************************************************************
	函数功能：
	读取dxf文件，获取dxf文件中指定图形类型数据
	return:
	成功返回 0，其他返回错误码
	input：
	path				:输入文件完整路径
	type				:筛选读取图形类型SciCadDataType 1:SCI_CAD_POINT,
														2:SCI_CAD_LINE,
														4:SCI_CAD_CIRCLE,
														8:SCI_CAD_ARC
														32:SCI_CAD_ELLIPSE
														64:SCI_CAD_LWPOLYLINE
														256:SCI_CAD_SPLINE
														511:SCI_CAD_ALLSHAPE
	scale				:缩放系数
	accuracy			:离散取样精度
	output：
	contoursArray		:输出Contour集合
	**********************************************************************************************************/
	long GetPoints2D(const wchar_t * path, int type, double scale, double accuracy, SciContourArray * contoursArray);
	/**********************************************************************************************************
	函数功能：
	读取dxf文件，获取dxf文件中指定图形类型数据
	return:
	成功返回 0，其他返回错误码
	input：
	path				:输入文件完整路径
	type				:筛选读取图形类型SciCadDataType 1:SCI_CAD_POINT,
														2:SCI_CAD_LINE,
														4:SCI_CAD_CIRCLE,
														8:SCI_CAD_ARC
														32:SCI_CAD_ELLIPSE
														64:SCI_CAD_LWPOLYLINE
														256:SCI_CAD_SPLINE
														511:SCI_CAD_ALLSHAPE
	scale				:缩放系数
	accuracy			:离散取样精度
	SciROIArray		:ROI限定, 支持SCI_ROI_RECT1,SCI_ROI_IRREGULAR,SCI_ROI_POLYGON类型
	output：
	contoursArray		:输出Contour集合
	**********************************************************************************************************/
	long GetPoints2D(const wchar_t* path, int type, double scale, double accuracy, SciROIArray &ROIs, SciContourArray *contoursArray);
	/**********************************************************************************************************
	函数功能：
	写入dxf文件，写入contourArray中的数据到dxf文件
	return:
	成功返回 0，其他返回错误码
	input：
	path				:输入文件完整路径
	contoursArray		:输入Contour集合
	output：
	**********************************************************************************************************/
	long SetPoints2D(const wchar_t* path, SciContourArray &contoursArray);
	/**********************************************************************************************************
	函数功能：
	设定基准点
	return:
	input：
	x			:基准点x坐标
	y			:基准点y坐标
	basePoint	:基准点
	output：
	**********************************************************************************************************/
	void setBasePoint(double x, double y);
	/**********************************************************************************************************
	函数功能：
	设定基准点
	return:
	input：
	basePoint	:基准点
	output：
	**********************************************************************************************************/
	void setBasePoint(SciPoint &basePoint);
	/**********************************************************************************************************
	函数功能：
	获取基准点
	return:
	input：
	output：
	double *x	:基准点x坐标
	double *y	:基准点y坐标
	**********************************************************************************************************/
	void getBasePoint(double *x, double *y);
	/**********************************************************************************************************
	函数功能：
	获取基准点
	return:
	input：
	output：
	basePoint	:基准点
	**********************************************************************************************************/
	void getBasePoint(SciPoint *basePoint);
	/**********************************************************************************************************
	函数功能：
	重新获取最后打开的一次文件数据，如果基准点发生变化可以获取到基准点变化后的数据
	return:	
	false没有历史数据，获取失败；true获取成功
	input：
	output：
	cadDataArray：输出Overlay集合
	**********************************************************************************************************/
	bool getRefreshData(SciOverlayPath *cadDataArray);
	/**********************************************************************************************************
	函数功能：
	重新获取最后打开的一次文件数据，如果基准点发生变化可以获取到基准点变化后的数据
	return:
	false没有历史数据，获取失败；	true,获取成功。
	input：
	output：
	contoursArray	:输出Contour集合
	**********************************************************************************************************/
	bool getRefreshData(SciContourArray *contoursArray);

private:
	void * pData;
};



class SCI_DLL_EXPORTS SciCad3d
{
public:
	SciCad3d();
	~SciCad3d();
public:
	/**********************************************************************************************************
	函数功能：
	读取dxf文件保存到shapeArr
	return:
	成功返回 0，其他返回错误码
	input：
	path		:输入路径
	output：
	shapeArr	:输出3d shape集合
	**********************************************************************************************************/
	long Load(const wchar_t* path, Sci3DShapeArray *shapeArr);
	/**********************************************************************************************************
	函数功能：
	保存shapeArr中到dxf文件
	return:
	成功返回 0，其他返回错误码
	input：
	path		:输入路径
	shapeArr	:输入3d shape集合，支持的shape类型:
		SCI_3DSHAPE_POINT, SCI_3DSHAPE_LINE, SCI_3DSHAPE_CIRCLE, SCI_3DSHAPE_PLANE, SCI_3DSHAPE_BOX,
		SCI_3DSHAPE_TRIANGLE, SCI_3DSHAPE_POLYGON, SCI_3DSHAPE_ELLIPSE, SCI_3DSHAPE_RECT, SCI_3DSHAPE_ARC,
		SCI_3DSHAPE_ANYSHAPE
	output：
	**********************************************************************************************************/
	long Save(const wchar_t* path, Sci3DShapeArray &shapeArr);
private:
	void* pData;
};
}