#pragma once

#include "Sci3DData.h"

//3D采样类型
enum Sci3DResampleType
{
	SCI_3D_RESAMPLE_RATIO = 0,    //向下采样
	SCI_3D_RESAMPLE_VOXEL,        //体素采样
	SCI_3D_RESAMPLE_MINDISTANCE   //最小距离采样
};

namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DSamplingDlg
	{
	public:
		Sci3DSamplingDlg();
		~Sci3DSamplingDlg();

		/****************************************************************************************************
		Function:ShowDialog
		Description:显示3D采样对话框界面
		Input:
		srcCloud		  		输入点云；
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ShowDialog(SciPointCloud &srcPointCloud);

		/****************************************************************************************************
		Function:ShowDialog
		Description:显示深度图3D采样对话框界面
		Input:
		srcImage		  		输入深度图；
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ShowDialog(SciRangeImage &srcRangeImage);
		
		/****************************************************************************************************
		Function:SetPointCloudParam
		Description:设置参数
		Input:
		ROI	             		 Sci3DRoi格式, ROI未赋值时，则处理全图，ROI只支持Box类型
		method                   采样方法，取值0,1,2.
								 方法0代表比例采样法；方法1代表体素采样法；方法2代表最小距离采样法。
		parameter1             	 参数1，不同方法时，代表含义不一致：
								 方法为0的时候，此参数代表采样比例，表示点云内连续几个点将只保留一个点，建议值：2，参数范围：[1,100000]间的整数
								 方法为1的时候，此参数代表体素边长，默认值是平均点距离，参数范围：（0,100000]
								 方法为2的时候，此参数代表最小距离，默认值是平均点距离，参数范围：（0,100000]
		parameter2               参数2，不同方法时，代表含义不一致：
								 方法为0的时候，此参数无效；
								 方法为1的时候，此参数代表最少点数，当体素内的点数小于最少点数，则体素内不保留点，
								 当体素内的点数大于或等于最少点数，则体素内只保留一个点（根据体素内的所有点求出的平均点），参数范围：[1,100000]间的整数，建议[1, 5]；
								 方法为2的时候，此参数代表最少点数，某个点的最小距离范围内点数小于最少点数，则此最小距离内不保留点，
								 某个点的最小距离范围内的点数大于或等于最少点数，则此最小距离内只保留一个点（根据最小距离内的所有点求出的平均点）参数范围：[1,100000]间的整数，建议[1, 5]。
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetPointCloudParam(Sci3DROI &ROI, int method, double parameter1, double parameter2);
		
		/****************************************************************************************************
		Function:GetPointCloudParam
		Description:获取参数
		Input:
		Output:
		ROI	             		 Sci3DRoi格式, ROI未赋值时，则处理全图，ROI只支持Box类型
		method                   采样方法，取值0,1,2.
								 方法0代表比例采样法；方法1代表体素采样法；方法2代表最小距离采样法。
		parameter1             	 参数1，不同方法时，代表含义不一致：
								 方法为0的时候，此参数代表向下采样比例，取值为>=1的整数；
								 方法为1的时候，此参数代表体素边长，参数范围：（0,100000]
								 方法为2的时候，此参数代表最小距离，参数范围：（0,100000]
		parameter2               参数2，不同方法时，代表含义不一致：
								 方法为0的时候，此参数无效；
								 方法为1的时候，此参数代表最少点数，参数范围：[1,100000]间的整数
								 方法为2的时候，此参数代表最少点数，参数范围：[1,100000]间的整数
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetPointCloudParam(Sci3DROI *ROI, int *method, double *parameter1, double *parameter2);

		/****************************************************************************************************
		Function:GetPointCloudAveDisatnce
		Description:获取输入点云的平均点间距离
		Input:
		Output:
		aveD	             	 输入点云的平均点间距离。
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetAveragePointDistance(double *aveD);

		/****************************************************************************************************
		Function:SetRangeImageParam
		Description:设置参数
		Input:
		method                   采样方法,0-4
		newWidth  				 新图像宽度 [1,1000000]
		newHeight				 新图象高度 [1,1000000]  注：newWidth*newHeight范围[1,1.6e9]
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetRangeImageParam(int method, int newWidth, int newHeight);

		/****************************************************************************************************
		Function:GetRangeImageParam
		Description:获取参数
		method                   采样方法,0-4
		newWidth  				 新图像宽度 [1,1000000]
		newHeight				 新图象高度 [1,1000000]  注：newWidth*newHeight范围[1,1.6e9]
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetRangeImageParam(int *method, int *newWidth, int *newHeight);

		/****************************************************************************************************
		Function:Execute
		Description:执行函数
		Input：
		srcPointCloud			 输入点云
		Output:
		dstPointCloud			 输出点云
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Execute(SciPointCloud &srcPointCloud, SciPointCloud *dstPointCloud); 
		
		/****************************************************************************************************
		Function:Execute
		Description:执行函数
		Input：
		srcRangeImage			 输入深度图
		Output:
		dstRangeImage			 输出深度图
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Execute(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage);

	private:
		void *pData;
	};


	class SCI_DLL_EXPORTS Sci3DSampling
	{
	public:
		Sci3DSampling();
		~Sci3DSampling();

		/**********************************************************************************************************
		Function:RatioSampling
		Description:点云下采样：在点云序列中保留第i个点（i % subsamplingRate == 0)，剩余的点数为原来点数的1/N
		Input:
		-srcPointCloud			 需要处理的点云，输入srcPointCloud支持与dstPointCloud同名
		-ROI 					 Sci3DRoi格式, ROI未赋值时，则处理全图，ROI只支持Box类型
		-subsamplingRate		 下采样率，取值范围：大于1的整数，剩余的点数为原来点数的1/N。建议值：2
		Output:
		-dstPointCloud			 输出点云 (required)
		Return:					 正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long RatioSampling(SciPointCloud& srcPointCloud, Sci3DROI &ROI, SciPointCloud *dstPointCloud, int subsamplingRate);

		/**********************************************************************************************************
		Function:VoxelSampling
		Description:根据体素的边长，创造voxel（体素，小方块），当体素内的点数小于最少点数，则体素内不保留点，
					当体素内的点数大于或等于最少点数，则体素内只保留一个点（根据体素内的所有点求出的平均点），
					通过调节最少点数，使得点云密集的地方均匀采样，稀疏离群点可以剔除。
					该方法比MinDistanceSampling方法快，但是会使得voxel grid能被看见。
		Input:
		-pointCloud				 需要处理的点云数据，输入srcPointCloud支持与dstPointCloud同名
		-ROI 					 Sci3DRoi格式, ROI未赋值时，则处理全图，ROI只支持Box类型
		-voxelSize				 体素的边长，即单位小方块的边长,取值范围：大于0的数
		-minNumPoints			 最少的点数，取值范围：大于0的整数，推荐值：1
		Output:
		-dstPointCloud			 输出点云 (required)
		Return:					 正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long VoxelSampling(SciPointCloud& srcPointCloud, Sci3DROI &ROI, SciPointCloud *dstPointCloud, double voxelSize, int minNumPoints);
			/**********************************************************************************************************
		Function:MinDistanceSampling
		Description:指定搜索半径内，当邻居点数少于最少邻居点数，此最小距离内不保留点，
					指定搜索半径内，当邻居点数大于或者等于最少邻居点数，此搜索半径内保留一个点（根据最小距离内的所有点求出的平均点）。
					搜索半径值越大，最少的邻居点越大，被清理的点就会越多。
		Input:
		-srcPointCloud			 需要处理的点云数据，输入srcPointCloud支持与dstPointCloud同名
		-ROI					 ROI Sci3DRoi格式, ROI未赋值时，则处理全图，ROI只支持Box类型
		-minDistance			 搜索半径值，取值范围为不为0的实数，正数为绝对值，负数表示所输入的负数*点平均距离的负值，
								 推荐值 -2.0，表示搜索半径是点平均距离的2倍，默认值是平均点距离。
		-minNumPoints			 最少点数，必须为大于0的整数，建议：1-5
		Output:
		-dstPointCloud			 输出点云 (required)
		Return:					 正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long MinDistanceSampling(SciPointCloud &srcPointCloud, Sci3DROI &ROI, SciPointCloud *dstPointCloud, double minDistance,int minNumPoints);

		/**********************************************************************************************************
		Function:GeometricSampling
		Description:点云几何采样：在点云特征点较多的区域增加采样点数量，特征点较少的区域减少采样点数量。
		Input:
		-srcPointCloud			 需要处理的点云，输入srcPointCloud支持与dstPointCloud同名
		-featurePoints 			 点云上的特征点集合		 
		-maxNumPoints			 最大采样数，最多只输出采样点的总数
		Output:
		-dstPointCloud			 输出点云 (required)
		Return:					 正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long GeometricSampling(SciPointCloud &srcPointCloud, SciPointCloud &featurePoints, SciPointCloud *dstPointCloud, int maxNumPoints);

		/**********************************************************************************************************
		Function:Resample
		Description:深度图采样
		Input:
		-srcRangeImage			 输入深度图，输入srcRangeImage支持与dstRangeImage同名
		-method:				 插值方法(内插)：   0: linear interpolation, 1: nearest neighbour algorithm, 2: cubic B-spline interpolation,
								 3: Catmull-Rom spline interpolation, 4: natural cubic spline interpolation.
		-newWidth  				 新图像宽度 [1,1000000]
		-newHeight				 新图象高度 [1,1000000]  注：newWidth*newHeight范围[1,1.6e9],在这个范围内如果系统内存不足也是会返回错误码的
		Output:
		-dstRangeImage			 结果
		Return:					 正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Resample(SciRangeImage& srcRangeImage, SciRangeImage *dstRangeImage, int method, int newWidth, int newHeight);
		
		/************************************************************************************************************************
		Function: 裁剪真实空间的3D点，获取真实位置x, 真实位置y, 真实位置z
		Input:
		srcRangeImage			 输入深度图像；
		ROI						 输入ROI(支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、点和mask)
		samplingRate			 采样率，表示对结果数组间隔（samplingRate - 1）个有效点进行采样; 取值范围（0， 图像宽度*图像高度）
		isDeleteINF				 是否保留无效值，0保留，1删除；
		Output:
		dstPointArray			 输出结果数组
		*************************************************************************************************************************/
		long Resample(SciRangeImage &srcRangeImage, SciROI &ROI, int samplingRate, bool isDeleteINF, SciVector3dArray *dstPointArray);
		
		/************************************************************************************************************************
		Function: 裁剪真实空间的3D点，获取真实位置x, 真实位置y, 真实位置z
		Input:
		srcRangeImage			 输入深度图像；
		method					 采样方法：0：最近邻采样，目前只支持输入0
		ROI						 输入ROI(支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、点和mask)
		samplingRateX			 采样率，表示对ROI内点进行X方向采样; 取值范围（0， 图像宽度）
		samplingRateY			 采样率，表示对ROI内点进行Y方向采样; 取值范围（0， 图像高度）
		isDeleteINF				 是否保留无效值，0保留，1删除；
		Output:
		dstPointArray			 输出结果数组
		*************************************************************************************************************************/
		long Resample(SciRangeImage &srcRangeImage, SciROI &ROI, int method, int samplingRateX, int samplingRateY, bool isDeleteINF, SciVector3dArray *dstPointArray);

	};

};

