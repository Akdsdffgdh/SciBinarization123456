
/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视软件有限公司
Version:        v2.2.1605.0
Date:           2016.04.25
Description:    导出灰度匹配函数接口
History:
v2.2.1605.0
1.将接口分为两个类
2.修改函数接口

History:
1.Huihui  Wu     2013/12/21  1.0.0         build this model.
2 Shiyue  Lai    2015/09/02  2.0.0         revise this model.
3.Ling    Cao    2016/04/25  v2.1.1605.0   revise this model.
********************************************************************************/
#pragma once
#include "SciData.h"

#define SCI_DLL_EXPORTS __declspec(dllexport)
namespace SCIMV
{
	class SCI_DLL_EXPORTS SciGreyMatchDlg
	{
	public:
		SciGreyMatchDlg();
		~SciGreyMatchDlg();
		
	private:
		void *pVar;
	public:
		/**********************************************************************************************
		Function:    ShowDialog
		Description: 显示对话框界面。
		Input:image	 源图像
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:    SetParam
		Description: 设置对话框界面参数。
		Input:       templateImage        用作比较的模板图像；
		mask                 用于屏蔽模板图像的mask,mask是选中最终用作模板计算的区域
		ROI                  感兴趣的匹配区域
		minScore             匹配的得分[40,100]
		matchCount           设定匹配的对象的个数[1,100]；
		OverlapRatio         多个匹配目标之间不重叠的距离比值[1,100]；
		startAngle           搜索起始角度[-180,180]；
		angleExtent          角度覆盖范围[0,360]；
		angleStep            角度步长[1,10]；
		pyramidLevel         分解级数；[-1,10] -1表示自动分层
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam(SciImage &templateImage, SciROI &mask, SciROI &ROI, int minScore, int matchCount,
			int overLapRatio, int startAngle, int angleExtent, int angleStep, int pyramidLevel);

		/**********************************************************************************************
		Function:    GetParam
		Description: 获取对话框界面参数。
		Output:      templateImage        用作比较的模板图像；
		mask                 用于屏蔽模板图像的mask,mask是选中最终用作模板计算的区域
		ROI                  感兴趣的匹配区域
		minMatchScore        匹配的得分[40,100]；
		matchCount           匹配的对象的个数[1,100]；
		OverlapRatio         多个目标之间不重叠的距离比值[1,100]；
		startAngle           搜索起始角度[-180,180]；
		angleExtent          搜索角度范围[0,360]；
		angleStep            角度步长[1,10]；
		pyramidLevel         分解级数[-1,7] -1表示自动分层；
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetParam(SciImage *templateImage, SciROI *mask, SciROI *ROI, int *minMatchScore, int *matchCount,
			int *overlapRatio, int *startAngle, int *angleExtent, int *angleStep, int *pyramidLevel);

		/**********************************************************************************************
		Function:     SetOriginPosition
		Description:  设置目标点的位置（相对于模板），如果不调用该函数，则默认目标点是模板的中心点
		Input:
		x              目标点的横坐标
		y               目标点的纵坐标
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetOriginPosition(float x, float y);

		/**********************************************************************************************
		Function:     GetOriginPosition
		Description:  获取目标点的位置（相对于模板），如果不调用该函数，则默认目标点是模板的中心点
		Input:
		x              目标点的横坐标
		y               目标点的纵坐标
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetOriginPosition(float *x, float *y);

		/**********************************************************************************************
		Function:    Execute
		Description: 在输入的图像中利用灰度匹配原理，匹配目标，并输出符合要求的得分、位置和角度
		Input:       srcImage		       输入的图像
		Output:
		matchedCenter           匹配的对象的坐标点
		matchedAngle            匹配的对象的相对旋转角度
		matchedScore            匹配的对象的得分
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &image, SciPointArray *matchedCenter, SciVarArray *matchedAngle, SciVarArray *MatchedScore);

		/**********************************************************************************************
		Function:     GetMatchedOriginPosition
		Description:  获取指定点的匹配结果
		调用次函数前必须先调用Execute,并且需要调用SetOriginPosition才有结果。
		Output:
		matchedOrigin       匹配的对象的坐标点
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetMatchedOriginPosition(SciPointArray *matchedOrigin);
	};


	class SCI_DLL_EXPORTS SciGreyMatch
	{
	public:
		SciGreyMatch(void);
		~SciGreyMatch(void);

		/**********************************************************************************************
		Function:    CreateTemplate
		Description: 对输入的模版图像进行处理，为匹配打下基础
		Input:
		Image                 输入图像
		mask                  模板mask
		pyramidLevel，        分解级数；[-1,10] -1表示自动分层
		Output:
		templateImages       各层模板信息
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long CreateTemplate(SciImage &Image, SciROI &mask, int pyramidLevel, SciImageArray *templateImage);

		/**********************************************************************************************
		Function:    Match
		Description: 在输入的图像中利用灰度匹配原理，匹配目标，并输出符合要求的得分、位置和角度
		Input:       srcImage		       输入的图像
		templateImage         输入各层模板图像
		ROI                   待匹配区域
		minMatchScore         匹配的得分阈值[1,100]；
		matchCount            设定匹配的对象的个数[1,~）；
		overlapRatio          多个目标之间不重叠的距离比值[1,100]；
		startAngle            搜索起始角度[-180,180]；
		angleExtent           搜索角度范围[0,360]；
		angleStep             角度步长[1,10]；
		Output:
		matchedCenter           匹配的对象的坐标点
		matchedAngle            匹配的对象的相对旋转角度
		matchedScore            匹配的对象的得分
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Match(SciImage &srcImage, SciImageArray &templateImage, SciROI &ROI, int minScore, int matchCount,
			int overLapRatio, int startAngle, int angleExtent, int angleStep,
			SciPointArray *matchedCenter, SciVarArray *matchedAngle, SciVarArray *MatchedScore);

		/**********************************************************************************************
		Function:     SetOriginPosition
		Description:  设置目标点的位置（相对于模板），如果不调用该函数，则默认目标点是模板的中心点
		Input:
		x              目标点的横坐标
		y               目标点的纵坐标
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetOriginPosition(float x, float y);

		/**********************************************************************************************
		Function:     GetMatchedOriginPosition
		Description:  获取指定点的匹配结果
		Output:
		matchedOrigin              匹配结果
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetMatchedOriginPosition(SciPointArray *matchedOrigin);
		/**********************************************************************************************
		Function:     GetAutoPyramidLevel
		Description:  获取自动金字塔层数

		Input:
		templateImage     输入的模版图像
		mask              屏蔽模版区域
		
		Output:
		PyramidLevel    金字塔级数

		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetAutoPyramidLevel(SciImage& tempImage, SciROI &mask, int*PyramidLevel);


		/**********************************************************************************************
		Function:    SaveFile
		Description: 将图片和mask存入文件中
		Input:
		templateImage         模板图像
		mask                  模板mask
		Output:
		filePath       文件路径
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SaveFile(SciImage &templateImage, SciROI &mask, SciVar *filePath);

		/**********************************************************************************************
		Function:    LoadFile
		Description: 加载文件读取模板图像和mask
		Input:
		filePath       文件路径
		Output:
		templateImage         模板图像
		mask                  模板mask
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long LoadFile(SciImage *templateImage, SciROI *mask, SciVar &filePath);

	private:
		void *pVar;
	};

}

