/***************************************************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version: 2.2.1605.0
Date: 2019.03.01
Description:导出聚焦法测高度的对话框类。
Others:只支持单通道灰度和三通道彩色图像，不支持四通道图像。
History:
Jieying Zhu 2015/12/15 built this moudle
Jieying Zhu 2016/03/22 finished the first version
Jieying Zhu 2016/08/09 rebuild this moudle
Ye JingYang 2019/03/01 rebuild this moudle
************************************************************************************************************/
#pragma once
#include "SciData.h"
#include "SciCamera.h"
#include "SciTcpIp.h"
#include "SciSerialPort.h"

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
	class SCI_DLL_EXPORTS SciFocus3DDlg
	{
	public:
		SciFocus3DDlg();
		~SciFocus3DDlg();

		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示3D聚焦的参数选择和操作的界面
		Input:
		cameraArray         相机列表, 界面只显示正常相机，若列表中所有相机均异常，则返回错误码
		TCPArray            TCP连接列表，界面只显示正常TCP连接，若列表中所有TCP连接均异常，则返回错误码
		serialPortArray     串口连接列表，界面只显示正常串口连接，若列表中所有串口连接均异常，则返回错误码
		Return: 成功返回SCI_OK，其他返回值见错误码。
		-----------------------------------------------------------------------------------------------*/
		long ShowDialog(SciCameraArray &cameraArray, SciTCPIPArray &TCPArray, SciSerialPortArray &serialPortArray);

		/**************************************************************************************************************************
		Function: SetParam
		Description: 设置对话框参数值
		Input:
		ROI			        设置对焦区域
		smoothSize          深度图平滑尺寸，取值3到101，数值越大平滑范围越大
		smoothIntensity     深度图平滑强度，取值0到10，数值越大平滑效果越明显
		fitSize             拟合尺寸，取值1到9的奇数，数值越大，聚焦过程记录中图像信息的前后范围越大，用于拟合深度的数据越多
		fitMethod           拟合方法，0为高斯拟合，1为重心拟合
		selCameraName       所选择的相机名称，仅为StringVal类型或WStringVal否则返回错误码，为空表示不选择相机
		modeSelectState     连接模式状态，取值0或1，0为TCP通讯，1为串口通讯
		selLinkName         所选择的连接名称，仅为StringVal类型或WStringVal否则返回错误码，为空表示不选择连接
		signStart           通讯控制的开始指令，StringVal类型或WStringVal，且非空，否则返回错误码
		signStop            通讯控制的停止指令，StringVal类型或WStringVal，且非空，否则返回错误码
		Return: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int smoothSize, int smoothIntensity, int fitSize, int fitMethod, 
			SciVar &selCameraName, int modeSelectState, SciVar &selLinkName, SciVar &signStart, 
			SciVar &signStop);

		/**********************************************************************************************
		Function: GetParam
		Description  : 获得参数界面参数
		Output:
		ROI			        对焦区域，支持正矩形
		smoothSize          深度图平滑尺寸
		smoothIntensity     深度图平滑强度
		fitSize             拟合尺寸
		fitMethod           拟合方法
		selCameraName       所选择的相机名称,StringVal类型
		modeSelectState     连接模式状态，0为TCP通讯，1为串口通讯
		selLinkName         所选择的连接名称,StringVal类型
		signStart           通讯控制的开始指令,StringVal类型
		signStop            通讯控制的停止指令,StringVal类型
		Return: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *smoothSize, int *smoothIntensity, int *fitSize,
			int *fitMethod, SciVar *selCameraName, int *modeSelectState, SciVar *selLinkName,
			SciVar *signStart, SciVar *signStop);

		/*******************************************************************************
		Function: Execute
		Description: 按当前设置，执行聚焦3D过程
		Input:
		cameraArray         相机列表,若所选相机异常，则返回错误码
		TCPArray            TCP连接列表，若所选TCP连接异常，则返回错误码
		serialPortArray     串口连接列表，若所选串口连接异常，则返回错误码
		Output:
		depthImage          检测深度图
		focusImage          检测聚焦图
		depthMatrix         检测深度原始数据矩阵，大小与深度图相同，SCI_MATRIX_FLOAT类型
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************************/
		long Execute(SciCameraArray &cameraArray, SciTCPIPArray &TCPArray, SciSerialPortArray &serialPortArray,
			SciImage *depthImage = NULL, SciImage *focusImage = NULL, SciMatrix *depthValueMatrix = NULL);

		/**********************************************************************************************
		Function: Stop
		Description  : 中止Execute函数的运行
		Return: 若中止成功返回true，若Execute函数未运行返回false
		**********************************************************************************************/
		bool Stop();

	private:
		void* pVar;
	};

	class SCI_DLL_EXPORTS SciFocus3D
	{
	public:
		SciFocus3D(void);
		~SciFocus3D(void);

	public:
		/*******************************************************************
		Function: FocusCurrentImage
		Description:对当前图像进行聚焦，作为循环采集处理中的循环函数，首次运行时请将
		gradDataMat梯度信息矩阵，depthDataMat深度信息矩阵，depthArray深度记录序列
		maxGradMat梯度最大值矩阵，maxGradIndexMat梯度最大值序号矩阵，focusImage聚焦图以
		空对象输入
		Input：
		srcImage            待检测图像
		ROI                 设置待检测区域,支持正矩形类型ROI
		curDepth            当前图像对应深度
		smoothSize          深度图平滑尺寸，取值3到101，数值越大平滑范围越大
		smoothIntensity     深度图平滑强度，取值0到10，数值越大平滑效果越明显
		fitSize             拟合尺寸，取值1到19，数值越大，聚焦过程记录中图像信息的前后范围越大，
		                    用于拟合深度的数据越多
		Input&Output:
		gradDataMat         梯度信息矩阵，SCI_MATRIX_FLOAT类型
		depthDataMat        深度信息矩阵，SCI_MATRIX_FLOAT类型
		depthArray          深度记录序列
		maxGradMat          梯度最大值矩阵，SCI_MATRIX_FLOAT类型
		maxGradIndexMat     梯度最大值序号矩阵，SCI_MATRIX_FLOAT类型
		focusImage          聚焦图
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************/
		long FocusCurrentImage(SciImage &srcImage, SciROI &ROI, float curDepth, int smoothSize, 
			int smoothIntensity, int fitSize, SciMatrix &gradDataMat, SciMatrix &depthDataMat, 
			SciVarArray &depthArray, SciMatrix &maxGradMat, SciMatrix &maxGradIndexMat, 
			SciImage &focusImage);

		/*******************************************************************
		Function: FitDepthImage
		Description: 对梯度信息矩阵和深度信息矩阵进行拟合，获得深度图，深度矩阵
		Input：
		fitMethod           拟合方法，0为高斯拟合，1为重心拟合
		gradDataMat         梯度信息矩阵，SCI_MATRIX_FLOAT类型
		depthDataMat        深度信息矩阵，SCI_MATRIX_FLOAT类型
		depthArray          深度记录序列
		maxGradIndexMat     梯度最大值序号矩阵，SCI_MATRIX_FLOAT类型
		Output:
		depthMat            输出的深度矩阵，SCI_MATRIX_FLOAT类型
		depthImage          深度图，像素值取0-255。像素值越大，深度越大。
		ratio               映射比例（检测到的像素高度映射到0-255的比例,ratio=diff/255）
		********************************************************************/
		long FitDepthImage(int fitMethod, SciMatrix &gradDataMat, SciMatrix &depthDataMat,
			SciVarArray &depthArray, SciMatrix &maxGradIndexMat, SciMatrix *depthMat = NULL,
			SciImage *depthImage = NULL);
	private:
		void *pVar;
	};
}

