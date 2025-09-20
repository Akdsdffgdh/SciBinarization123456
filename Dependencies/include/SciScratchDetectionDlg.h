#pragma once
#include "SciData.h"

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

	class SCI_DLL_EXPORTS SciScratchDetectionDlg
	{
	public:
		SciScratchDetectionDlg();
		~SciScratchDetectionDlg();
		/**********************************************************************************************
		Function:    ShowDialog
		Description: 显示界面
		Input:
			image	 输入要检测的图片。
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ShowDialog(SciImage &image); 


		/**********************************************************************************************
		Function:    SetParam
		Description: 设置界面参数
		Input:
				ROI				感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
				maxDetectNum	最大需检测的划痕数目，0表示检测所有的
				resizeSize      采样的尺寸，[1-50]，1表示原图， 其他数字表示缩小比例,针对大图，小图建议设置为1
				filterMethod	滤波方法0:均值  1：高斯 2：中值
				kernelSize      滤波核尺寸，[3,127]的奇数
				layerArray      层数组, 注：layerArray下的组名（即className可以为无定义），如果为layerArray，使用layerArray的默认参数
				isIgnore        是否忽略边界，ture:是；边界为ROI的边界
		Return:      成功返回0，其他返回值见错误码

		attention： 当输入图为 8U格式时，二值化的高低阈值方位为：[0,   255],偏移量：[0,   (255/2)],
		            当输入图为16U格式时，二值化的高低阈值方位为：[0, 65535],偏移量：[0, (65535/2)]
					与灰度有关特征的上下阈值与的输入图像的格式保持同步，8U：0-255， 16U：0-65535；  特征-边界灰度差值：8U: [-255,255]. 16U:[-65535, 65535];
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int maxDetectNum, int resizeSize, int filterMethod, int kernelSize, SciScratchLayerArray &layerArray, bool isIgnore);


		/**********************************************************************************************
		Function:    GetParam
		Description: 获取界面参数
		Onput:
			ROI				感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
			maxDetectNum	最大需检测的划痕数目，0表示检测所有的
			resizeSize      采样的尺寸
			filterMethod	滤波方法0:均值  1：高斯 2：中值
			kernelSize      滤波核尺寸，[3,127]的奇数
			layerArray      层数组
			isIgnore        是否忽略边界，true:是
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *maxDetectNum, int *resizeSize, int *filterMethod, int *kernelSize, SciScratchLayerArray *layerArray, bool *isIgnore);


		/**********************************************************************************************
		Function:    Execute
		Description: 执行函数
		Input:
			image				待检测图像
		Output:
			defectRegions       所有划痕对应的区域
			scratchNum          划痕数目
			layerIDs			划痕对应的层序列     长度=划痕数目
			groupIDs            划痕对应的组序列	 长度=划痕数目
			classNames          划痕对应的组序列	 长度=划痕数目
			dstImage			所有划痕区域构成的二值图
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long Execute(SciImage &image, SciRegionArray *defectRegions, int *scratchNum, SciVarArray *layerIDs, SciVarArray *groupIDs, SciVarArray *classNames,SciImage *dstImage = NULL);


		/**********************************************************************************************
		Function:    GetResult
		Description: 获取划痕对应的特征值
		Input:
			resultType		   特征序号，范围[0,30]，具体可以对应SciScratchFeatureType 0:面积  1：长度
		Output:
			resultArray        对应特征的结果，长度=划痕数目
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetResult(int resultType, SciVarArray *resultArray);


		/**********************************************************************************************
		Function:    GetRegion
		Description: 获取指定层，指定组的region
		Input:
			layerID		   层序号，0表示获取所有层对应的结果
			groupID		   组序号，0表示获取指定层的所有组的结果
		Output:
			defectRegion        指定层指定组对应的划痕region，当layer=0时，与执行函数结果一致
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetRegion(int layerID,int groupID,SciRegion *defectRegion);


		/**********************************************************************************************
		Function:    GetRegion
		Description: 获取指定层，指定类的region
		Input:
			layerID		   层序号，0表示获取所有层对应的结果[0,layerArray.Length()]
			className	   类名，All 表示获取指定层对应所有类的结果
		Output:
			defectRegion        指定层指类对应的划痕region，当layer=0时且className="All"时，与执行函数结果一致
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetRegion(int layerID, SciVar &className, SciRegion *defectRegion);//获取指定层，指定类别的region


		/**********************************************************************************************
		Function:    GetOneScratchRegion
		Description: 获取单个划痕的结果
		Input:
			index		   划痕序号[1,scratchNum]scratchNum实际检测出来的划痕数目
		Output:
			defectRegion        指定的划痕region
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetOneScratchRegion(int index,SciRegion *defectRegion);//获取指定划痕的region

	private:
		void *pVar;
	};




	class SCI_DLL_EXPORTS SciScratchDetection
	{
	public:
		SciScratchDetection();
		~SciScratchDetection();
		

		/**********************************************************************************************
		Function: Detect
		Description : 划痕检测
		Input:
			srcImage			输入图像
			ROI					感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
			maxDetectNum        检测划痕的最大数目>=0，为0则全部检测
			resizeSize          采样的尺寸大小 [1-50]，1表示原图， 其他数字表示缩小比例
			filterMethod		滤波方法，“0”均值，“1”高斯，“2“中值，缺省为0
			kernelSize			滤波核大小，[3,127]的奇数， 
			layerArray          层的集合，具体见该类的定义
			isIgnore            是否忽略边界， true:是
		Output:
			defectRegions		输出所有划痕区域
			scratchNum			划痕数目
			layerIDs			划痕的层数序列
			groupIDs			划痕的组别序列
			classNames			划痕的类别名序列
			dstImage			所有划痕区域构成的二值图
		Return		: 成功返回SCI_OK，其他返回值见错误码

		attention： 当输入图为 8U格式时，二值化的高低阈值方位为：[0,   255],偏移量：[0,   (255/2)]，
		            当输入图为16U格式时，二值化的高低阈值方位为：[0, 65535],偏移量：[0, (65535/2)]
					与灰度有关特征的上下阈值与的输入图像的格式保持同步，8U：0-255， 16U：0-65535；  特征-边界灰度差值：8U: [-255,255]. 16U:[-65535, 65535];
		**********************************************************************************************/
		long Detect(SciImage &srcImage, SciROI &ROI, int maxDetectNum, int resizeSize, int filterMethod, int kernelSize, SciScratchLayerArray &layerArray, bool isIgnore,
			SciRegionArray *defectRegions, int *scratchNum, SciVarArray *layerIDs, SciVarArray *groupIDs, SciVarArray *classNames,SciImage *dstImage = NULL);


		/**********************************************************************************************
		Function:    GetDiffImage
		Description: 获取差值图，对应界面类“差值图”按钮

		Output:
		diffImage        差值图
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetDifferImage(SciImage *diffImage);


		/**********************************************************************************************
		Function:    GetThresholdImage
		Description: 获取动态二值化的图，对应界面类“二值图”按钮

		Output:
		threshImage        二值图
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetThresholdImage(SciImage *threshImage);



		/**********************************************************************************************
		Function:    GetResult
		Description: 获取划痕对应的特征值
		Input:
		resultType		   特征序号，范围[0,30]，具体可以对应SciScratchFeatureType 0:面积  1：长度
		Output:
		resultArray        对应特征的结果，长度=划痕数目
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetResult(int resultType, SciVarArray *resultArray);


		/**********************************************************************************************
		Function:    GetRegion
		Description: 获取指定层，指定组的region
		Input:
		layerID		   层序号，0表示获取所有层对应的结果
		groupID		   组序号，0表示获取指定层的所有组的结果
		Output:
		defectRegion        指定层指定组对应的划痕region，当layer=0时，与执行函数结果移植
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetRegion(int layerID, int groupID, SciRegion *defectRegion);

		/**********************************************************************************************
		Function:    GetRegion
		Description: 获取指定层，指定类的region
		Input:
		layerID		   层序号，0表示获取所有层对应的结果[0,layerArray.Length()]
		className	   类名，All 表示获取指定层对应所有类的结果
		Output:
		defectRegion        指定层指类对应的划痕region，当layer=0时且className="All"时，与执行函数结果移植
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetRegion(int layerID, SciVar &className, SciRegion *defectRegion);//获取指定层，指定类别的region

		/**********************************************************************************************
		Function:    GetOneScratchRegion
		Description: 获取当个划痕的结果
		Input:
		index		   划痕序号[1,scratchNum]scratchNum实际检测出来的划痕数目
		Output:
		defectRegion        指定的划痕region
		Return:      成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetOneScratchRegion(int index, SciRegion *defectRegion);//获取指定划痕的region


	private:
		void *pVar;
	};
}



