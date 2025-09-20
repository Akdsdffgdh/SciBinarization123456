#ifndef SCICOLORMATCHDLG_H
#define SCICOLORMATCHDLG_H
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
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#endif

namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DCurveBasedDetectionDlg
	{
	public:
		Sci3DCurveBasedDetectionDlg();
		~Sci3DCurveBasedDetectionDlg();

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
		-templateImage				模板图像
		-ROI						输入ROI,支持正矩形、斜矩形、圆环形、无定义ROI
		-selectTemplate				是否选择模板图像，选择则不进行拟合，速度较快
		-contourDirection			轮廓方向，ROI为圆环形时0代表顺时针，1代表从外到内，ROI为其他类型时0代表从左到右，1代表从上到下
		-searchLineCount			搜索线条数，范围[1,1000]
		-samplingStep				采样步长，每隔N步取一个数据，以此减少拟合数据量。采样步长越小，拟合时间越长，缺陷结果越精确，范围[1,10]
		-fitMethod					拟合方法,0代表多项式拟合，1代表高斯拟合，2代表正弦拟合，3代表三次B样条曲线插值，
										4表示Catmull_Rom样条插值，5表示自然三次样条曲线插值
		-N							fitMethod为0时，表示多项式次数，范围[1,20];fitMethod为2时，表示正弦周期，范围大于等于1
		-rejectRatio				剔除异常点比例,范围：[0,99]
		-rejectDistance				剔除异常点的的距离，范围大于0
		-defectType					缺陷类型，0代表凹，1代表凸，2代表凹&凸
		-concaveThreshold			凹陷缺陷阈值，低于拟合平面该阈值的为凹陷，取值大于0
		-convexThreshold			凸起缺陷阈值，高于拟合平面该阈值的为凸起，取值大于0
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciRangeImage &templateImage, SciROI &ROI, bool selectTemplate, int contourDirection, int searchLineCount, int samplingStep, int fitMethod,
			 int N, int rejectRatio, double rejectDistance, int defectType, double concaveThreshold, double convexThreshold);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取3D表面拟合缺陷检测算子参数
		Output:
		-templateImage				模板图像
		-ROI						输入ROI
		-selectTemplate				是否选择模板图像，选择则不进行拟合，速度较快
		-contourDirection			轮廓方向，ROI为圆环形时0代表顺时针，1代表从外到内，ROI为其他类型时0代表从左到右，1代表从上到下
		-searchLineCount			搜索线条数
		-samplingStep				采样步长，每隔N步取一个数据，以此减少拟合数据量。采样步长越小，拟合时间越长，缺陷结果越精确
		-fitMethod					拟合方法,0代表多项式拟合，1代表高斯拟合，2代表正弦拟合，3代表三次B样条曲线插值，
										4表示Catmull_Rom样条插值，5表示自然三次样条曲线插值
		-N							fitMethod为0时，表示多项式次数;fitMethod为2时，表示正弦周期
		-rejectRatio				剔除异常点比例
		-rejectDistance				剔除异常点的的距离
		-defectType					缺陷类型，0代表凹，1代表凸，2代表凹&凸
		-concaveThreshold			凹陷缺陷阈值，低于拟合平面该阈值的为凹陷，取值大于0
		-convexThreshold			凸起缺陷阈值，高于拟合平面该阈值的为凸起，取值大于0
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciRangeImage *fitImage, SciROI *ROI, bool *selectTemplate, int *contourDirection, int *searchLineCount, int *samplingStep, int *fitMethod,
			int *N, int *rejectRatio, double *rejectDistance, int *defectType, double *concaveThreshold, double *convexThreshold);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数，根据设置的参数值进行3D表面拟合缺陷检测
		Input:
		-srcImage            输入的图像
		Output:
		-dstImage			 输出缺陷图像,三值图，128（灰色）表示无凹凸，0（黑色）表示凹陷，255（白色）表示凸起
		-diffImage			 差值图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciRangeImage &srcImage, SciImage *dstImage, SciRangeImage *diffImage = NULL);
	private:
		void *pVar;
	};


	class SCI_DLL_EXPORTS Sci3DCurveBasedDetection
	{
	public:
		Sci3DCurveBasedDetection();
		~Sci3DCurveBasedDetection();

		/**********************************************************************************************************
		Function: ExtractContour
		Description:        根据图像数据提取轮廓线
		Input:
		-srcImage			输入图像
		-ROI          		输入ROI,支持正矩形、斜矩形、圆环形、无定义ROI
		-contourDirection	轮廓方向，ROI为圆环形时0代表顺时针，1代表从外到内，ROI为其他类型时0代表从左到右，1代表从上到下
		-searchLineCount	搜索线条数，范围[1,1000]
		-samplingStep		采样步长，每隔N步取一个数据，以此减少拟合数据量。采样步长越小，拟合时间越长，缺陷结果越精确，范围[1,10]
		Output:
		-dstContour			输出轮廓线（x坐标从0开始）
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ExtractContour(SciRangeImage &srcImage, SciROI &ROI, int contourDirection, int searchLineCount, int samplingStep, SciPointArray* dstContour);


		/**********************************************************************************************************
		Function: GenFitCurve
		Description:        根据输入轮廓生成拟合曲线
		Input:
		-contours			输入轮廓点，ExtractContour函数提取的轮廓线
		-coef				输入拟合系数（通过SciGeometryMeasure模块中的拟合函数获取）
		-type				拟合方式，0表示多项式拟合，1表示高斯拟合，2表示正弦拟合
		Output:
		-dstContour			输出拟合轮廓线
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long GenFitCurve(SciPointArray &contours,SciVarArray &coef, int type, SciPointArray* dstContour);

		/**********************************************************************************************************
		Function: GenFitImage
		Description:        根据轮廓线生成表面
		Input:
		-srcImage			输入图像
		-ROI				输入ROI，，建议与ExtractContour函数的ROI保持一致
		-curvePoints        输入轮廓线，建议根据GenFitCurve或SciGeometryMeasure模块中的GenSplineCurve函数生成轮廓线
		-contourDirection	轮廓截面方向，建议与ExtractContour函数的contourDirection保持一致, ROI为圆环形时0代表顺时针，1代表从外到内，
								ROI为其他类型时0代表从左到右，1代表从上到下
		Output:
		-fitImage			输出拟合图像,ROI外接矩形内的拟合图
		-dstImage			输出图像，与原图像大小一致，ROI内为拟合结果，ROI外为无效值
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long GenSurface(SciRangeImage &srcImage, SciROI &ROI, SciRangeImage *fitImage, SciPointArray &curvePoints, int contourDirection, SciRangeImage *dstImage = NULL);

		/**********************************************************************************************************
		Function: CalDiffImage
		Description:       计算差值图像
		Input:
		-srcImage			输入图像
		-fitImage			输入拟合图像
		-ROI				输入ROI，建议与ExtractContour函数的ROI保持一致
		Output:
		-dstImage			输出差值图像
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalDiffImage(SciRangeImage &srcImage, SciRangeImage &fitImage, SciROI &ROI, SciRangeImage *dstImage);

		/**********************************************************************************************************
		Function: CalDefectImage
		Description:       计算缺陷图像
		Input:
		-diffImage			输入差值图像
		-ROI				输入ROI，建议与ExtractContour函数的ROI保持一致
		-defectType			输入缺陷类型，0代表凹，1代表凸，2代表凹&凸
		-concaveThreshold	凹陷阈值，低于拟合平面该阈值的为凹陷，取值大于0
		-convexThreshold	凸起阈值，高于拟合平面该阈值的为凸起，取值大于0
		Output:
		-dstImage			输出缺陷图像,三值图，128（灰色）表示无凹凸，0（黑色）表示凹陷，255（白色）表示凸起
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalDefectImage(SciRangeImage &diffImage, SciROI &ROI, SciImage *dstImage, int defectType, double concaveThreshold, double convexThreshold);

	private:

	};
}
#endif // SCIFITCURVEDETECTIONDLG_H
