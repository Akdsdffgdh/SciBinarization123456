/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v2.2.1610.0          
Date:		2016.10.06       
Description:    
			与图像相关的各种基本操作
History: 
v2.1.1605.0
            1、更改类名。
			2、更改错误码：假如第一个参数输入错误，例如超出范围则返回错误码 SCI_ERR_INPARA_1
			3、更新SciData。
			
v2.2.1610.0 
            1、新增函数Paste	


Shan Mao  2016/04/19 v2.2.1605.0  build this model .
Shan Mao  2016/10/06 v2.2.1610.0  rebuild this model .
Jingya Yi 2018/10/17 v3.0.0000.0  rebuild this model .

V3.1.1901.0
1、合并部分重载函数，主要包括：
	图像与常数的常用运算：加、减、乘、除、开平方；
	图像与常数的逻辑运算：与、或、非、异或；
	如下，以加法为例，将a函数与b函数进行合并，统一采用b函数；
	a、Add(SciImage &srcImage1,SciImage &srcImage2,SciImage *dstImage)
	b、Add(SciImage &srcImage1,SciImage &srcImage2,SciImage *dstImage,SciPoint &offsetPoint,double offsetAngle)
	粘贴操作（paste）与拼接操作（stich）功能部分重叠，用paste替代stich;

2、移除与其他模块重复算子：
	旋转、平移、裁剪、镜像采样函数移至对应模块；

3、新增BITMAP函数转换接口：
	ImageConvertBITMAP

4、新增ROI和Mask接口；
	图像与常数的常用运算：加、减、乘、除、开平方；
	图像与常数的逻辑运算：与、或、非、异或；
	图像与常数的比较运算：最大值、最小值；
Jingya Yi 2018/11/29 v3.1.1901.0  rebuild this model .


*************************************************/

#pragma once


#include "SciData.h"
#define  DLL_EXPORTS

#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

//Image Operator
//#define  SCI_ERR_DIFF_IMAGE_TYPE             1010016          	 //The type of images is difference.表示输入的多张图像位深不一致
//#define  SCI_ERR_DIFF_IMAGE_WIDTH            1010030          	 //The width of images is difference.表示输入的多张图像尺寸不一致
//#define  SCI_ERR_DIFF_IMAGE_HEIGHT           1010031          	 //The height of images is difference.表示输入的多张图像尺寸不一致
//#define  SCI_ERR_DIFF_IMAGE_CHANNEL          1010018          	 //The channel of images is difference.示输入的多张图像通道数不一致
//#define	 SCI_ERR_LENGTH_POINT_ARRAY          1010010       		 //The length of point array is wrong表示点数组长度不对
//#define  SCI_ERR_LENGTH_IMAGE_ARRAY          1010012       		 //The length of SciImageArray is wrong表示图像数组长度不对
//#define  SCI_ERR_UNKNOWN                     1010025          	 //Error unknown  
//#define  SCI_ERR_NOSUPPORTED                 2020101			 //Coefficients with angles are not supported  
//#define  SCI_ERR_PASTE			             2020102			 //error paste.



enum SciCompareType
{
	SCI_CLEAR_EQ = 0,
	SCI_CLEAR_GT,
	SCI_CLEAR_GE,
	SCI_CLEAR_LT,
	SCI_CLEAR_LE,
	SCI_CLEAR_NE
};

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciImageOperation
	{
	public:
		SciImageOperation();
		~SciImageOperation();


		/****************************************************************************************************
		Function:CreateConst
		Description:根据数据常量，创建一个图像。可创建SciImageType中任意类型的图像。不支持SCI_IMAGE_32F和SCI_IMAGE_64F
		Inout:
		    rows		行数
		    cols		列数
		    type		图像类型，取枚举SciImageType    
		    channel		通道数，输入值可为整数1，3，4
		    greyValue	灰度常量值，根据图像的类型决定范围。
						SCI_IMAGE_8U范围【0，255】，SCI_IMAGE_8S范围【-128，127】，SCI_IMAGE_16U范围【0，65535】
						SCI_IMAGE_16S范围【-32768，32767】，SCI_IMAGE_32S范围【-2147483647，2147483647】
						假如是单通道图像，取SciColorRGBA里面第一个值为全图的灰度，假如是三通道图像，constValue为全图的颜色
		Output:
		    dstImage	图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//与TBB无关，无内存复用，可以支持16U
		long CreateConst(SciImage *dstImage, int rows, int cols, SciImageType type, int channel, SciColorRGBA greyValue);

		/****************************************************************************************************
		Function:ImageConveter
		Description:根据图像数据指针，转换图像为SciImage格式，结果图片尺寸与通道与原图像保持一致。是浅拷贝关系！！！
		需要深拷贝，调用此函数后加上SciImage DeepCopy()。
		Input:
		    ImagePata	图像数据指针
			rows		行数
			cols		列数
			type		图像类型，取枚举SciImageType     
		    channel   	结果图像通道数；
			step        图片步长，默认为0，自动设置步长为图片宽度*通道数，也可手动设置图片步长。
		Output:
		    dstImage	目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!支持1,3,4通道   //与TBB无关，无内存复用，
		long ImageConvert(void* srcImageData, SciImage *dstImage, int rows, int cols, SciImageType type, int channel, int step = 0);

		/****************************************************************************************************
		Function:ImageConveterBITMAP
		Description:位图转换函数，转换图像为SciImage格式。
		Input:
		m_hBitmap 	位图句柄
		rows		行数
		cols		列数
		depth       为图像单通道深度，接受输入值为8，否则输出错误码；
		channel   	结果图像通道数，允许通道数为1和3、4；通道数需保持与m_hBitmap通道数一致，
					（注意：m_hBitmap的通道数与读图方式有关，例如利用CImage格式读图所得HBITMAP句柄通道数一般与CImage图片通道一致；
					Bitmap、QImage、QPixmap方式读图，所得HBITMAP句柄通道数往往是4）
		scanType    位图扫描模式，对于Bottom-Up DIBs扫描形式的图片取0，GDI中位图采用该模式，适用于Bitmap和CImage格式的转换；
		            对于Top-Down DIBs扫描形式的图片取1，QImage和QPixmap为该扫描形式；默认scanType=0;
		Output:
		dstImage	目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//保持原状，2010没改，depth只能是8
		long ImageConvertBITMAP(SciImage *dstImage,long m_hBitmap,  int rows, int cols, int depth, int channel, int scanType = 0);
		/****************************************************************************************************
		Function:Copy
		Description:复制一个完整图像。
		Input:
		    srcImage	源图像 
		Output:
		    dstImage	复制图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!!  //与TBB无关，无内存复用，
		long Copy(SciImage &srcImage,SciImage *dstImage);
		/****************************************************************************************************
		Function:AddBorder
		Description:复制一个图像并给图像加上一个值为自定义颜色的边框。目标图像边框增加的像素宽度为上下左右对应的参数值。
		Input:
		srcImage	源图像，仅支持单通道
		leftWidth	左边框宽度，为非负整数
		topWidth	上边框宽度，为非负整数
		rightWidth	右边框宽度，为非负整数
		bottomWidth	下边框宽度，为非负整数
		constValue  边框灰度值，8U图像范围[0,255],16U图像范围[0,65535],
		假如是单通道图像，取SciColorRGBA里面第一个值为边框的灰度，假如是三通道图像，constValue为边框的颜色
		Output:
		dstImage	边框图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!  //与TBB无关，无内存复用，
		long AddBorder(SciImage &srcImage, SciImage *dstImage, int leftWidth, int topWidth, int rightWidth, int bottomWidth, SciColorRGBA constValue);
		///****************************************************************************************************
		
		/****************************************************************************************************
		Function:GetPixelValue
		Description: 获取图像指定位置的灰度值，支持1,3,4通道，channel的起始值：1。
		Input:
		    image		图像
		    row			指定位置所在行数，范围[0,imageRowMax)
		    col			指定位置所在列数，图像[0,imageColMax)
		    channel		指定位置所在通道,channel值不大于输入图片的通道数；
		Output:
		    greyValue	获取的灰度值
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!   //与TBB无关，无内存复用，
		long GetPixelValue(SciImage &image,int row,int col,int channel,double *greyValue);

		/****************************************************************************************************
		Function:SetPixelValue
		Description:设置图像指定位置的灰度值，支持1,3,4通道，channel的起始值：1。 
		Input:
		    srcImage	源图像
		    row			指定位置所在行数,范围[0,imageRowMax)
		    col			指定位置所在列数,范围[0,imageColMax)
		    channel		指定位置所在通道,channel值不大于输入图片的通道数；
		    greyValue	设置的灰度值
		Output:
		    dstImage	改变灰度值得图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!   //与TBB无关，无内存复用，
		long SetPixelValue(SciImage &srcImage,SciImage *dstImage,int row,int col,int channel,double greyValue);

		/****************************************************************************************************
		Function:Transpose
		Description:图像转置，图像水平竖直方向互换。dst(i,j)=src(j,i)。
		Input:
		    srcImage	源图像，图片转置，支持8U和16U，支持3通道和单通道
		Output:
		    dstImage	转置后的目标图像
		Return:正确返回0，其他返回参见错误码。

		//*****************************************************************************************************/
		//支持16U!!!支持彩色图像!   //与TBB无关，无内存复用，
		long Transpose(SciImage &srcImage,SciImage *dstImage);

		/****************************************************************************************************
		Function:Affine
		Description:图像仿射变换，由初始3点和目标3点构成对应的3个点对进行变换。
		Input:
		    srcImage			源图
		    srcPoints			初始3点
		    correspondPoints	目标3点
		Output:
		    dstImage			仿射变换图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!    //与TBB无关，无内存复用，
		long Affine(SciImage &srcImage,SciImage *dstImage,SciPointArray &srcPoints,SciPointArray &correspondPoints);

		/****************************************************************************************************
		Function:Perspective
		Description:图像透视变换，由初始4点和目标4点构成对应的4个点对进行变换。
		Input:
		    srcImage			源图
		    srcPoints			初始4点
		    correspondPoints	目标4点
		Output:
		    dstImage			透视变换图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!     //与TBB无关，无内存复用，
		long Perspective(SciImage &srcImage,SciImage *dstImage,SciPointArray &srcPoints,SciPointArray &correspondPoints);

		/****************************************************************************************************
		Function:Warp
		Description:对输入图像用指定的中心对其进行极坐标变换。
		Input:
		    srcImage	源图像
		    centerX		变换中心点X，范围[0,srcImageColMax);
		    centerY		变换中心点Y，范围[0,srcImageRowMax);
		Output:
		    dstImage	目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!   //与TBB无关，无内存复用，
		long Warp(SciImage &srcImage, SciImage *dstImage,float centerX,float centerY);

		/****************************************************************************************************
		Function:Unwarp
		Description: 对输入图像用指定的中心对其进行极坐标反变换。
		Input:
		    srcImage	源图像
		    centerX		变换中心点X，范围[0,srcImageColMax);
		    centerY		变换中心点Y，范围[0,srcImageRowMax);
		    startAngle	极坐标变换起始角度:[0,360],且startAngle<endAngle;
		    endAngle	极坐标变换终止角度:[0,360]
		    startRadius	极坐标变换起始半径,0<endRadius<endRadius；
		    endRadius	极坐标变换终止半径
		Output:
		    dstImage	目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!     //与TBB无关，无内存复用，
		long Unwarp(SciImage &srcImage, SciImage *dstImage,float centerX,float centerY,float startAngle,float endAngle,int startRadius,int endRadius);

		/**********************************************************************************************
		Function: Add
		Description: 两幅图像通道，位深都一样，大小可不一样的源图像1 和源图像2根据对应像素值相加。
		相加的起始点为offsetPoint,这个点的坐标是以源图像1的第一个起始像素点为基准的.
		支持多通道图像
		旋转方向：逆时针方向。
		Input: 
		    srcImage1	输入源图像1
		    srcImage2	输入源图像2
			offsetPoint 起始点,范围[(0,0),(srcImage1ColMax,srcImage1RowMax));
			offsetAngle 旋转角度
			multConst   乘系数
			addConst    加系数
			(srcImage1+srcImage2)*multConst+addConst
		Output:
		    dstImage	输出相加后的图像
		Return: 成功返回0，其他返回值见错误码。
		********************************************************************************/
		//支持16U!!!支持彩色图像!支持设置TBB核数，无内存复用，
		long Add(SciImage &srcImage1, SciImage &srcImage2, SciImage *dstImage, SciPoint &offsetPoint, double offsetAngle, float multConst, float addConst);
		
		/**********************************************************************************************
		Function: AddConst
		Description: 将图像和一个灰度值常量进行加操作。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255]， 16U取值范围[0, 65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;  
	    Output:
		     dstImage	输出加操作后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!支持设置TBB核数，无内存复用，
		long AddConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue, float multConst, float addConst);

		/**********************************************************************************************
		Function: Subtract
		Description: 两幅图像通道，位深都一样，大小可不一样的源图像1 和源图像2根据对应像素值相减。
		相减的起始点为offsetPoint,这个点的坐标是以源图像1的第一个起始像素点为基准的.
		支持多通道图像
		旋转方向：逆时针方向。
		Input: 
		    srcImage1	输入源图像1
		    srcImage2	输入源图像2
			offsetPoint 起始点,范围[(0,0),(srcImage1ColMax,srcImage1RowMax));
			offsetAngle 旋转角度
			multConst   乘系数
			addConst    加系数
			(srcImage1-srcImage2)*multConst+addConst
		Output:
		    dstImage	输出相减后的图像
		Return: 成功返回0，其他返回值见错误码。
		********************************************************************************/
		//支持16U!!!支持彩色图像!支持设置TBB核数，无内存复用，
		long Subtract(SciImage &srcImage1, SciImage &srcImage2, SciImage *dstImage, SciPoint &offsetPoint, double offsetAngle, float multConst, float addConst);
		
		/**********************************************************************************************
		Function: SubtractConst
		Description: 将图像和一个灰度值常量进行减操作。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255], 16U取值范围[0, 65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出减操作后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!支持设置TBB核数，无内存复用，
		long SubtractConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue, float multConst, float addConst);

		/**********************************************************************************************
		Function: Multiply
		Description: 两幅图像通道，位深都一样，大小可不一样的源图像1 和源图像2根据对应像素值相乘。
		相乘的起始点为offsetPoint,这个点的坐标是以源图像1的第一个起始像素点为基准的.
		支持多通道图像
		旋转方向：逆时针方向。
		Input: 
		    srcImage1	输入源图像1
		    srcImage2	输入源图像2
			offsetPoint 起始点,范围[(0,0),(srcImage1ColMax,srcImage1RowMax));
			offsetAngle 旋转角度
			multConst   乘系数
			addConst    加系数
			(srcImage1*srcImage2)*multConst+addConst
		Output:
		    dstImage	输出相乘后的图像
		Return: 成功返回0，其他返回值见错误码。
		********************************************************************************/
		//支持16U!!!支持彩色图像!支持设置TBB核数，无内存复用，
		long Multiply(SciImage &srcImage1, SciImage &srcImage2, SciImage *dstImage, SciPoint &offsetPoint, double offsetAngle, float multConst, float addConst);
		
		/**********************************************************************************************
		Function: MultiplyConst
		Description: 将图像和一个灰度值常量进行乘操作。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255], 16U取值范围[0, 65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出乘操作后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!支持设置TBB核数，无内存复用，
		long MultiplyConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue, float multConst, float addConst);
		
		/**********************************************************************************************
		Function: Divide
		Description: 两幅图像通道，位深都一样，大小可不一样的源图像1 和源图像2根据对应像素值相除。
		相除的起始点为offsetPoint,这个点的坐标是以源图像1的第一个起始像素点为基准的.
		支持多通道图像
		旋转方向：逆时针方向。
		Input: 
		    srcImage1	输入源图像1
		    srcImage2	输入源图像2
			offsetPoint 起始点,范围[(0,0),(srcImage1ColMax,srcImage1RowMax));
			offsetAngle 旋转角度
			multConst   乘系数
			addConst    加系数
			(srcImage1/srcImage2)*multConst+addConst
		Output:
		    dstImage	输出相除后的图像
		Return: 成功返回0，其他返回值见错误码。
		********************************************************************************/
		//支持16U!!!支持彩色图像!支持设置TBB核数，无内存复用，
		long Divide(SciImage &srcImage1, SciImage &srcImage2, SciImage *dstImage, SciPoint &offsetPoint, double offsetAngle, float multConst, float addConst);
		
		
		/**********************************************************************************************
		Function: DivideConst
		Description: 将图像和一个灰度值常量进行除操作。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[1,255],16U取值范围[1, 65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出除操作后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!支持设置TBB核数，无内存复用，
		long DivideConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue, float multConst, float addConst);

		/**********************************************************************************************
		Function: Sqrt
		Description: 源图像每个像素开平方
		Input: 
		     srcImage	输入源图像
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出开方后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!  //与TBB无关，无内存复用，
		long Sqrt(SciImage &srcImage, SciROI &ROI, SciImage *dstImage);

		/**********************************************************************************************
		Function: BitAnd
		Description: 两幅图像通道，位深都一样，大小可不一样的源图像1 和源图像2根据对应像素值的二进制方式进行与操作。
		相除的起始点为offsetPoint,这个点的坐标是以源图像1的第一个起始像素点为基准的.
		支持多通道图像
		旋转方向：逆时针方向。
		Input: 
		    srcImage1	输入源图像1
		    srcImage2	输入源图像2
			offsetPoint 起始点,范围[(0,0),(srcImage1ColMax,srcImage1RowMax));
			offsetAngle 旋转角度
		Output:
		    dstImage	输出图像
		Return: 成功返回0，其他返回值见错误码。
		********************************************************************************/
		//支持16U!!!支持彩色图像!  //与TBB无关，无内存复用，
		long BitAnd(SciImage &srcImage1,SciImage &srcImage2,SciImage *dstImage,SciPoint &offsetPoint,double offsetAngle);

		/**********************************************************************************************
		Function: BitAndConst
		Description: 将图像和一个灰度值常量进行二进制方式的与操作。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255], 16U取值范围[0，65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出与操作后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long BitAndConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue);

		/**********************************************************************************************
		Function: BitOr
		Description: 两幅图像通道，位深都一样，大小可不一样的源图像1 和源图像2根据对应像素值的二进制方式进行或操作。
		相除的起始点为offsetPoint,这个点的坐标是以源图像1的第一个起始像素点为基准的.
		支持多通道图像
		旋转方向：逆时针方向。
		Input: 
		    srcImage1	输入源图像1
		    srcImage2	输入源图像2
			offsetPoint 起始点,范围[(0,0),(srcImage1ColMax,srcImage1RowMax));
			offsetAngle 旋转角度
		Output:
		    dstImage	输出图像
		Return: 成功返回0，其他返回值见错误码。
		********************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long BitOr(SciImage &srcImage1,SciImage &srcImage2,SciImage *dstImage,SciPoint &offsetPoint,double offsetAngle);

		/**********************************************************************************************
		Function: BitOrConst
		Description: 将图像和一个灰度值常量进行二进制方式的或操作。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255]，16U取值范围[0，65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出或操作后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long BitOrConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue);

		/**********************************************************************************************
		Function: BitXor
		Description: 两幅图像通道，位深都一样，大小可不一样的源图像1 和源图像2根据对应像素值的二进制方式进行异或操作。
		相除的起始点为offsetPoint,这个点的坐标是以源图像1的第一个起始像素点为基准的.
		支持多通道图像
		旋转方向：逆时针方向。
		Input: 
		    srcImage1	输入源图像1
		    srcImage2	输入源图像2
			offsetPoint 起始点,范围[(0,0),(srcImage1ColMax,srcImage1RowMax));
			offsetAngle 旋转角度
		Output:
		    dstImage	输出图像
		Return: 成功返回0，其他返回值见错误码。
		********************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long BitXor(SciImage &srcImage1,SciImage &srcImage2,SciImage *dstImage,SciPoint &offsetPoint,double offsetAngle);

		/**********************************************************************************************
		Function: BitXorConst
		Description: 将图像和一个灰度值常量进行二进制方式的异或。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255]，16U取值范围[0，65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出异或操作后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long BitXorConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue);

		/**********************************************************************************************
		Function: BitNot
		Description: 源图像素值得二进制方式取反
		Input: 
		     srcImage	输入源图像
	    Output:
		     dstImage	输出取反后的图像
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long BitNot(SciImage &srcImage,SciROI &ROI, SciImage *dstImage);


		/**********************************************************************************************
		Function: Compare
		Description: 图像比较。只支持单通道图像
		Input: 
		srcImage1	输入源图像1
		srcImage2	输入源图像2
		CompareType   比较类型：
		0：SCI_CLEAR_EQ,源图像1等于源图像2的像素点置0；（src1 is equal to src2）
	    1：SCI_CLEAR_GT,源图像1大于源图像2的像素点置0；（src1 is greater than src2）
		2：SCI_CLEAR_GE,源图像1大于或等于源图像2的像素点置0；（src1 is greater than or equal to src2）
	    3：SCI_CLEAR_LT,源图像1小于源图像2的像素点置0；    （src1 is less than src2）
		4：SCI_CLEAR_LE,源图像1小于或等于源图像2的像素点置0； （src1 is less than or equal to src2）
	    5：SCI_CLEAR_NE，源图像1不等于源图像2的像素点置0；   （src1 is unequal to src2）

		6：SCI_CLEAR_EQ_255,源图像1等于源图像2的像素点，8U图像置255，16U图像65535；（src1 is equal to src2）
		7：SCI_CLEAR_GT_255,源图像1大于源图像2的像素点置，8U图像置255，16U图像65535；（src1 is greater than src2）
		8：SCI_CLEAR_GE_255,源图像1大于或等于源图像2的像素点，8U图像置255，16U图像65535；（src1 is greater than or equal to src2）
		9：SCI_CLEAR_LT_255,源图像1小于源图像2的像素点，8U图像置255，16U图像65535；    （src1 is less than src2）
		10：SCI_CLEAR_LE_255,源图像1小于或等于源图像2的像素点，8U图像置255，16U图像65535； （src1 is less than or equal to src2）
		11：SCI_CLEAR_NE_255，源图像1不等于源图像2的像素点，8U图像置255，16U图像65535；；   （src1 is unequal to src2）
		Output:
		dstImage	输出比较操作后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!使用了TBB加速，无内存复用，
		long Compare(SciImage &srcImage1,SciImage &srcImage2,SciImage *dstImage,int compareType);

		/**********************************************************************************************
		Function: CompareConst
		Description: 将图像和一个灰度值常量进行比较操作。只支持单通道图像
		Input: 
		srcImage	输入源图像
		greyValue	灰度值常量，8U取值范围[0,255]，16U取值范围[0，65535]
		CompareType   比较类型：
		0：SCI_CLEAR_EQ,源图像1等于灰度值常量的像素点置0；（相当于Clear if =）
		1：SCI_CLEAR_GT,源图像1大于灰度值常量的像素点置0；（相当于Clear if >）
		2：SCI_CLEAR_GE,源图像1大于或等于灰度值常量的像素点置0；（相当于Clear if >=）
		3：SCI_CLEAR_LT,源图像1小于灰度值常量的像素点置0；    （相当于Clear if <）
		4：SCI_CLEAR_LE,源图像1小于或等于灰度值常量的像素点置0； （相当于Clear if <=）
		5：SCI_CLEAR_NE，源图像1不等于灰度值常量的像素点置0。   （相当于Clear if !=）

		6：SCI_CLEAR_EQ_255,源图像1等于灰度值常量的的像素点，8U图像置255，16U图像65535；（src1 is equal to src2）
		7：SCI_CLEAR_GT_255,源图像1大于灰度值常量的像素点置，8U图像置255，16U图像65535；（src1 is greater than src2）
		8：SCI_CLEAR_GE_255,源图像1大于或等于灰度值常量的像素点，8U图像置255，16U图像65535；（src1 is greater than or equal to src2）
		9：SCI_CLEAR_LT_255,源图像1小于灰度值常量的像素点，8U图像置255，16U图像65535；    （src1 is less than src2）
		10：SCI_CLEAR_LE_255,源图像1小于或等于灰度值常量的像素点，8U图像置255，16U图像65535； （src1 is less than or equal to src2）
		11：SCI_CLEAR_NE_255，源图像1不等于灰度值常量的像素点，8U图像置255，16U图像65535；；   （src1 is unequal to src2）
		ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
		Output:
		dstImage	输出比较操作后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!使用了TBB加速，无内存复用，
		long CompareConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue, int compareType);


		/**********************************************************************************************
		Function: PixelMax
		Description: 两幅图像大小，通道，位深都一样的多张源图像对应像素值比较，以最大值为结果图的对应像素值。
		Input: 
		     srcImageArray	输入源图像数组
	    Output:
		     dstImage	输出最大值的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long PixelMax(SciImageArray &srcImageArray, SciImage *dstImage);

		/**********************************************************************************************
		Function: PixelMaxConst
		Description: 将图像和一个灰度值常量进行比较，以最大值为结果图的对应像素值。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255]，16U取值范围[0，65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出最大值的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long PixelMaxConst(SciImage &srcImage, SciROI &ROI,SciImage *dstImage,int greyValue);

		/**********************************************************************************************
		Function: PixelMin
		Description: 两幅图像大小，通道，位深都一样的多张源图像对应像素值比较，以最小值为结果图的对应像素值。
		Input: 
		      srcImageArray	输入源图像数组
	    Output:
		     dstImage	输出最小值的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long PixelMin(SciImageArray &srcImageArray, SciImage *dstImage);

		/**********************************************************************************************
		Function: PixelMinConst
		Description: 将图像和一个灰度值常量进行比较，以最小值为结果图的对应像素值。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255]，16U取值范围[0，65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出最小值的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long PixelMinConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue);

		/**********************************************************************************************
		Function: PixelAverage
		Description: 两幅图像大小，通道，位深都一样的多张源图像对应像素值取平均值，以平均值为结果图的对应像素值。
		Input: 
		      srcImageArray	输入源图像数组
			  AverageType    求平均的方法，	方法0：全部相加求平均；
											方法1：去除最小求平均；要求数组长度大于1，至少两个
											方法2：去除最大求平均；要求数组长度大于1，至少两个
											方法3：去除最大最小求平均；要求数组长度大于2，至少三个。
	    Output:
		     dstImage	输出平均后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long PixelAverage(SciImageArray &srcImageArray, SciImage *dstImage, int averageType);

		/**********************************************************************************************
		Function: PixelAverageConst
		Description: 将图像和一个灰度值常量取平均值，以平均值为结果图的对应像素值。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255]，16U取值范围[0，65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出平均后的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long PixelAverageConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue);

		/**********************************************************************************************
		Function: Difference
		Description: 两幅图像大小，通道，位深都一样的源图像1 和源图像2求差异.
		Input: 
		     srcImage1	输入源图像1
		     srcImage2	输入源图像2
	    Output:
		     dstImage	输出差异图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long Difference(SciImage &srcImage1,SciImage &srcImage2,SciImage *dstImage);

		/**********************************************************************************************
		Function: DifferenceConst
		Description: 将图像和一个灰度值常量求两者的绝对差。支持彩色图像
		旋转方向：逆时针方向。
		Input: 
		     srcImage	输入源图像
		     greyValue	灰度值常量，8U取值范围[0,255]，16U取值范围[0，65535]
			 ROI        ROI操作区域，支持ROI的类型包括包括：正矩形、斜矩形、圆形、椭圆形、圆环、多边形、ROI_Mask类型;
	    Output:
		     dstImage	输出结果图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long DifferenceConst(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int greyValue);


		/****************************************************************************************************
		Function:Paste
		Description:将图2粘贴至图1，粘贴点(xOffset，yOffset),这个点的坐标是以源图像1的第一个起始像素点为基准的.支持多通道图像
		旋转方向：逆时针方向。
		Input:
		    srcImage1	源图像1
		    srcImage2	源图像2
		    PastePoint  指定粘贴点,范围[(-srcImage1ColMax,-srcImage1RowMax),(srcImage1ColMax,srcImage1RowMax));
			angle		旋转角度[0~360]
		Output:
		    dstImage	拼接组合的目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long Paste(SciImage &srcImage1,SciImage &srcImage2,SciImage *dstImage,SciPoint &pastePoint,double angle);

		/****************************************************************************************************
		Function:Paste
		Description:多张图像拼接，图像数组长度 = row*col，粘贴点(xOffset，yOffset),这个点的坐标是以(srcImageWidth*colID,srcImageHeight*RowID)为基准的.
		假设有6张图片，要拼接成两行三列的图像，结果图的宽固定为srcImageWidth*3，结果图的高固定为srcImageHeight*2.
		第一张图像，colID =0，RowID= 0；第二张图像，colID =1，RowID= 0；第三张图像，colID =2，RowID= 0.
		第四张图像，colID =0，RowID= 1；第五张图像，colID =1，RowID= 1；第六张图像，colID =2，RowID= 1.
		支持多通道图像,旋转方向：逆时针方向。当前只支持输入的图像长宽一致,通道数一致,图像类型一直，旋转角度为0.
		假如拼接点设置得太离谱，所有src图像与结果图无交集，返回对应错误码SCI_ERR_PASTE，生成图像为全黑。
		Input:
		srcImageArray		源图像数组
		row                 一行有多少张图像
		col                 一列有多少张图像
		pastePointArray			 指定粘贴点,范围
		angleArray				旋转角度[0~360]
		Output:
		dstImage	       拼接组合的目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long Paste(SciImageArray &srcImageArray, SciImage *dstImage,int row,int col, SciPointArray &pastePointArray, SciVarArray &angleArray);

		/****************************************************************************************************
		Function:Paste
		Description:多张图像拼接，图像数组长度 = row*col，重叠区域决定了两幅图像重叠的宽度和高度。多行多列，必须是同宽同高的图像
		Input:
		srcImageArray		源图像数组
		row                 结果图像有多少行，假如只有一行，允许图像的宽度不同
		col                 结果图像有多少列，假如只有一列，允许图像的高度不同
		overlapX            X方向上的重叠长度
		overlapY            Y方向上的重叠长度
		Output:
		dstImage	       拼接组合的目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//支持16U!!!支持彩色图像!//与TBB无关，无内存复用，
		long Paste(SciImageArray &srcImageArray, SciImage *dstImage, int row, int col, int overlapX = 0, int overlapY = 0);
		
		/****************************************************************************************************
		Function:ImageRowSeparate
		Description:按行分离图像，分离方式是以ImageNumbers为周期对图像进行采样，
		Input:
			srcImage	源图像，要求单通道图片
			ImageNumbers  分离出来的图像数目，取值范围最小值为2，最大值为输入图像行数；
		Output:
			DstImageArray	输出图像数组
			Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//只支持8U图像的输入//与TBB无关，无内存复用，
		long ImageRowSeparate(SciImage &srcImage, SciImageArray *DstImageArray, int imageNumbers);

		/****************************************************************************************************
		Function:ImageDepthConvert
		Description:转换图像位深
		Input:
		srcImage	待转换图像         //当前支持8S、16U、16S、32S图像转成8U，其他类型32F、64F返回错误码.
		type        转换类型, //当前支持8S、16U、16S、32S图像转成8U，type = 0，0代表CV_8U
					//当前只支持8U图像转成16U，其他类型返回错误码，输入type = 2，2代表转换为CV_16U
		Output:
		dstImage	输出结果图像
		
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//与TBB无关，无内存复用，
		long ImageDepthConvert(SciImage &srcImage, SciImage *dstImage, SciImageType type);
		/****************************************************************************************************
		Function:ImageFill
		Description:二值图像填充
		Input:
		srcImage	  待填充图像,仅支持二值图
		ROI           感兴趣区域
		IsDifference  二值图像填充后是否差分,0为假，非0为真
		Output:
		dstImage      输出二值填充后图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//只支持8U图像的输入//与TBB无关，无内存复用，
		long ImageFill(SciImage &srcImage, SciROI &ROI, bool IsDifference, SciImage *dstImage);
		/****************************************************************************************************
		Function:ImageFill
		Description:二值填充
		Input:
		srcRegion	  输入源区域，仅支持二值图
		ROI           感兴趣区域
		IsDifference  二值区域填充后是否差分,0为假，非0为真
		Output:
		dstRegion      输出二值填充后区域
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//只支持8U图像的输入//与TBB无关，无内存复用，
		long ImageFill(SciRegion &srcRegion, SciROI &ROI, bool IsDifference, SciRegion *dstRegion);


		private:
			void *pVar;

	};
}