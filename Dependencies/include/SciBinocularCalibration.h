/***************************************************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视科技有限公司
Version:
Date:
Description:
History:

************************************************************************************************************/
#pragma once
#include "SciData.h"

#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

namespace SCIMV
{
	//双目标定
	class SCI_DLL_EXPORTS SciBinocularCalibration
	{
	public:
		SciBinocularCalibration();
		~SciBinocularCalibration();

		/******************************************************************************************************************
		Function: binocularCalibration
		Description: 双目相机标定
		Input:
		calibImageArray1    相机1标定图像序列(应保证相机1和相机2的图像序列数量一致且均能检测成功，否则报错)
		calibImageArray2    相机2标定图像序列
		boardType           标定板类型:0为棋盘格，1为圆点
		boardRows           标定板行数;不得小于3
		boardCols           标定板列数;不得小于3,标定板行数跟列数应不一致，否则标定效果不稳定
		pointsGap           标定板点间间隔;
		Output:
		intrinsicMat1       相机1内参, 类型为SCI_MATRIX_DOUBLE
		distortionMat1      相机1镜头畸变系数矩阵，1x5矩阵，前三个为径向畸变，后两个为切向，类型为SCI_MATRIX_DOUBLE
		intrinsicMat2       相机2内参, 类型为SCI_MATRIX_DOUBLE
		distortionMat2      相机2镜头畸变系数矩阵，1x5矩阵，前三个为径向畸变，后两个为切向，类型为SCI_MATRIX_DOUBLE
		extrinsicMat        相机2到相机1的旋转平移矩阵，4x4外参, 类型为SCI_MATRIX_DOUBLE
		rectMapX1           相机1的X坐标校正矩阵，类型为SCI_MATRIX_FLOAT
		rectMapY1           相机1的Y坐标校正矩阵，类型为SCI_MATRIX_FLOAT
		rectMapX2           相机2的X坐标校正矩阵，类型为SCI_MATRIX_FLOAT
		rectMapY2           相机2的Y坐标校正矩阵，类型为SCI_MATRIX_FLOAT
		reprojectMat        重投影矩阵, 类型为SCI_MATRIX_DOUBLE
		essentialMat        本征矩阵, 类型为SCI_MATRIX_DOUBLE
		fundmentalMat       基础矩阵, 类型为SCI_MATRIX_DOUBLE
		errorArray          每幅标定板图像的标定误差

		Return: 算法成功返回0，失败返回错误码
		******************************************************************************************************************/
		long binocularCalibration(
			SciImageArray &calibImageArray1,
			SciImageArray &calibImageArray2,
			int boardType,
			int boardRows,
			int boardCols,
			double pointsGap,
			SciMatrix *intrinsicMat1,
			SciMatrix *distortionMat1,
			SciMatrix *intrinsicMat2,
			SciMatrix *distortionMat2,
			SciMatrix *extrinsicMat,
			SciMatrix *rectMapX1,
			SciMatrix *rectMapY1,
			SciMatrix *rectMapX2,
			SciMatrix *rectMapY2,
			SciMatrix *reprojectMat,
			SciMatrix *essentialMat,
			SciMatrix *fundmentalMat,
			SciVarArray *errorArray);

		/******************************************************************************************************************
		Function: binocularRectParameter
		Description: 根据双目标定的结果计算双目校正矩阵
		Input：
		intrinsicMat1       相机1内参，3x3矩阵，类型为SCI_MATRIX_DOUBLE，否则报错
		distortionMat1      相机1镜头畸变系数矩阵，1x5矩阵，前三个为径向畸变，后两个为切向，类型为SCI_MATRIX_DOUBLE
		intrinsicMat2       相机2内参, 3x3矩阵，类型为SCI_MATRIX_DOUBLE，否则报错
		distortionMat2      相机2镜头畸变系数矩阵，1x5矩阵，前三个为径向畸变，后两个为切向，类型为SCI_MATRIX_DOUBLE
		extrinsicMat        相机2到相机1的旋转平移矩阵，4x4矩阵，外参, 类型为SCI_MATRIX_DOUBLE，否则报错
		calibHeight         标定图像的高度
		calibWidth          标定图像的宽度
		Output：
		rectMapX1           相机1的X坐标校正矩阵，类型为SCI_MATRIX_FLOAT
		rectMapY1           相机1的Y坐标校正矩阵，类型为SCI_MATRIX_FLOAT
		rectMapX2           相机2的X坐标校正矩阵，类型为SCI_MATRIX_FLOAT
		rectMapY2           相机2的Y坐标校正矩阵，类型为SCI_MATRIX_FLOAT

		Return: 算法成功返回0，失败返回错误码
		******************************************************************************************************************/
		long binocularRectParameter(
			SciMatrix &intrinsicMat1,
			SciMatrix &distortionMat1,
			SciMatrix &intrinsicMat2,
			SciMatrix &distortionMat2,
			SciMatrix &extrinsicMat,
			int calibHeight,
			int calibWidth,
			SciMatrix *rectMapX1,
			SciMatrix *rectMapY1,
			SciMatrix *rectMapX2,
			SciMatrix *rectMapY2);

		/******************************************************************************************************************
		Function: binocularRectify
		Description: 根据标定参数进行双目校正（包含镜头畸变校正）
		Input：
		srcImage1           相机1待校正图像
		srcImage2           相机2待校正图像
		intrinsicMat1       相机1内参，3x3矩阵，类型为SCI_MATRIX_DOUBLE，否则报错
		distortionMat1      相机1镜头畸变系数矩阵，1x5矩阵，前三个为径向畸变，后两个为切向，类型为SCI_MATRIX_DOUBLE
		intrinsicMat2       相机2内参, 3x3矩阵，类型为SCI_MATRIX_DOUBLE，否则报错
		distortionMat2      相机2镜头畸变系数矩阵，1x5矩阵，前三个为径向畸变，后两个为切向，类型为SCI_MATRIX_DOUBLE
		extrinsicMat        相机2到相机1的旋转平移矩阵，4x4矩阵，外参, 类型为SCI_MATRIX_DOUBLE，否则报错
		calibHeight         标定图像的高度
		calibWidth          标定图像的宽度
		Output：
		dstImage1           相机1校正图像
		dstImage2           相机2校正图像

		Return: 算法成功返回0，失败返回错误码
		******************************************************************************************************************/
		long binocularRectify(
			SciImage &srcImage1,
			SciImage &srcImage2,
			SciImage *dstImage1,
			SciImage *dstImage2,
			SciMatrix &intrinsicMat1,
			SciMatrix &distortionMat1,
			SciMatrix &intrinsicMat2,
			SciMatrix &distortionMat2,
			SciMatrix &extrinsicMat,
			int calibHeight,
			int calibWidth);

		/******************************************************************************************************************
		Function: binocularRectify
		Description: 根据校正矩阵进行双目校正（包含镜头畸变校正）
		Input：
		srcImage1           相机1待校正图像
		srcImage2           相机2待校正图像
		rectMapX1           相机1的X坐标校正矩阵，类型为SCI_MATRIX_FLOAT，否则报错
		rectMapY1           相机1的Y坐标校正矩阵，类型为SCI_MATRIX_FLOAT，否则报错
		rectMapX2           相机2的X坐标校正矩阵，类型为SCI_MATRIX_FLOAT，否则报错
		rectMapY2           相机2的Y坐标校正矩阵，类型为SCI_MATRIX_FLOAT，否则报错
		Output：
		dstImage1           相机1校正图像
		dstImage2           相机2校正图像

		Return: 算法成功返回0，失败返回错误码
		******************************************************************************************************************/
		long binocularRectify(
			SciImage &srcImage1,
			SciImage &srcImage2,
			SciImage *dstImage1,
			SciImage *dstImage2,
			SciMatrix &rectMapX1,
			SciMatrix &rectMapY1,
			SciMatrix &rectMapX2,
			SciMatrix &rectMapY2);
	};
}
