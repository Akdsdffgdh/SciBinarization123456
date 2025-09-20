//#pragma once
/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v2.2.1605.0
Date:		2016.04.19
Description:
导出Blob分析的对话框类及算子类，实现界面的导出以及纯算子功能函数的导出
History:

v2.2.1605.0
1、添加错误码：假如第一个参数输入错误，例如超出范围则返回错误码 SCI_ERR_INPARA_1
2、添加标题图标。
3、拆分成界面类和算法类。
4、添加输出特征。

Long Guo 2013/6/24  v0.0.0.0      build this moudle
Shan Mao 2016/06/24 v2.2.1605.0   revise this model.
*************************************************/

#pragma once

#include "SciData.h"

#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif


enum SciBlobResultType
{
	SCI_BLOB_AREA = 0,
	SCI_BLOB_CENTERX, //中心
	SCI_BLOB_CENTERY,
	SCI_BLOB_FOCUSX,  //重心
	SCI_BLOB_FOCUSY,
	SCI_BLOB_ORIENT,
	SCI_BLOB_ASPECT,  //宽长比
	SCI_BLOB_HOLE,
	SCI_BLOB_ANGLE,
	SCI_BLOB_WIDTH,   //最小外接矩形的宽
	SCI_BLOB_HEIGHT,  //最小外接矩形的高
	SCI_BLOB_CONTLENGHT,   //区域轮廓长度
	SCI_BLOB_COMPACTNESS,  //紧凑度
	SCI_BLOB_HU1,
	SCI_BLOB_HU2,
	SCI_BLOB_HU3,
	SCI_BLOB_HU4,
	SCI_BLOB_HU5,
	SCI_BLOB_HU6,
	SCI_BLOB_GEOSYMMETRY,
	SCI_BLOB_CFDISTANCE,
	SCI_BLOB_RECT1CENTERX,
	SCI_BLOB_RECT1CENTERY,
	SCI_BLOB_RECT1WIDTH,
	SCI_BLOB_RECT1HEIGHT,
	SCI_BLOB_RECT1ASPRCT,

	//
	SCI_BLOB_BOUNDARY_DIFFERENCE,
	SCI_BLOB_DIFFERENCE
}; // blob分析结果输出类型定义


enum SciBlobGreyType
{
	SCI_BLOB_WHITE = 0,
	SCI_BLOB_BLACK,
	SCI_BLOB_GREY
}; // blob分析检测对象类型


/*
算子界面对话框的导出类，给用户使用
*/

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciBlobAnalysisDlg
	{
	public:
		SciBlobAnalysisDlg(void);
		~SciBlobAnalysisDlg(void);

	public:
		/******************************************************************************************************************
		函数：SetParam
		功能：设置参数
		参数：
		ROI              : 输入感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		greyType         : 输入处理灰度类型。0表示白色区域，1表示黑色区域、其它灰度区域，范围：[0，2]
		thresholdMethod  : 输入二值化的方式 ，范围：[0，2]
		blockSize        ：输入二值化滤波核大小，范围：[3，39]，只能是奇数
		lowerThreshold   : 输入低阈值
		upperThreshold   : 输入高阈值
		morphologyMethod : 输入形态学中运算方式：膨胀、腐蚀、开运算或闭运算，范围：[0，3]
		iteration        : 输入形态学中膨胀、腐蚀、开运算或闭运算次数，范围：[0，100]
		rows	         : 输入形态学滤波核行数，范围：[3，100]
		cols	         : 输入形态学滤波核列数，范围：[3，100]
		ignoreBoundary   : 输入是否忽略边界
		blobFilter       ：输入是否进行Blob筛选
		minValue         : 输入对应特征序号的最小值，数组长度不定，数组中某一个数超出范围将返回错误码，详情请查看说明书。
		maxValue         : 输入对应特征序号的最大值，数组长度不定，数组中某一个数超出范围将返回错误码，详情请查看说明书。
		IsScreenArray    : 输入判断各个筛选因子是否生效，数组长度不定，输入对应需要筛选的特征序号，序号范围为[0，27]。
		fillHole         : 输入填充洞
		resultType       : 输入排序条目索引,范围为[0,25]。具体类型见枚举型SciBlobResultType
		sortDirection    : 输入排序方向，范围：[0，10]
		返回值：正确返回0，错误返回其他值；
		******************************************************************************************************************/
		long SetParam(SciROI &ROI,
			int greyType,
			int thresholdMethod,
			int blockSize,
			int lowerThreshold,
			int upperThreshold,
			int morphologyMethod,
			int iteration,
			int rows,
			int cols,
			bool ignoreBoundary,
			bool blobFilter,
			SciVarArray &minValue,
			SciVarArray &maxValue,
			SciVarArray &IsScreenArray,
			bool fillHole,
			int resultType,
			int sortDirection);

		/******************************************************************************************************************
		Function: GetParam
		Description: 得到参数
		Output:
		ROI               输出感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		greyType          输出处理灰度类型。0表示白色区域，1表示黑色区域、其它灰度区域
		thresholdMethod   输出二值化的方式，现在只支持手动二值化
		blockSize         输出局部自适应二值化邻域块大小
		lowerThreshold    输出低阈值
		upperThreshold    输出高阈值
		morphologyMethod  输出形态学中运算方式：膨胀、腐蚀、开运算或闭运算
		iteration         输出形态学中膨胀、腐蚀、开运算或闭运算次数.
		rows	          输出形态学滤波核行数
		cols	          输出形态学滤波核列数
		ignoreBoundary    输出是否忽略边界
		blobFilter        输出是否进行Blob筛选
		minValue          输出所有筛选因子最小值
		maxValue          输出所有筛选因子最大值
		IsScreenArray     输出判断各个筛选因子是否生效
		fillHole          输出填充洞
		resultType        输出结果类型(用于排序)
		sortDirection     输出排序方向
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetParam(SciROI *ROI,
			int *greyType,
			int *thresholdMethod,
			int *blockSize,
			int *lowerThreshold,
			int *upperThreshold,
			int *morphologyMethod,
			int *iteration,
			int *rows,
			int *cols,
			bool *ignoreBoundary,
			bool *blobFilter,
			SciVarArray *minValue,
			SciVarArray *maxValue,
			SciVarArray *IsScreenArray,
			bool *fillHole,
			int *resultType,
			int *sortDirection);

		/******************************************************************************************************************
		Function: ShowDialog
		Description      显示界面
		Input:
		image       输入图象
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long ShowDialog(SciImage &image);

		/******************************************************************************************************************
		Function: Execute
		Description              执行函数
		Input:
		image                输入图象
		Output:
		dstimage             输出 结果图像
		dstRegionArray       输出 区域
		area                 输出 面积
		centerPoint          输出 中心点坐标
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long Execute(SciImage &image, SciImage *dstimage, SciRegionArray* dstRegionArray, SciVarArray* area, SciPointArray* centerPoint);

		/******************************************************************************************************************
		Function: GetResult
		Description: 根据输出结果的类型获取对应的值数组,此函数是对BlobAnalysis分析结果的补充
		Input:
		resultType          输入 结果类型序号，序号范围为[0，25]
		Output:
		resultArray         输出 结果数组
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetResult(int resultType, SciVarArray* resultArray);

	
	private:
		void *pVar;
	};

	class __declspec(dllexport) SciBlobAnalysis
	{
	public:
		SciBlobAnalysis(void);
		~SciBlobAnalysis(void);
	public:

		/******************************************************************************************************************
		Function: BlobAnalysis
		Description: blob分析算子（与逻辑）
		Input:
		preprocessedImage    输入 二值化后的图像，建议使用8U二值图，速度会更快，ROI外必须为黑色
		ROI                  输入感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		minValue             输入对应特征序号的最小值，数组长度不定，数组中某一个数超出范围将返回错误码，详情请查看说明书。
		maxValue             输入对应特征序号的最大值，数组长度不定，数组中某一个数超出范围将返回错误码，详情请查看说明书。
		featureType			 输入判断各个筛选因子是否生效，数组长度不定，输入对应需要筛选的特征序号，序号范围为[0，25]。
		fillHole             是否填充孔洞
		ignoreBoundary       是否忽略边界上的对象
		Output:
		dstBlobArray         输出blob区域数组
		resultArray			 输出轮廓特征矩阵
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long BlobAnalysis(SciImage &preprocessedImage,
			SciROI &ROI,
			SciVarArray &minValue,
			SciVarArray &maxValue,
			SciVarArray &featureType,
			bool fillHole,
			bool ignoreBoundary,		
			SciRegionArray *dstBlobArray,
			SciMatrix   *resultArray);

		/******************************************************************************************************************
		Function: BlobAnalysis
		Description: blob分析算子（ROI阵列）
		Input:
		preprocessedImage    输入 二值化后的图像，建议使用8U二值图，速度会更快，ROI外必须为黑色
		ROIArray             输入感兴趣区域数组，不允许出现重叠区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形以及mask七种类型ROI
		minValue             输入对应特征序号的最小值，数组长度不定，数组中某一个数超出范围将返回错误码，详情请查看说明书。
		maxValue             输入对应特征序号的最大值，数组长度不定，数组中某一个数超出范围将返回错误码，详情请查看说明书。
		featureType			 输入判断各个筛选因子是否生效，数组长度不定，输入对应需要筛选的特征序号，序号范围为[0，25]。
		fillHole             是否填充孔洞
		ignoreBoundary       是否忽略边界上的对象
		Output:
		dstBlobArray         输出blob区域数组
		resultArray			 输出轮廓特征矩阵，最后一列特征值为roi序号，表示当前区域为该roi下的区域
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long BlobAnalysis(SciImage &preprocessedImage,
			SciROIArray &ROIArray,
			SciVarArray &minValue,
			SciVarArray &maxValue,
			SciVarArray &featureType,
			bool fillHole,
			bool ignoreBoundary,
			SciRegionArray *dstBlobArray,
			SciMatrix   *resultArray);
		/******************************************************************************************************************
		Function: GetBlobArray
		Description: 得到所有blob的区域
		Input:
		preprocessedImage    输入二值化后的图像，建议使用8U二值图，速度会更快，ROI外必须为黑色
		ROI                输入感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		fillHole           是否填充孔洞
		ignoreBoundary     是否忽略边界上的对象
		Output:
		dstBlobArray         输出blob区域数组
			
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetBlobArray(SciImage &preprocessedImage, SciROI &ROI, bool fillHole, bool ignoreBoundary, SciRegionArray *dstBlobArray);

		/******************************************************************************************************************
		Function: GetBlobArray
		Description: 对二值化后的preprocessedImage，依据边界灰度差值和灰度差值筛选条件再筛选，得到筛选后的blob的区域
		Input:
		srcImage             输入原图
		preprocessedImage    输入二值化后的图像，建议使用8U二值图，速度会更快，ROI外必须为黑色
		ROI                输入感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		minvalue           特征最小值，比特征最大值小，输入8U图像时，取值范围[-255，255]，输入16U图像时，取值范围[-65535，65535]。
		maxValue           特征最大值，输入8U图像时，取值范围[-255，255]，输入16U图像时，取值范围[-65535，65535]
		featuretype        筛选条件，只能选择 26，27，ignoreBoundary为true时不能选择26
		fillHole           是否填充孔洞
		ignoreBoundary     是否忽略边界上的对象
		Output:
		dstBlobArray         输出blob区域数组

		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetBlobArray(SciImage &srcImage, SciImage &preprocessedImage, SciROI &ROI, SciVarArray &minvalue, SciVarArray &maxValue,
			SciVarArray &featuretype, bool fillHole, bool ignoreBoundary, SciRegionArray *dstBlobArray);
		/******************************************************************************************************************
		Function: GetBlobArray
		Description: 对blob区域数组，依据边界灰度差值和灰度差值筛选条件再筛选，得到筛选后的blob的区域
		Input:
		srcImage           输入原图
		srcBlobArray       输入待筛选的blob区域数组
		ROI                输入感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		minvalue           特征最小值，比特征最大值小，输入8U图像时，取值范围[-255，255]，输入16U图像时，取值范围[-65535，65535]。
		maxValue           特征最大值，输入8U图像时，取值范围[-255，255]，输入16U图像时，取值范围[-65535，65535]
		featuretype        筛选条件，只能选择 26，27，ignoreBoundary为true时不能选择26
		fillHole           是否填充孔洞
		ignoreBoundary     是否忽略边界上的对象
		Output:
		dstBlobArray         输出blob区域数组

		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetBlobArray(SciImage &srcImage, SciRegionArray &srcBlobArray, SciROI &ROI, SciVarArray &minvalue, SciVarArray &maxValue,
			SciVarArray &featuretype, bool fillHole, bool ignoreBoundary, SciRegionArray *dstBlobArray);


		/******************************************************************************************************************
		Function: GetBlobImage
		Description: 得到blob图像
		Input:
		blobArray    输入blob区域数组
		Output:
		dstImage           轮廓二值图像

		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetBlobImage(SciRegionArray &blobArray, SciImage *dstImage);

		/******************************************************************************************************************
		Function: GetBlobFeature
		Description: 计算blob区域特征
		Input:
		blobArray		  输入blob区域数组
		featureType       输入需要计算的特征类型序号，序号范围为[0，25]
		Output:
		featureArray       输出blob特征矩阵

		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetBlobFeature(SciRegionArray &blobArray,
			SciVarArray &featureType,
			SciMatrix *featureArray);


		/******************************************************************************************************************
		Function: BlobFilter
		Description: blob筛选算子
		Input:
		blobArray		  输入blob区域数组
		featureArray      输入轮廓特征矩阵
		featureType       输入需要筛选的特征类型序号，序号范围为[0，25]
		minValue          最小值
		maxValue          最大值
		Output:
		resultArray      输出blob特征矩阵
		dstBlobArray     输出blob区域数组
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long BlobFilter(SciRegionArray &blobArray,
			SciMatrix   &featureArray,
			int  featureType,
			double  minValue,
			double maxValue,
			SciMatrix   *resultArray,
			SciRegionArray *dstBlobArray);

		/******************************************************************************************************************
		Function: GetOrder
		Description: blob分析算子
		Input:
		blobArray        输入blob区域数组
		featureArray     输入轮廓特征矩阵
		resultType       输入用于排序的特征类型序号，序号范围为[0，25]
		sortDirection    排序方向：可选择 0 1 3 4 5 6 7 8 9 10
		Output:
		orderArray       排序后的特征矩阵
		dstBlobArray     输出blob区域数组
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetOrder(SciRegionArray &blobArray,
			SciMatrix   &featureArray,
			int resultType,
			int sortDirection,
			SciMatrix   *orderArray,
			SciRegionArray *dstBlobArray);

		/******************************************************************************************************************
		Function: GetOrder
		Description: blob组合排序算子
		Input:
		blobArray        输入blob区域数组
		featureArray     输入轮廓特征矩阵
		featuretype      输入用于排序的特征类型序号，序号范围为[0，25]
		sortDirection    排序方向：可选择 0 1
		Output:
		orderArray       排序后的特征矩阵
		dstBlobArray     输出blob区域数组
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetOrder(SciRegionArray &blobArray,
			SciMatrix   &featureArray,
			SciVarArray &featuretype,
			SciVarArray &sortDirection,
			SciMatrix   *orderArray,
			SciRegionArray *dstBlobArray);

		/******************************************************************************************************************
		Function: GetFixFeature
		Description: 确定特征阈值算子
		Input:
		blobA      输入需要的blob特征
		blobB     输入不需要的blob特征
		Output:
		fixfeature  特征矩阵数组，每一个矩阵中放入特征序号以及特征最大最小值，一个矩阵中的特征是“与”的关系，矩阵之间是“或”的关系
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/
		long GetFixFeature(SciMatrix& blobA, SciMatrix &blobB, SciMatrixArray *fixfeature);
		/******************************************************************************************************************
		Function: FeatureOr
		Description: 特征逻辑或运算
		Input:
		blob1     输入需要的blob特征区域
		feature1  输入blob1的特征矩阵
		blob2     输入需要的blob特征区域
		feature2  输入blob2的特征矩阵

		Output:
		dstRegionArray  输出或的blob区域
		dstMatrix       输出或的blob特征矩阵
		Return: 成功返回0,其他返回值见错误码；
		******************************************************************************************************************/

		long FeatureOr(SciRegionArray &blob1, SciMatrix &feature1, SciRegionArray &blob2, SciMatrix &feature2, SciRegionArray *dstRegionArray, SciMatrix *dstMatrix);

		

	private:
		void *pVar;
	};

}
