#pragma once

#include "stdafx.h"
#include "SciData.h"
#include "Sci3DData.h"

enum CompareType
{
	SCI_CLEAR_EQ = 0,
	SCI_CLEAR_GT,
	SCI_CLEAR_GE,
	SCI_CLEAR_LT,
	SCI_CLEAR_LE,
	SCI_CLEAR_NE
};

enum GradType
{
	SCI_SOBEL_X = 0,
	SCI_SOBEL_Y,
	SCI_SOBEL,
	SCI_SCHARR_X,
	SCI_SCHARR_Y,
	SCI_SCHARR,
	SCI_LAPLAICAN
};

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else

#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DImageMathematics
	{
	public:
		Sci3DImageMathematics();
		~Sci3DImageMathematics();
		/**********************************************************************************************************************
		Function:SciRangeImageAdd
		Description:对两幅图像在指定位置与角度上对相应真实高度进行相加操作
		dst(i,j) = src1(i,j) + src1(i,j)
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage1					源图像1 (为空返回错误码)
		srcRangeImage2					源图像2（为空返回错误码）
		offsetPoint						偏移点
		//偏移的基准点是两幅图像的左上角点，即源图像2起始点在源图像1上的位置,越界会返回参数1错误
		angle							角度
		//对第二幅图像进行旋转，旋转基准点是源图像2的左上角点，逆时针方向，范围0-360
		Output:
		dstRangeImage					结果图（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		***********************************************************************************************************************/
		long RangeImageAdd(SciRangeImage &srcRangeImage1, SciRangeImage &srcRangeImage2, SciRangeImage *dstRangeImage, SciPoint &offsetPoint, float angle);
		/**********************************************************************************************************************
		Function:SciRangeImageSub
		Description:对两幅图像对应位置的真实高度进行相减操作
		dst(i,j) = src1(i,j) - src2(i,j)
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage1					源图像1 (为空返回错误码)
		srcRangeImage2					源图像2（为空返回错误码）
		offsetPoint						偏移点
		//偏移的基准点是两幅图像的左上角点，即源图像2起始点在源图像1上的位置,越界会返回参数1错误
		angle							角度
		//对第二幅图像进行旋转，旋转基准点是图像2的左上角点，逆时针方向
		Output:
		dstRangeImage					结果图（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		***********************************************************************************************************************/
		long RangeImageSub(SciRangeImage &srcbRangeImage, SciRangeImage &srcfRangeImage, SciRangeImage *dstRangeImage, SciPoint &offsetPoint, float angle);
		/**********************************************************************************************************************
		Function:SciRangeImageMul
		Description:对两幅图像对应位置的真实高度进行相乘操作
		dst(i,j) = src1(i,j) * src2(i,j)
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage1					源图像1 (为空返回错误码)
		srcRangeImage2					源图像2（为空返回错误码）
		offsetPoint						偏移点
		//偏移的基准点是两幅图像的左上角点，即第二张图像起始点在第一张图像上的位置,越界会返回参数1错误
		angle							角度
		//对第二幅图像进行旋转，旋转基准点是图像2的左上角点，逆时针方向
		Output:
		dstRangeImage					结果图（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		***********************************************************************************************************************/
		long RangeImageMul(SciRangeImage &srcRangeImage1, SciRangeImage &srcRangeImage2, SciRangeImage *dstRangeImage, SciPoint &offsetPoint, float angle);
		/**********************************************************************************************************************
		Function:SciRangeImageDiv
		Description:对两幅图像对应位置的真实高度进行相除操作
		dst(i,j) = src1(i,j) / src2(i,j)
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage1					源图像1 (为空返回错误码)
		srcRangeImage2					源图像2（为空返回错误码）
		offsetPoint						偏移点
		//偏移的基准点是两幅图像的左上角点，即第二张图像起始点在第一张图像上的位置,越界会返回参数1错误
		angle							角度
		//对第二幅图像进行旋转，旋转基准点是图像2的左上角点，逆时针方向
		Output:
		dstRangeImage					结果图（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		***********************************************************************************************************************/
		long RangeImageDiv(SciRangeImage &srcRangeImage1, SciRangeImage &srcRangeImage2, SciRangeImage *dstRangeImage, SciPoint &offsetPoint, float angle);
		/**********************************************************************************************************************
		Function:SciRangeImageAtan2
		Description:对两幅图像对应位置的真实高度进行反正切操作
		dst(i,j) = atan(src2(i,j) / src1(i,j))
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage1					源图像1 (为空返回错误码)
		srcRangeImage2					源图像2（为空返回错误码）
		offsetPoint						偏移点
		//偏移的基准点是两幅图像的左上角点，即第二张图像起始点在第一张图像上的位置,越界会返回参数1错误
		angle							角度
		//对第二幅图像进行旋转，旋转基准点是图像2的左上角点，逆时针方向
		Output:
		dstRangeImage					结果图（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		***********************************************************************************************************************/
		long RangeImageAtan2(SciRangeImage &srcRangeImage1, SciRangeImage &srcRangeImage2, SciRangeImage *dstRangeImage, SciPoint &offsetPoint, float angle);
		/**********************************************************************************************************************
		Function:SciRangeImageMin
		Description:对两幅图像对应位置的真实高度进行最小值操作
		dst(i,j) = min(src1(i,j), src2(i,j))
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage1					源图像1 (为空返回错误码)
		srcRangeImage2					源图像2（为空返回错误码）
		offsetPoint						偏移点（第二张图像起始点在第一张图像上的位置,越界会返回参数1错误）
		//偏移的基准点是两幅图像的左上角点，即第二张图像起始点在第一张图像上的位置,越界会返回参数1错误
		angle							角度
		//对第二幅图像进行旋转，旋转基准点是图像2的左上角点，逆时针方向
		Output:
		dstRangeImage					结果图（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		***********************************************************************************************************************/
		long RangeImageMin(SciRangeImage &srcRangeImage1, SciRangeImage &srcRangeImage2, SciRangeImage *dstRangeImage, SciPoint &offsetPoint, float angle);
		/**********************************************************************************************************************
		Function:SciRangeImageMax
		Description:对两幅图像对应位置的真实高度进行最大值操作
		dst(i,j) = max(src1(i,j), src2(i.j))
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage1					源图像1 (为空返回错误码)
		srcRangeImage2					源图像2（为空返回错误码）
		offsetPoint						偏移点 （第二张图像起始点在第一张图像上的位置,越界会返回参数1错误）
		//偏移的基准点是两幅图像的左上角点，即第二张图像起始点在第一张图像上的位置,越界会返回参数1错误
		angle							角度
		//对第二幅图像进行旋转，旋转基准点是图像2的左上角点，逆时针方向
		Output:
		dstRangeImage					结果图（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		***********************************************************************************************************************/
		long RangeImageMax(SciRangeImage &srcRangeImage1, SciRangeImage &srcRangeImage2, SciRangeImage *dstRangeImage, SciPoint &offsetPoint, float angle);
		/**********************************************************************************************
		Function: RangeImageCompare
		Description: 对两幅图像对应位置的高度进行比较操作。
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage1					源图像1 (为空返回错误码)
		srcRangeImage2					源图像2（为空返回错误码）
		offsetPoint						偏移点
		//偏移的基准点是两幅图像的左上角点，即第二张图像起始点在第一张图像上的位置,越界会返回参数1错误
		angle							角度
		//对第二幅图像进行旋转，旋转基准点是图像2的左上角点，逆时针方向
		CompareType						比较类型：
										0：SCI_CLEAR_EQ,源图像1等于源图像2的高度点置setValue；
										1：SCI_CLEAR_GT,源图像1大于源图像2的高度点置setValue；
										2：SCI_CLEAR_GE,源图像1大于或等于源图像2的高度点置setValue；
										3：SCI_CLEAR_LT,源图像1小于源图像2的高度点置setValue；
										4：SCI_CLEAR_LE,源图像1小于或等于源图像2的高度点置setValue；
										5：SCI_CLEAR_NE，源图像1不等于源图像2的高度点置setValue;
		setValue						常量值
		Output:
		dstImage						比较操作后的图像(未置于setValue的位置，保留被比较图像src1的信息,结果图像数据类型会变换为32F，即真实高度运算后的值)。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long RangeImageCompare(SciRangeImage &srcRangeImage1, SciRangeImage &srcRangeImage2, SciRangeImage *dstRangeImage, SciPoint &offsetPoint, float angle, int compareType, double setValue);
		/**********************************************************************************************
		Function: SciRangeImageAddConst
		Description: 将图像真实高度值和一个高度值常量进行加操作。
		dst(i,j) = src(i,j) + offSetValue
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage					输入源图像
		ROI								ROI区域，支持ROI的类型包括包括：无定义ROI、正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask类型;
		OffsetValue						高度值常量
		Output:
		dstRangeImage					输出加操作后的图像（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long RangeImageAddConst(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, double OffsetValue);
		/**********************************************************************************************
		Function: SciRangeImageGain
		Description: 将图像真实高度值和一个增益值进行乘操作。
		dst(i,j) = src(i,j) * gainValue
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage					输入源图像
		ROI								ROI区域，支持ROI的类型包括包括：无定义ROI、正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask类型;
		gainValue						增益值常量
		Output:
		dstRangeImage					输出操作后的图像（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long RangeImageGain(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, double gainValue);
		/**********************************************************************************************
		Function: SciRangeImageAbs
		Description: 将图像进行绝对值操作。
		dst(i,j) = abs(src(i,j))
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage					输入源图像
		ROI								ROI区域，支持ROI的类型包括包括：无定义ROI、正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask类型;
		Output:
		dstRangeImage					输出操作后的图像（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long RangeImageAbs(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage);
		/**********************************************************************************************
		Function: SciRangeImageCos
		Description: 将图像进行余弦操作。
		dst(i,j) = cos(src(i,j))
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage					输入源图像
		ROI								ROI区域，支持ROI的类型包括包括：无定义ROI、正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask类型;
		Output:
		dstRangeImage					输出操作后的图像（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long RangeImageCos(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage);
		/**********************************************************************************************
		Function: SciRangeImageSin
		Description: 将图像进行正弦操作。
		dst(i,j) = sin(src(i,j))
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage					输入源图像
		ROI								ROI区域，支持ROI的类型包括包括：无定义ROI、正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask类型;
		Output:
		dstRangeImage					输出操作后的图像（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long RangeImageSin(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage);
		/**********************************************************************************************
		Function: SciRangeImagePow
		Description: 将图像进行指数操作。
		dst(i,j) = pow(src(i,j), PowValue)
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值
		Input:
		srcRangeImage					输入源图像
		ROI								ROI区域，支持ROI的类型包括包括：无定义ROI、正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask类型;
		PowValue						指数值常量
		Output:
		dstRangeImage					输出操作后的图像（结果图像数据类型会变换为32F，即真实高度运算后的值）
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long RangeImagePow(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, double PowValue);
		/**********************************************************************************************
		Function: RangeImageMaxMin
		Description: 返回图像的最大值与最小值，同时输出最大最小值位置。
		//目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		//支持不同数据类型、不同分辨率与偏移的图像间的运算 
		//图像操作的对象有一个是无效值，结果就为无效值,若过计算结果数值为无穷大或者NAN便置为无效值
		Input:
		srcRangeImage					输入源图像
		ROI								ROI区域，支持ROI的类型包括包括：无定义ROI、正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask类型;
		Output: 
		pmax							区域最大值位置
		pmin							区域最小值位置
		max								区域最大高度值
		min								区域最小高度值
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long RangeImageMaxMin(SciRangeImage &srcRangeImage, SciROI &ROI, SciPoint *pmax, SciPoint *pmin, double *max, double *min);
		///**********************************************************************************************
		//Function: SciRangeImageGrad
		//Description: 将图像x或y方向相邻位置进行梯度操作。
		////目前数据类型支持包括8U,8S,16U,16S,32S,32F,64F
		////支持不同数据类型、不同分辨率与偏移的图像间的运算
		////图像操作的对象有一个是无效值，结果就为无效值
		//Input:
		//srcRangeImage					输入源图像
		//ROI								ROI区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环类型（ROI外部填充0，图像边界填充0进行ROI内部的梯度计算）;
		//method                          （所有方法图像边缘梯度和ROI边缘的梯度值无意义，无效值的位置结果梯度值用无效值填充，无效值点填充0即不参与有效点的梯度计算）
		//								SCI_SOBEL_X：sobel算子求x方向梯度图
		//								SCI_SOBEL_Y: sobel算子求y方向梯度图
		//								SCI_SOBEL: X 、Y方向梯度图绝对值相加
		//								(暂未支持以下方法)
		//								SCI_SCHARR_X: 改进sobel算子求x方向梯度图
		//								SCI_SCHARR_Y: 改进sobel算子求y方向梯度图
		//								SCI_SCHARR: X 、Y方向梯度图0.5权重相加
		//								SCI_LAPLAICAN: laplacian算子求梯度图

		//Output:
		//dstRangeImage					输出操作后的图像（结果图像数据类型会变换为32F，即真实高度运算后的值）
		//Return: 成功返回0，其他返回值见错误码。
		//**********************************************************************************************/
		//long RangeImageGrad(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int method);
		/****************************************************************************************************
		Function:RangeImageAffine
		Description:图像仿射变换，由初始3点和目标3点构成对应的3个点对进行变换。
		Input:
		srcRangeImage					源图
		srcPair							源图3点
		dstPair							目标3点
		Output:
		dstRangeImage					仿射变换图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long RangeImageAffine(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage, SciPointArray &srcPair, SciPointArray &dstPair);
		/****************************************************************************************************
		Function:RangeImagePerspective
		Description:图像透视变换，由初始4点和目标4点构成对应的4个点对进行变换。
		Input:
		srcRangeImage					源图
		srcPair							源图4点
		dstPair							目标4点
		Output:
		dstRangeImage					透视变换图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long RangeImagePerspective(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage, SciPointArray &srcPair, SciPointArray &dstPair);
		/****************************************************************************************************
		Function:RangeImageWrap
		Description:图像极坐标变换，指定变换的中心点，越界部分用无效值填充。
		Input:
		srcRangeImage					源图
		center							指定变换中心点
		Output:
		dstRangeImage					极坐标变换图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long RangeImageWrap(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage, SciPoint &center);
		/****************************************************************************************************
		Function:RangeImageUnWrap
		Description:图像极坐标逆变换，指定变换的中心点和结果图像尺寸，超出逆变换的部分随机填充值。
		Input:
		srcRangeImage					源图
		center							指定变换中心点
		size							输出图像大小
		Output:
		dstRangeImage					极坐标逆变换图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long RangeImageUnWrap(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage, SciPoint &center, SciPoint &size);

		private:
			void* pVar;
	};
}