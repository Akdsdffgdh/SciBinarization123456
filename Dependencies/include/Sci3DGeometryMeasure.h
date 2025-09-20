// Sci3DGeometryMeasure.h : Sci3DGeometryMeasure DLL 的主头文件
//

#pragma once
#include "Sci3DData.h"

#include <vector>
class Sci3DShape;
class Sci3DRect;

//enum Sci3DLineSegmentDistanceType
//{
//	SCI_3D_LINESEGMENTS_MIN_DISTANCE,
//	SCI_3D_LINESEGMENTS_MAX_DISTANCE,
//	SCI_3D_LINESEGMENTS_SEGMENT1_MEDIUM_TO_SEGMENT2_DISTANCE,
//	SCI_3D_LINESEGMENTS_SEGMENT2_MEDIUM_TO_SEGMENT1_DISTANCE,
//};

//enum Sci3DRangeImageVolumnType
//{
//	SCI_3D_RANGEIMAGE_NO_INTERPOLATION,
//	SCI_3D_RANGEIMAGE_4_NEIGHBORHOOD_INTERPOLATION,
//	SCI_3D_RANGEIMAGE_8_NEIGHBORHOOD_INTERPOLATION
//};
namespace SCIMV
{


class __declspec(dllexport) Sci3DGeometryMeasure
{
public:
	Sci3DGeometryMeasure();
	~Sci3DGeometryMeasure();
public:
	/**********************************************************************************************************
	Function: PointToPointDistance
	Description:点到点的距离
	Input:
		srcPoint1       输入点1
		srcPoint2       输入点2
	Output:
		dist            两点之间距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToPointDistance(SciVector3d &srcPoint1, SciVector3d &srcPoint2, double *dist);
	/**********************************************************************************************************
	Function: PointToLineDistance
	Description:点到直线的距离
	Input:
	srcPoint        输入点
	srcLine         输入直线
	Output:
	dist            点到直线的距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToLineDistance(SciVector3d &srcPoint, Sci3DLine &srcLine, double *dist);
	
	/**********************************************************************************************************
	Function: PointToLineSegmentDistance
	Description:点到线段的距离
	Input:
	srcPoint           输入点
	srcLineSegment     输入线段
	Output:
	dist              点到线段的距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	//long PointToLineSegmentDistance(SciVector3d &srcPoint, Sci3DLineSegment &srcLineSegment, double *dist);
	
	/**********************************************************************************************************
	Function: PointToPlaneDistance
	Description:点到平面的距离
	Input:
	srcPoint       输入点
	srcPlane       输入平面
	Output:
	dist           点到平面的距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToPlaneDistance(SciVector3d &srcPoint, Sci3DPlane &srcPlane, double *dist);
	/**********************************************************************************************************
	Function: PointToSphereDistance
	Description:点到球面的距离
	Input:
	srcPoint       输入点
	srcSphere      输入球面
	Output:
	dist           点到球面的距离，若为正，则点在球面外，若为负，则点在球面内
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToSphereDistance(SciVector3d &srcPoint, Sci3DSphere &srcSphere, double *dist);
	/**********************************************************************************************************
	Function: PointToCircleDistance
	Description:点到圆的距离
	srcPoint       输入点
	srcCircle      输入圆
	Output:
	dist           点到圆的距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToCircleDistance(SciVector3d &srcPoint, Sci3DCircle &srcCircle, double *dist);
	/**********************************************************************************************************
	Function: PointToBoxDistance
	Description:点到立方体表面的距离
	srcPoint       输入点
	srcBox         输入立方体
	Output:
	dist           点到立方体的距离，若为正，则点在立方体外，若为负，则点在立方体内
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToBoxDistance(SciVector3d &srcPoint, Sci3DBox &srcBox, double *dist);
	/**********************************************************************************************************
	Function: PointToCylinderSurfaceDistance
	Description:点到圆柱面的距离
	srcPoint       输入点
	srcCylider     输入圆柱
	Output:
	dist           点到圆柱面的距离，若为正，则点在圆柱体外，若为负，则点在圆柱体内
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToCylinderSurfaceDistance(SciVector3d &srcPoint, Sci3DCylinder &srcCylider, double *dist);
	/**********************************************************************************************************
	Function: PointTolineProjection
	Description:点在直线上的投影
	Input:
	srcPoint       输入点
	srcLine        输入直线
	Output:
	dstPoint       点在直线上的投影点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToLineProjection(SciVector3d &srcPoint, Sci3DLine &srcLine, SciVector3d *dstPoint);
	/**********************************************************************************************************
	Function: PointToPlaneProjection
	Description:点在平面的投影点
	srcPoint       输入点
	srcPlane       输入平面
	Output:
	dstPoint       点在平面上的投影点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToPlaneProjection(SciVector3d &srcPoint, Sci3DPlane &srcPlane, SciVector3d *dstPoint);
	/**********************************************************************************************************
	Function: PointToCylinderSurfaceProjection
	Description:点在圆柱的投影点
	srcPoint       输入点
	srcCylider       输入圆柱
	Output:
	dstPoint       点在圆柱面上的投影点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToCylinderSurfaceProjection(SciVector3d &srcPoint, Sci3DCylinder &srcCylider, SciVector3d *dstPoint);
	/**********************************************************************************************************
	Function: PointToCircleProjection
	Description:点在圆的投影点
	srcPoint       输入点
	srcCircle      输入圆
	Output:
	dstPoint       点在圆上的投影点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToCircleProjection(SciVector3d &srcPoint, Sci3DCircle &srcCircle, SciVector3d *dstPoint);
	/**********************************************************************************************************
	Function: PointToSphereProjection
	Description:点在球面上的投影点
	srcPoint       输入点
	srcSphere      输入球面
	Output:
	dstPoint       点在球面上的投影点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToSphereProjection(SciVector3d &srcPoint, Sci3DSphere &srcSphere, SciVector3d *dstPoint);
	/**********************************************************************************************************
	Function: PointToBoxProjection
	Description:点在立方体的投影点
	srcPoint       输入点
	srcBox         输入立方体
	Output:
	dstPoint       点在立方体表面上的投影点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToBoxProjection(SciVector3d &srcPoint, Sci3DBox &srcBox, SciVector3d *dstPoint);

	/**********************************************************************************************************
	Function: FitPlane
	Description:拟合平面
	Input:
	srcPointCloud        输入点云,有效点数不少于3个
	Output:
	dstPlane       拟合到的平面
	meanError      平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FitPlane(SciPointCloud &srcPointCloud, Sci3DPlane *dstPlane, double *meanError = NULL);
	/**********************************************************************************************************
	Function: FitPlane
	Description:拟合平面
	Input:
	srcPoints       输入点云
	Output:
	dstPlane       拟合到的平面
	meanError      平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FitPlane(SciVector3dArray &srcPoints, Sci3DPlane *dstPlane, double *meanError = NULL);
	/**********************************************************************************************************
	Function: FitPlane
	Description:拟合平面
	Input:
	srcPoints        输入深度图
	ROI              ROI Sci2DRoi格式, 支持无定义ROI、正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
	Output:
	dstPlane       拟合到的平面
	meanError      平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FitPlane(SciRangeImage &srcImage, SciROI &ROI, Sci3DPlane *dstPlane, double *meanError = NULL);

	/**********************************************************************************************************
	Function: FitPlane
	Description:拟合平面
	Input:
	srcPoints        输入深度图
	ROIs             SciROIArray格式, ROIArray内部子ROI仅支持无定义ROI、rect1，rect2，circle，torrus，ellipse, polygon 以及 Mask，其他返回SCI_ERR_ROI_TYPE;
	Output:
	dstPlane       拟合到的平面
	meanError      平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FitPlane(SciRangeImage &srcImage, SciROIArray &ROIs, Sci3DPlane *dstPlane, double *meanError = NULL);

	/**********************************************************************************************************
	Function: FindConvexHull
	Description:凸包检测
	Input:
	srcPoints        输入深度图
	ROI             ROI Sci2DRoi格式, 支持无定义ROI、正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
	Output:
	mesh       凸包三角面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FindConvexHull(SciRangeImage &srcImage, SciROI &ROI, SciTriangleMesh* mesh);

	/**********************************************************************************************************
	Function: FindConvexHull
	Description:凸包检测
	Input:
	srcPoints        输入深度图
	ROIs             SciROIArray格式, ROIArray内部子ROI仅支持无定义ROI、rect1，rect2，circle，torrus，ellipse, polygon 以及 Mask，其他返回SCI_ERR_ROI_TYPE;
	Output:
	mesh       凸包三角面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FindConvexHull(SciRangeImage &srcImage, SciROIArray &ROIs, SciTriangleMesh* mesh);

	/**********************************************************************************************************
	Function: FindConvexHull
	Description:凸包检测
	Input:
	srcPoints        输入点数组

	Output:
	mesh       凸包三角面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FindConvexHull(SciVector3dArray &srcPoints, SciTriangleMesh* mesh);

	/**********************************************************************************************************
	Function: TrianglePlane
	Description:得到三角网格的一个面
	Input:
	mesh        输入三角网格
	i           三角面索引
	Output:
	dst      三角面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long TrianglePlane(SciTriangleMesh &mesh, int i, Sci3DPlane *dst);

	/**********************************************************************************************************
	Function: FitCircle
	Description:拟合2d圆, 点数不少于三个点
	Input:
	srcPointCloud   输入点云，有效点数不少于3个
	Output:
	dstCircle       拟合到的圆
	meanError       平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FitCircle(SciPointCloud &srcPointCloud, Sci3DCircle *dstCircle, double *meanError=NULL);
	/**********************************************************************************************************
	Function: FitCylinder
	Description:拟合圆柱
	Input:
	srcPointCloud   输入点云,有效点数不少于4个
	Output:
	dstCylinder     拟合到的圆柱
	meanError       平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FitCylinder(SciPointCloud &srcPointCloud, Sci3DCylinder *dstCylinder, double *meanError=NULL);
	
	/**********************************************************************************************************
	Function: FitLine
	Description:拟合直线
	Input:
	srcPointCloud  输入点云,有效点数不少于2个
	Output:
	dstLine        拟合到的直线
	meanError      平均距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FitLine(SciPointCloud &srcPointCloud, Sci3DLine *dstLine, double *meanError=NULL);
	
	/**********************************************************************************************************
	Function: FitSphere
	Description:拟合球面，点数不少于2个
	Input:
	srcPointCloud   输入点云
	Output:
	dstSphere       拟合到的球面
	meanError       平均距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long FitSphere(SciPointCloud &srcPointCloud, Sci3DSphere *dstSphere, double *meanError = NULL);

	/**********************************************************************************************************
	Function: FitPolySurface
	Description : 多项式拟合曲面，点数不少于3个
	Input :
	points               输入点数组
	n                    多项式次数
	residualThreshold    残差阈值，所有点的残差（迭代）小于该值，则停止迭代。残差阈值越小，拟合时间越长，缺陷结果越精确，取值大于等于0
	ratio                输入剔除最大残差比例，拟合后跟之前数据相减，以最大的差值80%作为例子，80%-100 % 的数据删除。残差比例越大，拟合时间越长，缺陷结果越精确，范围[1, 100]
	Output :
	coef          多项式系数         
	xCoefficients 多项式x的次数
    yCoefficients 多项式y的次数
	Return : 正确返回值为0，其他返回值详见错误码FitGaussianSurface
	**********************************************************************************************************/
	long FitPolySurface(SciVector3dArray &points, int n, double residualThreshold, double ratio , SciVarArray *coef, SciVarArray *xCoefficients, SciVarArray *yCoefficients);

	/**********************************************************************************************************
	Function: FitGaussianSurface
	Description : 高斯拟合曲面，点数不少于1个
	Input :
	points                         输入点数组
	residualThreshold              残差阈值，所有点的残差（迭代）小于该值，则停止迭代。残差阈值越小，拟合时间越长，缺陷结果越精确，取值大于等于0
	ratio                          输入剔除最大残差比例，拟合后跟之前数据相减，以最大的差值80%作为例子，80%-100 % 的数据删除。残差比例越大，拟合时间越长，缺陷结果越精确，范围[1, 100]
	Output :
	gaussianCoefficients           高斯拟合曲面系数
	Return : 正确返回值为0，其他返回值详见错误码FitGaussianSurfaceleast
	**********************************************************************************************************/
	long FitGaussianSurface(SciVector3dArray &points, double residualThreshold, double ratio, SciVarArray *gaussianCoefficients);

	//20220901新增
	/**********************************************************************************************************
	Function: LeastSqaurePlaneFit
	Description:    拟合平面
	Input:
	srcPoints       输入点数组
	maxUpperDist    参与拟合点在平面上方的最大偏差距离，大于0（如：平面上方距离为2，输入则为2；）
	minLowerDist    参与拟合点在平面下方的最大偏差距离，小于0（如：平面下方距离为2，输入则为-2；）
	iterations      迭代次数，最小为1
	Output:
	dstPlane        拟合到的平面
	meanError       平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LeastSqaurePlaneFit(SciVector3dArray &srcPoints, double maxUpperDist, double minLowerDist, int iterations, Sci3DPlane *dstPlane, double *meanError = NULL);

	/**********************************************************************************************************
	Function: LeastSqaurePlaneFit
	Description:     拟合平面
	Input:
	srcPoints        输入深度图
	ROI              ROI Sci2DRoi格式, 支持无定义ROI、正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
	maxUpperDist    参与拟合点在平面上方的最大偏差距离，大于0（如：平面上方距离为2，输入则为2；）
	minLowerDist    参与拟合点在平面下方的最大偏差距离，小于0（如：平面下方距离为2，输入则为-2；）
	iterations      迭代次数，最小为1
	Output:
	dstPlane         拟合到的平面
	meanError        平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LeastSqaurePlaneFit(SciRangeImage &srcImage, SciROI &ROI,
		double maxUpperDist, double minLowerDist, int iterations, Sci3DPlane *dstPlane, double *meanError = NULL);

	/**********************************************************************************************************
	Function: LeastSqaurePlaneFit
	Description:拟合平面
	Input:
	srcPoints        输入深度图
	ROIs             SciROIArray格式, ROIArray内部子ROI仅支持无定义ROI、rect1，rect2，circle，torrus，ellipse, polygon 以及 Mask，其他返回SCI_ERR_ROI_TYPE;
	maxUpperDist     参与拟合点在平面上方的最大偏差距离，不小于0（如：平面上方距离为2，输入则为2；）
	minLowerDist     参与拟合点在平面下方的最大偏差距离，不大于0（如：平面下方距离为2，输入则为-2；）
	iterations      迭代次数
	Output:
	dstPlane       拟合到的平面
	meanError      平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LeastSqaurePlaneFit(SciRangeImage &srcImage, SciROIArray &ROIs,
		double maxUpperDist, double minLowerDist, int iterations, Sci3DPlane *dstPlane, double *meanError = NULL);

	/**********************************************************************************************************
	Function: PlaneCoefficientConvert
	Description: 根据已知幅度参数转换为3D平面参数(垂直于XY平面的平面不建议使用，当A,B很大时，表示平面垂直于XY平面，存在误差)
	Input:
	A:           表征平面围绕y轴的旋转程度
	B:           表征平面围绕x轴的旋转程度
	C:           表征平面在z轴方向的平移距离
	shift:       偏移，对生成平面在z轴方向做进一步的偏移操作
	Output:
	dstPlane     根据参数生成的平面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long CoefficientPlaneConvert(double &A, double &B, double &C, double &shift, Sci3DPlane *dstPlane);

	/**********************************************************************************************************
	Function: PlaneCoefficientConvert
	Description: 根据已知3D平面参数转为幅度参数(垂直于XY平面的平面不建议使用，当A,B很大时，表示平面垂直于XY平面，存在误差)
	Input:
	inputPlane   已知平面
	Output:
	A:           表征平面围绕y轴的旋转程度
	B:           表征平面围绕x轴的旋转程度
	C:           表征平面在z轴方向的平移距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PlaneCoefficientConvert(Sci3DPlane &inputPlane, double *A, double *B, double *C);

	/**********************************************************************************************************
	Function: GetEquationParameter
	Description: 根据已知3D平面参数转为形象参数
	Input:
	inputPlane   已知平面
	Output:
	A:           x方向参数
	B:           y方向参数
	C:           z方向参数
	D：          原点到平面的距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long GetEquationParameter(Sci3DPlane& dstPlane, double *A, double *B, double *C, double *D);

	/**********************************************************************************************************
	Function: SetFromEquationParameter
	Description: 根据已知形象参数转为3D平面参数
	Input:
	A:           x方向参数
	B:           y方向参数
	C:           z方向参数
	D：          原点到平面的距离
	Output:
	inputPlane   根据参数生成的平面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long SetFromEquationParameter(double A, double B, double C, double D, Sci3DPlane *dstPlane);

	/**********************************************************************************************************
	Function: LeastSqaureCircleFit
	Description:拟合2d圆, 点数不少于三个点
	Input:
	srcPointArray   输入点数组，有效点数不少于3个
	Output:
	dstCircle       拟合到的圆
	meanError       平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LeastSqaureCircleFit(SciVector3dArray &srcPointArray, Sci3DCircle *dstCircle, double *meanError = NULL);

	/**********************************************************************************************************
	Function: LeastSqaureCylinderFit
	Description:拟合圆柱
	Input:
	srcPointArray   输入点数组,有效点数不少于4个
	Output:
	dstCylinder     拟合到的圆柱
	meanError       平均标准误差
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LeastSqaureCylinderFit(SciVector3dArray &srcPointArray, Sci3DCylinder *dstCylinder, double *meanError = NULL);

	/**********************************************************************************************************
	Function: LeastSqaureLineFit
	Description:拟合直线
	Input:
	srcPointArray  输入点数组,有效点数不少于2个
	Output:
	dstLine        拟合到的直线
	meanError      平均距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LeastSqaureLineFit(SciVector3dArray &srcPointArray, Sci3DLine *dstLine, double *meanError = NULL);

	/**********************************************************************************************************
	Function: LeastSqaureSphereFit
	Description:拟合球面，点数不少于2个
	Input:
	srcPointArray   输入点数组
	Output:
	dstSphere       拟合到的球面
	meanError       平均距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LeastSqaureSphereFit(SciVector3dArray &srcPointArray, Sci3DSphere *dstSphere, double *meanError = NULL);

	/**********************************************************************************************************
	Function: SolveLinerEquationsPolySurfaceFit
	Description : 多项式拟合曲面，点数不少于3个
	Input :
	points               输入点数组
	order                多项式阶数，最小为1
	iterations           迭代次数，最小为1
	residualThreshold    残差阈值，所有点的残差（迭代）小于该值，则停止迭代。残差阈值越小，拟合时间越长，缺陷结果越精确，取值大于0
	Output :
	coef          多项式系数
	xCoefficients 多项式x的次数
	yCoefficients 多项式y的次数
	Return : 正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long SolveLinerEquationsPolySurfaceFit(SciVector3dArray &points, int order, int iterations, double residualThreshold, SciVarArray *coef, SciVarArray *xCoefficients, SciVarArray *yCoefficients);

	/**********************************************************************************************************
	Function: SolveLinerEquationsGaussianSurfaceFit
	Description :                  高斯拟合曲面，点数不少于5个
	Input :
	points                         输入点数组
	iterations                     迭代次数，最小为1
	residualThreshold              残差阈值，所有点的残差（迭代）小于该值，则停止迭代。残差阈值越小，拟合时间越长，缺陷结果越精确，取值大于等于0
	Output :
	gaussianCoefficients           高斯拟合曲面系数
	Return : 正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long SolveLinerEquationsGaussianSurfaceFit(SciVector3dArray &points, int iterations, double residualThreshold, SciVarArray *gaussianCoefficients);

	/**********************************************************************************************************
	Function: LineTolineDistance
	Description:线到线的距离(输入的直线1与直线2必须为同一类型，且仅可以为直线或者线段类型；若为线段，计算的为线段的最近距离)
	Input:
	srcLine1       输入直线1
	srcLine2       输入直线2
	Output:
	dist           输出直线间距离
	dstPoint1      最近距离点对在line1上的点
	dstPoint2      最近距离点对在line2上的点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LineToLineDistance(Sci3DLine &srcLine1, Sci3DLine &srcLine2, double *dist, SciVector3d *dstPoint1=NULL, SciVector3d *dstPoint2=NULL);

	/**********************************************************************************************************
	Function: LinePlaneIntersection
	Description:直线与平面的交点
	Input:
	srcLine       输入直线
	srcPlane       输入平面
	Output:
	dstPoint      对应交点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LinePlaneIntersection(Sci3DLine &srcLine, Sci3DPlane &srcPlane, SciVector3d *dstPoint);
	/**********************************************************************************************************
	Function: LinesIntersection
	Description:直线与直线的交点
	Input:
	srcLine1       输入直线1
	srcLine2       输入直线2
	Output:
	dstPoint      对应交点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LinesIntersection(Sci3DLine &srcLine1, Sci3DLine &srcLine2, SciVector3d *dstPoint);
	/**********************************************************************************************************
	Function: PlanesIntersection
	Description:平面与平面的交线
	Input:
	srcPlane1       输入平面1
	srcPlane2       输入平面2
	Output:
	dstLine         对应交线
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PlanesIntersection(Sci3DPlane &srcPlane1, Sci3DPlane &srcPlane2, Sci3DLine *dstLine);
	/**********************************************************************************************************
	Function: PrincipleComponentAnalysis
	Description:主成分分析
	Input:
	srcPointCloud   输入点云,有效点云数量最少为3个
	Output:
	singularValue   奇异值
	eigenVector     对应奇异值的特征向量
	center          点云中心
	pose            变换矩阵
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PrincipleComponentAnalysis(SciPointCloud &srcPointCloud, SciVector3d *singularValue = NULL, SciVector3dArray *eigenVector = NULL, SciVector3d *center = NULL, SciMatrix4 *pose = NULL);
	/**********************************************************************************************************
	Function: Dimensionality
	Description:维度度
	Input:
	srcPointCloud   输入点云,有效点云数量最少为3个
	Output:
	ret             维度度

	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long Dimensionality(SciPointCloud &srcPointCloud, SciVector3d *ret);

	/**********************************************************************************************************
	Function: RansacBestLine
	Description: RANSAC拟合直线:在包含噪声的条件下进行拟合，随机采样点进行拟合
	Input:
	-srcPointCloud  输入点云，有效点个数不得小于3个
	-minNumPoints   定义了在最大范围内的邻点数目阈值，需小于点云数目(最小值为3)
	-maxDistance    最大范围
	-maxIterNum       迭代次数(大于等于3)
	-validPoints     参与了拟合的点云
	-invalidPoints   未参与拟合的点云
	Output:
	-bestLine      拟合到的直线
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long RansacBestLine(SciPointCloud &srcPointCloud, int minPointsNum, double maxDistance, int maxIterNum, Sci3DLine *dstLine, SciPointCloud *validPoints = NULL, SciPointCloud *invalidPoints = NULL);
	/**********************************************************************************************************
	Function: RansacBestPlane
	Description: RANSAC拟合平面:在包含噪声的条件下进行拟合，随机采样点进行拟合
	Input:
	-srcPointCloud  输入点云，有效点个数不得小于4个
	-minNumPoints   定义了在最大范围内的邻点数目阈值，需小于点云数目（最小值为4）
	-maxDistance       剔除距离
	-maxNumResults  拟合结果个数的最大值
	-maxIterNum       迭代次数(大于等于3)
	-validPoints     参与了拟合的点云
	-invalidPoints   未参与拟合的点云
	Output:
	-bestPlane      拟合到的平面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long RansacBestPlane(SciPointCloud &srcPointCloud, int minNumPoints, double maxDistance, int maxIterNum, Sci3DPlane *bestPlane, SciPointCloud *validPoints = NULL, SciPointCloud *invalidPoints = NULL);
	/**********************************************************************************************************
	Function: RansacBestCircle
	Description: RANSAC拟合圆:在包含噪声的条件下进行拟合，随机采样点进行拟合
	Input:
	-srcPointCloud  输入点云, 有效点个数不得小于4个
	-minRadius      最小半径
	-maxRadius      最大半径，最小半径和最大半径限定拟合圆的半径范围。
	-minNumPoints   定义了在最大范围内的邻点数目阈值，同时邻点数量不大于点云中有效点个数（最小值为4）
	-maxDistance    剔除距离
	-maxIterNum     迭代次数(大于等于3)
	-validPoints     参与了拟合的点云
	-invalidPoints   未参与拟合的点云
	Output:
	-bestCircle      拟合到的圆
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long RansacBestCircle(SciPointCloud &srcPointCloud, double minRadius, double maxRadius,
		int minNumPoints, double maxDistance, int maxIterNum, Sci3DCircle *bestCircle, SciPointCloud *validPoints = NULL, SciPointCloud *invalidPoints = NULL);
		
	/**********************************************************************************************************
	Function: RansacBestSphere
	Description: RANSAC拟合球面:在包含噪声的条件下进行拟合，随机采样点进行拟合
	Input:
	-srcPointCloud  输入点云,有效点云数量最少为4
	-minRadius      最小半径
	-maxRadius      最大半径，最小半径和最大半径限定拟合球面的半径范围。
	-minNumPoints   定义了在最大范围内的邻点数目阈值，同时邻点数量不大于点云中有效点个数（最小值为4）
	-maxDistance    剔除距离
	-maxIterNum     迭代次数(大于等于3)
	-validPoints     参与了拟合的点云
	-invalidPoints   未参与拟合的点云
	Output:
	-bestSphere      拟合到的球体
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long RansacBestSphere(SciPointCloud &srcPointCloud, double minRadius, double maxRadius,
		int minNumPoints, double maxDistance, int maxIterNum, Sci3DSphere *bestSphere, SciPointCloud *validPoints = NULL, SciPointCloud *invalidPoints = NULL);
		
	/**********************************************************************************************************
	Function: LineBoxIntersection
	Description: 线段与立方体交点
	Input:
	-srcLineSeg     输入线段（输入的直线类型为线段）
	-srcBox         输入立方体

	Output:
	-dstPoints		输出交点数组
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LineBoxIntersection(Sci3DLine &srcLineSeg, Sci3DBox &srcBox, SciVector3dArray *dstPoints);

	/**********************************************************************************************************
	Function: Sci3DShapeProjection
	Description: 3D图型在z=0平面上的投影图形
	Input:
	-src3DShape         输入图形 支持point、Line、LineSegment、Circle、Plane、Sphere、Triangle、Polygon
	Output:
	-dst3DShape         输出投影图形
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long Sci3DShapeProjection(Sci3DShape &src3DShape, Sci3DShape *dst3DShape);
	
	/**********************************************************************************************************
	Function: Sci3DShapeProjection
	Description: 3D图型在任意平面上的投影图形
	Input:
	-src3DShape          输入图形 支持point、Line、Segment、Circle、Plane、Sphere、Triangle、Polygon、 rect
	-plane               投影平面
	Output:
	-dst3DShape          输出投影图形
	Return:正确返回值为0，其他返回值详见错误码
**********************************************************************************************************/
	long Sci3DShapeProjection(Sci3DShape &src3DShape, Sci3DPlane &plane, Sci3DShape *dst3DShape);
	
	/**********************************************************************************************************
	Function: ComputePointCurvatures
	Description:          计算点云中每一点的曲率：曲率定义为与周围邻点的法向夹角平均值，反映了曲面的弯曲程度，平面的曲率为0。
	（三角网格数据中定义，曲率计算	更方便，需要定义主曲率、高斯曲率、平均曲率等。）
	Input:
	-srcPointCloud        需要计算的点云数据，点云中有效点云个数最少为3
	-searchRadius         邻域范围，负数则乘以平均点距离，推荐值：-4（不为0）
	Output:
	-curvatures           曲率数组，每个值对应点云中该点的曲率
	Return:               正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long ComputePointCurvatures(SciPointCloud &srcPointCloud, double searchRadius, Sci3DDoubleArray  *curvatures);
	
	/**********************************************************************************************************
	Function: ComputeScanAngles
	Description:          计算点云中每一点的扫描角度[0,pi] (计算每个点法向和参考平面的法向夹角，结果为弧度)
	Input:
	-srcPointCloud        需要计算的点云数据，最小点云有效点个数为3
	-referenceDirection   参考平面法向,推荐值 SciVector3d(0, 0, 1)
	Output:
	-angles               扫描角度数组，每个值对应点云中该点的扫描角度
	Return:               正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long ComputeScanAngles(SciPointCloud &srcPointCloud, SciVector3d &referenceDirection, Sci3DDoubleArray *angles);
	
	/**********************************************************************************************************
	Function: HausdorffDistance
	Description:          计算两个点云的HausdorffDistance，即即 A集合中的任一点ai 到集合B中的任意点的最短的距离di，
	然后在这些距离di中选择距离最长（远）的，即作为两个集合A与B之间的Hausdoff Distance
	Input:
	-srcPointCloud1       需要计算的点云数据1(点云中有效点个数最少为4个)
	-srcPointCloud2       需要计算的点云数据2(点云中有效点个数最少为4个)
	Output:
	-distance                    距离
	Return:               正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long HausdorffDistance(SciPointCloud &srcPointCloud1, SciPointCloud &srcPointCloud2, double *distance);
	
	/**********************************************************************************************************
	Function: ComputePointDensities
	Description:          计算点云的密度，值越高表示在指定范围内的邻点越多，越密集。通过KdTree的最近邻搜索功能实现
	Input:
	-srcPointCloud        需要计算的点云数据，点云中有效点个数最少为6
	-searchRadius		  指定搜索范围,取值范围为不为0的实数，正数为绝对值，负数表示所输入的负数*点平均距离的负值，
							 推荐值 -4.0，表示搜索半径是点平均距离的4倍
	Output:
	-densities	          密度数组，每个点对应一个值，反映了该点云所在点的密度。
	Return:               正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long ComputePointDensities(SciPointCloud &srcPointCloud, double searchRadius, Sci3DDoubleArray *densities);
	
	/**********************************************************************************************************
	Function: Centroid
	Description:        计算点云的中心点，即所有有效点的平均值。通过求x,y,z各分量的平均值获得。
	Input:
	-srcPointCloud      需要计算的点云数据
	Output:
	-center             如果不存在有效点，返回无穷值，否则点云中心
	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long Centroid(SciPointCloud &srcPointCloud, SciVector3d *center);

	/**********************************************************************************************************
	Function: LineToCircleDistance
	Description:        计算直线到圆的距离及其对应点。
	Input:
	-line      输入直线
	-circle 输入圆

	Output:
	-dstPointL             输出直线上对应最小距离的点
	-dstPointC           输出圆上对应最小距离的点
	-distance             输出距离
	Return:             正确返回0，其他返回参见错误码
**********************************************************************************************************/
	long LineToCircleDistance(Sci3DLine &line, Sci3DCircle &circle, SciVector3d *dstPointL, SciVector3d *dstPointC, double *distance);

	/**********************************************************************************************************
	Function: CircleToCircleDistance
	Description:        计算圆到圆的距离及其对应点。
	Input:
	-circle1      输入圆1
	-circle2      输入圆2
	Output:
	-dstPoint1            输出圆1上对应最小距离的点
	-dstPoint2            输出圆2上对应最小距离的点
	-distance             输出距离
	
	Return:             正确返回0，其他返回参见错误码
**********************************************************************************************************/
	long CircleToCircleDistance(Sci3DCircle &circle1, Sci3DCircle &circle2, SciVector3d *dstPoint1, SciVector3d *dstPoint2, double *distance);
	
	/**********************************************************************************************************
	Function: LineToBoxDistance
	Description:        计算直线到立方体的距离及其对应点。
	Input:
	-line      输入直线
	-box      输入立方体
	Output:
	-dstPoint1            输出直线上对应最小距离的点
	-dstPoint2            输出立方体上对应最小距离的点
	-distance             输出距离

	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long LineToBoxDistance(Sci3DLine &line, Sci3DBox &box, SciVector3d *dstPoint1, SciVector3d *dstPoint2, double *distance);

	/**********************************************************************************************************
	Function: FindExtremeValue
	Description:        计算点云在指定方向上的极大值和极小值
	Input:
	-pointCloud      输入点云，点云中有效点数最少为6个
	-direction      输入指定方向
	Output:
	-minPoints            输出点云中的极小值点
	-maxPoints          输出点云中的极大值点

	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long FindExtremeValue(SciPointCloud &pointCloud, SciVector3d &direction, SciVector3dArray *minPoints, SciVector3dArray *maxPoints);
	/**********************************************************************************************************
	Function: AngleFrom2Lines
	Description:     计算两条直线所在的夹角
	Input:
	-line1      输入直线1
	-line2      输入直线2
	Output:
	-angle      输出角度

	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long AngleFrom2Lines(Sci3DLine &line1, Sci3DLine &line2, double *angle);
	/**********************************************************************************************************
	Function: IncludeAngleFrom2Vectors
	Description:     计算两向量的夹角
	Input:
	-v1      输入向量1
	-v2      输入向量2
	Output:
	-angle      输出角度

	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long IncludeAngleFrom2Vectors(SciVector3d &v1, SciVector3d &v2, double *angle);
	/**********************************************************************************************************
	Function: AngleFromLineToPlane
	Description:     计算直线和平面的夹角
	Input:
	-line      输入直线
	-plane     输入平面
	Output:
	-angle     输出角度

	Return:    正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long AngleFromLineToPlane(Sci3DLine &line, Sci3DPlane &plane, double *angle);
	/**********************************************************************************************************
	Function: AngleFrom2Planes
	Description:     计算平面和平面的夹角
	Input:
	-plane1     输入平面1
	-plane2     输入平面2
	Output:
	-angle     输出角度

	Return:    正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long AngleFrom2Planes(Sci3DPlane &plane1, Sci3DPlane &plane2, double *angle);
	

	// 20211117新增
	/**********************************************************************************************************
	Function: PointToPointMidPoint
	Description:点到点的中点
	Input:
	srcPoint1       输入点1
	srcPoint2       输入点2
	Output:
	dstPoint        点到点的中点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToPointMidPoint(SciVector3d &srcPoint1, SciVector3d &srcPoint2, SciVector3d *dstPoint);

	/**********************************************************************************************************
	Function: PointToLineSegmentMidPoint
	Description:点到线段的中点
	Input:
	srcPoint       输入点
	srcLineSegment 输入线段
	Output:
	dstPoint        点到线段的中点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	//long PointToLineSegmentMidPoint(SciVector3d &srcPoint, Sci3DLineSegment &srcLineSegment, SciVector3d *dstPoint);

	/**********************************************************************************************************
	Function: PointToPlaneMidPoint
	Description:点到平面的中点
	Input:
	srcPoint       输入点
	Sci3DPlane     输入平面
	Output:
	dstPoint       点到平面的中点
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToPlaneMidPoint(SciVector3d &srcPoint, Sci3DPlane &srcPlane, SciVector3d *dstPoint);

	/**********************************************************************************************************
	Function: PointToLineMidLine
	Description:点到直线的中线
	Input:
	srcPoint1       输入点
	srcLine         输入直线
	Output:
	dstLine         点到直线的中线
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToLineMidLine(SciVector3d &srcPoint, Sci3DLine &srcLine, Sci3DLine *dstLine);

	/**********************************************************************************************************
	Function: PointToPointMidPlane
	Description:点到点的中间平面
	Input:
	srcPoint1       输入点1
	srcPoint2       输入点2
	Output:
	dstPlane        点到点的中间平面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToPointMidPlane(SciVector3d &srcPoint1, SciVector3d &srcPoint2, Sci3DPlane *dstPlane);

	/**********************************************************************************************************
	Function: PointToPlaneMidPlane
	Description:点到平面的中间平面
	Input:
	srcPoint       输入点
	srcPlane       输入平面
	Output:
	dstPlane       点到平面的中间平面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PointToPlaneMidPlane(SciVector3d &srcPoint, Sci3DPlane &srcPlane, Sci3DPlane *dstPlane);

	/**********************************************************************************************************
	Function: LineToPlaneDistance
	Description:直线与平面的距离
	srcLine        输入直线
	srcPlane       输入平面
	Output:
	dist           直线与平面的距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long LineToPlaneDistance(Sci3DLine &srcLine, Sci3DPlane &srcPlane, double *dist);

	/**********************************************************************************************************
	Function: PlaneToPlaneDistance
	Description:平面与平面的距离(两平面需要满足平行关系，否则无法计算距离)
	srcPlane1       输入平面1
	srcPlane2       输入平面2
	Output:
	dist            平面间的距离
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PlaneToPlaneDistance(Sci3DPlane &srcPlane1, Sci3DPlane &srcPlane2, double *dist);

	/**********************************************************************************************************
	Function: PlaneFormedByPointLine
	Description:点与直线构成的平面
	Input:
	srcPoint        输入点
	srcLine         输入直线
	Output:
	dstPlane        点与直线构成的平面
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PlaneFormedByPointLine(SciVector3d &srcPoint, Sci3DLine &srcLine, Sci3DPlane *dstPlane);

	/**********************************************************************************************************
	Function: PlaneFormedByLines
	Description:直线与直线构成的平面
	Input:
	srcLine1         输入直线1
	srcLine2         输入直线2
	Output:
	dstPlane         直线与直线构成的平面(构成的平面的法向量与两直线的两点起始位置有关，构成一条直线的两点起始位置互换，平面的法向量方向取反方向)
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long PlaneFormedByLines(Sci3DLine &srcLine1, Sci3DLine &srcLine2, Sci3DPlane *dstPlane);

	/**********************************************************************************************************
	Function: GetValueOfZ
	Description:已知平面信息，获取指定xy点处空间点的世界坐标系在Z轴的分量（应用于右手坐标系）
	Input:
	plane         需要计算的对象-3D平面
	x             指定点的x轴方向世界坐标值
	y             指定点的y轴方向世界坐标值
	Output:
	result   指定点的世界坐标系在Z轴的分量
	Return:正确返回值为0，其他返回值详见错误码
	**********************************************************************************************************/
	long GetValueOfZ(Sci3DPlane &plane, double &x, double &y, double *result);

	/**********************************************************************************************************
	Function: MovePlane
	Description:    向指定方向移动平面
	Input:
	-plane     输入平面
	-direction     输入移动方向
	-shift         输入移动距离
	Output:
	-dstPlane     输出移动后的平面

	Return:    正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long MovePlane(Sci3DPlane &plane, SciVector3d &direction, double shift, Sci3DPlane *dstPlane);

	//3D包围盒和包围球
	/**********************************************************************************************************
	Function: BoundingBox
	Description:        平行坐标轴最小包围盒算法, 直接计算给定点云的所有点x,y,z分量的最小和最大值，生成包围盒
	Input:
	-srcPointCloud      需要计算的点云数据，点云长度要大于1
	Output:
	-box                最小包围盒，请参考数据结构Sci3DBox
	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long BoundingBox(SciPointCloud &srcPointCloud, Sci3DBox *box);

	/**********************************************************************************************************
	Function: MinBoundingBox
	Description:        最小包围盒算法,点云的最小包围盒，不一定是正的
	Input:
	-srcPointCloud      需要计算的点云数据，点云长度要大于1
	Output:
	-box                最小包围盒，请参考数据结构Sci3DBox
	-diameter           点云直径 (optional)
	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long MinBoundingBox(SciPointCloud &srcPointCloud, Sci3DBox *box, double *diameter = NULL);

	/**********************************************************************************************************
	Function: FixOrientationBoundingBox
	Description:        固定方向最小包围盒：点云的在指定方向上的最小包围盒
	Input:
	-srcPointCloud      需要计算的点云数据，点云长度要大于1
	-dirX               包围盒的方向1
	-dirY               包围盒的方向2,必须与方向1垂直
	Output:
	-box                最小包围盒，请参考数据结构Sci3DBox
	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long FixOrientationBoundingBox(SciPointCloud &pointCloud, SciVector3d &dirX, SciVector3d &dirY, Sci3DBox *box);

	/**********************************************************************************************************
	Function: BoundingSphere
	Description:         MES: 最小包围球算法
	Input:
	-srcPointCloud       需要计算的点云数据，点云长度要大于1
	Output:
	-sphere              最小包围球，请参考数据结构Sci3DSphere
	Return:              正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long BoundingSphere(SciPointCloud srcPointCloud, Sci3DSphere *sphere);

	//20220901新增
	//3D包围盒和包围球
	/**********************************************************************************************************
	Function: BoundingBox
	Description:        平行坐标轴最小包围盒算法, 直接计算给定点数组的所有点x,y,z分量的最小和最大值，生成包围盒
	Input:
	-srcPointArray      需要计算的点数组数据，点数组长度要大于1
	Output:
	-box                最小包围盒，请参考数据结构Sci3DBox
	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long BoundingBox(SciVector3dArray &srcPointArray, Sci3DBox *box);

	/**********************************************************************************************************
	Function: MinBoundingBox
	Description:        最小包围盒算法,点数组的最小包围盒，不一定是正的
	Input:
	-srcPointArray      需要计算的点数组数据，点数组长度要大于1，无效点也会参与计算，影响最小包围盒的大小。
	Output:
	-box                最小包围盒，请参考数据结构Sci3DBox
	-diameter           点云直径 (optional)
	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long MinBoundingBox(SciVector3dArray &srcPointArray, Sci3DBox *box, double *diameter = NULL);

	/**********************************************************************************************************
	Function: FixOrientationBoundingBox
	Description:        固定方向最小包围盒：点数组的在指定方向上的最小包围盒
	Input:
	-srcPointArray      需要计算的点数组数据，点数组长度要大于1
	-dirX               包围盒的方向1
	-dirY               包围盒的方向2,必须与方向1垂直
	Output:
	-box                最小包围盒，请参考数据结构Sci3DBox
	Return:             正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long FixOrientationBoundingBox(SciVector3dArray &srcPointArray, SciVector3d &dirX, SciVector3d &dirY, Sci3DBox *box);

	/**********************************************************************************************************
	Function: BoundingSphere
	Description:         MES: 最小包围球算法
	Input:
	-srcPointArray       需要计算的点数组数据，点数组长度要大于1
	Output:
	-sphere              最小包围球，请参考数据结构Sci3DSphere
	Return:              正确返回0，其他返回参见错误码
	**********************************************************************************************************/
	long BoundingSphere(SciVector3dArray srcPointArray, Sci3DSphere *sphere);

	//long LocalMinima(SciRangeImage &srcImg1, std::vector<unsigned char> *dstImg, double kerW, double kerH);
	long Centroid(SciRangeImage& srcImage, SciROI ROI, SciVector3d* cen);



	//凸包算法
	long GetPlane(SciRangeImage &rangeImage,
		SciROIArray& ROI,
		double epsilon,
		double threshold,
		int step_w,
		int step_h,
		double xResolution,
		double yResolution,
		std::vector<Sci3DPlane>* ret,
		std::vector<SciVector3dArray>* dstPoints);
		

	void Select(double minAngle,
		double maxAngle,
		double minValue,
		double maxValue,
		std::vector<Sci3DPlane>* dstPlanes,
		std::vector<SciVector3dArray>* dstPointArray,
		std::vector<double>* area,
		std::vector<double>* angles,
		std::vector<double>* values);

	void* pData;
};

}
