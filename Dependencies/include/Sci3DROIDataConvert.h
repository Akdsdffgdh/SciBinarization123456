// Sci3DROIDataConvert.h : main header file for the Sci3DROIDataConvert DLL
//

#pragma once
#include "SciData.h"
#include "Sci3DData.h"
//#define SCI_3D_INFINITY 3.402823466e+38F

#include<vector>
using namespace std;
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

//class SCI_DLL_EXPORTS SciRun
//{
//public:
//	int Row;//游程的行号
//	int StartCol;//游程的起始列号
//	int EndCol;//游程的终止列号
//
//	/*********************************************************
//	operator[]: 访问和修改游程
//	Row             ->        index = 0
//	StartCol        ->        index = 1
//	StartCol        ->        index = 2
//	错误的index会返回int类型的小值-2147483648；
//	*********************************************************/
//	int& operator [] (int index);
//};

namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DROIDataConvert
	{
	public:
		Sci3DROIDataConvert();
		~Sci3DROIDataConvert();

		/******************************************************************************************************************
		Description:将ROI内部的点提取出来，输出的点数组为三维空间的真实位置
		Input:
		isDelectINF：    是否删除无效值 
		srcRangeImage：  输入深度图像
		shapeROI：		 输入ROI(支持point, rect，rect2，circle，torrus，ellipse, polygon和mask)
		samplingRate:	 表示对结果数组间隔（samplingRate - 1）个点进行采样
		isTbbUp:		 是否进行并行加速(此参数有效条件：正矩形ROI，不删除无效值, 不采样)；
		Output:
		dstPointArray：	 输出点数组格式：Vector（真实X位置，真实Y位置，真实高度）；
		******************************************************************************************************************/
		//支持TBB，暂不支持设置线程数，循环执行可在原数组的末尾附加数组
		long ROIToPointArray(SciRangeImage &srcRangeImage, SciROI &shapeROI, bool isDeleteINF, vector<SciVector3d> *dstPointArray);
		//重载：输出结果提供两种类型的接口，提取像素位置和相应位置的实际高度,不支持点ROI，不会清空原始结果数据，循环执行等同于：dstPointArray->Append(PointArray);
		long ROIToPointArray(SciRangeImage &srcRangeImage, SciROI &shapeROI, bool isDeleteINF, int samplingRate, bool isTbbUp, vector<SciVector3d> *dstPointArray);
		long ROIToPointArray(SciRangeImage &srcRangeImage, SciROI &shapeROI, bool isDeleteINF, int samplingRate, bool isTbbUp, SciVector3dArray *dstPointArray);
		//重载：提取像素位置和相应位置的实际高度
		/******************************************************************************************************************
		Description:将ROI内部的点提取出来，输出的点数组为像素位置与真实高度值
		Output:
		dstPointArray：	 输出点数组格式：Vector（像素X位置，像素Y位置，真实高度）；
		******************************************************************************************************************/
		long ROIToPixelPointArray(SciRangeImage &srcRangeImage, SciROI &shapeROI, bool isDeleteINF, vector<SciVector3d> *dstPointArray);
		/******************************************************************************************************************
		Function: ROIToPixelArray
		Description: 根据ROI将像素位置转为数组序列（index=i*cols+j）。
		srcRangeImage			 输入源图像
		shapeROI				 输入ROI或ROI数组(支持point、rect，rect2，circle，torrus，ellipse, polygon、mask)
		Output:
		pixelInd				 输出像素索引值
		size					 输出数组大小
		Return: 成功返回0,其他返回值见错误码
		******************************************************************************************************************/
		long ROIToPixelArray(SciRangeImage &srcRangeImage, SciROI &shapeROI, vector<int> *pixelInd, int *size);
		long ROIToPixelArray(SciRangeImage &srcRangeImage, SciROIArray &shapeROI, vector<int> *pixelInd, int *size);
		/******************************************************************************************************************
		Function: GetRectInfo
		Description: 获取ROI的最大外接矩形，并判断ROI是否越界（ROI与图像0相交算越界）。
		srcImageWidth			源图宽度
		srcImageHeight			源图高度
		ROI					    输入ROI，支持rect，rect2，circle，torrus，ellipse, polygon，mask
		Output:
		RectTopLeftX            ROI最大外接矩形的左上点X坐标。
		RectTopLeftY            ROI最大外接矩形的左上点Y坐标。
		RectWidth               ROI最大外接矩形的宽。
		RectHeight              ROI最大外接矩形的高。
		******************************************************************************************************************/
		long GetRectInfo(int srcImageWidth, int srcImageHeight, SciROI &ROI, int *RectXmin, int *RectYmin, int *RectWidth, int  *RectHeight);
		/******************************************************************************************************************
		Function: ROIImageExtraction
		Description: 根据ROI在源图截取roi图像。
		srcRangeImage		    输入源图像
		ROI					    输入ROI，支持rect，rect2，circle，torrus，ellipse, polygon,Mask
		isChangeColor		    是否截取深度图中的颜色数组，目前此参数不可用，默认设置为false，其他设置会返回错误码。
		type			        输入提取类型，只可选0,1,2。
								type选0，则结果图像大小是ROI外接矩形大小，结果图像是ROI外接矩形里的图；
								type选1，则结果图像大小是ROI大小，结果图像是ROI内的图，只支持正矩形，斜矩形和圆环
								type选2，则结果图像大小是ROI外接矩形大小，图像是ROI外接矩形的大小，ROI区域内是源图，非ROI区域用Z表示；
		Z						输入真实高度值，结果图像中非ROI区域用此高度值表示。没有设置范围(如果越界会变为无效值)
		Output:
		roiImage	            输出 一幅ROI区域的结果图像
		Return: 成功返回0,其他返回值见错误码
		******************************************************************************************************************/
		long ROIImageExtraction(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *roiRangeImage, bool isChangeColor = false, int type = 0, double Z = SCI_3D_INFINITY);
		/******************************************************************************************************************
		Function: ROIPointCloudExtration
		Description: 根据ROI在源图中截取无序点云
		srcPointCloud			输入点云
		ROI						输入ROI,目前只支持正BOX类型
		Output:
		dstPointCloud			输出截取的无序点云
		index					输出截取无序点云的序号
		*******************************************************************************************************************/
		long ROIPointCloudExtration(SciPointCloud &srcPointCloud, Sci3DROI &ROI, SciPointCloud *dstPointCloud, Sci3DIntArray *index);
		/******************************************************************************************************************
		Function: ROIImageRestore
		Description: 根据ROI将roi图像放回源图像中。
		srcRangeImage			 输入源图像
		roiRangeImage            输入处理后待放回源图像的ROI区域图
		ROI						 输入ROI，支持rect，rect2，circle，torrus，ellipse, polygon, Mask
		type					 输入提取类型，只能写0,1,2.
		Output:
		resultRangeImage	     输出 一幅结果图像
		Return: 成功返回0,其他返回值见错误码
		******************************************************************************************************************/
		//假如输入的roiRangeImage的宽高，和ROIImageExtraction取出的roiRangeImage宽高不一致就会返回1106001。
		long ROIImageRestore(SciRangeImage &srcRangeImage, SciRangeImage &roiRangeImage, SciROI &ROI, SciRangeImage *resultRangeImage, bool isChangeColor = false, int type = 0);
		/******************************************************************************************************************
		Function: ROIAdd
		Description: 对提供的两个ROI进行合并操作,合并后的destROI是Mask类型，两个src类型包含point, line, arc, undef, rect，rect2，
		circle，torrus，ellipse, polygon 以及 Mask，其他返回错误码;
		srcROI1						源roi1
		srcROI2						源roi2
		imageHeight					图像高度
		imageWidth					图像宽度
		Output:
		destROI						合并后roi
		******************************************************************************************************************/
		long ROIAdd(SciROI &srcROI1, SciROI &srcROI2, SciROI *destROI, int imageHeight, int imageWidth);
		///******************************************************************************************************************
		//Function: ROItoRUN
		//Description: 对提供的ROI转游程，类型包含point, line, arc, undef, rect，rect2，circle，torrus，ellipse, polygon 以及 Mask，其他返回错误码;
		//ROI							输入形状
		//IsOrdered					true:有序；false:无序；
		//imageHeight					图像高度
		//imageWidth					图像宽度
		//Output:
		//RUN							输出游程
		//******************************************************************************************************************/
		//long ROItoRUN(SciROI &ROI, vector<SciRun> *RUN, bool IsOrdered, int RangeImageWidth, int RangeImageHeight);


		//裁剪模块使用的内部函数
		long Crop(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int cropType, double value, SciVector3dArray *dstPointArray = NULL);
	};
}