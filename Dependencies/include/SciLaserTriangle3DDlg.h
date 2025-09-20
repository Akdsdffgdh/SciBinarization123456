/**********************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视软件有限公司
Version:        v3.1.1901.0
Date:           2018.12.06
Description:    导出图像显示控件函数接口
History:
v2.2.1605.0
Ling  Cao      2015/05/17  v2.2.1605.0   build this model.
v3.1.1901.0
JingYang Ye    2018/12/06  v3.1.1901.0   revise this model.
***********************************************************************/
#pragma once
#define SCI_DLL_EXPORTS __declspec(dllexport)
#include "SciData.h"
#include "SciCamera.h"
#include "SciTcpIp.h"
#include "SciSerialPort.h"

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciLaserTriangle3DDlg
	{
	public:
		SciLaserTriangle3DDlg(void);
		~SciLaserTriangle3DDlg(void);

	public:
		/*******************************************************************************
		Function: ShowDialog
		Description: 显示3D扫描线检测的界面
		Input：
		image               输入要处理的图片
		cameraArray         相机列表, 界面只显示正常相机，若列表中所有相机均异常，则返回错误码
		TCPArray            TCP连接列表，界面只显示正常TCP连接，若列表中所有TCP连接均异常，则返回错误码
		serialPortArray     串口连接列表，界面只显示正常串口连接，若列表中所有串口连接均异常，则返回错误码
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************************/
		long ShowDialog(SciImage &image, SciCameraArray &cameraArray, SciTCPIPArray &TCPArray,
			SciSerialPortArray &serialPortArray);

		/*******************************************************************************
		Function: SetParam
		Description: 设置3D激光线检测界面参数
		Input：
		ROI                 设置待检测区域,支持正矩形类型ROI
		analyseThreshold    分析阈值，保留灰度高于等于分析阈值的像素，取值范围0~255
		laserWidth          每一列中符合要求的点的最大数目,取值范围1`100
		filterSize          滤波核尺寸,取值范围1~50
		DeepImageWidth      深度图像宽度，取值范围1~10000
		DeepImageHeight     深度图像高度，取值范围1~10000
		selCameraName       所选择的相机名称，仅为StringVal类型或WStringVal否则返回错误码，为空表示不选择相机
		modeSelectState     连接模式状态，取值0或1，0为TCP通讯，1为串口通讯
		selLinkName         所选择的连接名称，仅为StringVal类型或WStringVal否则返回错误码，为空表示不选择连接
		signStart           通讯控制的开始指令，StringVal类型或WStringVal，且非空，否则返回错误码
		signStop            通讯控制的停止指令，StringVal类型或WStringVal，且非空，否则返回错误码
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************************/
		long SetParam(SciROI &ROI, int analyseThreshold, int laserWidth, int filterSize, int deepImageWidth, int deepImageHeight,
			SciVar &selCameraName, int modeSelectState, SciVar &selLinkName, SciVar &signStart, SciVar &signStop);

		/*******************************************************************************
		Function: GetParam
		Description: 获取3D激光线检测界面参数
		Output：
		ROI                 设置待检测区域,支持正矩形类型ROI
		analyseThreshold    分析阈值，保留灰度高于等于分析阈值的像素，取值范围0~255
		laserWidth          每一列中符合要求的点的最大数目,取值范围1`100
		filterSize          滤波核尺寸,取值范围1~50，且为奇数
		DeepImageWidth      深度图像宽度，取值范围1~1000
		DeepImageHeight     深度图像高度，取值范围1~1000
		selCameraName       所选择的相机名称,StringVal类型
		modeSelectState     连接模式状态，0为TCP通讯，1为串口通讯
		selLinkName         所选择的连接名称,StringVal类型
		signStart           通讯控制的开始指令,StringVal类型
		signStop            通讯控制的停止指令,StringVal类型
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************************/
		long GetParam(SciROI *ROI, int *analyseThreshold, int *laserWidth, int *filterSize, int *deepImageWidth,
			int *deepImageHeight, SciVar *selCameraName, int *modeSelectState, SciVar *selLinkName,
			SciVar *signStart, SciVar *signStop);

		/*******************************************************************************
		Function: Execute
		Description: 按当前设置，执行3D激光线检测过程
		Input:
		cameraArray         相机列表,若所选相机异常，则返回错误码
		TCPArray            TCP连接列表，若所选TCP连接异常，则返回错误码
		serialPortArray     串口连接列表，若所选串口连接异常，则返回错误码
		Output:
		deepImage           检测深度图
		deepValueMatrix     检测深度原始数据矩阵，行数为激光条纹的数目，列数为每条激光的点数
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************************/
		long Execute(SciCameraArray &cameraArray, SciTCPIPArray &TCPArray, SciSerialPortArray &serialPortArray,
			SciImage *deepImage = NULL, SciMatrix *deepValueMatrix = NULL);

		/**********************************************************************************************
		Function: Stop
		Description  : 中止Execute函数的运行
		Return: 若中止成功返回true，若Execute函数未运行返回false
		**********************************************************************************************/
		bool Stop();

	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciLaserTriangle3D
	{
	public:
		SciLaserTriangle3D(void);
		~SciLaserTriangle3D(void);

	public:
		/*******************************************************************
		Function: FindLaserLine
		Description:检测3D扫描线
		Input：
		Image               待检测图像
		ROI                 设置待检测区域,支持正矩形类型ROI
		analyseThreshold    分析阈值，保留灰度高于等于分析阈值的像素，取值范围0~255
		laserWidth          每一列中符合要求的点的最大数目,取值范围1`100
		filterSize          滤波核尺寸,取值范围1~50，且为奇数
		Output:
		targetPoint         目标激光点
		targetGrayValue     目标点对应的灰度值
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************/
		long FindLaserLine(SciImage &Image, SciROI &ROI, int analyseThreshold,
			int laserWidth, int filterSize, SciPointArray *targetPoint, SciVarArray *targetGrayValue);

		/*******************************************************************
		Function: ReconstructeImage
		Description: 输入所有检测到的激光线的相关信息，用激光线重构其对应的二值图
		Input：
		laserPoint			所有图片中最终确定的激光点的集合
		num					图片总数
		Output:
		dstImage            由激光点组成的图片
		ratio               映射比例（检测到的像素高度映射到0-255的比例,ratio=diff/255）
		********************************************************************/
		long ReconstructeImage(SciImage *dstImage, SciPointArray &laserPoint, int num, double * ratio);

		/*******************************************************************
		Function: Resample3D
		Description:对重构的图像进行采样（插值）
		Input：
		srcImage			待采样图片
		deepImageWidth      深度图像宽度，取值范围1~10000
		deepImageHeight     深度图像高度，取值范围1~10000

		Output:
		dstImage			采样后的图片
		********************************************************************/
		long Resample3D(SciImage srcImage, SciImage *dstImage, int deepImageWidth, int deepImageHeight);

	private:
		void *pVar;
	};

}
