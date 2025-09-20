/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
File name: SciGeometryMeasureDlg.h    
Author:            
Version: v2.2.1701.0        
Date: 2016.05.23                   
Description: 导出几何分析的算法类，实现各算子功能函数的导出
Others:  
Function List: 
History:  
1. Date: 2013.6.24
Author: wugz
2. Date: 2016.5.23
Modification: 优化部分算法，更新版本信息
*************************************************/
#pragma once

#include "SciData.h"



#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

//#define  SCI_OK                                    0                                    // 函数调用成功
//#define  SCI_ERR_EMPTY_IMG                         1100001                              // 图片为空
//#define  SCI_ERR_MEASURE_CONTOUR_EMPTY             1402001                              // 轮廓为空
//#define  SCI_ERR_MEASURE_REGION_EMPTY              1402002                              // 区域为空
//#define  SCI_ERR_MEASURE_PARALLEL                  1402003                              // 两条线平行
//#define  SCI_ERR_MEASURE_PARAM                     1402004                              // 参数错误
//#define  SCI_ERR_MEASURE_UNKNOWN                   1402005                              // 未定义的错误类型
//#define  SCI_ERR_MEASURE_INVALID_LINE              1402006                              // 不合理的构成直线的两个点
//#define  SCI_ERR_MEASURE_CONCENTRIX_CIRCLE         1402007                              // 同心圆
//#define  SCI_ERR_MEASURE_INVALID_REDIUS            1402008                              // 非法半径
//#define  SCI_ERR_MEASURE_NOT_PARALLEL              1402009                              // 两直线不平行
//#define  SCI_ERR_MEASURE_COLLINEATION              1402010                              // 共线;

//enum SciRoundnessType
//{
//	SCI_GEOMETRYMEASURE_ROUNDNESS_AREA_PARIMETER_RATIO,//面积周长比
//	SCI_GEOMETRYMEASURE_ROUNDNESS_FITTING_CIRCLE_ERROR,// 拟合圆误差
//	SCI_GEOMETRYMEASURE_ROUNDNESS_AREA_FITTING_CIRCLE_RATIO,// 面积和拟合圆面积比
//	SCI_GEOMETRYMEASURE_ROUNDNESS_AREA_APOGEE_RATIO,// 面积与距离重心最远点构成的圆面积比
//};

enum SciContourToContourDistanceType
{
	SCI_GEOMETRYMEASURE_CONTOURS_POINT_TO_POINT_DISTANCE,
	SCI_GEOMETRYMEASURE_CONTOURS_POINT_TO_SEGMENT_DISTANCE,
	SCI_GEOMETRYMEASURE_CONTOURS_SEGMENT_TO_SEGMENT_DISTANCE
};

enum SciPointToLineSegmentDistanceType
{
	SCI_GEOMETRYMEASURE_POINT_TO_LINESEGMENT_MIN_DISTANCE,
	SCI_GEOMETRYMEASURE_POINT_TO_LINESEGMENT_MAX_DISTANCE,
	SCI_GEOMETRYMEASURE_POINT_TO_LINESEGMENT_MEAN_DISTANCE,
};
/*
算子界面对话框的导出类，给用户使用
*/
namespace SCIMV
{

	class SCI_DLL_EXPORTS SciGeometryMeasureDlg
	{
	public:
		SciGeometryMeasureDlg(void);
		~SciGeometryMeasureDlg(void);

	public:	
		/******************************************************************************************************************
		Function: PointToPointDistance
		Description: 点到点的距离
		Input:
			srcPoint1      输入 第一个点；
			srcPoint2      输入 第二个点；
		Output:     
			distance       输出 距离；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PointToPointDistance(SciPoint &srcPoint1,SciPoint &srcPoint2,double *distance);

		/******************************************************************************************************************
		Function: MidPoint
		Description: 求2点构成的线段的中点
		Input:
			srcPoint1      输入 第一个点；
			srcPoint2      输入 第二个点；
		Output:     
			dstPoint       输出 两个点的中点；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long MidPoint(SciPoint &srcPoint1,SciPoint &srcPoint2,SciPoint *dstPoint );

		/******************************************************************************************************************
		Function: LinesIntersection
		Description: 直线与直线的交点
		Input:
			line1StartPoint     输入 第一条线第一个点；
			line1EndPoint       输入 第一条线第二个点；
			line2StartPoint     输入 第二条线第一个点；
			line2EndPoint       输入 第二条线第二个点；
		Output:     
			dstPoint            输出交点；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LinesIntersection(SciPoint &line1StartPoint ,
							   SciPoint &line1EndPoint,
							   SciPoint &line2StartPoint,
							   SciPoint &line2EndPoint,
							   SciPoint *dstPoint);

		/******************************************************************************************************************
		Function: PerpendicularProjection
		Description:计算一个点在一条直线上的投影
		Input:
			srcPoint         输入 第一个点；
			lineStartPoint   输入 直线第一个点；
			lineEndPoint     输入 直线第二个点；
		Output:     
			dstPoint         输出 垂足；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PerpendicularProjection(SciPoint &srcPoint,SciPoint &lineStartPoint,SciPoint &lineEndPoint,SciPoint *dstPoint);

		/******************************************************************************************************************
		Function: VectorAngle
		Description: 获取由两个点构成的向量的向量角
		Input:
			srcPoint1     输入 构成向量的第一个点；
			srcPoint2     输入 构成向量的第二个点；
		Output:      
			angle         输出 向量的向量角，范围[0, 360)
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long VectorAngle(SciPoint &srcPoint1, SciPoint &srcPoint2, double *angle);

		/******************************************************************************************************************
		Funtion: AngleFrom3Points
		Description: 点srcPoint2和点srcPoint1构成向量BA，点srcPoint2和点srcPoint3构成向量BC,计算向量BA到向量BC的旋转角
		Input:
			srcPoint1     输入 第一个点A；
			srcPoint2     输入 第二个点B；
			srcPoint3     输入 第三个点C；
		Output:     
			angle         输出 向量BA到向量BC的旋转角；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long AngleFrom3Points(SciPoint &srcPoint1,SciPoint &srcPoint2,SciPoint &srcPoint3,double *angle);

		/******************************************************************************************************************
		Funtion: AngleFrom4Points
		Description: 点srcPoint1和点srcPoint2构成向量AB，点srcPoint3和点srcPoint4构成向量CD,计算向量AB到向量CD的旋转角
		Input:
			srcPoint1     输入 第一个点A；
			srcPoint2     输入 第二个点B；
			srcPoint3     输入 第三个点C；
			srcPoint4     输入 第四个点D；
		Output:     
			angle         输出 向量(AB)到向量(CD)的旋转角；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long AngleFrom4Points(SciPoint &srcPoint1,SciPoint &srcPoint2,SciPoint &srcPoint3,SciPoint &srcPoint4,double *angle);

		/******************************************************************************************************************
		Function: BissectingLine
		Description: 输出三角形以A为顶点的角平分线与边BC的交点
		Input:
			vertexA				输入 三角形的第一个顶点A；
			vertexB				输入 三角形的第一个顶点B；
			vertexC				输入 三角形的第一个顶点C；
		Output:      
			dstPoint   输出 顶点A的角平分线与边BC的交点；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long BissectingLine(SciPoint &vertexA,
							SciPoint &vertexB,
							SciPoint &vertexC,
							SciPoint *dstPoint);
		
		/******************************************************************************************************************
		函数：BissectingLine
		功能：两直线的角平分线
		参数：
		srcPoint1   : 输入第一条直线第一个点；
		srcPoint2   : 输入第一条直线第二个点；
		srcPoint3   : 输入第二条直线第一个点；
		srcPoint4   : 输入第二条直线第二个点；
		dstPoint1  : 输出角平分线第一个点；
		dstPoint2  : 输出角平分线第二个点；
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long BissectingLine(SciPoint &srcPoint1, SciPoint &srcPoint2, SciPoint &srcPoint3, SciPoint &srcPoint4, SciPoint* dstPoint1, 
			SciPoint* dstPoint2);
		
		/******************************************************************************************************************
		函数：BissectingVector
		功能：两向量的角平分向量
		参数：
		srcPoint1   : 输入第一个向量的起点；
		srcPoint2   : 输入第一个向量的终点；
		srcPoint3   : 输入第二个向量的起点；
		srcPoint4   : 输入第二个向量的终点；
		dstPoint1  : 输出角平分向量的起点；
		dstPoint2  : 输出角平分向量的终点；由起点终点构成的平分向量长度和第一个向量的长度一致；
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long BissectingVector(SciPoint &srcPoint1, SciPoint &srcPoint2, SciPoint &srcPoint3, SciPoint &srcPoint4, SciPoint* dstPoint1, SciPoint* dstPoint2);

		/******************************************************************************************************************
		Function: MidLine
		Description: A，B和C三个点构成的三角形以点A为顶点的中位线
		Input:
			vertexA				输入 三角形的第一个顶点A；
			vertexB				输入 三角形的第一个顶点B；
			vertexC				输入 三角形的第一个顶点C；
		Output:   
			dstPoint1           输出 以A为顶点的中位线第一个点；
			dstPoint2           输出 以A为顶点的中位线第二个点；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long MidLine(SciPoint &vertexA, SciPoint &vertexB, SciPoint &vertexC, SciPoint *dstPoint1, SciPoint *dstPoint2);

		/******************************************************************************************************************
		Function: PolygonCenter
		Description: 多边形重心，多边形顶点数必须大于等于3个
		Input: 
			srcPointArray        输入 多边形顶点；
		Output:     
			dstPoint             输出 重心点；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PolygonCenter(SciPointArray &srcPointArray,SciPoint *dstPoint);

		/******************************************************************************************************************
		Function: PolygonArea
		Description: 多边形面积，多边形顶点数必须大于等于3个
		Input:
			srcPointArray        输入 多边形顶点；
		Output:     
			area                 输出 多边形面积；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PolygonArea(SciPointArray &srcPointArray,double *area);

		/******************************************************************************************************************
		Function: PointArrayCenter
		Description: 点数组中心，点数组中点的个数需要大于等于1
		Input:
		srcArray        输入 点数组；
		Output:
		dstPoint             输出 所有点的几何中心点；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PointArrayCenter(SciPointArray &srcArray, SciPoint *dstPoint);


		/******************************************************************************************************************
		Function: leastAbsoluteFitLine
		Description: 最小一乘法线性拟合，输入点个数必须大于等于2
		Input:
		srcPointArray        输入 点序列；最少为3，且点数组的首尾点的横坐标、纵坐标均不能相等
		Iterations           输入 迭代次数；最少为1，默认值1
		Output:
		dstPoint1            输出 目标点1；
		dstPoint2            输出 目标点2；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LeastAbsoluteFitLine(SciPointArray &srcPointArray, int Iterations, SciPoint *startPoints, SciPoint *endPoints);

		/******************************************************************************************************************
		Function: LeastSqaureFitLine
		Description: 最小二乘法线性拟合，输入点个数必须大于等于2，且点数组的首尾点的横坐标、纵坐标均不能相等
		Input:
		srcPointArray        输入 点序列；最少为2
		Iterations           输入 迭代次数；最少为1，默认值1
		Output:
		dstPoint1            输出 目标点1；
		dstPoint2            输出 目标点2；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LeastSqaureFitLine(SciPointArray &srcPointArray, int Iterations, SciPoint *startPoints, SciPoint *endPoints);

		/******************************************************************************************************************
		Function: LeastAbsoluteFitCircle
		Description: 最小一乘法圆形拟合，输入点个数必须大于等于3
		Input:
		srcPointArray        输入 点序列；最少为3
		Iterations           输入 迭代次数；最少为1，默认值1
		Output:
		dstCenter            输出 圆心点；
		radius               输出 半径；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LeastAbsoluteFitCircle(SciPointArray &srcPointArray, int Iterations, SciPoint *dstCenter, double *radius);

		/******************************************************************************************************************
		Function: LeastSqaureFitCircle
		Description: 最小二乘法圆形拟合，输入点个数必须大于等于3
		Input:
		srcPointArray        输入 点序列；最少为3
		Iterations           输入 迭代次数；最少为1，默认值1
		Output:
		dstCenter            输出 圆心点；
		radius               输出 半径；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LeastSqaureFitCircle(SciPointArray &srcPointArray, int Iterations, SciPoint *dstCenter, double *radius);
	
		/******************************************************************************************************************
		Function: LeastAbsoluteFitEllipse
		Description: 最小一乘法椭圆拟合，输入点个数必须大于等于5
		Input:
		srcPointArray        输入 点序列；
		Iterations           输入 迭代次数；最少为1，默认值1
		Output:
		dstCenter            输出 椭圆重心点；
		width                输出 椭圆的宽；
		height               输出 椭圆的高；
		angle                输出 旋转角度；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LeastAbsoluteFitEllipse(SciPointArray &srcPointArray, int Iterations, SciPoint *dstCenter, float *width, float *height, float *angle);

		/******************************************************************************************************************
		Function: LeastSqaureFitEllipse
		Description: 最小二乘法椭圆拟合，输入点个数必须大于等于5
		Input:
		srcPointArray        输入 点序列；
		Iterations           输入 迭代次数；最少为1，默认值1
		Output:
		dstCenter            输出 椭圆重心点；
		width                输出 椭圆的宽；
		height               输出 椭圆的高；
		angle                输出 旋转角度；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LeastSqaureFitEllipse(SciPointArray &srcPointArray, int Iterations, SciPoint *dstCenter, float *width, float *height, float *angle);

		/******************************************************************************************************************
		Function: LeastAbsolutePolynomialFit
		Description: 最小一乘法多项式拟合，输入点个数必须大于等于5,且输入的点数组中的首尾点的横竖坐标均不相等
		Input:
		srcPointArray        输入 点序列；
		Order                输入 系数阶数[0,100]；
		Iterations           输入 迭代次数(大于0)；，默认值1
		Output:
		disCoefficient       输出 拟合得到的多项式系数
		CurveContours        输出 拟合得到的轮廓
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LeastAbsolutePolynomialFit(SciPointArray &srcPointArray, int Order, int Iterations, SciVarArray *disCoefficient, SciContour *CurveContours);

		/******************************************************************************************************************
		Function: LeastSqaurePolynomialFit
		Description: 最小二乘法多项式拟合，输入点个数必须大于等于2,且输入的点数组中的首尾点的横竖坐标均不相等
		Input:
		srcPointArray        输入 点序列；
		Order                输入 系数阶数[0，100]；，默认值3
		Iterations           输入 迭代次数（大于0）；，默认值1
		Output:
		disCoefficient       输出 拟合得到的多项式系数
		CurveContours        输出 拟合得到的轮廓
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LeastSqaurePolynomialFit(SciPointArray &srcPointArray, int Order, int Iterations, SciVarArray *disCoefficient, SciContour *CurveContours);

		//新移植过来的多项式拟合
		/**********************************************************************************************************
		Function: GenPolynomialCurve
		Description:        根据轮廓线计算多项式拟合曲线的参数
		Input:
		-contours			输入轮廓点（x坐标从0开始）最少2个点
		-N					多项式次数[1,20]
		-rejectRatio		剔除比例[0,99]，默认值80
		-rejectDistance		剔除距离,大于0，默认值1
		Output:
		-coef				输出拟合曲线参数
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long GenPolynomialCurve(SciPointArray &contours, int N, int rejectRatio, double rejectDistance, SciVarArray *coef);
		
		/**********************************************************************************************************
		Function: GenGaussianCurve
		Description:        根据轮廓线计算高斯拟合曲线的参数
		Input:
		-contours			输入轮廓点（x坐标从0开始）,最少2个点
		-rejectRatio		剔除比例[0,99]，默认值80
		-rejectDistance		剔除距离,大于0，默认值1
		Output:
		-coef				输出拟合曲线参数
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long GenGaussianCurve(SciPointArray &contours, int rejectRatio, double rejectDistance, SciVarArray *coef);

		/**********************************************************************************************************
		Function: GenSinCurve
		Description:        根据轮廓线计算正弦拟合曲线的参数
		Input:
		-contours			输入轮廓点（x坐标从0开始），最少2个点
		-T					正弦周期[1,10000]，默认值1
		-rejectRatio		剔除比例[1,99]，默认值80
		-rejectDistance		剔除距离,大于0，默认值1
		Output:
		-coef				输出拟合曲线参数
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long GenSinCurve(SciPointArray &contours, int T, int rejectRatio, double rejectDistance, SciVarArray *coef);

		/**********************************************************************************************************
		Function: GenSplineCurve
		Description:        根据输入轮廓生成样条曲线
		Input:
		-contours			输入轮廓点（x坐标从0开始），最少3个点,且不为封闭曲线(另：输入点数组的首尾点的横坐标不能相同)
		-splineType			样条曲线方式，0表示三次B样条曲线插值，1表示Catmull_Rom样条插值，2表示自然三次样条曲线插值，默认值0
		Output:
		-dstContour			输出样条轮廓线
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long GenSplineCurve(SciPointArray &contours, int splineType, SciPointArray* dstContour);

		/******************************************************************************************************************
		Function: PointTolineDistance
		Description: 点到线的距离
		Input:
			srcPoint             输入 点；
			lineStartPoint       输入 直线上第一个点；
			lineEndPoint         输入 直线上第二个点；
		 Output:  
			distance             输出 距离；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PointToLineDistance(SciPoint &srcPoint ,SciPoint &lineStartPoint,SciPoint &lineEndPoint,double *distance);

		/******************************************************************************************************************
		Function: LineToLineDistance
		Description: 计算线段到线段的距离
		Input:
			line1StartPoint     输入 第一条线段上第一个端点；
			line1EndPoint       输入 第一条线段上第二个端点；
			line2StartPoint     输入 第二条线段上第一个端点；
			line2EndPoint       输入 第二条线段上第二个端点；
			mode                输入 模式： 0:线段的最短距离，1：线段的最大距离，2：线段1中点到线段2的距离，3：线段2中点到线段1的距离，4:平行直线之间的距离。
		 Output:  
			distance            输出 距离；
			dstPoint1			线段1上的对应该距离的点
			dstPoint2			线段2上的对应该距离的点
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LineToLineDistance(SciPoint &line1StartPoint,
								SciPoint &line1EndPoint,
								SciPoint &line2StartPoint,
								SciPoint &line2EndPoint,
								int mode, 
								double *distance,
								SciPoint *dstPoint1,
								SciPoint *dstPoint2);

		/******************************************************************************************************************
		Function: PointToContourDistance
		Description: 计算点到轮廓的距离
		Input:
			srcContour         输入 轮廓；
			srcPoint           输入 点；
		Output:
			minPoint           输出 轮廓上最小距离对应点
			minDistance        输出 最小距离
			maxPoint           输出 轮廓上最大距离对应点
			maxDistance        输出 最大距离
		Return: 成功返回0，其他返回值见错误码
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long PointToContourDistance(SciContour &srcContour, SciPoint &srcPoint,  SciPoint *minPoint, double* minDistance, SciPoint *maxPoint, double* maxDistance);

		/******************************************************************************************************************
		Function: ContourToLineDistance
		Description: 计算轮廓到线的距离
		Input:
			srcContour        输入 轮廓；
			lineStartPoint    输入 直线上一个点；
			lineEndPoint      输入 直线上另一个点；
		Output:
			distances         轮廓上所有点到直线的距离数组
			minPoint          输出 轮廓上最小距离对应点
			minDistance       输出 最小距离
			maxPoint          输出 轮廓上最大距离对应点
			maxDistance       输出 最大距离
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long ContourToLineDistance(SciContour &srcContour, SciPoint &lineStartPoint, SciPoint &lineEndPoint, SciVarArray *distances, SciPoint *minPoint, double* minDistance, SciPoint *maxPoint, double* maxDistance);
		
		/******************************************************************************************************************
		Function: ContourToLineSegmentDistance
		Description: 计算轮廓到线段的距离
		Input:
		srcContour        输入 轮廓；
		lineStartPoint    输入 直线上一个点；
		lineEndPoint      输入 直线上另一个点；
		Output:
		distances         轮廓上所有点到直线的距离数组
		minPoint          输出 轮廓上最小距离对应点
		minDistance       输出 最小距离
		maxPoint          输出 轮廓上最大距离对应点
		maxDistance       输出 最大距离
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long ContourToLineSegmentDistance(SciContour &srcContour, SciPoint &lineStartPoint, SciPoint &lineEndPoint, SciVarArray *distances, SciPoint *minPoint, double* minDistance, SciPoint *maxPoint, double* maxDistance);

		/******************************************************************************************************************
		Function: ContourToContourDistance
		Description: 计算轮廓到轮廓的距离
		Input:
			srcContour1       输入 第一个轮廓；
			srcContour2       输入 第二个轮廓；
			type              输入 轮廓间距离方法。type为0，则计算第一条个轮廓上的点和第二条轮廓上的点的最大或最小距离
												 type为1，则计算第一条个轮廓上的点到第二条轮廓上的相邻点构成的线段的最大或最小距离（适用与两轮廓有着较强对应关系的情况下）
												 type为2，则计算第一条轮廓上的点及其相邻点构成的线段到第二条轮廓的距离（适用与两轮廓有着较强对应关系的情况下）
		Output:
			minPoint1         输出 最小距离对应的第一条轮廓上的点
			minPoint2         输出 最小距离对应的第二条轮廓上的点
			minDistance       输出 最小距离；
			maxPoint1         输出 最大距离对应的第一条轮廓上的点
			maxPoint2         输出 最大距离对应的第二条轮廓上的点
			maxDistance       输出 最大距离；

		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long ContourToContourDistance(SciContour &srcContour1, SciContour &srcContour2, int type, SciPoint *minPoint1, SciPoint *minPoint2, double* minDistance, SciPoint *maxPoint1, SciPoint *maxPoint2, double* maxDistance);
		
		/******************************************************************************************************************
		Function: RegionToRegionMinDistance
		Description: 求区域间最小距离
		Input:
		region1          输入区域1
		region2          输入区域2

		Output:
		minDistance      输出最小距离
		point1           输出区域1中的最小距离点
		point2           输出区域2中的最小距离点
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long RegionToRegionMinDistance(SciRegion &region1, SciRegion &region2, float *minDistance, SciPoint *point1, SciPoint *point2);

		/******************************************************************************************************************
		Function: PointArrayToPointArrayDistance
		Description: 计算在指定分组下的两个点数组中各组点的间距
		Input:
		Points1         输入的点数组1(点数组的长度至少为1，且大于等于GroupSize*GroupNum)
		Points2         输入的点数组2(点数组的长度至少为1，且大于等于GroupSize*GroupNum)
		GroupSize       点数组被分组后的组容量（至少为1）
		GroupNum        点数组被分为的组数（至少为1）
		type            计算方法类型（目前只有一种方法）
		Output:
		dstArray1        各个分组间的间距距离
		centerPoints1    包围点数组1各个分组的旋转矩形中心点集
		directions1      包围点数组1各个分组的旋转矩形的旋转角
		centerPoints2    包围点数组2各个分组的旋转矩形中心点集
		directions2      包围点数组2各个分组的旋转矩形的旋转角
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PointArrayToPointArrayDistance(SciPointArray &Points1, SciPointArray &Points2, double GroupSize, double GroupNum, int type, 
											SciVarArray *dstArray, SciPointArray *centerPoints1, SciVarArray *directions1,
											SciPointArray *centerPoints2, SciVarArray *directions2);

		/******************************************************************************************************************
		Function: ContourScaling
		Description: 计算轮廓按比例缩放后的轮廓
		Input:
		srcContour			输入轮廓；
		core				缩放中心；
		scalingRatio		缩放比例；
		Output:
		dstContour			输出轮廓；

		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long ContourScaling(SciContour &srcContour, SciPoint &core, double scalingRatio, SciContour *dstContour);

		/******************************************************************************************************************
		Function: SampleOvaLArc
		Description: 在椭圆圆弧上的采取样本点
		Input:
		center			椭圆中心
		fWidth			椭圆长轴
		fHeight			椭圆短轴
		fAngle			椭圆倾斜角度，范围[0,360]
		startAngle		圆弧起始角度, 范围[0,360]
		range			圆弧角度跨度, 范围[0,360]
		sampleNum		样本点个数, 不少于3个
		Output:
		dstPointArray	样本点数组
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long SampleOvalArc
			(
			SciPoint& center,
			float fWidth,
			float fHeight,
			float fAngle,
			float startAngle,
			float range,
			int sampleNum,
			SciPointArray *dstPointArray
			);

		/******************************************************************************************************************
		Function: SampleCircleArc
		Description: 在圆弧上的采取样本点
		Input:
		center			圆弧圆心
		radius          圆弧半径
		startAngle		圆弧起始角度, 范围[0,360]
		range			圆弧角度跨度, 范围[0,360]
		sampleNum		样本点个数, 不少于3个
		Output:
		dstPointArray	样本点数组
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long SampleCircleArc
			(
			SciPoint& center,
			float radius,
			float startAngle,
			float range,
			int sampleNum,
			SciPointArray *dstPointArray
			);

		/******************************************************************************************************************
		Function: LineCircleIntersection
		Description: 获取直线和圆的交点
		Input:
			srclinePoint1     	直线上的第一个点
			srclinePoint2     	直线上的第二个点
			center				圆心坐标
			radius				圆半径
		Output:	
			points				直线与圆的交点数组
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LineCircleIntersection(SciPoint &srclinePoint1, SciPoint &srclinePoint2, SciPoint &center, double radius, SciPointArray *points);

		/******************************************************************************************************************
		Function: IncludedAngle
		Description: 获取两个向量间的夹角或者两条直线间的夹角
		Input:
			line1StartPoint		第一条直线上的第一个点
			line1EndPoint		第一条直线上的第二个点
			line2StartPoint		第二条直线上的第一个点
			line2EndPoint		第二条直线上的第二个点
			mode				夹角模式，向量间的夹角[0, 180],或者是直线间的夹角[0, 90]      
		Output:
			angle				夹角
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long IncludedAngle(SciPoint &line1StartPoint, SciPoint &line1EndPoint,SciPoint &line2StartPoint,SciPoint &line2EndPoint, int mode, double *angle);

		/******************************************************************************************************************
		Function: CircleToCircleIntersection
		Description: 获取两个圆的交点
		Input:
			center1				第一个圆的圆心坐标
			radius1				第一个圆的半径
			center2				第二个圆的圆心坐标
			radius2				第二个圆的半径
		Output:
			points				圆与圆的交点数组
			area				圆和圆相交重叠部分的面积
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long CircleToCircleIntersection(SciPoint &center1, double radius1, SciPoint &center2, double radius2, SciPointArray *points, double *area);

		/******************************************************************************************************************
		Function: PointToCircleDistance
		Description: 获取点到圆的距离，并判断点和圆的位置关系
		Input:
		srcPoint				输入点
		center					输入圆的圆心
		radius					输入圆的半径
		Output:
		distance				输出点到圆的距离，若值为正，则点在圆外，若值为负，则在圆内
		dstPoint				输出圆上距离输入点最近的点
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long PointToCircleDistance(SciPoint &srcPoint, SciPoint &center, double radius, double *distance, SciPoint *dstPoint);

		/******************************************************************************************************************
		Function: PointToOvalDistance
		Description: 获取点到椭圆的距离，并判断点和圆的位置关系
		Input:
		srcPoint						输入点
		center							椭圆中心
		width							椭圆长轴
		height							椭圆短轴
		angle							椭圆倾斜角
		Output:
		distance				输出点到椭圆的距离，若值为正，则点在椭圆外，若值为负，则在椭圆内，值为0，则在椭圆上
		dstPoint				输出距离给定点最近的椭圆上的点
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long PointToOvalDistance(SciPoint &srcPoint, SciPoint &center, double width, double height, double angle, double *distance, SciPoint *dstPoint);

		/******************************************************************************************************************
		Function: TangentFromPointToCircle
		Description: 获取过圆外一点的圆的切线
		Input:
		srcPoint				输入圆外的点
		center					输入圆的圆心
		radius					输入圆的半径
		Output:
		tangentPoints			输出过该点的切线与圆的切点
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long TangentFromPointToCircle(SciPoint &srcPoint, SciPoint &center, double radius, SciPointArray *tangentPoints);
		
		/******************************************************************************************************************
		Function: PointToPolygonDistance
		Description: 获取点到凸多边形的距离
		Input:
		srcPoint				输入点
		polygon				多边形顶点数组
		Output:
		distance				输出点到多边形的距离
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PointToPolygonDistance(SciPoint &srcPoint, SciPointArray &polygon, double *distance);
		
		/******************************************************************************************************************
		Function: LineOvalIntersection
		Description: 获取直线和椭圆的交点
		Input:
		lineStartPoint				输入直线的第一个点
		lineEndPoint				输入直线的第二个点
		center							椭圆中心
		width							椭圆长轴
		height							椭圆短轴
		angle							椭圆倾斜角
		Output:
		dstPoints						输出直线和椭圆的交点
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LineOvalIntersection(SciPoint &lineStartPoint, SciPoint &lineEndPoint, SciPoint &center, double width, double height, double angle, SciPointArray *dstPoints);
		
		/******************************************************************************************************************
		Function: Roundness
		Description: 获取多边形的圆度
		Input:
		srcPoints					输入点（不小于10个）
		roundnessType				圆度类型，SCI_GEOMETRYMEASURE_ROUNDNESS_AREA_PARIMETER_RATIO 面积周长比
											SCI_GEOMETRYMEASURE_ROUNDNESS_FITTING_CIRCLE_ERROR 拟合圆误差
											SCI_GEOMETRYMEASURE_ROUNDNESS_AREA_FITTING_CIRCLE_RATIO 面积和拟合圆面积比
											SCI_GEOMETRYMEASURE_ROUNDNESS_AREA_APOGEE_RATIO 面积与距离重心最远点构成的圆面积比
		resultValue					圆度值，范围[0,1]，越接近1，则越接近正圆
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long Roundness(SciPointArray &srcPoints, int roundnessType, double *resultValue);

		/******************************************************************************************************************
		Function: Straightness
		Description: 获取点集的直线度
		Input:
		srcPoints					输入点（不小于10个）
		straightnessType		    直线度类型0 (直线度在 0~1 之间. 越接近1时分布趋于直线，越接近0时分布趋于圆形)
									直线度类型1 (两点法,计算得到的直线度为0~+∞，数值越小，点集的分布越趋于直线分布)
									//直线度类型2 (切比雪夫法计算直线度)

		resultValue					直线度
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long Straightness(SciPointArray &srcPoints, int straightnessType, double *resultValue);

		/******************************************************************************************************************
		Function: Rectangularity
		Description: 获取多边形的矩形度，计算多边形面积和最小外接矩形的面积比
		Input:
		srcPoints						输入多边形顶点数组
		resultValue					矩形度值，范围[0,1]，越接近1，则越接近矩形
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long Rectangularity(SciPointArray &srcPoints, double *resultValue);

		/******************************************************************************************************************
		Function: MinAreaRectangularity
		Description: 获取多边形的最小外接矩形
		Input:
		srcPoints						输入点数组
		Output:
		center							最小外接矩形中心
		width							最小外接矩形宽
		height							最小外接矩形高
		angle							最小外接矩形倾斜度
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long MinAreaRectangularity(SciPointArray &srcPoints, SciPoint *center, double *width, double *height, double *angle);

		/******************************************************************************************************************
		Function: ContourScaling
		Description: 轮廓缩放
		Input:
		srcContour             输入 轮廓；
		segStartPoint          输入 轮廓偏移量；
		Output:
		dstContour             输出 偏移后的轮廓；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long ContourScaling(SciContour &srcContour, double offset, SciContour *dstContour);

		/******************************************************************************************************************
		Function: PointToSegmentDistance
		Description: 点到线段的距离
		Input:
		srcPoint             输入 点；
		segStartPoint        输入 线段上第一个点；
		segEndPoint          输入 线段上第二个点；
		type                 输入 点到线段距离类型
								0:点到线段的最短距离
								1:点到线段的最大距离
								2:点到线段中点的距离
		Output:
		distance             输出 距离；
		dstPoint             线段上对应该距离的点
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long PointToSegmentDistance(SciPoint &srcPoint, SciPoint &segStartPoint, SciPoint &segEndPoint, int type, double *distance, SciPoint *dstPoint);

		/******************************************************************************************************************
		Function: PointsToLineDistance
		Description: 点数组到直线的距离
		Input:
		srcPoints             输入 点数组；
		lineStartPoint        输入 直线上第一个点；
		lineEndPoint          输入 直线上第二个点；
		Output:
		minDistPoint          输出 点数组中距离直线最近的点
		minDist               输出 点数组距离直线最近的距离
		maxDistPoint          输出 点数组中距离直线最远的点
		maxDist               输出 点数组距离直线最远的距离
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long PointsToLineDistance(SciPointArray &srcPoints, SciPoint &lineStartPoint, SciPoint &lineEndPoint, SciPoint *minDistPoint, double *minDist, SciPoint *maxDistPoint, double *maxDist);
		
		/******************************************************************************************************************
		Function: PointsToSegmentDistance
		Description: 点数组到线段的距离
		Input:
		srcPoints            输入 点数组；
		segStartPoint        输入 线段上第一个点；
		segEndPoint          输入 线段上第二个点；
		Output:
		minDistPoint          输出 点数组中距离线段最近的点
		minDist               输出 点数组距离线段最近的距离
		maxDistPoint          输出 点数组中距离线段最远的点
		maxDist               输出 点数组距离线段最远的距离
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long PointsToSegmentDistance(SciPointArray &srcPoints, SciPoint &segStartPoint, SciPoint &segEndPoint, SciPoint *minDistPoint, double *minDist, SciPoint *maxDistPoint, double *maxDist);
		
		/******************************************************************************************************************
		Function: PolygonToLineDistance
		Description: 多边形到直线的距离
		Input:
		srcPoints             输入 多边形顶点对应的点数组；
		lineStartPoint        输入 直线上第一个点；
		lineEndPoint          输入 直线上第二个点；
		Output:
		minDistPoint          输出 多边形中距离直线最近的点
		minDist               输出 多边形距离直线最近的距离
		maxDistPoint          输出 多边形中距离直线最远的点
		maxDist               输出 多边形距离直线最远的距离
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long PolygonToLineDistance(SciPointArray &srcPolygon, SciPoint &lineStartPoint, SciPoint &lineEndPoint, SciPoint *minDistPoint, double *minDist, SciPoint *maxDIstPoint, double *maxDist);
		
		/******************************************************************************************************************
		Function: PolygonToSegmentDistance
		Description: 多边形到线段的距离
		Input:
		srcPolygon             输入 多边形顶点对应的点数组；
		segStartPoint          输入 线段上第一个点；
		segEndPoint            输入 线段上第二个点；
		Output:
		minDistPoint          输出 多边形上距离线段最近的点
		minDist               输出 多边形上离线段最近的距离
		maxDistPoint          输出 多边形上距离线段最远的点
		maxDist               输出 多边形上离线段最远的距离
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long PolygonToSegmentDistance(SciPointArray &srcPolygon, SciPoint &segStartPoint, SciPoint &segEndPoint, SciPoint *minDistPoint, double *minDist, SciPoint *maxDIstPoint, double *maxDist);
		
		/******************************************************************************************************************
		Function: PointToCirclePosRelation
		Description: 点和圆的位置关系
		Input:
		srcPoint             输入 点；
		center               输入 圆心
		radius               输入 圆半径
		Output:
		posRelation          输出 位置关系
								  0：圆上
								  -1：圆内
								  1：圆外
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PointToCirclePosRelation(SciPoint &srcPoint, SciPoint &center, double radius, int *posRelation);
		
		/******************************************************************************************************************
		Function: PointToOvalPosRelation
		Description: 点和椭圆的位置关系
		Input:
		srcPoint            输入 点；
		center              输入 椭圆圆心
		width               输入 椭圆长轴
		height              输入 椭圆短轴
		angle               输入 椭圆倾斜角
		Output:
		posRelation         输出 位置关系

		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PointToOvalPosRelation(SciPoint &srcPoint, SciPoint &center, double width, double height, double angle, int *posRelation);
		
		/******************************************************************************************************************
		Function: PointToPolygonPosRelation
		Description: 点和多边形的位置关系
		Input:
		srcPoints            输入 点；
		polygon             输入 多边形顶点数组
		Output:
		posRelation         输出 位置关系

		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long PointToPolygonPosRelation(SciPoint &srcPoint, SciPointArray &polygon, int *posRelation);
		
		/******************************************************************************************************************
		Function: SegmentToLineDistance
		Description: 线段到直线的距离
		Input:
		segStartPoint         输入 线段上的第一个端点
		segEndPoint           输入 线段上的第二个端点
		lineStartPoint        输入 直线上第一个点；
		lineEndPoint          输入 直线上第二个点；
		type                  距离类型：0 最短距离， 1 最大距离
		Output:
		dstPoint              输出 对应最短或最大距离的线段上的点
		distance              输出 对应的距离
		Return: 成功返回0，其他返回值见错误码；
		Others: 缺省输出，请传入NULL指针
		******************************************************************************************************************/
		long SegmentToLineDistance(SciPoint &segStartPoint, SciPoint &segEndPoint, SciPoint &lineStartPoint, SciPoint &lineEndPoint, int type, SciPoint *dstPoint, double *distance);
		
		/******************************************************************************************************************
		函数：ParallerLine
		功能：过一点，计算与给定直线平行的直线上的另一个点
		参数：
		srcPoint          :输入直线外一点；
		lineStartPoint   : 输入直线第一个点；
		lineEndPoint     : 输入直线第二个点；
		output:
		dstPoint:          输出过该点与直线平行的直线上的另一个点
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long ParallerLine(SciPoint &srcPoint, SciPoint &lineStartPoint, SciPoint &lineEndPoint, SciPoint *dstPoint);

		//新增函数
		/******************************************************************************************************************
		函数：LineRectangularIntersection
		功能：计算直线和矩形交点
		参数：
		lineStartPoint   : 输入直线第一个点；
		lineEndPoint     : 输入直线第二个点；
		center           ：矩形中心
		width            ：矩形长
		height           ：矩形宽
		angle            ：矩形旋转角度
		output:
		dstPoints:        ：直线与矩形交点数组，若数组长度为0，则说明没有交点
		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long LineRectangularIntersection(SciPoint &lineStartPoint, SciPoint &lineEndPoint, SciPoint &center, double width, double height, double angle, SciPointArray *dstPoints);
	
		/******************************************************************************************************************
		函数：LineContourIntersection
		功能：计算直线和轮廓的交点
		参数：
		linePoint1     : 输入直线第一个点；
		linePoint2     : 输入直线第二个点；
		srcContour     : 输入轮廓；
		output:
		dstPoints       ：直线与轮廓交点数组，若数组长度为0，则说明没有交点
		返回值          ：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long LineContourIntersection(SciPoint &linePoint1, SciPoint &linePoint2, SciContour &srcContour, SciPointArray *dstPoints);
	
		/******************************************************************************************************************
		函数：ContourToCircleDistance
		功能：计算轮廓到圆的距离
		参数：
		srcContour   : 输入轮廓；
		center     : 输入圆心坐标；
		radius     ：输入圆半径
	
		output：
		minDistPoint1 ：对应最小距离的轮廓上的点
		minDistPoint2 ：对应最小距离的圆上的点
		minDist       ：最小距离
		maxDistPoint1 ：对应最大距离的轮廓上的点
		maxDistPoint2 ：对应最大距离的圆上的点
		maxDist       ：最大距离
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long ContourToCircleDistance(SciContour &srcContour, SciPoint &center, double radius, SciPoint *minDistPoint1, SciPoint *minDistPoint2, double *minDist, SciPoint *maxDistPoint1, SciPoint *maxDistPoint2, double *maxDist);
		
		/******************************************************************************************************************
		函数：LineSegmentOvalIntersection
		功能：线段和椭圆交点
		参数：
		lineStartPoint   : 线段起点
		lineEndPoint     : 线段终点；
		center           : 输入椭圆圆心坐标；
		width            ：输入椭圆长轴长度
		height           ：输入椭圆短轴长度
		angle            ：输入椭圆角度
		output：
		dstPoints        ：输出交点数组，若数组长度为0，则说明没有相交
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long LineSegmentOvalIntersection(SciPoint &lineStartPoint, SciPoint &lineEndPoint, SciPoint &center, double width, double height, double angle, SciPointArray *dstPoints);
		
		/******************************************************************************************************************
		函数：LineSegmentCircleIntersection
		功能：线段和圆交点
		参数：
		lineStartPoint   : 线段起点
		lineEndPoint     : 线段终点；
		center           : 输入圆心坐标；
		radius           ：输入圆半径
		output：
		dstPoints        ：输出交点数组，若数组长度为0，则说明没有相交
		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long LineSegmentCircleIntersection(SciPoint &lineStartPoint, SciPoint &lineEndPoint, SciPoint &center, double radius, SciPointArray *dstPoints);
		
		/******************************************************************************************************************
		函数：ContourToOvalDistance
		功能：计算轮廓到椭圆的距离
		参数：
		srcContour   : 输入轮廓；
		center     : 输入椭圆圆心坐标；
		width     ：输入椭圆长轴长度
		height    ：输入椭圆短轴长度
		angle     ：输入椭圆角度

		output：
		minDistPoint1 ：对应最小距离的轮廓上的点
		minDistPoint2 ：对应最小距离的椭圆上的点
		minDist       ：最小距离
		maxDistPoint1 ：对应最大距离的轮廓上的点
		maxDistPoint2 ：对应最大距离的椭圆上的点
		maxDist       ：最大距离

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long ContourToOvalDistance(SciContour &srcContour, SciPoint &center, double width, double height, double angle, SciPoint *minDistPoint1, SciPoint *minDistPoint2, double *minDist, SciPoint *maxDistPoint1, SciPoint *maxDistPoint2, double *maxDist);
		
		/******************************************************************************************************************
		函数：OvalRectangularIntersection
		功能：椭圆和矩形交点和相交面积
		参数：
		center_o ：输入椭圆圆心
		width_o : 输入椭圆长轴长度
		height_o ：输入椭圆短轴长度
		angle_o ： 输入椭圆角度
		center_r ：输入矩形中心
		width_r ： 输入矩形长
		height_r ： 输入矩形宽
		angle_r ： 输入矩形角度
		output：
		dstPoints ：输出交点数组，若数组长度为0，则说明没有相交
		area : 相交面积
		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long OvalRectangularIntersection(SciPoint &center_o, double width_o, double height_o, double angle_o, SciPoint &center_r, double width_r, double height_r, double angle_r, SciPointArray *dstPoints, double *area);
		
		/******************************************************************************************************************
		函数：CircleRectangularIntersection
		功能：圆和矩形交点和相交面积
		参数：
		center_c ：输入圆心
		radius ： 输入圆半径
		center_r ：输入矩形中心
		width_r ： 输入矩形长
		height_r ： 输入矩形宽
		angle_r ： 输入矩形角度，且角度范围[0~360]
		output：
		dstPoints ：输出交点数组，若数组长度为0，则说明没有相交
		area : 相交面积
		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long CircleRectangularIntersection(SciPoint &center_c, double radius, SciPoint &center_r, double width_r, double height_r, double angle_r, SciPointArray *dstPoints, double *area);
		
		/******************************************************************************************************************
		函数：PolygonCircleIntersection
		功能：多边形和圆交点以及相交面积
		参数：
		srcPolygon ： 输入多边形
		center ：输入圆心
		radius ： 输入圆半径

		output：
		dstPoints ：输出交点数组，若数组长度为0，则说明没有相交
		area : 相交面积
		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long PolygonCircleIntersection(SciPointArray &srcPolygon, SciPoint &center, double radius, SciPointArray *dstPoints, double *area);
		
		/******************************************************************************************************************
		函数：PolygonOvalIntersection
		功能：多边形和椭圆交点和相交面积
		参数：
		srcPolygon : 输入多边形
		center ：输入椭圆圆心
		width : 输入椭圆长轴长度
		height ：输入椭圆短轴长度
		angle ： 输入椭圆角度

		output：
		dstPoints ：输出交点数组，若数组长度为0，则说明没有相交
		area : 相交面积
		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long PolygonOvalIntersection(SciPointArray &srcPolygon, SciPoint &center, double width, double height, double angle, SciPointArray *dstPoints, double *area);

		//20200411新增函数
		/******************************************************************************************************************
		函数：PointToRectangularPos
		功能：点和矩形的位置关系
		参数：
		srcPoint : 输入点
		center ：输入矩形中心
		width : 输入矩形长
		height ：输入矩形宽
		angle ： 输入矩形角度

		output：
		pos ：输出关系，若为0，则在矩形上，若为1，则在矩形外，若为-1，则在矩形内
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointToRectangularPos(SciPoint &srcPoint, SciPoint &center, double width, double height, double angle, int *pos);
		
		/******************************************************************************************************************
		函数：ContourToRectangularDistance
		功能：计算轮廓到矩形的距离
		参数：
		srcContour   : 输入轮廓；
		center     : 输入矩形中心坐标；
		width     ：输入矩形长轴长度
		height    ：输入矩形短轴长度
		angle     ：矩形旋转角度

		output：
		minPoint1 ：对应最小距离的轮廓上的点
		minPoint2 ：对应最小距离的矩形上的点
		minDist       ：最小距离
		maxPoint1 ：对应最大距离的轮廓上的点
		maxPoint2 ：对应最大距离的矩形上的点
		maxDist       ：最大距离

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long ContourToRectangularDistance(SciContour &srcContour, SciPoint &center, double width, double height, double angle, SciPoint *minPoint1, SciPoint *minPoint2, double *minDist, SciPoint *maxPoint1, SciPoint *maxPoint2, double *maxDist);
		
		/******************************************************************************************************************
		函数：RectAngularPolygonIntersection
		功能：计算矩形和多边形的交点和相交面积
		参数：

		center     : 输入矩形中心坐标；
		width     ：输入矩形长轴长度
		height    ：输入矩形短轴长度
		angle     ：矩形旋转角度
		srcPolygon：输入多边形
		output：
		dstPoints ：输出交点数组，若数组长度为0，则说明没有相交
		area : 相交面积

		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long RectAngularPolygonIntersection(SciPoint &center, double width, double height, double angle, SciPointArray &srcPolygon, SciPointArray *dstPoints, double *area);
		
		/******************************************************************************************************************
		函数：PolygonsIntersection
		功能：计算多边形和多边形的交点和相交面积
		参数：
		srcPolygon1：输入多边形1
		srcPolygon2：输入多边形2
		output：
		dstPoints ：输出交点数组，若数组长度为0，则说明没有相交
		area : 相交面积

		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long PolygonsIntersection(SciPointArray &srcPolygon1, SciPointArray &srcPolygon2, SciPointArray *dstPoints, double *area);	
		
		/******************************************************************************************************************
		函数：OvalsIntersection
		功能：计算椭圆和椭圆的交点和相交面积
		参数：

		center1 ：输入椭圆1圆心
		width1 : 输入椭圆1长轴长度
		height1 ：输入椭圆1短轴长度
		angle1 ： 输入椭圆1角度
		center2 ：输入椭圆2圆心
		width2 : 输入椭圆2长轴长度
		height2 ：输入椭圆2短轴长度
		angle2 ： 输入椭圆2角度
		output：
		dstPoints ：输出交点数组，若数组长度为0，则说明没有相交
		area : 相交面积

		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long OvalsIntersection(SciPoint &center1, double width1, double height1, double angle1, SciPoint &center2, double width2, double height2, double angle2, SciPointArray *dstPoints, double *area);
		
		/******************************************************************************************************************
		函数：CircleOvalIntersection
		功能：计算圆和椭圆的交点和相交面积
		参数：

		center_c ：输入圆心
		radius ：输入圆半径
		center_r ：输入椭圆圆心
		width_r : 输入椭圆长轴长度
		height_r ：输入椭圆短轴长度
		angle_r ： 输入椭圆角度
		output：
		dstPoints ：输出交点数组，若数组长度为0，则说明没有相交
		area : 相交面积

		返回值：正确返回0，错误返回其他值；
		//oo
		******************************************************************************************************************/
		long CircleOvalIntersection(SciPoint &center_c, double radius, SciPoint &center_r, double width_r, double height_r, double angle_r, SciPointArray *dstPoints, double *area);
		
		/******************************************************************************************************************
		函数：PointArrayToPointDistance
		功能：计算点数组到点的最大最小距离
		参数：
		srcArray ： 输入点数组
		srcPoint ： 输入点
	
		output：
		minPoint ： 输出最小距离对应的点数组上的点
		minDist：输出最小距离
		maxPoint ： 输出最大距离对应的点数组上的点
		maxDist：输出最大距离
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArrayToPointDistance(SciPointArray &srcArray, SciPoint &srcPoint, SciPoint *minPoint, double *minDist, SciPoint *maxPoint, double *maxDist);
		
		/******************************************************************************************************************
		函数：PointArrayToCircleDistance
		功能：计算点数组到圆的最大最小距离
		参数：
		srcArray   : 输入点数组  ；
		center     : 输入圆心坐标；
		radius     ：输入圆半径

		output：
		minPoint1 ：对应最小距离的点数组中的点
		minPoint2 ：对应最小距离的圆上的点
		minDist   ：最小距离
		maxPoint1 ：对应最大距离的点数组上的点
		maxPoint2 ：对应最大距离的圆上的点
		maxDist   ：最大距离

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArrayToCircleDistance(SciPointArray &srcArray, SciPoint &center, double radius, SciPoint *minPoint1, SciPoint *minPoint2, double *minDist, SciPoint *maxPoint1, SciPoint *maxPoint2, double *maxDist);
		
		/******************************************************************************************************************
		函数：PointArrayToOvalDistance
		功能：计算点数组到椭圆的最大最小距离
		参数：
		srcArray   : 输入点数组；
		center     : 输入椭圆圆心坐标；
		width     ：输入椭圆长轴长度
		height    ：输入椭圆短轴长度
		angle     : 输入椭圆倾斜角

		output：
		minDistPoint1 ：对应最小距离的点数组上的点
		minDistPoint2 ：对应最小距离的椭圆上的点
		minDist       ：最小距离
		maxDistPoint1 ：对应最大距离的点数组上的点
		maxDistPoint2 ：对应最大距离的椭圆上的点
		maxDist       ：最大距离

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArrayToOvalDistance(SciPointArray &srcArray, SciPoint &center, double width, double height, double angle, SciPoint *minDistPoint1, SciPoint *minDistPoint2, double *minDist, SciPoint *maxDistPoint1, SciPoint *maxDistPoint2, double *maxDist);
		
		/******************************************************************************************************************
		函数：PointArrayToRectAngularDistance
		功能：计算点数组到矩形的最大最小距离
		参数：
		srcArray   : 输入点数组；
		center     : 输入矩形中心坐标；
		width     ：输入矩形长轴长度
		height    ：输入矩形短轴长度
		angle     ：矩形旋转角度

		output：
		minDistPoint1 ：对应最小距离的点数组上的点
		minDistPoint2 ：对应最小距离的矩形上的点
		minDist       ：最小距离
		maxDistPoint1 ：对应最大距离的点数组上的点
		maxDistPoint2 ：对应最大距离的矩形上的点
		maxDist       ：最大距离

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArrayToRectAngularDistance(SciPointArray &srcArray, SciPoint &center, double width, double height, double angle, SciPoint *minPoint1, SciPoint *minPoint2, double *minDist, SciPoint *maxPoint1, SciPoint *maxPoint2, double *maxDist);
		
		/******************************************************************************************************************
		函数：PointArrayToContourDistance
		功能：计算点数组到轮廓的最大最小距离
		参数：
		srcArray   : 输入点数组；
		srcContour   ：输入轮廓

		output：
		minDistPoint1 ：对应最小距离的点数组上的点
		minDistPoint2 ：对应最小距离的轮廓上的点
		minDist       ：最小距离
		maxDistPoint1 ：对应最大距离的点数组上的点
		maxDistPoint2 ：对应最大距离的轮廓上的点
		maxDist       ：最大距离

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArrayToContourDistance(SciPointArray &srcArray, SciContour &srcContour, SciPoint *minPoint1, SciPoint *minPoint2, double *minDist, SciPoint *maxPoint1, SciPoint *maxPoint2, double *maxDist);
		
		/******************************************************************************************************************
		函数：PointArraySelectedByCircle
		功能：使用圆截取点数组
		参数：
		srcArray   : 输入点数组；
		center   ：输入圆心
		radius   : 输入半径
	

		output：
		dstArray ：输出点数组

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArraySelectedByCircle(SciPointArray &srcArray, SciPoint &center, double radius, SciPointArray *dstArray);
		
		/******************************************************************************************************************
		函数：PointArraySelectedByOval
		功能：使用椭圆截取点数组
		参数：
		srcArray   : 输入点数组；
		center   ：输入椭圆圆心
		width   : 输入椭圆长轴
		height  : 输入椭圆短轴
		angle   ：输入倾斜角度

		output：
		dstArray ：输出点数组

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArraySelectedByOval(SciPointArray &srcArray, SciPoint &center, double width, double height, double angle, SciPointArray *dstArray);
		
		/******************************************************************************************************************
		函数：PointArraySelectedByRectangular
		功能：使用矩形截取点数组
		参数：
		srcArray   : 输入点数组；
		center   ：输入矩形中心
		width   : 输入矩形长
		height  : 输入矩形宽
		angle   ：输入倾斜角度

		output：
		dstArray ：输出点数组

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArraySelectedByRectangular(SciPointArray &srcArray, SciPoint &center, double width, double height, double angle, SciPointArray *dstArray);
		
		/******************************************************************************************************************
		函数：PointArraySelectedByPolygon
		功能：使用多边形截取点数组
		参数：
		srcArray   : 输入点数组；
		srcPolygon : 输入多边形

		output：
		dstArray ：输出点数组

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArraySelectedByPolygon(SciPointArray &srcArray, SciPointArray &polygon, SciPointArray *dstArray);
		
		/******************************************************************************************************************
		函数：PointArraySelectedByContours
		功能：使用封闭轮廓截取点数组
		参数：
		srcArray   : 输入点数组；
		srcContour : 输入轮廓

		output：
		dstArray ：输出点数组

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long PointArraySelectedByContours(SciPointArray &srcArray, SciContour &srcContour, SciPointArray *dstArray);
		
		/******************************************************************************************************************
		函数：ContourSelectedByCircle
		功能：使用圆截取轮廓
		参数：
		srcContour   : 输入轮廓；
		center   ：输入圆心
		radius   : 输入半径


		output：
		dstContour ：输出轮廓

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long ContourSelectedByCircle(SciContour &srcContour, SciPoint &center, double radius, SciContour *dstContour);
		
		/******************************************************************************************************************
		函数：ContourSelectedByOval
		功能：使用椭圆截取轮廓
		参数：
		srcContour   : 输入轮廓；
		center   ：输入椭圆圆心
		width   : 输入椭圆长轴
		height  : 输入椭圆短轴
		angle   ：输入倾斜角度

		output：
		dstContour ：输出轮廓

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long ContourSelectedByOval(SciContour &srcContour, SciPoint &center, double width, double height, double angle, SciContour *dstContour);
		
		/******************************************************************************************************************
		函数：ContourSelectedByRectangular
		功能：使用矩形截取轮廓
		参数：
		srcContour   : 输入轮廓；
		center   ：输入矩形中心
		width   : 输入矩形长
		height  : 输入矩形宽
		angle   ：输入倾斜角度

		output：
		dstContour ：输出轮廓

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long ContourSelectedByRectangular(SciContour &srcContour, SciPoint &center, double width, double height, double angle, SciContour *dstContour);
		
		/******************************************************************************************************************
		函数：ContourSelectedByPolygon
		功能：使用多边形截取轮廓
		参数：
		srcContour   : 输入轮廓；
		srcPolygon ：输入多边形

		output：
		dstContour ：输出轮廓

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long ContourSelectedByPolygon(SciContour &srcContour, SciPointArray &srcPolygon, SciContour *dstContour);
		
		/******************************************************************************************************************
		函数：ContourSelectedByContour
		功能：使用轮廓2截取轮廓1
		参数：
		srcContour1   : 输入轮廓1；
		srcContour2   ：输入轮廓2

		output：
		dstContour ：输出轮廓

		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long ContourSelectedByContour(SciContour &srcContour1, SciContour &srcContour2, SciContour *dstContour);
	
		/******************************************************************************************************************
		函数：LineSegmentToCircleDistance
		功能：线段到圆的最大最小距离
		参数：
		srcPoint1   : 输入线段的第一个点
		srcPoint2   ：输入线段的第二个点
		center      : 圆心
		radius      ：圆半径

		output：
		minDist     ：最小距离
		minPoint1   : 最小距离对应线段上的点
		minPoint2   : 最小距离对应圆上的点
		maxDist     ：最大距离
		maxPoint1   : 最大距离对应线段上的点
		maxPoint2   : 最大距离对应圆上的点
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long LineSegmentToCircleDistance(SciPoint &srcPoint1, SciPoint &srcPoint2, SciPoint &center, double radius, double *minDist, SciPoint *minPoint1, SciPoint *minPoint2, double *maxDist, SciPoint *maxPoint1, SciPoint *maxPoint2);
		
		/******************************************************************************************************************
		函数：LineSegmentToOvalDistance
		功能：线段到椭圆的最大最小距离
		参数：
		srcPoint1   : 输入线段的第一个点
		srcPoint2   ：输入线段的第二个点
		center      : 椭圆圆心
		width       ：椭圆长轴
		height      ：椭圆短轴
		angle       ：椭圆倾斜角度

		output：
		minDist     ：最小距离
		minPoint1   : 最小距离对应线段上的点
		minPoint2   : 最小距离对应圆上的点
		maxDist     ：最大距离
		maxPoint1   : 最大距离对应线段上的点
		maxPoint2   : 最大距离对应圆上的点
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long LineSegmentToOvalDistance(SciPoint &srcPoint1, SciPoint &srcPoint2, SciPoint &center, double width, double height, double angle, double *minDist, SciPoint*minPoint1, SciPoint *minPoint2, double *maxDist, SciPoint *maxPoint1, SciPoint *maxPoint2);

		/******************************************************************************************************************
		函数：FindDefectRegion
		功能：查找轮廓缺陷区域
		参数：
		contour     : 输入轮廓,点数组的最小长度为4
		maxDist     ：最大拟合距离，取值范围(0，INF)，默认值1
		maxVertexNum: 最大多边形节点数，取值范围[0, INF)，否则取值为0，默认值4
		defectDist  : 缺陷剔除距离，取值范围(0, INF)，默认值1
		defectNum   ：剔除区间最小点数，取值范围[1, INF)，默认值1
		output：

		defectRegion：输出缺陷轮廓
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long FindDefectRegion(SciContour &contour, double maxDist, int maxVertexNum, double defectDist, int defectNum, SciContourArray *defectRegion);
		
		/******************************************************************************************************************
		函数：FindPolygon
		功能：拟合多边形（折线）
		参数：
		srcPoints   :输点数组，最小长度为2
		maxDist     ：最大拟合距离，取值范围(0，INF)，默认值100
		maxVertex   : 最大多边形节点数，取值范围[0, INF)，否则取值为0，默认值4
		isClosed    ：是否封闭，默认值true
		output：
		dstPolygon：输出多边形（折线）
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long FindPolygon(SciPointArray &srcPoints, double maxDist, int maxVertexNum, bool isClosed, SciPointArray *dstPolygon);

		/******************************************************************************************************************
		函数：RegionApproxPolygon
		功能：区域的近似多边形
		参数：
		Region		: 输入区域
		maxDist     ：近似精度的参数，这是原始曲线与其近似值之间的最大距离。

		output：
		dstPolygon  ：输出区域的近似多边形
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long RegionApproxPolygon(SciRegion &Region, double maxDist, SciPointArray *dstPolygon);


		private:
		SciROI     m_currentROI; 	    //当前区域
		SciPointArray m_pointA ;		//点序列
    
	};

}