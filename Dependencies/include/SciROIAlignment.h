// SciROIAlignment.h : SciROIAlignment DLL 的主头文件
//

#pragma once

//#ifndef __AFXWIN_H__
//	#error "在包含此文件之前包含“stdafx.h”以生成 PCH 文件"
//#endif
//#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif
#include "resource.h"		// 主符号
#include "SciData.h"
#include "Sci3DData.h"
//enum SciFlipAxisType
//{
//	SCI_FILP_AXIS_X,
//	SCI_FILP_AXIS_Y,
//	SCI_FILP_AXIS_Z,
//	SCI_FILP_AXIS_XY,
//	SCI_FILP_AXIS_XZ,
//	SCI_FILP_AXIS_YZ,
//	SCI_FILP_AXIS_XYZ,
//};

// CSciROIAlignmentApp
// 有关此类实现的信息，请参阅 SciROIAlignment.cpp
//

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciROIAlignment
	{
	public:
		SciROIAlignment();
		~SciROIAlignment();
		//virtual ~SciROIAlignment();

	public:
		/******************************************************************************************************************
		Function：GenAlignMatrix
		Desciption：ROI补正矩阵计算
		Input：
		point1       输入第一次匹配点
		angle1       输入第一次匹配的角度
		point2       输入第二次匹配点
		angle2       输入第二次匹配的角度
		Output:
		alignMatrix     输出转换矩阵
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long GenAlignMatrix(SciPoint &point1, float angle1, SciPoint &point2, float angle2, SciMatrix *alignMatrix);

		/******************************************************************************************************************
		Function：GenPointsAlignMatrix
		Desciption：点数组补正矩阵计算
		Input：
		PointArray1     输入点数组PointArray1
		PointArray2     输入点数组PointArray2
		Output:
		SciMatrix       输出补正矩阵
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long GenPointsAlignMatrix(SciPointArray &PointArray1, SciPointArray &PointArray2, SciMatrix *alignMatrix);

		/******************************************************************************************************************
		Function：FlipAxis
		Desciption：翻转当前坐标系
		Input：
		srcAlignMatrix		输入校正矩阵(一，输入为3*3矩阵时，flipType仅支持0、1、3。二，输入为4*4矩阵时，flipType支持0-6)
		flipType			翻转类型
		0：翻转x轴
		1：翻转y轴
		2：翻转z轴
		3：翻转x轴和y轴
		4：翻转x轴和z轴
		5：翻转y轴和z轴
		6：翻转x、y、z轴。
		Output:
		dstAlignMatrix		输出转换后的校正矩阵
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long FlipAxis(SciMatrix &srcAlignMatrix, int flipType, SciMatrix *dstAlignMatrix);

		/******************************************************************************************************************
		Function：GenInvertAlignMatrix
		Desciption：计算ROI补正矩阵的逆矩阵
		Input：
		alignMatrix         补正矩阵
		Output:
		invertAlignMatrix   输出补正矩阵的逆矩阵
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long GenInvertAlignMatrix(SciMatrix &alignMatrix, SciMatrix *invertAlignMatrix);

		/******************************************************************************************************************
		Function：ComposeAlignMatrix
		Desciption：计算补正矩阵的乘法。
		Input：
		leftMatrix           左边的矩阵,3*3矩阵。矩阵由GenAlignMatrix或GenInvertAlignMatrix生成。
		rightMatrix          右边的矩阵,3*3矩阵。矩阵由GenAlignMatrix或GenInvertAlignMatrix生成。
		Output:
		composeAlignMatrix   输出左右矩阵相乘后的结果矩阵，输出矩阵为3*3矩阵。
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long ComposeAlignMatrix(SciMatrix &leftMatrix, SciMatrix &rightMatrix, SciMatrix *composeAlignMatrix);

		/******************************************************************************************************************
		Function：ROIAlignment
		Desciption：ROI补正
		Input：
		srcROI     输入ROI
		alignMatrix   输入转换矩阵
		Output:
		dstROI     输出ROI
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long ROIAlignment(SciROI &srcROI, SciROI *dstROI, SciMatrix &alignMatrix);
		/******************************************************************************************************************
		Function：RegionAlignment
		Desciption：区域补正
		Input：
		srcRegion     输入Region
		alignMatrix   输入转换矩阵
		Output:
		dstRegion     输出Region
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long RegionAlignment(SciRegion &srcRegion, SciRegion *dstRegion, SciMatrix &alignMatrix);

		/******************************************************************************************************************
		Function：ContourProject
		Desciption：轮廓映射
		Input：
		srcContour     输入轮廓
		ProjectMatrix   输入转换矩阵
		Output:
		dstContour     输出轮廓
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long ContourProject(SciContour &srcContour, SciContour *dstContour, SciMatrix &ProjectMatrix);
		/******************************************************************************************************************
		Function：PointProject
		Desciption：点映射
		Input：
		srcPoint     输入点
		ProjectMatrix   输入转换矩阵
		Output:
		dstPoint     输出点
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long PointProject(SciPoint &srcPoint, SciPoint *dstPoint, SciMatrix &ProjectMatrix);
		/******************************************************************************************************************
		Function：PointArrayProject
		Desciption：点数组映射
		Input：
		srcPoint     输入点数组
		ProjectMatrix   输入转换矩阵
		Output:
		dstPoint     输出点数组
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long PointArrayProject(SciPointArray &srcPoints, SciPointArray *dstPoints, SciMatrix &ProjectMatrix);
		/******************************************************************************************************************
		Function：GenAlignMatrix_3D
		Desciption：3D补正矩阵计算
		Input：
		point1        输入第一次匹配点
		angle1x       输入第一次匹配的x方向旋转角度
		angle1y       输入第一次匹配的y方向旋转角度
		angle1z       输入第一次匹配的z方向旋转角度
		point2        输入第二次匹配点
		angle2x       输入第二次匹配的x方向旋转角度
		angle2y       输入第二次匹配的y方向旋转角度
		angle2z       输入第二次匹配的z方向旋转角度
		Output:
		alignMatrix     输出转换矩阵
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long GenAlignMatrix_3D(SciVector3d &point1, float angle1x, float angle1y, float angle1z, SciVector3d &point2, float angle2x, float angle2y, float angle2z, SciMatrix *alignMatrix);
		/******************************************************************************************************************
		Function：PointProject_3D
		Desciption：3D点映射
		Input：
		srcPoints     3D点
		ProjectMatrix   输入转换矩阵
		Output:
		dstPoints     3D点
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long PointProject_3D(SciVector3d &srcPoint, SciVector3d *dstPoint, SciMatrix &ProjectMatrix);
		/******************************************************************************************************************
		Function：PointArrayProject_3D
		Desciption：3D点数组映射
		Input：
		srcPoints     3D点数组
		ProjectMatrix   输入转换矩阵
		Output:
		dstPoints     3D点数组
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long PointArrayProject_3D(SciVector3dArray &srcPoints, SciVector3dArray *dstPoints, SciMatrix &ProjectMatrix);

	private:
		void *pVar;
	};

};
