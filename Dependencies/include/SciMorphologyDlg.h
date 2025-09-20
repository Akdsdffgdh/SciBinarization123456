//#pragma once
//
//#include "scimorphology_global.h"
//
//class SCIMORPHOLOGY_EXPORT SciMorphology
//{
//public:
//	SciMorphology();
//};

/**********************************************************************************************************/
/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v3.1.1901.0
Date:		2018.12.07
Description:
导出形态学的对话框类，实现界面的导出以及纯算子功能函数的导出
History:
Li Zhou 2013/01/30 0.0.0 build this moudle
Li Zhou 2013/06/01 0.0.0 modify the arrangement of  rows and cols
Li Zhou 2013/06/02 0.0.0 add enumeration SciMorphologyMethod and SciMorphStructureShape to SciMorphologyDlg
Li Zhou 2013/06/04 0.0.0 alter the SciData and SciImageWnd
Li Zhou 2013/06/04 1.0.0 finish first version
v2.2.1605.0
1、添加错误码：假如第一个参数输入错误，例如超出范围则返回错误码 SCI_ERR_INPARA_1
2、添加标题图标。
3、拆分成两个类。

*************************************************/

#pragma once
#include "SciData.h"

enum SciMorphologyMethod
{
	SCI_MORPH_DILATE,
	SCI_MORPH_ERODE,
	SCI_MORPH_OPEN,
	SCI_MORPH_CLOSE,
	SCI_MORPH_GRADIENT,
	SCI_MORPH_TOPHAT,
	SCI_MORPH_BLACKHAT,
	SCI_MORPH_EXTRACTBORDER,
	SCI_MORPH_HITORMISS
};

#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

namespace SCIMV //定义名空间
{
	class SCI_DLL_EXPORTS SciMorphologyDlg
	{
	public:
		SciMorphologyDlg(void);
		~SciMorphologyDlg(void);

	public:
		//显示形态学对话框
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示形态学处理界面
		Input:
		image    输入要处理的图片。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image);
		//设置和获取算子参数
		/**********************************************************************************************
		Function: SetParam
		Description: 设置形态学处理参数
		Input:
		ROI                   感兴趣区域。
		morphMethod           形态学处理方法，0代表膨胀，1代表腐蚀，2代表开运算，3代表闭运算，4代表梯度运算，
		5代表顶帽运算，6代表黑帽运算，7代表提取边缘，8代表击中击不中。
		kernelShape           形态核的形状，0代表矩形，1代表十字形，2代表椭圆。
		rows                  形态核的行数。[1，100]
		cols                  形态核的列数。[1，100]
		anchorX               锚点的x坐标。 [-1-99] -1默认为中心
		anchorY               锚点的y坐标。 [-1-99] -1默认为中心
		iteration             迭代次数。    [0-100]
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int morphMethod, int kernelShape, int rows, int cols, int anchorX, int anchorY, int iteration);
		/**********************************************************************************************
		Function: GetParam
		Description: 获取形态学处理参数
		Output:
		ROI                   感兴趣区域。
		morphMethod           形态学处理方法。
		kernelShape           形态核的形状。
		rows                  形态核的行数。
		cols                  形态核的列数。
		anchorX               锚点的x坐标。
		anchorY               锚点的y坐标。 
		iteration             迭代次数。   
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *morphMethod, int *kernelShape, int *rows, int *cols, int *anchorX, int *anchorY, int *iteration);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		srcImage    输入源图像。
		Output:
		dstImage    输出结果图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);

	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciMorphology
	{
	public:
		SciMorphology(void);
		~SciMorphology(void);

	public:
		//图像处理函数
		/**********************************************************************************************
		Function: Erode
		Description: 腐蚀
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		element     输入形态核
		iteration   迭代次数[0-100]
		Output:
		dstImage    输出腐蚀后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Erode(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMorphStructure &element, int iteration);
		/**********************************************************************************************
		Function: Erode
		Description: 腐蚀
		Input:
		srcRegion    输入源区域，仅支持二值图。
		ROI         感兴趣区域。
		element     输入形态核
		iteration   迭代次数[0-100]
		Output:
		dstRegion    输出腐蚀后的区域。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Erode(SciRegion &srcRegion, SciROI &ROI, SciRegion *dstRegion, SciMorphStructure &element, int iteration);


		/**********************************************************************************************
		Function: Dilate
		Description: 膨胀
		Input:
		srcImage   输入源图像。
		ROI         感兴趣区域。
		element     输入形态核。
		iteration   迭代次数[0-100]
		Output:
		dstImage    输出膨胀后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Dilate(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMorphStructure &element, int iteration);
		/**********************************************************************************************
		Function: Dilate
		Description: 膨胀
		Input:
		srcRegion    输入源区域，仅支持二值图。
		ROI         感兴趣区域。
		element     输入形态核。
		iteration  迭代次数[0-100]
		Output:
		dstRegion    输出膨胀后的区域。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Dilate(SciRegion &srcRegion, SciROI &ROI, SciRegion *dstRegion, SciMorphStructure &element, int iteration);



		/**********************************************************************************************
		Function: Open
		Description: 开运算
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		element     输入形态核。
		iteration   迭代次数[0-100]
		Output:
		dstImage    输出开运算后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Open(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMorphStructure &element, int iteration);
		/**********************************************************************************************
		Function: Open
		Description: 开运算
		Input:
		srcRegion    输入源区域，仅支持二值图。
		ROI         感兴趣区域。
		element     输入形态核。
		iteration   迭代次数[0-100]
		Output:
		dstRegion    输出开运算后的区域。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Open(SciRegion &srcRegion, SciROI &ROI, SciRegion *dstRegion, SciMorphStructure &element, int iteration);


		/**********************************************************************************************
		Function: Close
		Description: 闭运算
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		element     输入形态核。
		iteration   迭代次数[0-100]
		Output:
		dstImage    输出闭运算后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Close(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMorphStructure &element, int iteration);
		/**********************************************************************************************
		Function: Close
		Description: 闭运算
		Input:
		srcRegion    输入源区域，仅支持二值图。
		ROI         感兴趣区域。
		element     输入形态核。
		iteration   迭代次数[0-100]
		Output:
		dstRegion    输出闭运算后的区域。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Close(SciRegion &srcRegion, SciROI &ROI, SciRegion *dstRegion, SciMorphStructure &element, int iteration);


		/**********************************************************************************************
		Function: Gradient
		Description:梯度运算
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		element     输入形态核。
		Output:
		dstImage    输出梯度运算后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Gradient(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMorphStructure &element);
		/**********************************************************************************************
		Function: Gradient
		Description:梯度运算
		Input:
		srcRegion    输入源区域。仅支持二值图
		ROI         感兴趣区域。
		element     输入形态核。
		Output:
		dstRegion    输出梯度运算后的区域。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Gradient(SciRegion &srcRegion, SciROI &ROI, SciRegion *dstRegion, SciMorphStructure &element);


		/**********************************************************************************************
		Function: TopHat
		Description: 顶帽运算
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		element     输入形态核。
		iteration   迭代次数[0-100]
		Output:
		dstImage    输出顶帽运算后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long TopHat(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMorphStructure &element, int iteration);
		/**********************************************************************************************
		Function: TopHat
		Description: 顶帽运算
		Input:
		srcRegion    输入源区域。仅支持二值图
		ROI         感兴趣区域。
		element     输入形态核。
		iteration   迭代次数[0-100]
		Output:
		dstRegion    输出顶帽运算后的区域。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long TopHat(SciRegion &srcRegion, SciROI &ROI, SciRegion *dstRegion, SciMorphStructure &element, int iteration);


		/**********************************************************************************************
		Function: BlackHat
		Description: 黑帽运算
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		element     输入形态核。
		iteration  迭代次数[0-100]
		Output：
		dstImage     输出黑帽运算后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long BlackHat(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMorphStructure &element, int iteration);
		/**********************************************************************************************
		Function: BlackHat
		Description: 黑帽运算
		Input:
		srcRegion    输入源区域。仅支持二值图
		ROI         感兴趣区域。
		element     输入形态核。
		iteration   迭代次数[0-100]
		Output：
		dstRegion     输出黑帽运算后的区域。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long BlackHat(SciRegion &srcRegion, SciROI &ROI, SciRegion *dstRegion, SciMorphStructure &element, int iteration);


		/**********************************************************************************************
		Function: ExtractBorder
		Description:提取边界运算
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		element     输入形态核。
		Output:
		dstImage    输出提取边界后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ExtractBorder(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMorphStructure &element);
		/**********************************************************************************************
		Function: ExtractBorder
		Description:提取边界运算
		Input:
		srcRegion    输入源区域。仅支持二值图
		ROI         感兴趣区域。
		element     输入形态核。
		Output:
		dstRegion    输出提取边界后的区域。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ExtractBorder(SciRegion &srcRegion, SciROI &ROI, SciRegion *dstRegion, SciMorphStructure &element);


		/**********************************************************************************************
		Function: HitOrMiss
		Description:击中或击不中运算
		Input:
		srcImage     输入源图像。
		ROI          感兴趣区域。
		element1     输入形态核1
		element2     输入形态核2，与形态核1互补。
		Output:
		dstImage     输出提取边界后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long HitOrMiss(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMorphStructure &element1, SciMorphStructure &element2);
		/**********************************************************************************************
		Function: HitOrMiss
		Description:击中或击不中运算
		Input:
		srcRegion     输入源区域。仅支持二值图
		ROI          感兴趣区域。
		element1     输入形态核1
		element2     输入形态核2，与形态核1互补。
		Output:
		dstRegion     输出提取边界后的区域。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long HitOrMiss(SciRegion &srcRegion, SciROI &ROI, SciRegion *dstRegion, SciMorphStructure &element1, SciMorphStructure &element2);

	private:
		void *pVar;
	};
}

