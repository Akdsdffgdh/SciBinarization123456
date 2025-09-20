/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视软件有限公司
Version:        v2.2.1605.0
Date:           2016.04.26
Description:    导出特征匹配函数接口
History:
v2.2.1605.0
1.修改类名为SciFeatureMatch
2.将接口分为两个类
3.修改函数接口
Ling  Cao       2016/04/26  v2.2.1605.0   revise this model.
*************************************************/
#pragma once
#include "SciData.h"

enum SciDetectorMethod
{
	SCI_FEATUREMATCH_DETECTOR_STABLE = 0,
	SCI_FEATUREMATCH_DETECTOR_FAST,
	SCI_FEATUREMATCH_DETECTOR_EDGEPOINT
};

enum SciDescriptorMethod
{
	SCI_FEATUREMATCH_DESCRIPTOR_STABLE = 0,
	SCI_FEATUREMATCH_DESCRIPTOR_FAST
};

enum SciMatcherMethod
{
	SCI_FEATUREMATCH_MATCHER_STABLE = 0,
	SCI_FEATUREMATCH_MATCHER_FAST
};

namespace SCIMV //定义名空间
{

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else[]
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciFeatureMatchDlg
	{
	public:
		SciFeatureMatchDlg(void);
		~SciFeatureMatchDlg(void);

	private:
		void *pVar;

	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示特征匹配界面
		Input:
		image	 输入要匹配的图片。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image);
		/**********************************************************************************************
		Function: SetParam
		Description: 设置特征匹配算子参数
		Input:
		templateImage       模板图片
		mask                用来屏蔽区域的mask:支持正矩形、斜矩形、mask类型、多边形、圆、椭圆
		ROI			        匹配图片ROI:支持正矩形、斜矩形、mask类型、多边形、圆、椭圆
		detectorMethod		特征点提取器方法
		可以使用SciData.h中定义的SciDetectorMethod枚举类型。也可以参照以下值进行设定：

		可设置值：0，1， 2
		0 ：SCI_FEATUREMATCH_DETECTOR_STABLE方法
		1 ：SCI_FEATUREMATCH_DETECTOR_FAST方法
		2 : SCI_FEATUREMATCH_DETECTOR_EDGEPOINT方法
		descriptorMethod	特征点描述符生成器方法
		可以使用SciData.h中定义的SciDescriptorMethod枚举类型。也可以参照以下值进行设定：

		可设置值：0， 1
		0 ：SCI_FEATUREMATCH_DESCRIPTOR_STABLE方法
		1 ：SCI_FEATUREMATCH_DESCRIPTOR_FAST方法
		matcherMethod		特征点匹配器方法
		可以使用SciData.h中定义的SciMatcherMethod枚举类型。也可以参照以下值进行设定：

		可设置值：0
		0 ：SCI_FEATUREMATCH_MATCHER_STABLE方法

		sampleStep		    图像采样步伐

		可设置值：1， 2， 4
		1 ：源图像采样
		2 ：源图像1/2采样
		4 ：源图像1/4采样
		scaleRange          尺度范围
		在匹配结果不精确或出现特征点、匹配点不足的情况下，可适当调大尺度范围。

		可设置值：0， 1， 2， 3
		0：[1, 1]
		1：[1/2, 2]
		2：[1/4, 4]
		3：[1/8, 8]
		detectorThreshold	提取器阈值,用于控制特征点数量
		范围：[1, 255]
		matcherThreshold	匹配器阈值，用于控制匹配点数量
		范围：[1, 100]
		matchCount			最大匹配个数

		范围：[1, 10000]
		当设置为100时等效于自动匹配
		Return:                 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciImage &templateImage,
			SciROI &mask,
			SciROI &ROI,
			int detectorMethod,
			int descriptorMethod,
			int matcherMethod,
			int sampleStep,
			int scaleRange,
			int detectorThreshold,
			int matcherThreshold,
			int matchCount);
		/**********************************************************************************************
		Function: SetOriginPosition
		Description: 设置目标点的位置（相对于模板），如果不调用该函数，则默认目标点是模板的中心点
		Input:
		x             目标点的横坐标
		y             目标点的纵坐标
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetOriginPosition(float x, float y);

		/**********************************************************************************************
		Function: GetOriginPosition
		Description: 获取目标点的位置（相对于模板）
		Output:
		x              目标点的横坐标
		y              目标点的纵坐标
		Return: 成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetOriginPosition(float *x, float *y);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取特征匹配算子参数
		Output:
		templateImage       模板图片
		mask                用来屏蔽区域的mask
		ROI			        匹配图片ROI
		detectorMethod		特征点提取器方法
		descriptorMethod	特征点描述符生成器方法
		matcherMethod		特征点匹配器方法
		sampleStep		    图像采样步伐
		scaleRange          尺度范围
		detectorThreshold	提取器阈值
		matcherThreshold	匹配器阈值
		matchCount			最大匹配个数
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciImage *templateImage,
			SciROI *mask,
			SciROI *ROI,
			int *detectorMethod,
			int *descriptorMethod,
			int *matcherMethod,
			int *sampleStep,
			int *scaleRange,
			int *detectorThreshold,
			int *matcherThreshold,
			int *matchCount);
		/************************************************************************
		Function: GetFeaturePoint
		Description: 获取模板图像和匹配图像的特征点
		Output:
		templateFeatureNum      模板图像特征点
		srcImageFeatureNum      匹配图像特征点
		Return: 成功返回0,其他返回值见错误码。
		************************************************************************/
		long GetFeaturePoint(SciFeaturePointArray *templateKeyPoint, SciFeaturePointArray *srcImageKeyPoint);
		/**********************************************************************************************
		Function: Execute
		Description: 匹配图像执行函数
		Input:
		srcImage	     输入匹配图像
		Output:
		center		     输出匹配结果——中心点
		angle		     输出匹配结果——角度
		scale		     输出匹配结果——尺度
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &srcImage, SciPointArray *center, SciVarArray *angle, SciVarArray *scale);
		/**********************************************************************************************
		Function: GetMatchedOriginPosition
		Description: 获取指定点的匹配结果
		调用此函数前必须先调用Execute,并且需要调用SetOriginPosition才有结果。
		Output:
		matchedOrigin       匹配的对象的坐标点
		Return: 成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetMatchedOriginPosition(SciPointArray *matchedOrigin);
	};
	class SCI_DLL_EXPORTS SciFeatureMatch
	{
	public:
		SciFeatureMatch(void);
		~SciFeatureMatch(void);

		/**********************************************************************************************
		Function: SetOriginPosition
		Description: 设置目标点的位置（相对于模板），如果不调用该函数，则默认目标点是模板的中心点
		Input:
		x              目标点的横坐标
		y              目标点的纵坐标
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetOriginPosition(float x, float y);
		/**********************************************************************************************
		Function：CreateTemplate
		Description：创建特征匹配模板
		Input:
		templateImage     模板图像
		mask              用来屏蔽区域的mask:支持正矩形、斜矩形、mask类型、多边形、圆、椭圆
		detectorMethod    特征点提取器方法，可设置值：0，1， 2
											0 ：SCI_FEATUREMATCH_DETECTOR_STABLE方法
											1 ：SCI_FEATUREMATCH_DETECTOR_FAST方法
											2 : SCI_FEATUREMATCH_DETECTOR_EDGEPOINT方法
		descriptorMethod  特征点描述符生成器方法 ，可设置值：0， 1
											0 ：SCI_FEATUREMATCH_DESCRIPTOR_STABLE方法
											1 ：SCI_FEATUREMATCH_DESCRIPTOR_FAST方法
		sampleStep	      图像采样步伐	可设置值：1， 2， 4
											1 ：源图像采样
											2 ：源图像1/2采样
											4 ：源图像1/4采样
		scaleRange        尺度范围可设置值：0， 1， 2， 3
											0：[1, 1]
											1：[1/2, 2]
											2：[1/4, 4]
											3：[1/8, 8]	
		detectorThreshold 提取器阈值 范围：[1, 255]
		Output:
		templateKeyPoint  模板的特征点
		templateDescriptor模板的描述符
		Return:               成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long CreateTemplate(SciImage &templateImage,
			SciROI &mask,
			int detectorMethod,
			int descriptorMethod,
			int sampleStep,
			int scaleRange,
			int detectorThreshold,
			SciFeaturePointArray *templateKeyPoint,
			SciFeatureDescriptor *templateDescriptor
			);
		/**********************************************************************************************
		Function: Match
		Description: 匹配图像
		Input:
		srcImage	      输入匹配图像
		ROI               输入匹配ROI:支持正矩形、斜矩形、mask类型、多边形、圆、椭圆
		matcherMethod	  特征点匹配器方法 可设置值：0 ：SCI_FEATUREMATCH_MATCHER_STABLE方法
		matcherThreshold  匹配器阈值 	范围：[1, 100]
		matchCount		  最大匹配个数 范围：[1, 10000]
		templateKeyPoint  模板的特征点
		templateDescriptor模板的描述符
		Output:
		center		     输出匹配结果——中心点
		angle		     输出匹配结果——角度
		scale		     输出匹配结果——尺度
		Return:成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long Match(SciImage &srcImage,
			SciROI &ROI,
			SciFeaturePointArray &templateKeyPoint,
			SciFeatureDescriptor &templateDescriptor,
			int matcherMethod,
			int matcherThreshold,
			int matchCount,
			SciPointArray *center,
			SciVarArray *angle,
			SciVarArray *scale);
		/**********************************************************************************************
		Function: GetMatchedOriginPosition
		Description: 获取指定点的匹配结果
		Output:
		matchedOrigin           匹配结果
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetMatchedOriginPosition(SciPointArray *matchedOrigin);
		/**********************************************************************************************
		Function: SaveFile
		Description: 保存模板特征点及相关参数
		Input:
		templateImage	     模板图像
		mask				 模板ROI:支持正矩形、斜矩形、mask类型、多边形、圆、椭圆
		filePath			 存储的路径
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long SaveFile(SciImage &templateImage, SciROI &mask, SciVar &filePath);
		/**********************************************************************************************
		Function:LoadFile
		Description:读取模板特征点及相关参数
		Input:
		filePath			 加载模板的路径
		OutPut：
		templateImage		 模板图像
		mask				 模板ROI
		Return:成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long LoadFile(SciImage *templateImage, SciROI *mask, SciVar &filePath);
		/**********************************************************************************************
		Function: GetSrcImgFeature
		Description: 得到匹配图像的特征点
		Input:
		srcImage	      输入匹配图像
		ROI               输入匹配ROI:支持正矩形、斜矩形、mask类型、多边形、圆、椭圆
		Output:
		srcImageKeyPoint  匹配图像的特征点
		Return:成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetSrcImgFeature(SciImage &srcImage, SciROI &ROI, SciFeaturePointArray *srcImageKeyPoint);
	private:
		void *pVar;
	};



}//SCIMV