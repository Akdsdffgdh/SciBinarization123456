#pragma once

#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif
#include "SciData.h"



//#include "scilamination_global.h"

//class SCILAMINATION_EXPORT SciLamination
//{
//public:
//	SciLamination();
//};

namespace SCIMV
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciLaminationDlg
	{
	public:
		SciLaminationDlg();
		~SciLaminationDlg();

	private:
		void *pVar;
	public:

		/*
		*Function:设置供选择的信息
		*Input:
		pointsNameArray  : 使用showDialog时提供的待选择的点对应的名称数组
		pointsArray      : 使用showDialog时提供的待选择的点
		anglesNameArray  : 使用showDialog时提供的待选择的角度对应名称数组
		anglesArray      : 使用showDialog时提供的待选择的角度
		*/
		long InputAvailableInfo(SciVarArray &pointsNameArray,SciPointArray &pointsArray,SciVarArray &anglesNameArray,SciVarArray &anglesArray);

		/*
		*Function:设置界面参数
		*Input:
			   selPointsNameArray     : 已选择的点对应的名称数组
			   selAnglesNameArray     : 已供选择的角度对应名称数组
			   filesPathArray              : 文件路径数组
			   anticlockwise          : 角度方向是否以逆时针为正
			   referCamNum            : 基准位相机的数目
			   referCamCalState       ：基准位相机是否可以九点标定的状态
			   ureferCamNum           ：非基准位相机数目
			   ureferCamCalState      ：非基准位相机是否可以九点标定的状态
			   oneCamModelEum          :单相机时的模式， 只有一个相机时该参数有效。
										角度方向为逆时针时： 11、（贴合）相机不在机械手上 ； 12（贴合）相机在机械手上；13 单相机多点位；14 （抓取）相机不在机械手上；15 （抓取）相机在机械手上；
										角度方向为顺时针时： 1、（贴合）相机不在机械手上 ； 2（贴合）相机在机械手上；3 单相机多点位；4 （抓取）相机不在机械手上；5 （抓取）相机在机械手上；
			   mulRCamMethod           :基准位四个相机时的计算方式 1：对角线交点  2：中线交点
			   mulUCamMethod           :非基准位四个相机时的计算方式 1：对角线交点  2：中线交点
		*/

		long SetParam(SciVarArray &selPointsNameArray, SciVarArray &selAnglesNameArray, SciVarArray &filesPathArray, bool anticlockwise,
			          int referCamNum, bool referCamCalState,int ureferCamNum,bool ureferCamCalState,int oneCamModelEum,int mulRCamMethod,int mulUCamMethod);

		/*
		*Function: 设置参数对话框
		*/
		long ShowDialog();

		/*Function:获取界面参数
		*Output:
			   selPointsNameArray     : 已选择的点对应的名称数组
			   selAnglesNameArray     : 已供选择的角度对应名称数组
			   filesPath              : 文件路径数组
			   anticlockwise          : 角度方向是否以逆时针为正
			   referCamNum            : 基准位相机的数目
			   referCamCalState       ：基准位相机是否可以九点标定的状态
			   ureferCamNum           ：非基准位相机数目
			   ureferCamCalState      ：非基准位相机是否可以九点标定的状态
			   oneCamModelEum          :单相机时的模式， 只有一个相机时该参数有效。
										角度方向为逆时针时： 11、（贴合）相机不在机械手上 ； 12（贴合）相机在机械手上；13 单相机多点位；14 （抓取）相机不在机械手上；15 （抓取）相机在机械手上；
										角度方向为顺时针时： 1、（贴合）相机不在机械手上 ； 2（贴合）相机在机械手上；3 单相机多点位；4 （抓取）相机不在机械手上；5 （抓取）相机在机械手上；
			   mulRCamMethod           :基准位四个相机时的计算方式 1：对角线交点  2：中线交点
			   mulUCamMethod           :非基准位四个相机时的计算方式 1：对角线交点  2：中线交点
		*/
		long GetParam(SciVarArray *selPointsNameArray, SciVarArray *selAnglesNameArray, SciVarArray *filesPathArray, bool *anticlockwise,
			int *referCamNum, bool *referCamCalState, int *ureferCamNum, bool *ureferCamCalState, int *oneCamModelEum,int *mulRCamMethod, int *mulUCamMethod);


		/*Function:执行函数
		*Input:
		      pointsArray: 输入的所有参考点
			  pointsNameArray:输入所有参考点对应的参数名
		      anglesArray: 输入的所有参考角度（配合前面选中的名称获取相应的值进行计算）
			  anglesNameArray:输入的所有参考角度对应的参数名
		*Output:
		      offsetX:   最终的x偏移
			  offsetY：  最终的y偏移
			  offsetA:   最终的角度偏移

		*/
		long Execute(SciPointArray &pointsArray,SciVarArray &pointsNameArray,SciVarArray &anglesArray,SciVarArray &anglesNameArray,
			         SciVar *offsetX,SciVar *offsetY,SciVar *offsetA);



	};
}