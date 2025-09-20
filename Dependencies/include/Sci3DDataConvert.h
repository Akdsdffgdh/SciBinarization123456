#ifndef SCI_3DDATA_CONVERT
#define SCI_3DDATA_CONVERT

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
	class SCI_DLL_EXPORTS Sci3DDataConvert
	{
	public:
		void *pVar;
	public:
		Sci3DDataConvert();
		~Sci3DDataConvert();	


		/**********************************************************************************************************
		Function: ROITo3DShape
		Description:        二维形状转换到三维，直接对应XY平面，增加z坐标，z=0
		Input:
		-srcROI             待转换的二维ROI，不支持UNDEF, IRREGULAR, ARC, MASK几种类型
		-zMin				3DShape的Z轴分量的最小值，范围：[-65535,65535]，超出范围设为-65535，最小值应小于等于最大值
		-zMax			    3DShape的Z轴分量的最大值，范围：[-65535,65535]，超出范围设为65535，最大值应大于等于最小值
		-resolutionX        X轴方向分辨率，默认值1.0
		-offsetX			X轴方向偏移量，默认值0.0
		-resolutionY        Y轴方向分辨率，默认值1.0
		-offsetY			Y轴方向偏移量，默认值0.0
		Output:
		-dstshape3D         三维形状转换结果（require)，与输入类型相同
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ROITo3DShape(SciROI &srcROI, Sci3DShape *dstshape3D, double zMin, double zMax, 
			double resolutionX, double offsetX,
			double resolutionY, double offsetY);


		/**********************************************************************************************************
		Function: Sci3DShapeToROI
		Description:        三维形状转换到二维，直接投影到XY平面，即z坐标置为0
		Input:
		-srcshape3D         待转换的三维形状，不支持UNDEF, CYLINDER, TORUS, TUBE, ARC, ANYSHAPE这几种类型
		Output:
		-dstROI             二维形状转换结果（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long Sci3DShapeToROI(Sci3DShape &srcshape3D, SciROI *dstROI);


		/**********************************************************************************************************
		Function: RangeImageToImage
		Description:        深度图转普通二维图像数据：考虑储存成其它格式的图像的时候可以用。适用于深度图数值分布集中的情况。
							例如对于8U，将深度图的最大最小值区间的值映射到，min, max ->1 255,无效值 ->0 
							对于16U，将深度图的最大最小值区间的值映射到，min, max ->1 65535,无效值 ->0			
							与带scale, offset两参数的ImageToRangeImage结合使用
		Input:
		-srcRangeImage      待转换的深度图8U, 8S,16U,16S,32S,32f,64f)
		-type               转换后的图像类型，目前只支持8U, 16U
		Output:
		-dstImage           图像转换结果（require)
		-resolutionXYZ      深度图的属性（避免丢失）
		-offsetXYZ          深度图的属性（避免丢失）
		-scale		        灰度->高度的放缩比例
		-offset             灰度->高度的偏移量
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageToImage(SciRangeImage &srcRangeImage, SciImage *dstImage, int type,
			double *scale, double *offset,
			double *resolutionX = NULL, double *offsetX = NULL,
			double *resolutionY = NULL, double *offsetY = NULL,
			double *resolutionZ = NULL, double *offsetZ = NULL);


		/**********************************************************************************************************
		Function: RangeImageToImage
		Description:        深度图转普通二维图像数据：考虑储存成其它格式的图像的时候可以用。适用于深度图数值分布集中的情况并且需截取数据的情况。
		例如对于8U，最大（ZMax）最小值（ZMin）区间的值映射到，min, max ->1 255,无效值 ->0,
		原图中小于ZMin的值会等于min，原图中大于ZMax的值会等于max;
		对于16U，最大（ZMax）最小值（ZMin）区间的值映射到，min, max ->1 65535,无效值 ->0,
		实际高度计算公式为  实际高度 = (存储值-GrayMin)/(GrayMax- GrayMin)*(ZMax - ZMin)+ZMin。
		Input:
		-srcRangeImage      待转换的深度图8U, 8S,16U,16S,32S,32f,64f)
		-type               转换后的图像类型，目前只支持8U, 16U，即0和2
		-ZMin 				深度上的最小的真实值
		-ZMax				深度上的最大的真实值
		-GrayMin			深度上的最小的真实值要对应图像上最小的灰度值（例如8U,则为（0,255]的整数) （0为无效值），16U（0,65535]的整数) （0为无效值）
		-GrayMax			深度上的最大的真实值要对应图像上最大的灰度值（例如8U,则为 (0,255]的整数）16U（0,65535]的整数) （0为无效值）
		Output:
		-dstImage           图像转换结果（require)
		-resolutionXYZ      深度图的属性（避免丢失）
		-offsetXYZ          深度图的属性（避免丢失）
		-scale		        灰度->高度的放缩比例
		-offset             灰度->高度的偏移量
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageToImage(SciRangeImage &srcRangeImage, SciImage *dstImage, int type,
			double ZMin, double ZMax, int GrayMin, int GrayMax,
			double *scale, double *offset,
			double *resolutionX = NULL, double *offsetX = NULL,
			double *resolutionY = NULL, double *offsetY = NULL,
			double *resolutionZ = NULL, double *offsetZ = NULL);


		/**********************************************************************************************************
		Function: RangeImageToImage   2022.04.15添加
		Description:        深度图以块为单位转换为普通二维图像数据：考虑储存成其它格式的图像的时候可以用。
		适用于需要凸显深度图局部像素差异的情况。
		Input:
		-srcRangeImage      待转换的深度图（8U,8S,16U,16S,32S,32F,64F)
		-type               转换后的图像类型，目前只支持8U, 16U
		-width              块在X方向的像素大小，范围为1到图像最大宽度。
		-height             块在Y方向的像素大小，范围为1到图像最大高度。
		-upOffset           块内深度上真实值的均值上偏移量，非负数且upOffset和downOffset不能同时为0。
		-downOffset         块内深度上真实值的均值下偏移量，非负数且upOffset和downOffset不能同时为0。
		Output:
		-dstImage           图像转换结果
		-resolutionXYZ      深度图的属性（避免丢失）
		-offsetXYZ          深度图的属性（避免丢失）
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageToImage(SciRangeImage &srcRangeImage, SciImage *dstImage, int type,
			int width, int height, double upOffset, double downOffset,
			double *resolutionX = NULL, double *offsetX = NULL,
			double *resolutionY = NULL, double *offsetY = NULL,
			double *resolutionZ = NULL, double *offsetZ = NULL);
		

		/**********************************************************************************************************
		Function: ImageToRangeImage
		Description:        普通二维图像转深度图数据：考虑储存成其它格式的图像的时候可以用。当前不支持彩色图。
							与带scale, offset两参数的RangeImageToImage结合使用
		Input:
		-srcImage           待转换的普通二维图(8U, 16U)
		-dataType			转换后的深度图数据类型(8U,8S,16U,16S,32S,32F,64F)
		-scale		        灰度->高度的放缩比例
		-offset             灰度->高度的偏移量
		-resolutionX        X轴方向分辨率，默认值1.0
		-offsetX			X轴方向偏移量，默认值0.0
		-resolutionY        Y轴方向分辨率，默认值1.0
		-offsetY			Y轴方向偏移量，默认值0.0
		-resolutionZ        Z轴方向分辨率，默认值1.0
		-offsetZ			Z轴方向偏移量，默认值0.0
		Output:
		-dstRangeImage      图像转换结果（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ImageToRangeImage(SciImage &srcImage, SciRangeImage *dstRangeImage, int dataType,
			double scale, double offset,
			double resolutionX, double offsetX,
			double resolutionY, double offsetY,
			double resolutionZ, double offsetZ);

		
		/**********************************************************************************************************
		Function: ImageToRangeImageAuto
		Description:        普通二维图像转深度图数据：考虑储存成其它格式的图像的时候可以用。当前不支持彩色图。与不带scale, offset两参数的RangeImageToImage结合使用
		Input:
		-srcImage           待转换的普通二维图(8U, 16U)
		-dataType			转换后的深度图数据类型(8U, 16U, 16S, 32S, 32F, 64F)
		-resolutionX        X轴方向分辨率，默认值1.0
		-offsetX			X轴方向偏移量，默认值0.0
		-resolutionY        Y轴方向分辨率，默认值1.0
		-offsetY			Y轴方向偏移量，默认值0.0
		-resolutionZ        Z轴方向分辨率，默认值1.0
		-offsetZ			Z轴方向偏移量，默认值0.0
		Output:
		-dstRangeImage      图像转换结果（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ImageToRangeImageAuto(SciImage &srcImage, SciRangeImage *dstRangeImage, int dataType,
			double resolutionX, double offsetX,
			double resolutionY, double offsetY,
			double resolutionZ, double offsetZ);


		/**********************************************************************************************************
		Function: RangeImageToImageAuto   2021.11.25添加
		Description:        深度图转普通二维图像数据：考虑储存成其它格式的图像的时候可以用。适用于深度图数值分布分散的情况。
							例如对于8U->16U，将最大最小值区间[1,255]的值映射到，min, max ->[1,65535],无效值 ->0 
							对于16U->8U，将最大最小值区间[1,65535]的值映射到，min, max ->[1,255],无效值 ->0	
							32\64F -> 8\16U,则是依据   灰度值=（存储值 ）/resolutionZ+offsetZ 来计算。 
							默认转换到 8U的offsetZ=0.01 resolutionZ =127  默认转换到 16U的offsetZ=0.001 resolutionZ =32768
							8S->8U，将最大最小值区间[-128,128]的值映射到，min, max ->[1,255],无效值 ->0
							16S->8U，将最大最小值区间[-32768,32768]的值映射到，min, max ->[1,65535],无效值 ->0
							16S->8U，将最大最小值区间[-32768,32768]的值映射到，min, max ->[1,255],无效值 ->0
							16S->16U，将最大最小值区间[-32768,32768]的值映射到，min, max ->[1,65535],无效值 ->0
		Input:
		-srcRangeImage      待转换的深度图8U, 8S,16U,16S,32S,32F,64F)
		-type               转换后的图像类型，目前只支持8U, 16U，即0和2
		Output:
		-dstImage           图像转换结果（require)
		-resolutionXYZ      深度图的属性（避免丢失）
		-offsetXYZ          深度图的属性（避免丢失）
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageToImageAuto(SciRangeImage &srcRangeImage, SciImage *dstImage, int type,
			double *resolutionX = NULL, double *offsetX = NULL,
			double *resolutionY = NULL, double *offsetY = NULL,
			double *resolutionZ = NULL, double *offsetZ = NULL);

		
		/**********************************************************************************************************
		Function: RangeImageDataTypeConvert
		Description:        深度图类型转换（不支持同类型转换）,支持输入输出同名
		Input:
		-srcRangeImage      待转换的深度图(8U\8S\16U\16S\32S\32F\64F)(16S只支持转32F)
		-type               转换后的图像类型(8U\8S\16U\32S\32F\64F)
		Output:
		-dstRangeImage      图像转换结果(8U\8S\16U\32S\32F\64F)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageDataTypeConvert(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage, int type);


		/**********************************************************************************************************
		Function: RangeImageToPointCloud
		Description:        将深度图转换成点云：直接通过位姿矩阵, 通过图像坐标转换为世界坐标转换成点云
		Input:
		-srcRangeImage      待转换的深度图
		Output:
		-dstPointCloud      目标输出点云（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImageToPointCloud(SciRangeImage &srcRangeImage, SciPointCloud *dstPointCloud);


		/**********************************************************************************************************
		Function: PointCloudToRangeImage
		Description:        将点云转换成深度图：先将世界坐标点转换成图像坐标，然后对周边像素进行加权分配像素值。
							pixelSize绝对值取值范围在（0，1）的时候深度图像素增加，绝对值取值范围大于1的时候，深度图像素减少。
		Input:
		-srcPointCloud      待转换的点云
		-poseMatrix         标定或创建的位姿矩阵：建议值：单位矩阵SciMatrix4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1)
		-imageWidth         深度图宽度（大于0的整数）
		-imageHeight        深度图高度（大于0的整数）
		Output:
		-dstRangeImage      深度图转换结果（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long PointCloudToRangeImage(SciPointCloud &srcPointCloud, SciRangeImage *dstRangeImage, SciMatrix4 &poseMatrix, int imageWidth, int imageHeight);

		
		/**********************************************************************************************************
		Function: PointCloudToRangeImage
		Description:        将点云转换成深度图：先将世界坐标点转换成图像坐标，然后对周边像素进行加权分配像素值。
		Input:
		-srcPointCloud      待转换的点云
		-upDirection        深度图Z指向的方向向量，建议值：(0,0,1)
		-resolutionX        深度图X方向分辨率
		-resolutionY        深度图Y方向分辨率
		Output:
		-dstRangeImage      深度图转换结果（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long PointCloudToRangeImage(SciPointCloud &srcPointCloud, SciRangeImage *dstRangeImage, SciVector3d &upDirection, double resolutionX, double resolutionY);

		/**********************************************************************************************************
		Function: PointCloudToRangeImage
		Description:        将点云转换成深度图：先将世界坐标点转换成图像坐标，然后对周边像素进行加权分配像素值。
		Input:
		-srcPointCloud      待转换的点云
		-poseMatrix         标定或创建的位姿矩阵：建议值：单位矩阵SciMatrix4(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1)
		-resolutionX        深度图X方向分辨率
		-resolutionY        深度图Y方向分辨率
		Output:
		-dstRangeImage      深度图转换结果（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long PointCloudToRangeImage(SciPointCloud &srcPointCloud, SciRangeImage *dstRangeImage, SciMatrix4 &poseMatrix, double resolutionX, double resolutionY);

		/**********************************************************************************************************
		Function: PointCloudToRangeImage
		Description:        有序点云转换成深度图：忽略XY值，将Z值直接赋值深度图。
		Input:
		-srcPointCloud      待转换的点云       
		-imageWidth         图像宽
		-imageHeight        图像高
		-resolutionX        深度图X方向分辨率
		-resolutionY        深度图Y方向分辨率
		-offsetX            深度图X方向偏移
		-offsetY            深度图Y方向偏移
		Output:
		-dstRangeImage      深度图转换结果（require)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long PointCloudToRangeImage(SciPointCloud &srcPointCloud, SciRangeImage *dstRangeImage, int imageWidth, int imageHeight,
			double resolutionX, double resolutionY, double offsetX, double offsetY);

		/**********************************************************************************************************
		Function: RangeImagePostureCorrect
		Description:        对输入的深度图进行位姿校正。
		Input:
		-srcRangeImage      输入需要校正位姿的深度图(8U\8S\16U\16S\32S\32F\64F)
		-plane				校正位姿的平面，将根据该平面的法向生成位姿矩阵
		-resolutionX        输出深度图X方向分辨率
		-resolutionY        输出深度图Y方向分辨率
		-sampleStep         采样步长,取值范围[1-100]
		-interMethod        插值方式
		0: no inter,
		1: linear interpolation,
		2: nearest neighbour algorithm,
		3: cubic B-spline interpolation,
		4: Catmull-Rom spline interpolation,
		5: natural cubic spline interpolation.
		-width              输出图像宽度
		-height             输出图像高度
		Output:
		-dstRangeImage      深度图转换结果（require，64F)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImagePostureCorrect(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage, Sci3DPlane &plane, float resolutionX, float resolutionY, int sampleStep, int interMethod, int width, int height);

		/**********************************************************************************************************
		Function: RangeImagePostureCorrect
		Description:        对输入的深度图进行位姿校正。
		Input:
		-srcRangeImage      输入需要校正位姿的深度图数组(支持不同分辨率输入，支持n个输入，8U\8S\16U\16S\32S\32F\64F)
		注意：需要拼接后的最左端的部分作为第一张图输入
		-SciMatrixArray		位姿矩阵数组
		-type               以第几张图为基准坐标系,取值范围[0,n]，n为输入图像个数
		例：type=1，则SciMatrixArray[0]矩阵变为单位矩阵SciMatrixArray[0].inv*SciMatrixArray[0],
		其它矩阵会变为SciMatrixArray[0].inv*SciMatrixArray[i]
		-resolutionX        输出深度图X方向分辨率
		-resolutionY        输出深度图Y方向分辨率
		-sampleStep         采样步长,取值范围[1-100]
		-interMethod        插值方式
		0: no inter,
		1: linear interpolation,
		2: nearest neighbour algorithm,
		3: cubic B-spline interpolation,
		4: Catmull-Rom spline interpolation,
		5: natural cubic spline interpolation.
		-width              输出图像宽度
		-height             输出图像高度
		Output:
		-dstRangeImage      深度图转换结果(32F)
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImagePostureCorrect(SciRangeImageArray &srcRangeImage,
			SciMatrixArray &PoseMatrix, int type, 
			float resolutionX, float resolutionY,
			int sampleStep, int interMethod,
			int width, int height, SciRangeImage *dstRangeImg);

		/**********************************************************************************************************
		Function: RangeImagePostureCorrect
		Description:          对输入的深度图进行位姿校正。
		Input:
		-srcRangeImage        输入需要校正位姿的深度图(8U\8S\16U\16S\32S\32F\64F)
		-templateRangeImage	  输入模板图像(8U\8S\16U\16S\32S\32F\64F)
		-angleX               沿X方向旋转角，范围[0,360]，逆时针旋转，如330度为顺时针旋转30度
		-angleY               沿Y方向旋转角，范围[0,360]
		-angleZ               沿Z方向旋转角，范围[0,360]
		-offsetX              沿X方向偏移，无具体限制
		-offsetY              沿Y方向偏移，无具体限制
		-offsetZ              沿Z方向偏移，无具体限制
		Output:
		-dstRangeImage        深度图转换结果（require,(64F))
		Return:               正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long RangeImagePostureCorrect(SciRangeImage &srcRangeImage, SciRangeImage &templateRangeImage, SciRangeImage *dstRangeImage,
			double angleX, double angleY, double angleZ, double offsetX, double offsetY, double offsetZ);
	};
}
#endif
