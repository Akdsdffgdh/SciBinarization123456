#pragma once

/***************************************************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version: 2.2.1605.0           
Date: 2016.4.28        
Description: 导出找边缘类的界面和纯算子
History: 
Li Zhou 2013/05/03 0.0.0 build this moudle
Li Zhou 2013/05/17 0.0.0 add enumeration SciFindEdgeMethod to SciFindEdgeDlg
Li Zhou 2013/06/04 0.0.0 alter SciData and SciImageWnd
Li Zhou 2013/06/04 1.0.0 finish first version
Chao Luo 2015/05/15      add function ExtractContours and delete other edge functions
Chao Luo 2015/05/16		 refactor the project
Chao Luo 2015/05/16      finish second version

v2.2.1605.0
1、添加错误码：假如第一个参数输入错误，例如超出范围则返回错误码 SCI_ERR_INPARA_1
2、添加标题图标。
3、拆分成界面类和算法类。

Li Le 2016/04/19 v2.2.1605.0   build this model . 
************************************************************************************************************/


#pragma once
#include "SciData.h"
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

namespace SCIMV //定义名空间
{

class SCI_DLL_EXPORTS SciContourExtractionDlg
{
public:
	SciContourExtractionDlg(void);
	~SciContourExtractionDlg(void);
public:

	//显示参数设置对话框
	/**********************************************************************************************
	Function: ShowDialog
	Description:        显示边缘检测界面
	Input: 
	srcImage            输入要处理的图片。
	Return:             成功返回0，其他返回值见错误码。
	**********************************************************************************************/
	long ShowDialog(SciImage &srcImage);

	//设置和获取算子参数
	/**********************************************************************************************
	Function: SetParam
	Description:        设置边缘检测参数
	Input: 
	ROI					感兴趣区域，支持正矩阵、斜矩形、任意形状、mask、无定义五种类型ROI，无定义类型ROI处理整幅图像
	Precision			轮廓提取精度，0表示亚像素精度，1表示像素精度
	extractionMethod    边缘检测方法，0表示sobel找边，1表示canny找边，2表示deriche1找边，3表示deriche2找边，
	4表示lanser1，5表示lanser2，6表示shen
	filterCoeff         滤波系数，范围是[0.1-50]
	lowThreshold        阈值取值的大小，范围是[0-255]
	highThreshold       阈值取值的大小，范围是[0-255]
	minContourLength    最短轮廓长度，范围是[0-100000]
	maxContourLength    最长轮廓长度，范围是[0-100000]
	Return:             成功返回0，其他返回值见错误码。
	**********************************************************************************************/

	long SetParam(SciROI &ROI, int Precision, int extractionMethod, double filterCoeff, int lowThreshold,
		int highThreshold,int minContourLength,int maxContourLength);

	/**********************************************************************************************
	Function: GetParam
	Description:        获取边缘检测参数
	Output: 
	ROI					感兴趣区域，支持正矩阵、斜矩形、任意形状、mask、无定义五种类型ROI，无定义类型ROI处理整幅图像
	Precision			轮廓提取精度，0表示亚像素精度，1表示像素精度
	extractionMethod    边缘检测方法，0表示sobel找轮廓，1表示canny找轮廓，2表示deriche1找轮廓，3表示deriche2找轮廓，
						4表示lanser1找轮廓，5表示lanser2找轮廓，6表示shen找轮廓
	filterCoeff         滤波系数，范围是[0.1-50]
	lowThreshold        阈值取值的大小，范围是[0-255]
	highThreshold       阈值取值的大小，范围是[0-255]
	minContourLength    最短轮廓长度，范围是[0-100000]
	maxContourLength    最长轮廓长度，范围是[0-100000]
	Return:             成功返回0，其他返回值见错误码。
	**********************************************************************************************/

	long GetParam(SciROI *ROI, int *Precision, int *extractionMethod, double *filterCoeff, int *lowThreshold,
		int *highThreshold,int *minContourLength,int *maxContourLength);

	/**********************************************************************************************
	Function: Execute
	Description:       边缘检测执行函数
	Input: 
	srcImage		   输入需要处理的图片
	Output:
	contours           表示边缘检测得到的轮廓
	Return:			   成功返回0，其他返回值见错误码。
	**********************************************************************************************/

	long Execute( SciImage &srcImage,SciContourArray  *contours);

private:

	void *pVar;

};

class SCI_DLL_EXPORTS SciContourExtraction
{
public:
	SciContourExtraction(void);
	~SciContourExtraction(void);

	/**********************************************************************************************
	Function: ExtractContours
	Description:       边缘检测算子
	Input: 
	srcImage		   输入需要处理的图片
	ROI					感兴趣区域，支持正矩阵、斜矩形、任意形状、mask、无定义五种类型ROI，无定义类型ROI处理整幅图像
	Precision			轮廓提取精度，0表示亚像素精度，1表示像素精度
	extractionMethod    边缘检测方法，0表示sobel找边，1表示canny找边，2表示deriche1找边，3表示deriche2找边，
						4表示lanser1，5表示lanser2，6表示shen
	filterCoeff         滤波系数，范围是[0.1-50]
	lowThreshold       阈值取值的大小，范围是[0-255]
	highThreshold      阈值取值的大小，范围是[0-255]
	minContourLength   最短轮廓长度，范围是[0-100000]
	maxContourLength   最长轮廓长度，范围是[0-100000]
	Output:
	contours           表示边缘检测得到的轮廓
	Return:            成功返回0，其他返回见错误码。
	**********************************************************************************************/

	long ExtractContours(SciImage &srcImage, SciROI &ROI, int Precision,
		int extractionMethod, double filterCoeff,
		int lowThreshold, int highThreshold,
		int minContourLength, int maxContourLength,
		SciContourArray  *contours );

	/**********************************************************************************************
	Function: ExtractEdgeImage
	Description:       获取边缘图像
	Input:
	srcImage		   输入需要处理的图片
	ROI					感兴趣区域，支持正矩阵、斜矩形、任意形状、mask、无定义五种类型ROI，无定义类型ROI处理整幅图像
	Precision			轮廓提取精度，0表示亚像素精度，1表示像素精度
	extractionMethod    边缘检测方法，0表示sobel找边，1表示canny找边，2表示deriche1找边，3表示deriche2找边，
	4表示lanser1，5表示lanser2，6表示shen
	filterCoeff         滤波系数，范围是[0.1-50]
	lowThreshold       阈值取值的大小，范围是[0-255]
	highThreshold      阈值取值的大小，范围是[0-255]
	Output:
	dstImage           轮廓图
	Return:            成功返回0，其他返回见错误码。
	**********************************************************************************************/

	long ExtractEdgeImage(SciImage &srcImage, SciROI &ROI, SciImage  *dstImage, int Precision,
		int extractionMethod, double filterCoeff,
		int lowThreshold, int highThreshold
		);

	/**********************************************************************************************
	Function: TrackContours
	Description:       轮廓跟踪
	Input:
	srcImage		   输入需要处理的轮廓图像
	ROI					感兴趣区域，支持正矩阵、斜矩形、任意形状、mask、无定义五种类型ROI，无定义类型ROI处理整幅图像
	minContourLength   最短轮廓长度，范围是[0-100000]
	maxContourLength   最长轮廓长度，范围是[0-100000]
	Output:
	contours           表示边缘检测得到的轮廓
	Return:            成功返回0，其他返回见错误码。
	**********************************************************************************************/
	long TrackContours(SciImage &srcImage,SciROI &ROI, int minContourLength, int maxContourLength, SciContourArray *contours);

};
}






