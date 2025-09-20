#pragma once
#include "SciData.h"
//#include "scicontouroperation_global.h"


#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif


enum SciContourOperationFunctionType
{
	SCI_CONTOUR_SELECT = 0,
	SCI_CONTOUR_SEGMENT,
	SCI_CONTOUR_UNIONADJ,
	SCI_CONTOUR_UNIONLINE,
	SCI_CONTOUR_UNIONARC,
	SCI_CONTOUR_SORT,
	SCI_CONTOUR_SMOOTH,
	SCI_CONTOUR_ADDNOSIZE,
	SCI_CONTOUR_CLIPENDPOINTS,
	SCI_CONTOUR_CLIPCONTOURS,
	SCI_CONTOUR_CLOSECONTOUR,
	SCI_CONTOUR_TRANSCONTOUR,
	SCI_CONTOUR_REMOVEOVERLAPCONTOUR,

};
enum SciContourOperationSortContoursMode
{
	SCI_SORTCONTOUR_UPPER_LEFT = 0,
	SCI_SORTCONTOUR_UPPER_RIGHT,
	SCI_SORTCONTOUR_LOWER_LEFT,
	SCI_SORTCONTOUR_LOWER_RIGHT,
	SCI_SORTCONTOUR_CENTER_POINT,
};
enum SciContourOperationSelectFeature
{
	SCI_SORTCONTOUR_SELECT_POINTNUM = 0,
	SCI_SORTCONTOUR_SELECT_CONTOURPERIMETER,
};
enum SciContourOperationSampleMethod
{
	SCI_SAMPLE_METHOD_SRC_INTERVAL = 0,
	SCI_SAMPLE_METHOD_DST_LENGTH,
};
enum SciContourOperationInterpMethod
{
	SCI_EQUIDISTANCECONTOURS_INTERPMETHOD_LINE = 0,
	SCI_EQUIDISTANCECONTOURS_INTERPMETHOD_SPLINE,
};
namespace SCIMV
{
	class SCI_DLL_EXPORTS SciContourOperationDlg
	{
	public:
		SciContourOperationDlg(void);
		~SciContourOperationDlg(void);

	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示轮廓修复界面
		Input:
		srcImage			输入要显示的图片
		contours			输入要处理的轮廓
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &srcImage, SciContourArray &contours);

		/**********************************************************************************************
		Function: SetParam
		Description: 设置轮廓修复界面参数
		Input:
		inString			输入的轮廓字符串参数(格式一般为："PARAM=..."，PARAM=函数编号，参数列表，如有多个则用分号隔开，即,"PARAM=...;PARAM=...")
							例如：轮廓平滑，则inString="PARAM=5,11";多个函数则用分号隔开
		Return:				成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciVar &inString);

		/**********************************************************************************************
		Function: GetParam
		Description:		获取轮廓修复界面参数
		Output:
		inString			输出的轮廓字符串参数
		Return:				成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciVar *inString);

		/**********************************************************************************************
		Function: Execute
		Description:		轮廓修复的执行函数
		Input:
		contours        输入待处理的轮廓,支持同名变量输入输出
		Output:
		dstContours		输出的处理后的轮廓
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciContourArray &contours, SciContourArray *dstContours);


	private:
		void *pVar;
	};


	//*********************************************************************************************************************************

	class SCI_DLL_EXPORTS SciContourOperation
	{

	public:
		SciContourOperation(void);
		~SciContourOperation(void);
		/************************************************************************
		Function: SmoothContours
		Description:轮廓平滑
		Input:
		contours			输入的轮廓数组,支持同名变量输入输出
		smoothCont			轮廓平滑窗口大小，范围：1,3，5,7,....,101,建议值: 5
		Output:
		SmoothedContours	平滑后的轮廓数组
		Return: 成功返回0,其他返回值见错误码。
		************************************************************************/
		long SmoothContours(SciContourArray &contours, int smoothCont, SciContourArray *smoothedContours);

		/************************************************************************
		Function: SortContours
		Description:轮廓排序，输入轮廓，根据外接矩形的顶点坐标排序轮廓
		Input:
		contours		    输入的轮廓数组,支持同名变量输入输出
		sortRectVertex		选取外接矩形的四个顶点以及中心点作为排序依据，范围：[0,4],取值为4时按中心点坐标排序；建议值：0
		isAscending		    排序输出的顺序是按距离值升序（true）还是降序(false)排序，建议值：true
		isRowPrecedent		排序优先级，true:按Y(行)坐标优先排序，false：按X(列)坐标优先排序,建议值：true
		Output:
		sortedContours		排序后的轮廓数组
		Return:				成功返回0,其他返回值见错误码。
		************************************************************************/
		long SortContours(SciContourArray  &contours,
			int sortRectVertex, bool isAscending, bool isRowPrecedent,
			SciContourArray  *sortedContours);

		/**********************************************************************************************
		Function: SelectContours
		Description:轮廓筛选，输入轮廓，根据相关属性筛选轮廓
		Input:
		contours			输入的轮廓数组,支持同名变量输入输出
		features			按照属性筛选轮廓，范围：[0,13],0表示点数,1表示长度,2表示面积,3表示宽度,4表示高度,5表示中心点X,6表示中心点Y,
		7表示圆度,8表示密实度,9表示最大直径,10表示矩形度,11表示长宽比,12表示等效直径,13表示伸长率
		minValue			轮廓筛选属性的最小值，范围：[0,1000000]
		maxValue			轮廓筛选属性的最大值，范围：[0,1000000]
		isAscending		    输出的顺序是按特征值升序（true）还是降序(false)排序，建议值：false
		Output:
		selectContours		输出的轮廓数组
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long SelectContours(SciContourArray  &contours,
			int features, double minValue, double maxValue, bool isAscending,
			SciContourArray  *selectContours);


		/**********************************************************************************************
		Function: SegmentContours
		Description: 轮廓分割，将轮廓分割成线段，圆弧。
		Input:
		contours			输入的轮廓数组,支持同名变量输入输出
		smoothCont			轮廓平滑窗口大小，范围：1,3,5,7,....,101,建议值: 5
		maxLineDist1		第一轮迭代的最小线段高度，范围：[0,100000],建议值: 4
		maxLineDist2		第二轮迭代的最小线段高度，范围：[0,100000],建议值: 2
		Output:
		contoursSplit		输出分割后的轮廓数组
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long SegmentContours(SciContourArray &contours,
			int smoothCont, float maxLineDist1, float maxLineDist2,
			SciContourArray *contoursSplit);

		/**********************************************************************************************
		Function: UniteAdjectionContours
		Description: 轮廓相近连接，连接端点相近的轮廓
		Input:
		contours			输入的轮廓,支持同名变量输入输出
		maxDist             两轮廓满足轮廓最近连接的最大欧式距离，范围：[0,10000],建议值: 10
		isClose				连接方式，true：首尾端点加入考虑，当存在与其他轮廓的端点距离小于首尾点的距离时，
		才会发生连接，false: 不检查首尾，建议值: true
		Output:
		unionContours		输出的轮廓数组
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long UniteAdjectionContours(SciContourArray &contours,
			float maxDist, bool isClose,
			SciContourArray *unionContours);

		/**********************************************************************************************
		Function: UniteCollinearContours
		Description: 轮廓共线连接
		Input:
		contours					输入的轮廓数组,支持同名变量输入输出
		maxDistRel				两连接点在较长轮廓拟合线上的最大投影距离相对较长轮廓长度的比值，范围[0,10000],建议值1
		maxDistAbs				两连接点在较长轮廓拟合线上的最大投影距离，范围：[0,10000],建议值:10
		maxShift					另一条线段的端点到拟合线的最大距离，范围：[0,10000],建议值: 2
		maxAngle				两线段的最大夹角，范围: [0, 90]，建议值: 30
		maxLineOverlap      两线段在拟合线上投影的最大重叠长度，范围：[0,10000],建议值: 0
		Output:
		unionContours		输出的轮廓数组
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long UniteCollinearContours(SciContourArray &contours,
			float maxDistRel, float maxDistAbs,
			float maxShift, float maxAngle, float maxLineOverlap,
			SciContourArray *unionContours);
		/**********************************************************************************************
		Function: UniteCocircularContours
		Description: 轮廓共圆连接
		Input:
		contours            输入的轮廓数组,支持同名变量输入输出
		maxArcAngleDiff     两连接点在较小圆上对应的最大圆心角，范围: [0, 180]，建议值: 30
		maxArcOverlap		重叠圆弧在较小圆上对应的最大圆心角，范围: [0, 360]，建议值: 6
		maxTangentAngle		连接线与连接点切线最大夹角，范围: [0, 90]，建议值: 10
		maxDist			    连接点的最大欧式距离，范围：[0,10000],建议值: 30
		maxRadiusDiff		最大半径差，范围：[0,10000],建议值: 10
		maxCenterDist       最大圆心距离，范围：[0,10000],建议值: 10
		Output:
		unionContours		输出的轮廓数组
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long UniteCocircularContours(SciContourArray &contours,
			float maxArcAngleDiff, float maxArcOverlap,
			float maxTangentAngle, float maxDist,
			float maxRadiusDiff, float maxCenterDist,
			SciContourArray *unionContours);

		/**********************************************************************************************
		Function: closeContours
		Description: 轮廓闭合
		Input:
		contours            输入的轮廓数组,支持同名变量输入输出
		Output:
		closedContours		输出的轮廓数组
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long CloseContours(SciContourArray  &contours, SciContourArray  *closedContours);

		/**********************************************************************************************
		Function: ClipContours
		Description: 轮廓剪切
		Input:
		contours            输入的轮廓数组,支持同名变量输入输出

		topLeft				左上点  [0,100000]
		buttonRight			右下点  [0,100000]
		Output:
		clipedContours		输出的轮廓数组
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long ClipContours(SciContourArray  &contours, SciPoint &topLeft, SciPoint &buttonRight, SciContourArray  *clipedContours);

		/**********************************************************************************************
		Function: ClipEndPoints
		Description: 切除端点
		Input:
		contours            输入的轮廓数组,支持同名变量输入输出
		length				长度，范围：[0,100000]
		Output:
		clipedContours		输出的轮廓数组
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long ClipEndPoints(SciContourArray  &contours, int length, SciContourArray  *clipedContours);

		/**********************************************************************************************
		Function: AddNosize
		Description: 给轮廓添加噪声
		Input:
		contours            输入的轮廓数组,支持同名变量输入输出
		numRegrPoints		领域大小，范围：1,3,5,7,....,101,建议值: 3
		amplitude			添加噪声的幅值,范围为：[0,100]
		Output:
		nosiecontours		输出噪声轮廓
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long AddNoise(SciContourArray  &contours, int numRegrPoints, double amplitude, SciContourArray  *nosiecontours);

		/**********************************************************************************************
		Function: TransContours
		Description: 对轮廓进行变换
		Input:
		contours            输入的轮廓数组,支持同名变量输入输出
		orignPoint			原始点,范围：[-100000,-100000]到[100000,100000]
		orignAngle          原始角度,范围：[-180,180]
		transedPoints       变换之后的点，范围：[-100000,-100000]到[100000,100000]
		transedAngle		变换之后的角度,范围：[-180,180]
		Output:
		transedContours		    输出变换之后的轮廓
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long TransContours(SciContourArray &contours, SciPoint &orignPoint, double orignAngle, SciPoint &transedPoints, double transedAngle, SciContourArray *transedContours);
		/**********************************************************************************************
		Function: RemoveOverlapContour
		Description: 融合两轮廓重叠段，令较长轮廓为主轮廓，利用均值替代主轮廓重叠段，最后保留主轮廓；
		Input:
		contour1          输入轮廓1,轮廓为非空、非闭合轮廓，否则返回错误码,支持同名变量输入输出
		contour2          输入轮廓2,轮廓为非空、非闭合轮廓，否则返回错误码,支持同名变量输入输出
		distTolerance     两轮廓重复段距离阈值，当两轮廓之间距离最小值大于该阈值时，将返回错误码；取值范围[0,100000]
		method            主轮廓非重叠部分处理方法，取0时主轮廓非重叠部分不变，取1时比较两轮廓非重叠段长度，保留较长部分；其他值返回错误码
		Output:
		dstcontour		  输出融合后轮廓
		Return:           成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long RemoveOverlapContour(SciContour &contour1, SciContour &contour2, double distTolerance, int method, SciContour *dstcontour);
		/**********************************************************************************************
		Function: GetEquidistanceContours
		Description: 得到等距轮廓
		Input:
		contours				 输入轮廓,支持同名变量输入输出		
		distance				 等距距离：正数外扩，负数内缩
		Output:
		changedSrcContour		 改变后的原轮廓
		equidistanceContours     输出等距轮廓
		Return:					 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long GetEquidistanceContours(SciContour &contours, double distance,SciContour *changedSrcContour, SciContour *equidistanceContours);

		/**********************************************************************************************
		Function: SampleContour
		Description: 轮廓采样
		Input:
		contours		  输入轮廓,支持同名变量输入输出
		method			  采样方法，0：根据采样比例进行采样，sampleSize参数可为小数；
								   1:根据设定的目标轮廓个数进行采样，sampleSize参数向上取整；
		sampleSize        采样大小
		Output:
		contours          采样后的轮廓
		Return:           成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long SampleContour(SciContourArray &contours, int method, double sampleSize, SciContourArray *sampleContour);
		/******************************************************************************************************************
		Function: ScalingContour
		Description: 轮廓缩放
		Input:
		srcContour             输入 轮廓,支持同名变量输入输出
		offset          输入 轮廓偏移量；
		Output:
		scalingContour         输出 偏移后的轮廓；
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long ScalingContour(SciContour &srcContour, double offset, SciContour *scalingContour);
		/**********************************************************************************************
		Function: CurvatureSmoothContour
		Description: 轮廓曲率平滑
		Input:
		srcContour				输入轮廓,支持同名变量输入输出
		percentage				剔除比率[1,99] ,建议值40
		Output:
		dstContour              输出平滑后的轮廓
		Return: 成功返回0,其他返回值见错误码。
		**********************************************************************************************/
		long  CurvatureSmoothContour(SciContour &srcContour, int percentage, SciContour *dstContour);
	};



}
//#endif