#pragma once
#include "SciData.h"

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

enum SciContourMomentsType
{
	SCI_CONTOUR_MOMENTS_SPATIAL = 0,			//空间距
	SCI_CONTOUR_MOMENTS_CENTRAL,				//中心距
	SCI_CONTOUR_MOMENTS_NORMALIZEDCENTRAL,      //归一化中心距
	SCI_CONTOUR_MOMENTS_HU						//Hu矩
};

enum SciContourMaxPointType
{
	SCI_CONTOUR_MAXPOINT_HIGHTEST = 0,                //最高点
	SCI_CONTOUR_MAXPOINT_LOWEST,					  //最低点
	SCI_CONTOUR_MAXPOINT_LEFTMOST,					  //最左点
	SCI_CONTOUR_MAXPOINT_RIGHTMOST					  //最右点
};

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciContourFeature
	{
	public:
		SciContourFeature();
		~SciContourFeature();

		/**********************************************************************************************
		Function: GetContourCenter
		Description: 获取轮廓的中心
		Input:
		contours            输入的轮廓数组
		Output:
		center				输出的轮廓中心点
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourCenter(SciContour &contours, SciPoint *center);

		/**********************************************************************************************
		Function: GetContourArea
		Description: 获取轮廓的面积
		Input:
		contours            输入的轮廓数组
		Output:
		area				输出的轮廓面积
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourArea(SciContour &contours,double *area);

		/**********************************************************************************************
		Function: GetContourPerimeter
		Description: 获取轮廓的周长
		Input:
		contours            输入的轮廓
		Output:
		perimeter			输出的轮廓周长
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourPerimeter(SciContour  &contours, double *perimeter);

		/**********************************************************************************************
		Function: GetBoundRect
		Description: 轮廓的外接正矩形
		Input:
		contour            输入的轮廓
		Output:
		topLeftPoint	   轮廓外接正矩形的左上点
		bottomRightPoint   轮廓外接正矩形的右下点
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetBoundRect(SciContour &contour, SciPoint *topLeftPoint, SciPoint *bottomRightPoint);

		/**********************************************************************************************
		Function: GetSmallestRectangle
		Description: 轮廓的外界斜矩形
		Input:
		contour            输入的轮廓
		Output:
		centerPoint		   轮廓外接斜矩形的中心
		width			   轮廓外接斜矩形的宽度
		height			   轮廓外接斜矩形的高度
		angle			   轮廓外接斜矩形的角度(角度范围为(-90,90))
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetSmallestRect(SciContour &contour, SciPoint *centerPoint, double *width, double *height, double *angle);

		/**********************************************************************************************
		Function: GetBoundCircle
		Description: 轮廓的外接圆
		Input:
		contour            输入的轮廓
		Output:
		center				轮廓外接圆的圆心
		radius				轮廓外接圆的半径
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetBoundCircle(SciContour &contour, SciPoint *center, double *radius);

		/**********************************************************************************************
		Function: GetBiggestInnerCircle
		Description: 轮廓的最大内接圆
		Input:
		contour            输入的轮廓
		Output:
		center				轮廓最大内接圆的圆心
		radius				轮廓最大内接圆的半径
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetBiggestInnerCircle(SciContour &contour, SciPoint *center, double *radius);

		/**********************************************************************************************
		Function: GetPolygonsContour
		Description: 轮廓的多段线逼近
		Input:
		contour            输入的轮廓
		epsilon			   逼近精度 [0,100000]
		Output:
		polyContours		逼近多段线轮廓
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetPolygonsContour(SciContour &contour, double epsilon, SciContour *polyContours);

		/**********************************************************************************************
		Function: GetContourMoments
		Description: 矩
		Input:
		contour            输入的轮廓
		type			   轮廓矩的类型：范围[0,3],0表示空间矩，1表示中心矩，2表示归一化中心矩，3表示Hu矩；
		Output:
		moment			   轮廓矩
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourMoments(SciContour &contour, int type, SciVarArray *moment);

		/**********************************************************************************************
		Function: GetGravityAndOrientation
		Description: 获取轮廓点的重心和方向
		Input:
		contour            输入的轮廓
		Output:
		gravity			   重心
		orientation        方向(范围为[-90,90])
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetGravityAndOrientation(SciContour &contour, SciPoint *gravity, double *orientation);

		/**********************************************************************************************
		Function: GetconvexHull 
		Description: 轮廓的凸包
		Input:
		contour            输入的轮廓
		Output:
		hull               轮廓的凸包
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetconvexHull(SciContour &contour, SciContour *hull);

		/**********************************************************************************************
		Function: GetContourCircularity
		Description: 获得轮廓圆度
		Input:
		contour				输入的轮廓
		Output:
		circularity			输出的轮廓圆度
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourCircularity(SciContour &contour, double *circularity);

		/**********************************************************************************************
		Function: GetContourRectangularity
		Description: 获得轮廓矩形度:
		Input:
		contour				输入的轮廓
		Output:
		rectangularity		输出的轮廓矩形度
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourRectangularity(SciContour &contour, double *rectangularity);

		/**********************************************************************************************
		Function: GetContourSolidit
		Description: 获取轮廓的密实度
		Input:
		contour             输入的轮廓
		Output:
		solidity			密实度
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourSolidity(SciContour &contour, double *solidity);

		/**********************************************************************************************
		Function: GetContourElongation
		Description: 获取轮廓的伸长率
		Input:
		contour             输入的轮廓
		Output:
		elongation			伸长率
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourElongation(SciContour &contour, double *elongation);

		/**********************************************************************************************
		Function: GetMaxPoints
		Description: 得到轮廓的最值点
		Input:
		contours            输入的轮廓数组
		type			    最值点的类型，范围：[0,3]，0表示最高点，1表示最低点，2表示最左，3表示最右点
		Output:
		maxPoint		    轮廓的最值点
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetMaxPoints(SciContour &contour, int  type, SciPoint *maxPoint);

		/**********************************************************************************************
		Function: GetContourDiameter
		Description: 获取轮廓的直径
		Input:
		contour             输入的轮廓
		Output:
		firstPoint			轮廓点最远距离的第一个点
		lastPoint			轮廓点最远距离的第二个点
		diameter			直径(轮廓点的最远距离)
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourDiameter(SciContour &contour, SciPoint *firstPoint, SciPoint *lastPoint, double *diameter);

		/**********************************************************************************************
		Function: GetContourEquivalentDiameter
		Description: 获取轮廓的等效直径
		Input:
		contour             输入的轮廓
		Output:
		equivalentDiameter  等效直径
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourEquivalentDiameter(SciContour &contour, double *equivalentDiameter);

		/**********************************************************************************************
		Function: GetDistanceOfGravityAndCenter
		Description: 获取轮廓的中重距离
		Input:
		contour             输入的轮廓
		Output:
		distance		    中重距离
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetDistanceOfGravityAndCenter(SciContour &contour, double *distance);

		/**********************************************************************************************
		Function: GetContourAspectRatio
		Description: 获取轮廓的长宽比
		Input:
		contour             输入的轮廓
		Output:
		aspect		        长宽比[0,1]
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourAspectRatio(SciContour &contour, double *aspect);

		/**********************************************************************************************
		Function: GetContourCompactness
		Description: 获取轮廓的紧凑度
		Input:
		contour         输入的轮廓
		Output:
		compactness		紧凑度
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourCompactness(SciContour &contour, double *compactness);

		/**********************************************************************************************
		Function: GetContourAttribute
		Description: 获取轮廓的全局特征
		Input:
		contour         输入的轮廓
		Output:
		compactness		输出的轮廓全局特征值，0：圆弧，1：线段
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetContourAttribute(SciContour &contours, int *attribute);
	};
}