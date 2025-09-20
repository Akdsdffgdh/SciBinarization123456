
#pragma once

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
	class SCI_DLL_EXPORTS SciDop
	{
	public:
		SciDop();
		~SciDop();
		//dop的那个recurrenceCoeffs和导数
		//底层级别接口

		/**********************************************************************************************************
		Function: GenerateDopBasis （用于全局多项式拟合）
		Description:        生成一组离散正交多项式正交基
		Input:
		-srcArray					输入的点数组的x序列
		-n					基函数数量（对应多项式阶数减1）
		Output:
		-basis				输出离散多项式正交基
		-derivativeBasis				多项式正交基的导数
		-recurrenceCoeffs	递归系数（可用于插值和普通多项式系数递推）
		Return:             正确返回0
		**********************************************************************************************************/
		long GenerateDopBasis(Sci3DDoubleArray& srcArray, int n, SciMatrix* basis, SciMatrix* recurrenceCoeffs = NULL, SciMatrix* derivativeBasis = NULL);
		/**********************************************************************************************************
		Function: GenerateGramDopBasis （用于全局多项式拟合）
		Description:       生成一组离散正交多项式标准正交基(Gram节点）
		Input:
		-m					在[-1,1]之间均匀采样的m个点的x序列
		-n					基函数数量（对应多项式阶数减1）
		Output:
		-basis				输出离散多项式正交基
		-derivativeBasis				多项式正交基的导数
		-recurrenceCoeffs	递归系数（可用于插值和普通多项式系数递推）
		Return:             正确返回0
		**********************************************************************************************************/
		long GenerateGramDopBasis(int m, int n, SciMatrix* basis, SciMatrix* recurrenceCoeffs = NULL, SciMatrix* derivativeBasis = NULL);


		/**********************************************************************************************************
		Function: GenerateDopLocalBasis （用于局部样条多项式拟合）
		Description:      生成一组离散正交局部样条多项式正交基
		Input:
		-srcArray				  输入的点数组的x序列
		-n	              基函数数量
		-kernelSize		  局部邻域核大小（奇数），范围(n,n+[1,3,5,7,...], 推荐n+[1,3,5] ，比n大太多容易过拟合
		Output:
		-basis		  输出离散局部样条多项式正交基
		Return:           正确返回0
		**********************************************************************************************************/
		long GenerateDopLocalBasis(Sci3DDoubleArray& srcArray, int n, int kernelSize, SciMatrix* basis);
		//下面俩帮永斌写的
		long GenerateDopLocalBasis(Sci3DDoubleArray& x, Sci3DDoubleArray &originDataX, int n, int kernelSize, SciMatrix* dst);
		long GenerateDopLocalBasis(Sci3DDoubleArray& x, Sci3DDoubleArray& y, int n, int kernelSize, SciMatrix* dst, SciMatrix* polyCoeffs, SciMatrixArray *recurrenceCoeffs);
		/**********************************************************************************************************
		Function: GenerateGramDopLocalBasis （用于全局多项式拟合）
		Description:       生成一组离散正交多项式标准正交基(Gram节点）
		Input:
		-m					在[-1,1]之间均匀采样的m个点的x序列
		-n					基函数数量（对应多项式阶数减1）
		-kernelSize		    局部邻域核大小（奇数），范围(n,n+[1,3,5,7,...], 推荐n+[1,3,5] ，比n大太多容易过拟合
		Output:
		-basis				输出离散局部样条多项式正交基
		Return:             正确返回0
		**********************************************************************************************************/
		long GenerateGramDopLocalBasis(int m, int n, int kernelSize, SciMatrix* basis);


		/**********************************************************************************************************
		Function: DopDiffLocal
		Description:      生成一个全局矩阵算子，该算子实现了局部微分的计算
		Input:
		-x				  输入的点数组的x序列
		-n                基函数数量
		-kernelSize		  局部邻域核大小（奇数）
		Output:
		-localDifferentialMatrix			  输出局部微分的结果
		Return:              正确返回0
		**********************************************************************************************************/
		long DopDiffLocal(Sci3DDoubleArray& x, int n, int kernelSize, SciMatrix* localDifferentialMatrix);


		/**********************************************************************************************************
		Function: dopGenConstrainedBasis
		Description:      该函数将一组约束C应用于一组基函数B 。
		Input:
		-constraint			 约束条件
		-basis				 离散多项式正交基
		Output:
		-constraintBasis					 约束基函数
		-X					 Bc＝B*X //如果没用可以写到内部
		Return:              正确返回0
		**********************************************************************************************************/
		long DopConstrainedBasis(SciMatrix &constraint, SciMatrix &basis, SciMatrix *constraintBasis, SciMatrix *X);

		/**********************************************************************************************************
		Function: DopGenConstrained
		Description:      计算一组约束条件下的特定函数，并确定一组以齐次方式满足约束条件的基函数 。
		Input:
		-srcArray				  输入的点数组的x序列
		-n						  基函数数量
		-constraintMatrix		  约束矩阵，m个约束条件，T大小为 m * 3，矩阵第一列代表阶数
		0 0 1
		如 T =	0 1 1
		2 2 0
		就代表曲线通过(0,1), (1,1)两个点
		同时曲线的二阶导数曲线通过(2,0)这个点
		- kernelSize		    局部邻域核大小（奇数）
		- nD				局部基函数数量
		Output:
		-dstArray				 输出对应x点数组的y坐标
		-constraintBasisMatrix	 约束基函数矩阵
		-polyCoeffs				 多项式系数，长度为 n
		Return:           正确返回0
		**********************************************************************************************************/
		//long DopGenConstrained(Sci3DDoubleArray &x, int n, SciMatrix &T, Sci3DDoubleArray *ypMD, SciMatrix *Bh);
		long DopGenConstrained(Sci3DDoubleArray &srcArray, int n, SciMatrix &constraintMatrix, Sci3DDoubleArray *dstArray, SciMatrix *constraintBasisMatrix, Sci3DDoubleArray *polyCoeffs);
		long DopGenConstrained(Sci3DDoubleArray &srcArray, int n, SciMatrix &constraintMatrix, int kernelSize, int nD, Sci3DDoubleArray *dstArray, SciMatrix *constraintBasisMatrix, Sci3DDoubleArray *polyCoeffs);
		/**********************************************************************************************************
		Function: DopSine
		Description:      生成一组正弦基函数及其导数 。
		Input:
		-basisPoints			 基函数中的点数
		-n				 基函数数量
		Output:
		-dstArray			 在[0,1]之间均匀采样的basisPoints个点的序列
		-basis				输出离散多项式正交基
		-derivativeBasis				多项式正交基的导数
		Return:              正确返回0
		**********************************************************************************************************/
		long DopSine(int basisPoints, int n, Sci3DDoubleArray *dstArray, SciMatrix *basis, SciMatrix *derivativeBasis);


		/**********************************************************************************************************
		Function: dopFit
		Description:         高阶次正交多项式拟合
		Input:
		-srcArrayX				     输入的点数组的x序列
		-srcArrayY				     输入的点数组的y序列
		-n                   基函数数量（对应多项式阶数减1）
		Output:
		-polyCoeffs			 多项式系数
		-basis				 输出离散多项式正交基
		-recurrenceCoeffs    递归系数（可用于插值和普通多项式系数递推）
		Return:              正确返回0
		**********************************************************************************************************/
		long DopFit(Sci3DDoubleArray &srcArrayX, Sci3DDoubleArray &srcArrayY, int n, Sci3DDoubleArray *polyCoeffs, SciMatrix *basis, SciMatrix *recurrenceCoeffs);

		/**********************************************************************************************************
		Function: dopVal
		Description:       计算高阶拟合的结果
		Input:
		-srcArray				     输入的点数组的x序列
		-polyCoeffs			      多项式系数
		-basis					离散多项式正交基
		-recurrenceCoeffs			递归系数（可用于插值和普通多项式系数递推）
		Output:
		- dstArray				高阶拟合的结果
		Return:              正确返回0
		**********************************************************************************************************/
		long DopVal(Sci3DDoubleArray &srcArray, Sci3DDoubleArray &polyCoeffs, SciMatrix &basis, SciMatrix &recurrenceCoeffs, Sci3DDoubleArray *dstArray);


		/**********************************************************************************************************
		Function: dopInterpolate
		Description:       利用生成的正交基，和拟合的系数，进行多项式插值计算
		Input:
		-srcArray					要执行插值的列向量
		-polyCoeffs			多项式的系数
		-recurrenceCoeffs   递归系数
		Output:
		-dstyArray			插值结果
		-basis				插值点对应的基函数
		Return:             正确返回0
		**********************************************************************************************************/
		long DopInterpolate(Sci3DDoubleArray &srcArray, Sci3DDoubleArray &polyCoeffs, SciMatrix &recurrenceCoeffs, Sci3DDoubleArray *dstyArray, SciMatrix *basis);
		long DopInterpolate(Sci3DDoubleArray &originData, int kernelSize, Sci3DDoubleArray &x, SciMatrix &polyCoeffs, SciMatrixArray &recurrenceCoeffs, Sci3DDoubleArray *dsty, SciMatrix *dstg);
		long DopLocalInterpolate(Sci3DDoubleArray &x, Sci3DDoubleArray &polyCoeffs, SciMatrix &recurrenceCoeffs, Sci3DDoubleArray *dsty, SciMatrix *dstg);
		/**********************************************************************************************************
		Function: DopWeighted
		Description:       生成离散正交加权基
		Input:
		-basis			离散多项式正交基
		-weight					权重，其长度必须与点数相同
		Output:
		-UI				Bw = B * Ui//感觉这个接口可以不输出
		-weightedBasis				加权多项式基
		Return:             正确返回0
		**********************************************************************************************************/
		long DopWeighted(SciMatrix &basis, SciMatrix &weight, SciMatrix *Ui, SciMatrix *weightedBasis);

		//应用级别接口

		/**********************************************************************************************************
		Function: dopGramPolyTransform （正交频域变换）
		Description:    2D 图像 Gram polynomial transformation
		Input:
		-src				输入图像值矩阵
		Output:
		-dst				频谱分布
		-basisX					x方向正交基
		-basisY					y方向正交基
		Return:             正确返回0
		**********************************************************************************************************/
		long DopGramPolyTransform(SciMatrix &src, SciMatrix*dst, SciMatrix *basisX, SciMatrix*basisY);
		/**********************************************************************************************************
		Function: dopGramPolyInverseTransform （正交频域逆变换）
		Description:      正交频域逆变换
		Input:
		-src				输入图像频谱分布
		-basisX					x方向正交基
		-basisY					y方向正交基
		Output:
		-dst				图像值分布
		Return:              正确返回0
		**********************************************************************************************************/
		long DopGramPolyInverseTransform(SciMatrix &src, SciMatrix &Bx, SciMatrix&By, SciMatrix*dst);

		/**********************************************************************************************************
		Function: PolyCurveApproxByConstrained
		Description:       带约束项的曲线拟合。
		Input:
		-srcArrayX				  输入的点数组的x序列
		-srcArrayY				  输入的点数组的y序列
		-n						  基函数数量
		-constraintMatrix		  约束矩阵，m个约束条件，T大小为 m * 3，矩阵第一列代表阶数
										0 0 1
								如 T =	0 1 1
										2 2 0
								  就代表曲线通过(0,1), (1,1)两个点
							同时曲线的二阶导数曲线通过(2,0)这个点
		Output:
		-dstArrayY				输出拟合结果
		Return:              正确返回0
		**********************************************************************************************************/
		long PolyCurveApproxByConstrained(Sci3DDoubleArray &srcArrayX, Sci3DDoubleArray&srcArrayY, int n, SciMatrix &constraintMatrix, Sci3DDoubleArray *dstArrayY);
		/**********************************************************************************************************
		Function: PolyCurveApproxByWeighted
		Description:       带权重的曲线拟合。
		Input:
		-srcArrayX				  输入的点数组的x序列
		-srcArrayY				  输入的点数组的y序列
		-n						  基函数数量
		-weightedMatrix			  权重矩阵
		
		Output:
		-dstArrayY				输出拟合结果
		Return:              正确返回0
		**********************************************************************************************************/
		long PolyCurveApproxByWeighted(Sci3DDoubleArray &srcArrayX, Sci3DDoubleArray&srcArrayY, int n, SciMatrix &weightedMatrix, Sci3DDoubleArray *dstArrayY);

		/**********************************************************************************************************
		Function: polyCurveApprox
		Description:       。
		
		Input:
		-srcX
		-srcY
		order
		Output:
		-dstY				输出深度图
		-coef
		-B
		-rG
		Return:              正确返回0
		**********************************************************************************************************/
		long PolyCurveApprox(Sci3DDoubleArray &srcX, Sci3DDoubleArray&srcY, int order, Sci3DDoubleArray *dstY, Sci3DDoubleArray *coef, SciMatrix *B, SciMatrix *rG);

		long DopPolyCurveVal(Sci3DDoubleArray &coef, SciMatrix &B, Sci3DDoubleArray *dstY);
		long DopPolyCurveVal(Sci3DDoubleArray &coef, SciMatrix &rG, Sci3DDoubleArray &xArr, Sci3DDoubleArray *yArr);
		/**********************************************************************************************************
		Function: PolyCurveApproxByDop
		Description:       根据输入2d点数组拟合曲线，并生成对应曲线上对应X坐标的Y
		Input:
		-srcX				输入点数组的X坐标
		-srcY				输入点数组的Y坐标
		-order				基函数数量
		-resampleX			采样的X坐标

		Output:
		-dstY				输出X对应的Y拟合结果
		-coef				拟合系数
		Return:              正确返回0
		**********************************************************************************************************/
		long PolyCurveApproxByDop(Sci3DDoubleArray &srcX, Sci3DDoubleArray&srcY, int order, Sci3DDoubleArray &resampleX, Sci3DDoubleArray *dstY);

		long PolyCurveApproxByDop(Sci3DDoubleArray &srcX, Sci3DDoubleArray&srcY, int order, Sci3DDoubleArray *dstY);

		long PolyCurveApproxByDop(Sci3DDoubleArray &srcX, Sci3DDoubleArray&srcY, int order, Sci3DDoubleArray *dstY, Sci3DDoubleArray *coef);
		/**********************************************************************************************************
		Function: PolyCurveApproxByLocalDop
		Description:		生成一个全局矩阵算子，该算子实现了局部正交多项式拟合
		Input:
		-src				点数组
		-order				基函数数量
		-kernelSize			局部邻域核大小（奇数）
		-sampleX			采样点X坐标
		-kernelSizeCol		X方向局部邻域核大小
		Output:
		-dstY				输出X对应的Y拟合结果
		Return:              正确返回0
		**********************************************************************************************************/
		long  PolyCurveApproxByLocalDop(SciPointArray &src, int order, int kernelSize, Sci3DDoubleArray &sampleX, Sci3DDoubleArray *dstY);
		/**********************************************************************************************************
		Function: PolySurfaceApproxByLocalDop
		Description:       深度图局部正交多项式拟合
		Input:
		-srcRangeImage      输入深度图
		kernelSizeX		X方向局部邻域核大小（奇数）
		kernelSizeY		Y方向局部邻域核大小（奇数）
		orderX          X方向基函数数量
		orderY			Y方向基函数数量

		Output:
		-dst				输出深度图
		Return:              正确返回0
		**********************************************************************************************************/
		long  PolySurfaceApproxByLocalDop(SciRangeImage &srcRangeImage, int kernelSizeX, int kernelSizeY, int orderX, int orderY, SciRangeImage *dstRangeImage);
		/**********************************************************************************************************
		Function: PolySurfaceApproxByLocalDop
		Description:        深度图正交多项式拟合
		Input:
		-srcRangeImage      输入深度图
		orderX			X方向基函数数量
		orderY			Y方向基函数数量
		Output:
		-dst			    输出深度图
		Return:              正确返回0
		**********************************************************************************************************/
		long PolySurfaceApproxByDop(SciRangeImage &srcRangeImage, int orderX, int orderY, SciRangeImage *dstRangeImage);
		long PolySurfaceApproxByDopGenConstrained(SciRangeImage &srcRangeImage, int orderX, int orderY, SciMatrix &constraintMatrixX, SciMatrix &constraintMatrixY, SciRangeImage *dstRangeImage);
		long PolySurfaceApproxByWeighted(SciRangeImage &srcRangeImage, int orderX, int orderY, SciMatrix &weightedMatrix, SciRangeImage *dstRangeImage);
		/**********************************************************************************************************
		Function: PolySurfaceGradientDop
		Description:       计算深度图的局部梯度
		Input:
		-srcRangeImage     输入深度图
		kernelSizeY		Y方向局部邻域核大小（奇数）
		kernelSizeX		X方向局部邻域核大小（奇数）
		orderX            X方向基函数数量
		orderY			Y方向基函数数量
		dx					X方向步长
		dy					Y方向步长
		Output:
		-gXdst			    输出X方向梯度
		-gYdst		        输出Y方向梯度
		-gTdst		        输出总梯度
		Return:              正确返回0
		**********************************************************************************************************/
		long PolySurfaceGradientDop(SciRangeImage &srcRangeImage, int kernelSizeX, int kernelSizeY, int orderX, int orderY, int dx, int dy, SciMatrix *gradientX, SciMatrix *gradientY, SciMatrix *magnitude);
		/**********************************************************************************************************
		Function: ImageFillHoles
		Description:       填充ROI区域的无效值孔洞
		Input:
		-srcRangeImage      待填充图像
		-ROI                                ROI
		order			基函数数量
		Output:
		-dstRangeImage                输出图像
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		//long RangeImageFillHoles(SciRangeImage &srcRangeImage, SciROI &ROI, int kernelSize, SciRangeImage *dstRangeImage, int method);
		long RangeImageFillHoles(SciRangeImage &srcRangeImage, SciROI &ROI, int order, SciRangeImage *dstRangeImage);
		long RangeImageFillHoles(SciRangeImage &srcRangeImage, SciROI &ROI,  SciRangeImage *dstRangeImage);
		long SurfaceReconstructionByGradient(SciRangeImage &gradientX, SciRangeImage &gradientY, int number, SciRangeImage *dstRangeImage);
	private:
		void *pVar;

	};
}

