#pragma once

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

#include "SciData.h"
#include "Sci3DData.h"

namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DSurfaceBasedDetectionDlg
	{
	public:
		Sci3DSurfaceBasedDetectionDlg();
		~Sci3DSurfaceBasedDetectionDlg();

		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示3D表面拟合缺陷检测算子界面
		Input:
		-image    输入要处理的图片。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciRangeImage &image);

		/**********************************************************************************************
		Function: SetParam
		Description: 设置3D表面拟合缺陷检测算子参数，
		Input:
		-templateImage				输入模板图像
		-ROI						输入ROI,支持正矩形、斜矩形、圆环形、圆形、椭圆形、多边形ROI
		-mask						输入屏蔽区域,相对于ROI外接矩形的位置，坐标原点是ROI外接矩形的左上角
		-selectTemplate				输入是否选择模板图像，选择则不进行拟合，速度较快
		-fitMethod					输入拟合方法,0代表多项式拟合，1代表高斯拟合
		-samplingStep				输入采样步长，每隔N步取一个数据，以此减少拟合数据量。采样步长越小，拟合时间越长，缺陷结果越精确，范围[1,10000]
		-N							输入多项式次数 2-5
		-ratio						输入剔除最大残差比例，拟合后跟之前数据相减，以最大的差值80%作为例子，80%-100%的数据删除。
										残差比例越大，拟合时间越长，缺陷结果越精确，范围[1,100]
		-residualThreshold			输入残差阈值，所有点的残差（迭代）小于该值，则停止迭代。残差阈值越小，拟合时间越长，缺陷结果越精确，取值大于等于0
		-defectType					输入缺陷类型，0代表凹，1代表凸，2代表凹&凸
		-concaveThreshold			输入凹陷缺陷阈值，低于拟合平面该阈值的为凹陷，取值大于0
		-convexThreshold			输入凸起缺陷阈值，高于拟合平面该阈值的为凸起，取值大于0
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciRangeImage &templateImage, SciROI &ROI, SciROI &mask, bool selectTemplate, int fitMethod, int samplingStep, int N, int ratio,
			double residualThreshold, int defectType, double concaveThreshold, double convexThreshold);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取3D表面拟合缺陷检测算子参数
		Output:
		-fitImage					输出模板图像
		-ROI						输出引用ROI
		-mask						输出屏蔽区域
		-selectTemplate				输出是否选择模板图像，选择则不进行拟合，速度较快
		-fitMethod					输出拟合方法,0代表多项式拟合，1代表高斯拟合
		-samplingStep				输出采样步长，范围[1,10000]
		-N							输出多项式次数 2-5
		-ratio						输出剔除最大残差比例，范围[1,100]
		-residualThreshold			输出残差阈值，取值大于等于0
		-defectType					输出缺陷类型，0代表凹，1代表凸，2代表凹&凸
		-concaveThreshold			输出凹陷缺陷阈值，低于拟合平面该阈值的为凹陷，取值大于0
		-convexThreshold			输出凸起缺陷阈值，高于拟合平面该阈值的为凸起，取值大于0
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciRangeImage *templateImage, SciROI *ROI, SciROI *mask, bool *selectTemplate, int *fitMethod, int *samplingStep, int *N, int *ratio,
			double *residualThreshold, int *defectType, double *concaveThreshold, double *convexThreshold);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数，根据设置的参数值进行3D表面拟合缺陷检测
		Input:
		-srcImage            输入的图像
		Output:
		-dstImage			 输出缺陷图像,三值图，128（灰色）表示无凹凸，0（黑色）表示凹陷，255（白色）表示凸起
		-diffImage			 差值图像，x/y方向分辨率与原图像一致，z值为真实值
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciRangeImage &srcImage, SciImage *dstImage, SciRangeImage *diffImage = NULL);
	private:
		void* pVar;
	};

	class SCI_DLL_EXPORTS Sci3DSurfaceBasedDetection
	{
	public:
		Sci3DSurfaceBasedDetection();
		~Sci3DSurfaceBasedDetection();


		/**********************************************************************************************************
		Function: FitSurface
		Description:       曲面面拟合，以ROI数组内的点拟合曲面
		Polynomial surface equation: z(x,y) =
		C(0)     + C(1)*x     + C(3)*x^2   + C(6)*x^3 ... C(?)*x^N
		+ C(2)*y   + C(4)*x*y   + C(7)*x^2*y + ...
		+ C(5)*y^2 + C(8)*x*y^2 + ...
		+ .....  .....  .....
		+ C((N+1)*(N+2)/2-1)*y^N
		拟合后的参数数组coef长度为(N+1)*(N+2)/2,幂次项服从排列组合二项式幂律分布。
		高斯曲面拟合方程: z(x,y) = A*exp[-(x-B)^2/2C-(y-D)^2/2E]
		由于高斯方程的要求，需要满足图像值>0. 否则报错。
		Input:
		-srcImage			输入图像
		-ROI          		输入ROI，拟合图像生成的区域,,支持正矩形、斜矩形、圆环形、圆形、椭圆形、多边形ROI
		-mask				屏蔽区域，相对于ROI外接矩形的位置，坐标原点是ROI外接矩形的左上角
		-fitMethod			拟合方法,0代表多项式拟合，1代表高斯拟合
		-samplingStep		输入采样步长，每隔N步取一个数据，以此减少拟合数据量。采样步长越小，拟合时间越长，缺陷结果越精确，范围[1,10000]
		-N					多项式次数 2-5
		-ratio				输入剔除最大残差比例，拟合后跟之前数据相减，以最大的差值80%作为例子，80%-100%的数据删除。
								残差比例越大，拟合时间越长，缺陷结果越精确，范围[1,100]
		-residualThreshold	残差阈值，所有点的残差（迭代）小于该值，则停止迭代。残差阈值越小，拟合时间越长，缺陷结果越精确，取值大于等于0
		Output:
		-dstImage			拟合图像，x/y方向分辨率与原图像一致，z值为真实值
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long FitSurface(SciRangeImage &srcImage, SciROI &ROI, SciROI &mask, SciRangeImage *dstImage,
			int fitMethod, int samplingStep, int N, int ratio, double residualThreshold);


		/**********************************************************************************************************
		Function: CalDiffImage
		Description:       计算差值图像
		Input:
		-srcImage			输入图像
		-fitImage			输入拟合图像
		-ROI				输入ROI,建议与FitSurface函数的ROI保持一致		
		Output:
		-dstImage			输出差值图像，x/y方向分辨率与原图像一致，z值为真实值
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalDiffImage(SciRangeImage &srcImage, SciRangeImage &fitImage, SciROI &ROI, SciRangeImage *dstImage);

		/**********************************************************************************************************
		Function: CalDefectImage
		Description:       计算缺陷图像
		Input:
		-diffImage			输入差值图像
		-ROI				输入ROI,建议与FitSurface函数的ROI保持一致
		-defectType			输入缺陷类型，0代表凹，1代表凸，2代表凹&凸
		-concaveThreshold	凹陷阈值，低于拟合平面该阈值的为凹陷，取值大于0
		-convexThreshold	凸起阈值，高于拟合平面该阈值的为凸起，取值大于0
		Output:
		-dstImage			输出缺陷图像,三值图，128（灰色）表示无凹凸，0（黑色）表示凹陷，255（白色）表示凸起
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalDefectImage(SciRangeImage &diffImage, SciROI &ROI, SciImage *dstImage, int defectType, double concaveThreshold, double convexThreshold);

		/**********************************************************************************************
		Function: DetectRegions
		Description: 检测区域缺陷
		Input:
		-srcImage					输入图像
		-srcRegions					输入待检测区域数值
		-fitMethod					输入拟合方法,0代表多项式拟合，1代表高斯拟合
		-samplingStep				输入采样步长，每隔N步取一个数据，以此减少拟合数据量。采样步长越小，拟合时间越长，缺陷结果越精确，范围[1,10000]
		-N							输入多项式次数 2-5
		-ratio						输入剔除最大残差比例，拟合后跟之前数据相减，以最大的差值80%作为例子，80%-100%的数据删除。
										残差比例越大，拟合时间越长，缺陷结果越精确，范围[1,100]
		-residualThreshold			输入残差阈值，所有点的残差（迭代）小于该值，则停止迭代。残差阈值越小，拟合时间越长，缺陷结果越精确，取值大于等于0
		-defectType					输入缺陷类型，0代表凹，1代表凸，2代表凹&凸
		-concaveThreshold			输入凹陷缺陷阈值，低于拟合平面该阈值的为凹陷，取值大于0
		-convexThreshold			输入凸起缺陷阈值，高于拟合平面该阈值的为凸起，取值大于0

		Output:
		-dstRegions					输出缺陷区域
		-dstImage					输出缺陷图像,二值图，0（黑色）表示背景，255（白色）表示缺陷
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long DetectRegions(SciRangeImage &srcImage, SciRegionArray &srcRegions, int fitMethod, int samplingStep, int N, int ratio, double residualThreshold,
			int defectType, double concaveThreshold, double convexThreshold, SciRegionArray *dstRegions = NULL, SciImage *dstImage = NULL,SciRangeImage *diffImage = NULL);
	
		/**********************************************************************************************
		Function: SurfaceBasedDetection
		Description: 缺陷检测
		Input:
		-srcImage					输入图像
		-ROI						输入ROI，拟合图像生成的区域,,支持正矩形、斜矩形、圆环形、圆形、椭圆形、多边形ROI
		-fitMethod					输入拟合方法,0代表多项式拟合，1代表高斯拟合
		-samplingStep				输入采样步长，每隔N步取一个数据，以此减少拟合数据量。采样步长越小，拟合时间越长，缺陷结果越精确，范围[1,10000]
		-N							输入多项式次数 2-5
		-ratio						输入剔除最大残差比例，拟合后跟之前数据相减，以最大的差值80%作为例子，80%-100%的数据删除。
										残差比例越大，拟合时间越长，缺陷结果越精确，范围[1,100]
		-residualThreshold			输入残差阈值，所有点的残差（迭代）小于该值，则停止迭代。残差阈值越小，拟合时间越长，缺陷结果越精确，取值大于等于0
		-defectType					输入缺陷类型，0代表凹，1代表凸，2代表凹&凸
		-concaveThreshold			输入凹陷缺陷阈值，低于拟合平面该阈值的为凹陷，取值大于0
		-convexThreshold			输入凸起缺陷阈值，高于拟合平面该阈值的为凸起，取值大于0

		Output:
		-dstImage					输出缺陷图像,三值图，128（灰色）表示无凹凸，0（黑色）表示凹陷，255（白色）表示凸起
		-diffImage					输出差值图像，x/y方向分辨率与原图像一致，z值为真实值
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long SurfaceBasedDetection(SciRangeImage &srcImage, SciROI &ROI, int fitMethod, int samplingStep, int N, int ratio, double residualThreshold,
			int defectType, double concaveThreshold, double convexThreshold, SciImage *dstImage, SciRangeImage *diffImage = NULL);
	private:
		void* pVar;
	};
}
