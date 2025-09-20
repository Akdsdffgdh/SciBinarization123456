/************************************************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视软件有限公司
Version:        v3.1.1901.0
Date:           2018.12.05
Description:    图像清晰度评价算法（自动对焦)的函数导出接口

History:
v2.2.1605.0
1.将接口分为两个类
v3.1.1901.0
1.添加相机通讯功能
2.优化界面和代码

Again           2013/08/20  1.0.0         build this model.
Jtmai           2014/01/02  2.0.0         revise this model.
Ling Cao        2016/05/06  v2.2.1605.0   revise this model.
Jingyang Ye     2018/12/05  v3.1.1901.0   revise this model.
************************************************************************************************************/
#pragma once
#define SCI_DLL_EXPORTS __declspec(dllexport)
#include "SciData.h"
#include "SciCamera.h"
#include "SciTcpIp.h"
#include "SciSerialPort.h"

enum SciFocusMethod
{
	SCI_VARIANCE = 0,
	SCI_EVA_IMPROVE,
	SCI_IMAGE_DIFFERENCE,
	SCI_GRADIENT
};
namespace SCIMV
{
	class SCI_DLL_EXPORTS SciFocusDlg
	{
	public:
		SciFocusDlg(void);
		~SciFocusDlg(void);

	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description : 显示图像清晰度参数设置界面
		Input:
		image               输入图像，只支持单通道图像，否则返回错误码1100006
		                    若图像为空返回错误码1100001
		cameraArray         相机列表, 界面只显示正常相机对象
		TCPArray            TCP连接列表，界面只显示正常TCP对象
		serialPortArray     串口连接列表，界面只显示正常串口对象
		Return: 若界面显示成功并点击确定按钮返回0，点击取消按钮返回2，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image, SciCameraArray &cameraArray, SciTCPIPArray &TCPArray, SciSerialPortArray &serialPortArray);

		/**********************************************************************************************
		Function: SetParam
		Description : 设置图像清晰度界面参数
		Input:
		ROI			        设置对焦区域,支持SCI_ROI_RECT1,SCI_ROI_RECT2和SCI_ROI_UNDEF类型，其余报错1100002
		curImageOnly        是否只处理当前图像
		method		        设置运算图像清晰度得分算法，其余取值报错1100009
		SCI_VARIANCE 或者0是方差法
		SCI_EVA_IMPROVE或者1是点锐度法，
		SCI_IMAGE_DIFFERENCE或者2是差分法，
		SCI_GRADIENT或者3是梯度法
		selCameraName       所选择的相机名称，仅为StringVal类型或WStringVal，否则报错11000010
		modeSelectState     连接模式状态，取值0或1，0为TCP通讯，1为串口通讯，其余取值报错1100011
		selLinkName         所选择的连接名称，仅为StringVal类型或WStringVal，否则报错1100012
		signStart           通讯控制的开始指令，StringVal类型或WStringVal且非空，否则报错1100013
		signStop            通讯控制的停止指令，StringVal类型或WStringVal且非空，
		                    且不与开始指令相同，否则报错1100014
		Return: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciROI &ROI, bool curImageOnly, int method, SciVar &selCameraName, int modeSelectState, SciVar &selLinkName,
			SciVar &signStart, SciVar &signStop);

		/**********************************************************************************************
		Function: GetParam
		Description  : 获得图像清晰度界面参数
		Output:
		ROI			        对焦区域，支持正矩形，斜矩形ROI
		curImageOnly        是否只处理当前图像
		method		        计算图像清晰度得分算法
		SCI_VARIANCE 或者0是方差法
		SCI_EVA_IMPROVE或者1是点锐度法，
		SCI_IMAGE_DIFFERENCE或者2是差分法，
		SCI_GRADIENT或者3是梯度法
		selCameraName       所选择的相机名称,StringVal类型
		modeSelectState     连接模式状态，0为TCP通讯，1为串口通讯
		selLinkName         所选择的连接名称,StringVal类型
		signStart           通讯控制的开始指令,StringVal类型
		signStop            通讯控制的停止指令,StringVal类型
		Return: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, bool *curImageOnly, int *method, SciVar *selCameraName, 
			int *modeSelectState, SciVar *selLinkName, SciVar *signStart, SciVar *signStop);

		/**********************************************************************************************
		Function: Execute
		Description  : 计算图像清晰度执行函数
		Input：
		image               输入图像，只支持单通道图像，否则返回错误码1100006
		                    若图像为空返回错误码1100001
		cameraArray         相机列表,若所选相机异常，则返回错误码1902003
		TCPArray            TCP连接列表，若所选TCP连接异常，则返回错误码1902004
		serialPortArray     串口连接列表，若所选串口连接异常，则返回错误码1902004
		Output:
		bestScore           图像最佳清晰度得分
		bestPos             最佳清晰度对应位置
		Return: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &image, SciCameraArray &cameraArray, SciTCPIPArray &TCPArray, SciSerialPortArray &serialPortArray,
			double *bestScore, double *bestPos);

		/**********************************************************************************************
		Function: Stop
		Description  : 中止Execute函数的运行
		Return: 若中止成功返回true，若Execute函数未运行返回false
		**********************************************************************************************/
		bool Stop();

	private:
		void* pVar;

	};

	class SCI_DLL_EXPORTS SciFocus
	{
	public:
		SciFocus(void);
		~SciFocus(void);
	public:
		/**********************************************************************************************
		Function: GetFocusScore
		Description: 计算图像清晰度分数方法
		Input:
		srcImage	输入图像，只支持单通道图像，否则返回错误码1100006
		            若图像为空返回错误码1100001
		ROI			输入对焦区域，支持SCI_ROI_RECT1,SCI_ROI_RECT2和SCI_ROI_UNDEF类型，其余报错1100002
		            若ROI完全超出图像，报错1100003
		method		输入运算图像清晰度得分算法, 其余取值报错1100008
		SCI_VARIANCE 或者0是方差法
		SCI_EVA_IMPROVE或者1是点锐度法，
		SCI_IMAGE_DIFFERENCE或者2是差分法，
		SCI_GRADIENT或者3是梯度法
		Output:
		score		输出计算得分。
		Return: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long GetFocusScore(SciImage &srcImage, SciROI &ROI, int method, double *score);

		/**********************************************************************************************
		Function: FocusCurveFit
		Description: 图像分数曲线拟合，传入待拟合曲线点，传出拟合得到的曲线点，得分最高的位置和分数
		Input:
		srcPoints	需要拟合的点。
		Output:
		dstPoints	输出拟合得到的曲线的点。
		bestPos		输出统计数组拟合的最优位置。
		bestScore	输出统计数组最高得分。
		Return: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long FocusCurveFit(SciPointArray &srcPoints, SciPointArray *dstPoints, double *bestPos, double *bestScore);

		/**********************************************************************************************
		Function: FocusScoreStatistics
		Description: 统计得分数组中分数最高的点以及点的位置
		Input:
		scoreArray	double型得分储存数组。
		Output:
		bestIndex	输出分数最高点的位置。
		bestScore	输出最高分数。
		Return: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long FocusScoreStatistics(SciVarArray &scoreArray, double *bestIndex, double *bestScore);

	private:
		void *pVar;
	};
}
