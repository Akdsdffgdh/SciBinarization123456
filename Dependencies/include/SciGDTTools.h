#pragma once
#include "Sci3DData.h"
#include "SciErrorCode.h"
#include <vector>

namespace SCIMV
{
	class __declspec(dllexport) SciGDTTools
	{

	public:
		SciGDTTools();
		~SciGDTTools();
	public:
		
		/**********************************************************************************************************
		Function: Straightness
		Description: 	利用高度尺规测量为避免目标物倾斜，根据左右高度用小型千斤顶进行固定后，
								笔直移动目标物或高度尺规进行测量。最大值与最小值之差（ΔH），就是真直度。补充：数据中最大值最小值之间的差值
		Input:
			data 输入测量高度数据，最少为2个点
		Output:
			Straightnes 直线度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Straightness(Sci3DDoubleArray& data, double *straightness);

		/**********************************************************************************************************
		Function: ChebyshevStraightness
		Description: 	且比学夫直线度,最大误差最小化直线评价
		Input:
		data 输入测量高度数据，最少为3个点
		outlinerPercentage 去除点比例
		Output:
		Straightnes 直线度
		SciLine     评价的最大误差最小化直线
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long ChebyshevStraightness(SciPointArray& data, double outlinerPercentage, double* straightness, SciLine* line = NULL);

		/**********************************************************************************************************
		Function: Straightness
		Description: 	利用三坐标测量仪测量，得到一组点坐标，操作中，需要保持其仅向一个方向移动 补充：所有点到平面距离的最大最小值之差
		Input:
			points     输入一组点坐标，最少为3个点
			base_plane 基准平面
			removeRate 移除点数量的比例, 取值范围为[0-1）
			type       计算类型(0:两点法（取前三个点参与计算）；1：距离法；2：切比雪夫法)
		Output:
			Straightnes 直线度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Straightness(SciVector3dArray& points, double removeRate, int type, Sci3DPlane& base_plane, double *straightness);

		/**********************************************************************************************************
		Function: HeightFlatness
		Description: 		利用千分表测量，得到一组距离，计算最大距离，输入一组测量距离值，以及基准高度 补充：减掉基准值之后的最大值

		Input:
			data 输入一组高度测量值
			base_value 基准高度
		Output:
			Flatness 平面度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long HeightFlatness(Sci3DDoubleArray& data, double base_value, double *flatness);

		/**********************************************************************************************************
		Function: TriangleFlatness
		Description: 		利用三坐标测量仪测量，得到一组点坐标，补充：三角法（只取前四个点进行计算）
		Input:
			points     输入一组高度测量值，最少为4个点
		Output:
			Flatness   平面度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long TriangleFlatness(SciVector3dArray& points, double *flatness);

		/**********************************************************************************************************
		Function: CrossFlatness
		Description: 		利用三坐标测量仪测量，得到一组点坐标，交叉法 ：对角构成两条交叉的直线，两条直线之间的距离即为平面度

		Input:
		points     输入一组高度测量值，最少为4个点（多于4个点只取前4个点）
		Output:
		Flatness 平面度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long CrossFlatness(SciVector3dArray& points, double *flatness);

		/**********************************************************************************************************
		Function: ExtremeFlatness
		Description:                 利用三坐标测量仪测量，得到一组点坐标, 选取满足偏离距离条件的点参与计算
		Input:
		points                       输入一组高度测量值
		upperThreshold               参与计算的在拟合平面上方偏离的最远距离
		lowerThreshold               参与计算的在拟合平面下方偏离的最远距离
		upperNum                     拟合平面上方最远的upperNum个点
		lowerNum                     拟合平面下方最远的lowerNum个点
		Output:
		flatness                     平面度
		averageDis                   剔除后所有点到平面的距离求平均
		removedPoints                剔除的点数组
		upperPoints                  平面上方的前upperNum个点（有序点数组）
		lowerpoints                  平面下方的前lowerNum个点（有序点数组）
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long ExtremeFlatness(SciVector3dArray& points, int upperThreshold, int lowerThreshold, int upperNum, int lowerNum,
			double *flatness, double *averageDis = NULL, SciVector3dArray *removedPoints = NULL, SciVector3dArray *upperPoints = NULL, SciVector3dArray *lowerpoints = NULL);

		/**********************************************************************************************************
		Function: ResidualFlatness
		Description: 		利用三坐标测量仪测量，得到一组点坐标
		Input:
		points     输入一组高度测量值
		Output:
		Flatness 平面度     计算所有点距离拟合平面距离的残差平方和的均值来表征平面度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long ResidualFlatness(SciVector3dArray& points, double *flatness);

		/**********************************************************************************************************
		Function: ChebyshevFlatness
		Description: 		利用三坐标测量仪测量，得到一组点坐标,使用切比雪夫评价计算平面度
		Input:
		points     输入一组高度测量值（切比雪夫法：对输入的点集按照一定的规则剔除掉指定比例数量的点，最终计算出平面度）
		removeRate 输入——移除点数量的比例, 取值范围为[0-1）
		Output:
		Flatness 平面度
		upperPlane 切比雪夫评价中的上平面
		lowerPlane 切比雪夫评价中的下平面
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long ChebyshevFlatness(SciVector3dArray& points, double removeRate, double *flatness, Sci3DPlane *upperPlane = NULL, Sci3DPlane *lowerPlane = NULL);

		/**********************************************************************************************************
		Function: Roughness
		Description: 		利用三坐标测量仪测量，得到一组点坐标计算粗糙度，粗糙度包含以下诸多参数
		Input:
		points              输入一组高度测量值
		Output:
		Sa                  算术平面粗糙度
		Sz                  最大高度粗糙度
		Sp                  最大峰度粗糙度
		Sv                  最大谷度粗糙度
		Sq                  根均方粗糙度 
		Sku                 峭度（尖度）
		Ssk                 偏差程度
		Sdr                 界面拓展面积比
		Sdq                 均方根斜率
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Roughness(SciVector3dArray &points, double *Sa, double *Sz, double *Sp, double *Sv, double *Sq, double *Sku, double *Ssk, double *Sdr, double*Sdq);

		/**********************************************************************************************************
		Function: Roundness
		Description: 		利用千分尺测量，得到一组间距  补充：计算最大值和最小值之间的差值
		Input:
			data 输入一组测量距离值
		Output:
			Roundness 圆度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Roundness(Sci3DDoubleArray& data, double *roundness);

		/**********************************************************************************************************
		Function: Roundness
		Description: 		利用三坐标测量仪测量圆度
		Input:
			points      输入一组点坐标
			removeRate  输入——移除点数量的比例, 取值范围为[0-1）
			type        输入——计算类型（0：最小二乘残差基于豪斯多夫距离计算；1：切比雪夫法基于欧氏距离计算）
		Output:
			Roundness 圆度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Roundness(SciVector3dArray& points, double removeRate, int type, double *roundness);

		/******************************************************************************************************************
		Function：Sphericity
		Description：切比雪夫逼近法测量球面度
		Input：
		-points				输入点数组
		-removeRate	剔除点的比例，[0,1]，推荐值0.05 (ISO 10360-8:2013 标准）
		type       计算类型（0：最小二乘残差法；1：切比雪夫法）
		Output：
		-sphericity				输出球度
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long Sphericity(SciVector3dArray &points, double removeRate, int type, double *sphericity);

		/**********************************************************************************************************
		Function: Parallelism
		Description: 		利用三坐标测量仪测量平行度，补充：点到平面的最大最小距离的差值
		Input:
			points     输入一组点坐标
			removeRate 移除点数量的比例, 取值范围为[0-1）
			type       计算类型（0：距离法；1：切比雪夫法）
			base_plane 基准平面
		Output:
			Parallelism 平行度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Parallelism(SciVector3dArray& points, double removeRate, int type, Sci3DPlane& base_plane, double *parallelism); //平行度
		long Parallelism(SciRangeImage& srcRangeImage, SciROI ROI, double removeRate, int type, Sci3DPlane& base_plane, double *parallelism);

		/**********************************************************************************************************
		Function: AixsPerpendicularity
		Description: 		利用三坐标测量仪测量轴垂直度,轴垂直度为垂直于基准平面的圆柱包围的最远点到圆柱中心轴的距离的和
		Input:
		points       输入一组点坐标
		removeRate   输入——移除点的比例, 取值范围为[0-1）
		type         输入——计算类型(type=0：最小二乘法；type=1:为切比雪夫法，剔除掉计算过程中距离数组中指定比例的数)
		base_plane   输入——基准平面
		Output:
		AixsPerpendicularity  输出——垂直度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long AixsPerpendicularity(SciVector3dArray& points, double removeRate, int type, Sci3DPlane& base_plane, double *AixsPerpendicularity); //轴垂直度

		/**********************************************************************************************************
		Function: Perpendicularity
		Description: 		利用三坐标测量仪测量垂直度,垂直度是垂直于基准平面且距离最远的两个包含被测平面上的点的平面之间的距离
		Input:
			points       输入一组点坐标
			removeRate   输入——移除点的比例, 取值范围为[0-1）
			type         输入——计算类型(type=0：最小二乘法；type=1:为切比雪夫法，剔除掉计算过程中距离数组中指定比例的数)
			base_plane   输入——基准平面
		Output:
			Perpendicularity  输出——垂直度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Perpendicularity(SciVector3dArray& points, double removeRate, int type, Sci3DPlane& base_plane, double *perpendicularity); //垂直度

		/**********************************************************************************************************
		Function: Perpendicularity
		Description: 		切比雪夫垂直度（基于投影）
		Input:
		points       输入一组点坐标
		removeRate   输入——移除点的比例, 取值范围为[0-1）
		base_plane   输入——基准平面
		Output:
		Perpendicularity  输出——垂直度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Perpendicularity(SciVector3dArray& points, double removeRate, Sci3DPlane& base_plane, double *perpendicularity); 

		/**********************************************************************************************************
		Function: Angularity
		Description: 		利用三坐标测量仪测量倾斜度  补充：拟合一个平面，平行平面距离最小的情况下的距离
		Input:
			points 输入一组点坐标
			removeRate   输入——移除点的比例, 取值范围为[0-1）
			type         输入——计算类型(type=0：最小二乘法；type=1:为切比雪夫法，剔除掉计算过程中距离数组中指定比例的数)
			angle 基准角
			base_plane 基准平面
		Output:
			Angularity 倾斜度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Angularity(SciVector3dArray& points, double removeRate, int type, double angle, Sci3DPlane& base_plane, double *angularity);//倾斜度

		/**********************************************************************************************************
		Function: Coaxiality
		Description: 		利用三坐标测量仪测量同轴度  补充：每个高度拟合一个圆，得到无数圆心。然后计算各圆心到直线的距离的最大值
		Input:
			pointsArray  输入—— 点数组，该数组是由每一个高度上取一组点后，合并组成的
			VarArray     输入—— 点数组中每个分组的中点的个数，和pointsArray中数据的分布一一对应
			removeRate   输入—— 移除距离的比例, 取值范围为[0-1）
			type         输入—— 计算类型(type=0时为最小二乘法；type=1时为切比雪夫法，剔除掉圆心到直线的距离数组中指定比例的数)
			base_axis    输入—— 基准轴
		Output:
			Coaxiality 同轴度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Coaxiality(SciVector3dArray& pointsArray, SciVarArray& VarArray, double removeRate, int type, Sci3DLine& baseAxis, double *coaxiality);

		/**********************************************************************************************************
		Function: Concentricity
		Description: 		利用三坐标测量仪测量同心度     补充：每个高度拟合一个圆，得到无数圆心。然后计算各圆心到点的距离的最大值
		Input:
			pointsArray  输入—— 点数组，即在每一个空间圆上取一组点，合并组成的
			VarArray     输入—— 点数组中每个分组的中点的个数，和pointsArray中数据的分布一一对应
			removeRate   输入—— 移除距离的比例, 取值范围为[0-1）
			type         输入—— 计算类型(type=0时为最小二乘法；type=1时为切比雪夫法）
			base_center  基准圆心
		Output:
			Concentricity 同心度
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long Concentricity(SciVector3dArray& pointsArray, SciVarArray& VarArray, double removeRate, int type, SciVector3d& baseCenter, double *concentricity);
		
		/**********************************************************************************************************
		Function: CircularRunout
		Description: 		利用三坐标测量仪测量圆跳动    补充：每个高度的点，到轴线的最大最小距离的差值，然后输出这些差值的最大值
		Input:
			pointsArray  输入一组点数组，即在每一个高度上取一组点
			VarArray     输入—— 点数组中每个分组的中点的个数，和pointsArray中数据的分布一一对应,且数组内元素要求为长整形
			removeRate   输入——移除组数的比例, 取值范围为[0-1）
			type         输入——计算类型(type=0时为最小二乘法；type=1时为切比雪夫法)
			baseAxis     输入——基准轴
		Output:
			CircularRunout 圆跳动
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long CircularRunout(SciVector3dArray& pointsArray, SciVarArray& VarArray, double removeRate, int type, Sci3DLine& baseAxis, double *circularRunout);

		/**********************************************************************************************************
		Function: TotalRunout
		Description: 	 利用三坐标测量仪测量全跳动   补充：所有点到轴线的距离的最大最小距离的差值的最大值
		Input:
			points       输入一组点
			removeRate   输入——移除点的比例, 取值范围为[0-1）
			type         输入——计算类型(type=0时为最小二乘法；type=1时为切比雪夫法)
			baseAxis     输入——基准轴
		Output:
			TotalRunout 全跳动
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long TotalRunout(SciVector3dArray& points, double removeRate, int type, Sci3DLine& baseAxis, double *totalRunout);

	public:
		void* pData;
	};
}


