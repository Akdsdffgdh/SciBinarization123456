/***************************************************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视科技有限公司
Version: v3.1.1901.0
Date: 2018.11.27
Description: 导出二值化的对话框类，实现界面的导出以及纯算子功能函数的导出
History:
Li Zhou 2013/01/28 0.0.0 build this moudle
Li Zhou 2013/05/18 0.0.0 modify the Interface of colorthreshold
Li Zhou 2013/06/04 1.0.0 finish first version
JieYing Zhu 2016/08/08 revised this moudle
: separate one export class into two.
JingYang Ye 2018/03/08 modified this moudle
Quan Tang 2018.11.27 v3.1.1901.0 modified the Interface of colorthreshold
************************************************************************************************************/
#pragma once
#include "SciData.h"
#include "Sci3DData.h"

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
#define SCI_DLL_EXPORTS __at3tribute__((visibility("default")))
#endif

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciColorThresholdDlg
	{
	public:
		SciColorThresholdDlg(void);
		~SciColorThresholdDlg(void);
	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示彩色二值化界面
		Input:
		image    输入要处理的图片。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function: SetParam
		Description: 设置彩色二值化算子参数
		Input:
		ROI                   输入感兴趣区域,支持类型：正矩形、斜矩形、圆形、多边形、椭圆形、圆环形、无定义区域。
		colors				  所有颜色区间组成的二维数组，每一组包含6个值，分别为第一通道的低阈值、第一通道的高阈值、
							  第二通道的低阈值、第二通道的高阈值、第三通道的低阈值以及第三通道的高阈值，且
							  输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		colorSpace            输入彩色二值化颜色空间，0代表RGB，1代表HSL，2代表HSV，3代表HSI
		grayValue             输入灰度值，结果图像中非ROI区域用此灰度值表示。范围[0，255]
		isInColors1			  是否在第一通道区间内
		isInColors2			  是否在第二通道区间内
		isInColors3			  是否在第三通道区间内
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciROI &ROI, Sci2DVarArray &colors, int colorSpace, int grayValue, bool isInChannel1, bool isInChannel2, bool isInChannel3);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取彩色二值化算子参数
		Output:
		ROI                   获取感兴趣区域,支持类型：正矩形、斜矩形、圆形、多边形、椭圆形、圆环形、无定义区域。
		colors				  所有颜色区间组成的二维数组，每一组包含6个值，分别为第一通道的低阈值、第一通道的高阈值、
							  第二通道的低阈值、第二通道的高阈值、第三通道的低阈值以及第三通道的高阈值，且
							  输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		colorSpace            获取彩色二值化颜色空间，0代表RGB，1代表HSL，2代表HSV，3代表HSI
		grayValue             输入灰度值，结果图像中非ROI区域用此灰度值表示。范围[0，255]
		isInColors1			  是否在第一通道区间内
		isInColors2			  是否在第二通道区间内
		isInColors3			  是否在第三通道区间内
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, Sci2DVarArray *colors, int *colorSpace, int *grayValue, bool *isInChannel1, bool *isInChannel2, bool *isInChannel3);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数，根据设置的参数值对输入的彩色图像进行二值化
		Input:
		srcImage           输入的彩色图像
		Output:
		dstImage           彩色图像的二值化结果图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);

	private:
		void* pVar;
	};


	class SCI_DLL_EXPORTS SciColorThreshold
	{
	public:
		SciColorThreshold(void);
		~SciColorThreshold(void);

		/**********************************************************************************************
		Function: ColorThreshold
		Description: 对输入的彩色图像进行二值化，并输出二值化后的图像
		Input:
		srcImage              输入源图像。
		ROI                   输入感兴趣区域,支持类型：正矩形、斜矩形、圆形、多边形、椭圆形、圆环形、无定义区域。
		colors				  所有颜色区间组成的二维数组，每一组包含6个值，分别为第一通道的低阈值、第一通道的高阈值、
							  第二通道的低阈值、第二通道的高阈值、第三通道的低阈值以及第三通道的高阈值，且
							  输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		colorSpace            输入彩色二值化颜色空间，0代表RGB，1代表HSL，2代表HSV，3代表HSI
		grayValue             输入灰度值，结果图像中非ROI区域用此灰度值表示。范围[0，255]
		isInColors1			  是否在第一通道区间内
		isInColors2			  是否在第二通道区间内
		isInColors3			  是否在第三通道区间内
		Output：
		dstImage              输出二值化后的图片
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ColorThreshold(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, Sci2DVarArray &colors, int colorSpace, int grayValue, bool isInChannel1, bool isInChannel2, bool isInChannel3);

		/**********************************************************************************************
		Function: GetColorMap
		Description: 获取一组颜色区间内HSV/HSL/HSV颜色空间立方体图片
		imageType		图像类型
		color			一组颜色区间组成的数组，包含6个值，分别为第一通道的低阈值、第一通道的高阈值、
						第二通道的低阈值、第二通道的高阈值、第三通道的低阈值以及第三通道的高阈值，且
						输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		isInColors1		是否在第一通道区间内
		isInColors2		是否在第二通道区间内
		isInColors3		是否在第三通道区间内
		colorSpace      输入彩色二值化颜色空间1代表HSL，2代表HSV，3代表HSI
		Output：
		colorMap        输出HSV/HSL/HSV颜色空间立方体图片
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetColorMap(SciImage *colorMap, SciImageType imageType, SciVarArray &color, bool isInChannel1, bool isInChannel2, bool isInChannel3, int colorSpace);

		/**********************************************************************************************
		Function: GetColorCubeMesh
		Description: 获取一组颜色区间内RGB颜色空间立方体三角网格
		imageType		图像类型
		color			一组颜色区间组成的数组，包含6个值，分别为第一通道的低阈值、第一通道的高阈值、
						第二通道的低阈值、第二通道的高阈值、第三通道的低阈值以及第三通道的高阈值，且
						输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		isInColors1		是否在第一通道区间内
		isInColors2		是否在第二通道区间内
		isInColors3		是否在第三通道区间内
		Output：
		mesh			输出RGB颜色空间立方体三角网格
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetColorCubeMesh(SciTriangleMesh *mesh, SciImageType imageType, SciVarArray &color, bool isInChannel1, bool isInChannel2, bool isInChannel3);

		/**********************************************************************************************
		Function: GetHistData
		Description: 获取彩色图像一组颜色区间内的直方图数据
		Input:
		srcImage        输入源图像。
		ROI             输入感兴趣区域,支持类型：正矩形、斜矩形、圆形、多边形、椭圆形、圆环形、无定义区域。
		color			一组颜色区间组成的数组，包含6个值，分别为第一通道的低阈值、第一通道的高阈值、
						第二通道的低阈值、第二通道的高阈值、第三通道的低阈值以及第三通道的高阈值，
						输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		colorSpace      输入彩色二值化颜色空间，0代表RGB，1代表HSL，2代表HSV，3代表HSI
		Output：
		histData		输出当前彩色图像三个通道每个灰度级的个数分布情况存储在变量数组里面,长度为3，
						第一通道存储在histData[0]中，第二通道存储在histData[1]中，第三通道存储在histData[2]中，
						当输入源图像类型为SCI_IMAGE_8U时，histData[i]的长度都为256，
						当输入源图像类型为SCI_IMAGE_16U时，histData[i]的长度都为65535，

		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetHistData(SciImage &srcImage, SciROI &ROI, SciVarArray &color, int colorSpace, Sci2DVarArray *histData);

		/**********************************************************************************************
		Function: ExtractColors
		Description: 提取单个overlay中包含的颜色数组
		Input:
		srcImage              输入源图像。
		overlay				  选取的颜色区域，支持矩形、斜矩形、扇形、圆形以及多边形提取
		colorSpace            输入彩色二值化颜色空间，0代表RGB，1代表HSL，2代表HSV，3代表HSI
		Output：
		extractedColors		  从单个overlay中提取的颜色数组
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ExtractColors(SciImage &srcImage, SciOverlay &overlay, int colorSpace, Sci2DVarArray *extractedColors);

		/**********************************************************************************************
		Function: CombineColors
		Description: 对所有的颜色数组进行整合（可先使用ExtractColors函数提取出每个overlay中包含的颜色数组，然后再对
					 所有的颜色数组进行整合）
		Input:
		allExtractedColors              所有overlay中提取的颜色数组
		Output：
		colors						    整合后的颜色数组
		histData    
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long CombineColors(Sci2DVarArray &allExtractedColors, Sci2DVarArray *colors);

	private:
		void* pVar;
	};
}

