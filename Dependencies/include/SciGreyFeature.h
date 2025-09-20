#pragma once
#include "SciData.h"

enum SciGreyFeaturePointType
{
	SCI_GREYFEATURE_POINT_TYPE_SIFT = 0,
	SCI_GREYFEATURE_POINT_TYPE_SURF,
	SCI_GREYFEATURE_POINT_TYPE_ORB,
	SCI_GREYFEATURE_POINT_TYPE_FAST,
	SCI_GREYFEATURE_POINT_TYPE_STAR,
	SCI_GREYFEATURE_POINT_TYPE_BRISK,
};
enum SciGreyFeatureDescriptorType
{
	SCI_GREYFEATURE_DESCRIPTOR_TYPE_SIFT = 0,
	SCI_GREYFEATURE_DESCRIPTOR_TYPE_SURF,
	SCI_GREYFEATURE_DESCRIPTOR_TYPE_ORB,
	SCI_GREYFEATURE_DESCRIPTOR_TYPE_BRIEF,
	SCI_GREYFEATURE_DESCRIPTOR_TYPE_BRISK,
	SCI_GREYFEATURE_DESCRIPTOR_TYPE_FREAK,
};

enum SciGreyFeatureLBPType
{
	SCI_GREYFEATURE_LBP_TYPE_TYPICAL = 0,
	SCI_GREYFEATURE_LBP_TYPE_CIRCULAR,
	SCI_GREYFEATURE_LBP_TYPE_ROTATION,
	SCI_GREYFEATURE_LBP_TYPE_EQUAL
};

enum SciGreyFeatureGLCMDirection
{
	SCI_GREYFEATURE_GLCM_DIRECTION_HORIZONTAL = 0,
	SCI_GREYFEATURE_GLCM_DIRECTION_VERTICAL,
	SCI_GREYFEATURE_GLCM_DIRECTION_ANGLE45,
	SCI_GREYFEATURE_GLCM_DIRECTION_ANGLE135
};

#define SCI_DLL_EXPORTS __declspec(dllexport)

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciGreyFeature
	{
	public:
		SciGreyFeature();
		~SciGreyFeature();
		
		/**********************************************************************************************
		Function: GetFeaturePoint
		Description: 获取图像的特征点和特征点描述符:
		Input:
		srcImage				输入的图像
		ROI						输入的ROI区域，支持正矩形、斜矩形、mask类型的ROI
		featurPointType			特征点检测方法: 0 : SIFT   1: SURF  2: ORB  3:FAST  4:STAR  5: BRISK
		featureDescriptType		特征点描述符方法：0: SIFT  1: SURF  2:ORB   3:BRIEF  4：BRISK  5：FREAK
		pyramidLevel			金字塔层数  取值范围：[1,4]
		threshold				判断像素点是否为特征点的阈值，取值范围[0,100]，建议值：20
		Output:
		featurePointArray		图像的特征点数组
		featureDescriptor		特征点的描述符(即特征向量)
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetFeaturePoint(SciImage &srcImage, SciROI &ROI, int featurPointType, int featureDescriptType, int pyramidLevel , double threshold ,
			SciFeaturePointArray *featurePointArray, SciFeatureDescriptor *featureDescriptor);

		/**********************************************************************************************
		Function: GetLBPImage
		Description: 获得图像的LBP特征图:
		Input:
		srcImage				输入的图像
		ROI						输入的ROI区域，支持正矩形、斜矩形、mask类型的ROI
		type					LBP方法选择：0 原始3*3邻域的LBP  1、圆形LBP  2、旋转不变LBP  3、等价LBP
		num						LBP的邻域点数量，取值范围[4,32]
		radius					LBP的邻域半径	[1,3]	
		Output:
		dstImage        		LBP特征图像
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetLBPImage(SciImage &srcImage, SciROI &ROI, SciImage *dstImage,int type, int num , int radius);

		/**********************************************************************************************
		Function: GetHogFeature
		Description: 获得图像的hog特征:
		Input:
		srcImage				输入的图像
		ROI						输入的ROI区域，支持正矩形、斜矩形、mask类型的ROI
		wndWidth				窗口宽度，取值为64的倍数，如64，128
		wndHeigth				窗口高度，取值为64的倍数，如64，128
		step					移动步长，取值范围[0,2]
		nbins					梯度方向数，取值范围[1,18]，建议值9		
		Output:
		hogFeature				图像的hog特征向量
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetHogFeature(SciImage &srcImage, SciROI &ROI, SciVarArray *hogFeature, int wndWidth, int wndHeigth, int step, int nbins);

		/**********************************************************************************************
		Function: GetGaborImage
		Description: 获得图像的Gabor滤波图
		Input:
		srcImage				输入的图像
		ROI						输入的ROI区域，支持正矩形、斜矩形、mask类型的ROI
		ksize					滤波器尺寸，范围：大于等于2，不超过图像高度和宽度两者中的最大值的五分之一,建议取值为奇数，建议值21
		sigma					高斯标准差，范围：大于0，建议值：3		
		theta					Gabor的方向，范围：[0,360],建议值：60
		lambd					正弦因子的波长,范围：大于0，建议值：1.15
		psi						相位偏移，范围：[-180,180],建议值：92	
		Output:
		dstImage				Gabor特征图像
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetGaborImage(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, double ksize, double sigma, double theta, double lambd , double psi);

		/**********************************************************************************************
		Function: GetTextureLawsImage
		Description: 获得图像的TextureLaws图:
		Input:
		srcImage				输入的图像
		ROI						输入的ROI区域，支持正矩形、斜矩形、mask类型的ROI
		Output:
		dstImage				TextureLaws特征图像
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetTextureLawsImage(SciImage &srcImage, SciROI &ROI, SciImage *dstImage);

		/**********************************************************************************************
		Function: GetTamuraFeature
		Description: 获得图像的Tamura统计特征:
		Input:
		srcImage				输入的图像
		ROI						输入的ROI区域，支持正矩形、斜矩形、mask类型的ROI
		Output:
		coarseness				粗糙度
		tamuraContrast			对比度
		directionality			方向性
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetTamuraFeature(SciImage &srcImage, SciROI &ROI, double *coarseness, double *tamuraContrast, double *directionality);

		/**********************************************************************************************
		Function: GetEntropyGreyFeature
		Description: 获得图像的熵和各向异性系数特征:
		Input:
		srcImage				输入的图像
		ROI						输入的ROI区域，支持正矩形、斜矩形、mask类型的ROI
		Output:
		entropy					熵
		anisotropy				各向异性系数
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetEntropyGreyFeature(SciImage &srcImage, SciROI &ROI, double *entropy, double *anisotropy);

		/**********************************************************************************************
		Function: GetGLCMFeature
		Description: 获得图像的灰度共生矩阵特征:
		Input:
		srcImage				输入的图像
		ROI						输入的ROI区域，支持正矩形、斜矩形、mask类型的ROI
		angleDirection			方向		[0,3]
		greyClass				灰度等级	[2,256]，建议值：4
		Output:
		entropy					熵
		energy					能量
		correlation				自相关性
		homogeneity				逆差分矩
		contrast				对比度
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetGLCMFeature(SciImage &srcImage, SciROI &ROI, int angleDirection, int greyClass,double *entropy, double *energy, double *correlation,
			double *homogeneity, double *contrast);

		/**********************************************************************************************
		Function: GetMSERFeature
		Description: 获得图像的最大极值稳定区域:
		Input:
		srcImage				输入的图像
		ROI						输入的ROI区域,支持正矩形、斜矩形、mask类型的ROI
		delta					两个区域间的灰度差	[0,20]
		minArea					区域最小像素数		不小于0，不大于最大maxArea
		maxArea					区域最大像素数      不小于minArea
		maxVariation			两个区域的偏差		[0,1]
		Output:
		dstImage			    最大极值稳定区域
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetMSERFeature(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int delta, int minArea, int maxArea, double maxVariation);
	};
}