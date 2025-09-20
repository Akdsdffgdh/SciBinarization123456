/************************************************* 
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
File name: SciROIAlignment.h              
Version: v2.2.1605.0        
Date: 2016.05.20          
Description: 导出ROIAlignment的算子类，实现算子功能函数的导出
History:  
Data: 2016.5.20
Modification: 更新链接库及版本信息
*************************************************/


#pragma once
#include "scidata.h"
#include "Sci3DData.h"
#include "resource.h"		// main symbols
#define PI 3.1415926


#include<iostream>
#include<algorithm>
#include<cstdlib>
#include<fstream>
//#include <Eigen/Geometry>
using namespace std;
//using namespace Eigen;

// CSciROIAlignmentApp
// See SciROIAlignment.cpp for the implementation of this class
//

	class  SciROIAlignmentAlg
	{
	public:
		SciROIAlignmentAlg();
		~SciROIAlignmentAlg();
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
		flip         改值置为true，则对二维直角坐标系进行翻转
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
			srcAlignMatrix		输入校正矩阵
			flipType			翻转类型
								0：翻转x轴
								1：翻转y轴
								2：翻转z轴
								3: 翻转xy轴
								4：翻转xz轴
								5: 翻转yz轴
								6：翻转xyz轴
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
		long GenInvertAlignMatrix(SciMatrix &alignMatrix,SciMatrix *invertAlignMatrix);

		/******************************************************************************************************************
		Function：ComposeAlignMatrix
		Desciption：计算补正矩阵的乘法。
		Input：
		leftMatrix           左边的矩阵,3*3矩阵。
		rightMatrix          右边的矩阵,3*3矩阵。
		Output:
		composeAlignMatrix   输出左右矩阵相乘后的结果矩阵，输出矩阵为3*3矩阵。
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long ComposeAlignMatrix(SciMatrix &leftMatrix,SciMatrix &rightMatrix,SciMatrix *composeAlignMatrix);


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
		long ROIAlignment(SciROI &srcROI,SciROI *dstROI,SciMatrix &alignMatrix);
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
		long ContourProject(SciContour &srcContour,SciContour *dstContour,SciMatrix &ProjectMatrix);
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
		Function：PointProject
		Desciption：点映射
		Input：
		srcPoint     输入点
		ProjectMatrix   输入转换矩阵
		Output:
		dstPoint     输出点
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long PointProject_3D(SciVector3d &srcPoint, SciVector3d *dstPoint, SciMatrix &ProjectMatrix);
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
		long PointArrayProject_3D(SciVector3dArray &srcPoints, SciVector3dArray *dstPoints, SciMatrix &ProjectMatrix);
		/******************************************************************************************************************
		Function：GenAlignMatrix3D
		Desciption：补正矩阵计算
		Input：
		point1        输入第一次匹配点
		angle1x       输入第一次匹配的角度
		point2       输入第二次匹配点
		angle2       输入第二次匹配的角度
		Output:
		alignMatrix     输出转换矩阵
		Return:成功返回0，其他见错误码
		******************************************************************************************************************/
		long GenAlignMatrix_3D(SciVector3d &point1, float angle1x, float angle1y, float angle1z, SciVector3d &point2, float angle2x, float angle2y, float angle2z, SciMatrix *alignMatrix);

	};
