#pragma once
#include "Sci3DData.h"
#include "SciData.h"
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

	class SCI_DLL_EXPORTS Sci3DDataOperation
	{
	public:
		Sci3DDataOperation();
		~Sci3DDataOperation();



		/**********************************************************************************************************
		Function: CreateUniform3DShapePointCloud
		Description:   均匀地生成包含大约为N个点的3DShape点云数据
		Input:
		-shape3d       输入生成随机点云的ROI: 特殊情况：Line->LineSegment; LineSegment->Capsule(radius 1; Point->Sphere(radius 1），
		暂不支持LineSet这一种类型的3DShape
		-numPoints     总点数 大于0的整数，实际生成点数可能会稍有差异 建议值：1000
		Output:
		-dstPointCloud 结果生成点云（require)
		Return:        正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long CreateUniform3DShapePointCloud(SciPointCloud* dstPointCloud, Sci3DShape& shape3d, int numPoints);

		/**********************************************************************************************************
		Function: CreateRandom3DShapePointCloud
		Description:   生成3DShape范围内的随机点云数据
		Input:
		-shape3d             输入生成随机点云的ROI: 特殊情况：Line->LineSegment; LineSegment->Capsule(radius 1; Point->Sphere(radius 1），
		暂不支持LineSet这一种类型的3DShape
		-numPoints           点数，大于0的整数  建议值：1000
		Output:
		-dstPointCloud       结果生成点云（require)
		Return:              正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long CreateRandom3DShapePointCloud(SciPointCloud* dstPointCloud, Sci3DShape& shape3d, int numPoints);

		/**********************************************************************************************************
		Function: ApplyGaussianNoise
		Description:   给深度图数据添加高斯噪声
		Input:
		-srcRangeImage       输入深度图
		-sigma               高斯噪声参数,高斯噪声的标准差，取值范围：（0，1]。
		Output:
		-dstRangeImage            结果生成深度图（require)
		Return:              正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long ApplyGaussianNoise(SciRangeImage& srcRangeImage, SciRangeImage* dstRangeImage, double sigma);

		/**********************************************************************************************************
		Function: ApplyGaussianNoise
		Description:   给点云数据添加高斯噪声（点数不变，浮动点的位置）
		Input:
		-srcPointCloud       输入点云
		-sigma               高斯噪声参数,高斯噪声的标准差，小于等于0时则替换为平均点距离，  建议值：-1
		Output:
		-dstPointCloud       结果生成点云（require)
		Return:              正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long ApplyGaussianNoise(SciPointCloud& srcPointCloud, SciPointCloud* dstPointCloud, double sigma);

		/**********************************************************************************************************
		Function: ApplyNormalGaussianNoise
		Description:   给点云数据在法向方向添加高斯噪声（点数不变，法向上浮动点的位置）
		Input:
		-srcPointCloud       输入点云
		-sigma               高斯噪声参数,高斯噪声的标准差，小于等于0时则替换为平均点距离，  建议值：-1
		Output:
		-dstPointCloud       结果生成点云（require)
		Return:              正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long ApplyNormalGaussianNoise(SciPointCloud& srcPointCloud, SciPointCloud* dstPointCloud, double sigma);


		/**********************************************************************************************************
		Function: AddRandomNoise
		Description:   给点云数据在BoundingBox范围内添加随机噪声（增加的噪声为新的随机点）
		Input:
		-srcPointCloud       输入点云
		-numPoints           噪声点数，大于0的整数  建议值：1000
		Output:
		-dstPointCloud       结果生成点云（require)
		Return:              正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long AddRandomNoise(SciPointCloud& srcPointCloud, SciPointCloud* dstPointCloud, int numPoints);


		/**********************************************************************************************************
		Function: Normalization
		Description:        点云数据归一化
		Input:
		-srcPointCloud      待转换的点云
		-type               归一化类型，参考OPENCV归一化类型： 0：Norm_minmax, 1:Norm_inf, 2: Norm_L1, 3:norm_L2 推荐：0
							Norm_minmax：线性缩放到[min,max]之间，其中min对应之前坐标最小值，max对应之前坐标最大值
							norm_L2：此时min,max值自动设置为-1, 1(无法修改)
							norm_L1：此时min,max值自动设置为-1, 1(无法修改) 推荐：norm_L1
		-min                归一化后的最小值 (真实值,非图象值，非浮点型数据类型注意），type为0时有效，取值范围为任意实数，推荐： -1
		-max                归一化后的最大值 (真实值,非图象值，非浮点型数据类型注意），type为0时有效，取值范围为大于min的任意实数，推荐： 1
		Output:
		-dstPointCloud      点云归一化结果（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long Normalization(SciPointCloud& srcPointCloud, SciPointCloud* dstPointCloud, int type, double min, double max);

		/**********************************************************************************************************
		Function: Normalization
		Description:        深度图数据归一化
		Input:
		-srcRangeImage      待转换的图像
		-type               归一化类型，参考OPENCV归一化类型： 0：Norm_minmax, 1:Norm_inf, 2: Norm_L1, 3:norm_L2 推荐：0
							Norm_minmax：线性缩放到[min,max]之间，其中min对应之前坐标最小值，max对应之前坐标最大值
							norm_L2：此时min,max值自动设置为-1, 1(无法修改)
							norm_L1：此时min,max值自动设置为-1, 1(无法修改) 推荐：norm_L1
		-min                归一化后的最小值 (真实值,非图象值，非浮点型数据类型注意），type为0时有效，取值范围为任意实数，推荐： -1
		-max                归一化后的最大值 (真实值,非图象值，非浮点型数据类型注意），type为0时有效，取值范围为大于min的任意实数，推荐： 1
		Output:
		-dstRangeImage           深度图归一化结果（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long Normalization(SciRangeImage& srcRangeImage, SciRangeImage* dstRangeImage, int type, double min, double max);


		/**********************************************************************************************************
		Function: RangeImageValueAdjustment
		Description:         调整图像值。将深度图值域强制设置成[Min, Max],即小于Min的值都设置为Min, 大于Max的值都设置为Max
		Input:
		-srcRangeImage      输入深度图
		-ROI                ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-type				0：阈值截断，强制设置成[Min, Max],即小于Min的值都设置为Min, 大于Max的值都设置为Max
		1：线性拉伸，通过平移缩放线性变换为[Min, Max], 变换方程为:	a * fromMin + b = toMin; 如果深度图数据为恒定值，则映射为Min
		-toMin  			阈值下界 (真实值,非图象值，非浮点型数据类型注意）
		-toMax				阈值上界 (真实值,非图象值，非浮点型数据类型注意）
		Output:
		-dstRangeImage       结果
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long RangeImageValueAdjustment(SciRangeImage& srcRangeImage, SciROI& ROI, SciRangeImage* dstRangeImage, int type, double toMin, double toMax);


		/**********************************************************************************************************
		Function: ImageFillHoles
		Description:       填充ROI区域的无效值孔洞
		Input:
		-srcRangeImage      待填充图像
		-ROI				ROI,支持全图、正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-method				填充方法，预留接口，0：均值填充
		Output:
		-dstRangeImage		输出图像
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageFillHoles(SciRangeImage& srcRangeImage, SciROI& ROI, SciRangeImage* dstRangeImage, int method);

		/**********************************************************************************************************
		Function: ImageFillHoles
		Description:       填充ROI区域的无效值孔洞
		Input:
		-srcRangeImage      待填充图像
		-ROI				ROI,支持全图、正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-method				填充方法，预留接口，0：均值填充，1：正交多项式拟合填充
		-order				多项式阶数，method为1时生效，范围大于0
		kernelShape          形态核的形状，0代表矩形，1代表十字形，2代表椭圆。
		rows                 形态核的行数。[1，100]
		cols                 形态核的列数。[1，100]
		anchorX              锚点的x坐标。 [-1-99] -1默认为中心
		anchorY              锚点的y坐标。 [-1-99] -1默认为中心
		iteration            迭代次数。    [0-100]
		Output:
		-dstRangeImage		输出图像
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageFillHoles(SciRangeImage& srcRangeImage, SciROI& ROI, SciRangeImage* dstRangeImage, int method, int order,
			int kernelShape, int rows, int cols, int anchorX, int anchorY, int iteration);

		/**********************************************************************************************************
		Function:ComputeNormals
		Description:计算点云法向
		Input:
		-srcPointSet	点数组
		Output:
		-normals		点法向数组
		Return:正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		///for point sets
		long ComputeNormals(SciVector3dArray& srcPointSet, SciVector3dArray* normals);


		////for triangle mesh
		/**********************************************************************************************************
		Function:ComputeNormals
		Description:计算三角网格法向
		Input:
		-srcPointSet		点数组
		-indices			面数组
		Output:
		-faceNormals		面法向数组
		-vertexNormals		点法向数组
		Return:正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ComputeNormals(SciVector3dArray& srcPointSet, Sci3DIntArray& indices,
			SciVector3dArray* faceNormals, SciVector3dArray* vertexNormals);

		////for triangle mesh
		/**********************************************************************************************************
		Function:ComputeNormals
		Description:计算深度图法向
		Input:
		-srcRangeImage		输入深度图
		Output:
		-normals			深度图每点的法向量,总长度为width*height，点Point(i,j)的法向量序号为i*width+j，width为深度图的宽，height为深度图的高
		Return:正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ComputeNormals(SciRangeImage& srcRangeImage, SciVector3dArray* normals);

		/****************************************************************************
		Function: RangeImageAddBorder
		Description:图像增加边界。
		Input:
		-srcRangeImage		源图像
		-top				上边界像素长度
		-bottom				下边界像素长度
		-left				左边界像素长度
		-right				右边界像素长度
		-borderType			边界类型，0表示用常数value填充，1表示用边界的数值填充，2表示对称填充，3表示用另一边的像素填充，
								4表示以边界像素为轴对称填充
		-value				填充数值 (真实值,非图象值，非浮点型数据类型注意），borderType为0时有效。
		Output:
		dstRangeImage	    结果图像
		Return:正确返回0，其他返回参见错误码。
		****************************************************************************/
		long RangeImageAddBorder(SciRangeImage& srcRangeImage, SciRangeImage* dstRangeImage, int top, int bottom,
			int left, int right, int borderType, double value = 0);

		/****************************************************************************
		Function: RangeImageCreatConst
		Description:根据数据常量，创建一个深度图像，可创建SciImageType中任意类型的图像。
		Input:
		-width				结果图像宽度
		-height				结果图像高度
		-dataType			结果图像数据类型
		-resolutionZ		结果图像z方向分辨率
		-offsetZ			结果图像z方向偏移
		-resolutionX		结果图像x方向分辨率
		-offsetX			结果图像x方向偏移
		-resolutionY		结果图像y方向分辨率
		-offsetY			结果图像y方向偏移
		-value				创建数值 (真实值,非图象值，非浮点型数据类型注意）。
		Output:
		dstRangeImage	    结果图像
		Return:正确返回0，其他返回参见错误码。
		****************************************************************************/
		long RangeImageCreatConst(SciRangeImage* dstRangeImage, int width, int height, int dataType, double resolutionZ = 1, double offsetZ = 0,
			double resolutionX = 1, double offsetX = 0, double resolutionY = 1, double offsetY = 0, double value = 0);

		/**********************************************************************************************************
		Function:Mirror
		Description:图像镜像。水平镜像即绕Y轴翻转，垂直镜像即绕X轴翻转，中心镜像即绕X轴和Y轴翻转。
		Input:
		srcImage	源图像
		mirrorType	可选的镜像模式：SCI_MIRROR_CENTER，SCI_MIRROR_VER，SCI_MIRROR_HOR
		Output:
		dstRangeImage	镜像图像
		Return:正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long Mirror(SciRangeImage& srcImg1, SciRangeImage* dstImage, int  mirrorType);

		/**********************************************************************************************************
		Function:ComputeCurvatures
		Description:计算点云曲率。
		Input:
		pointCloud		输入点云
		neighborhood	领域范围,小于0则为默认值
		Output:
		curvatures		输出点云曲率
		Return:正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ComputeCurvatures(SciPointCloud& pointCloud, Sci3DDoubleArray* curvatures, double neighborhood = -1);

		/**********************************************************************************************************
		Function:ComputeCurvatures
		Description:计算深度图曲率:不可以同名调用。
		Input:
		srcRangeImage		输入深度图
		neighborhood		领域范围,大于0的邻域核
		Output:
		curvatures			输出深度图曲率
		Return:正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ComputeCurvatures(SciRangeImage& srcRangeImage, SciROI& ROI, SciRangeImage* curvatures, int neighborhood);

		/**********************************************************************************************************
		Function:RangeImageGradient
		Description:计算深度图梯度。
		Input:
		srcRangeImage		输入深度图
		ROI					输入ROI
		ksizeX				X方向滤波器尺寸,取值为大于0的奇数
		ksizeX				Y方向滤波器尺寸,取值为大于0的奇数
		Output:
		gradientX			输出X方向梯度图
		gradientY			输出Y方向梯度图
		magnitude			输出幅值图
		angle				输出角度图
		Return:正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageGradient(SciRangeImage& srcRangeImage, SciROI& ROI, SciImage* gradientX = NULL, SciImage* gradientY = NULL,
			SciImage* magnitude = NULL, SciImage* angle = NULL, int ksizeX = 3, int ksizeY = 3);


		///重载：从2209移植过来
		/**********************************************************************************************************
		Function:RangeImageGradient
		Description:计算深度图梯度。离散计算：目前0，1相同逻辑。
		Input:
		srcRangeImage		输入深度图
		ROI					输入ROI
		ksizeX				X方向滤波器尺寸,取值为大于3的奇数
		ksizeY				Y方向滤波器尺寸,取值为大于3的奇数
		Output:
		gradientX			输出X方向梯度图
		gradientY			输出Y方向梯度图
		magnitude			输出幅值图
		angle				输出角度图
		Return:正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageGradient(SciRangeImage& srcRangeImage, SciROI& ROI, int ksizeX, int ksizeY,
			SciRangeImage* gradientX = NULL, SciRangeImage* gradientY = NULL,
			SciRangeImage* magnitude = NULL, SciRangeImage* angle = NULL);


		/**********************************************************************************************************
		Function:ComputeRangeImageNeighborsNum
		Description:计算深度图最近邻像素点个数
		Input:
		srcRangeImage		输入深度图
		ROI                 输入感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		ksizeX				X方向滤波器尺寸,取值为大于等于3的奇数
		ksizeX				Y方向滤波器尺寸,取值为大于等于3的奇数
		Output:
		numbers				输出结果个数数组
		numberID			输出结果数对应的像素序号, col = ID%width, row = ID/width
		Return:正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ComputeRangeImageNeighborsNum(SciRangeImage& srcRangeImage, SciROI& ROI, int ksizeX, int ksizeY, Sci3DIntArray* numbers, Sci3DIntArray* numberID = NULL);


		private:
			void* pVar;
	};
}