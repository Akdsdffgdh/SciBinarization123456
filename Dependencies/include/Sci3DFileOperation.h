
////#pragma once
//#include "Sci3DData.h"
//#include <vector>
////#include "cv.h"
//
//using namespace std;
//using namespace cv;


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
	/**********************************************************************************************************
	***********************************************************************************************************
	Section
	File Input/Output
	文件读写操作函数类
	***********************************************************************************************************
	**********************************************************************************************************/

	class SCI_DLL_EXPORTS  Sci3DFileOperation
	{
	public:
		Sci3DFileOperation();
		~Sci3DFileOperation();

		///////////////////三角网格IO
		/**********************************************************************************************************
		Function: Load
		Description:          读取三角网格, 支持的格式obj、ply、stl、off、stmt。
		Input:
		-filename             文件路径字符串
		-normal               是否加载法向
		-color                是否加载颜色
		Output:
		-triangleMesh         三角网格
		Return:               返回0表示成功，其他返回值见错误码
		**********************************************************************************************************/
		long Load(SciTriangleMesh *triangleMesh,SciVar &Filename, bool normal = false, bool color = false);
		/**********************************************************************************************************
		Function: Save
		Description:          保存三角网格, 支持的格式obj、ply、stl、off、stmt。
		Input:
		-filename             文件路径字符串
		-triangleMesh         三角网格
		-normal               是否保存法向
		-color                是否保存颜色
		Return:               返回0表示成功，其他返回值见错误码
		**********************************************************************************************************/
		long Save(SciTriangleMesh &triangleMesh,SciVar &Filename,  bool normal = false, bool color = false);

		///////////////////点云IO
		/**********************************************************************************************************
		Function: Load
		Description:          读取点云, 支持的格式ply、obj、asc、xyz、txt、xyzn、xyzrgb、spt 、pcd。
		Input:
		-filename             文件路径字符串
		-normal               是否加载法向
		-color                是否加载颜色
		Output:
		-pointCloud           点云
		Return:               返回0表示成功，其他返回值见错误码
		**********************************************************************************************************/
		long Load(SciPointCloud *pointCloud,SciVar &Filename,  bool normal = false, bool color = false);
		/**********************************************************************************************************
		Function: Save
		Description:          保存点云, 支持的格式ply、obj、asc、xyz、txt、xyzn、xyzrgb、spt、pcd。
		Input:
		-filename             文件路径字符串
		-pointCloud           点云
		-normal               是否保存法向
		-color                是否保存颜色
		Return:               返回0表示成功，其他返回值见错误码
		**********************************************************************************************************/
		long Save(SciPointCloud &pointCloud,SciVar &Filename,  bool normal = false, bool color = false);




		///////////////////深度图IO
		/**********************************************************************************************************
		Function: Load
		Description:          读取深度图, 支持的格式srt, png, jpg, bmp, csv,mri,jxf,tif
		Input:
		-filename             文件路径字符串
		-color                是否加载颜色
		Output:
		-rangeImage           深度图
		Return:               返回0表示成功，其他返回值见错误码
		**********************************************************************************************************/
		long Load(SciRangeImage *rangeImage, SciVar &filename, bool color = false);

		/**********************************************************************************************************
		Function: Load
		Description:          读取深度图, 支持的格式ecd
		Input:
		-filename             文件路径字符串
		-xInterval            x的分辨率
		-yInterval            y的分辨率
		-zInterval            z的分辨率
		Output:
		-rangeImage           深度图
		Return:               返回0表示成功，其他返回值见错误码
		**********************************************************************************************************/

		long Load(SciRangeImage *rangeImage, SciVar &filename, double xInterval = 1, double yInterval = 1, double zInterval=1);

		/**********************************************************************************************************
		Function: Save
		Description:          保存深度图, 支持的格式srt, png, jpg, bmp, csv, ecd,mri,jxr，tif, 有序pcd
		Input:
		-filename             文件路径字符串
		-color                是否保存颜色
		Output:
		-rangeImage           深度图
		Return:               返回0表示成功，其他返回值见错误码
		**********************************************************************************************************/
		long Save(SciRangeImage &rangeImage, SciVar &filename, bool color= false);

		/**********************************************************************************************************
		Function: Load
		Description:          读取交换格式, 支持的格式ssp,igs和iges(POINT,LINE,LINESEGMENT,CIRCLE,ARC,其他支持的形状以LINESEGMENT读出),
		dxf(POINT,LINE,LINESEGMENT,CIRCLE,ARC,POLYGON,其中TRIANGLE，RECT以POLYGON读出，其他支持的形状以LINESEGMENT读出);
		Input:
		-filename             文件路径字符串
		Output:
		-Sci3DShapeArray      形状
		Return:               返回0表示成功，其他返回值见错误码
		**********************************************************************************************************/
		long Load(Sci3DShapeArray *ShapeArray, SciVar &filename);
		/**********************************************************************************************************
		Function: Save
		Description:          保存交换格式, 支持的格式dxf、iges和igs(POINT,LINE,LINESEGMENT,CIRCLE,BOX,TRIANGLE,POLYGON,RECT
		ARC,ANYSHAPE),ssp;
		Input:
		-filename             文件路径字符串
		Output:
		-Sci3DShapeArray      形状
		Return:               返回0表示成功，其他返回值见错误码
		**********************************************************************************************************/
		long Save(Sci3DShapeArray &ShapeArray, SciVar &filename);

	};

}