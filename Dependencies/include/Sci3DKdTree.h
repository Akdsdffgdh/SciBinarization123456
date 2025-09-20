#pragma once
#include "Sci3DData.h"

namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DKdTree
	{
	public:
		Sci3DKdTree();
		~Sci3DKdTree();

		/*******************************************************
		Function: CreateKdTree
		Description:根据输入的点云创建KdTree,在寻找临近点前，需创建KdTree
		Input:
		-pointCloud              输入的点云
		return:
		成功返回0，其他返回值见错误码。
		********************************************************/
		long CreateKdTree(SciPointCloud& pointCloud);

		/*******************************************************
		Function: CreateKdTree
		Description:根据输入的点集数组创建KdTree，在寻找临近点前，需创建KdTree
		-pointArray             输入的点集数组
		return:
		成功返回0，其他返回值见错误码。
		********************************************************/
		long CreateKdTree(const SciVector3dArray& pointArray);

		/*******************************************************
		Function: Insert
		Description：将点插入到已有KdTree
		-point                  需要插入的点
		********************************************************/
		long Insert(const SciVector3d& point);

		/*******************************************************
		Function: Delete
		Description：将已有KdTree中的某个点删除, 重新构建kdtree
		-point                  需要插入的点
		return:
		成功则返回0，其他返回值见错误码。
		********************************************************/
		long Delete(const SciVector3d& point);

		/*******************************************************
		Function：FindNeighbor
		Description:在给定的maxDistance之内找出距离point最近的点
		Input:
		-point                  输入点，以输入点为起始点搜索临近点
		-maxDistance            搜索距离大于等于0
		-type                   type = 0时寻找maxDistance范围内除本身外最近点，type = 1时寻找maxDistance内任意一点
		Output:
		-neighborPosition       搜索到的目标点
		-neighborIndex          对应目标点的索引
		-neighborDistance       对应目标点到输入点的距离
		Return:
		成功则返回0,其他返回值见错误码。
		********************************************************/
		long FindNeighbor(const SciVector3d& point, double maxDistance, int type, SciVector3d *neighborPosition, int *neighborIndex, double *neighborDistance);
		
		/*******************************************************
		Function：FindKNearestNeighbors
		Description: 寻找point的k个最近邻点，此函数暂未实现，放置接口。
		Input:
		-point                 输入点，以输入点为起始点搜索临近点
		-KNumNeighbors         需要找的点临近点个数
		Output:
		-numNeighbors          搜索到的目标点个数
		-neighborPosition      搜索到的目标点数组
		-neighborIndex         对应目标点的索引数组
		-neighborDistance      对应目标点到输入点的距离数组
		Return:
		成功则返回0，其他返回值见错误码。
		********************************************************/
	/*	long FindKNearestNeighbors(const SciVector3d& point, int KNumNeighbors, int *numNeighbors,
			SciVector3dArray *neighborPosition = NULL, Sci3DIntArray *neighborIndex = NULL, Sci3DDoubleArray *neighborDistance = NULL);*/

		/*******************************************************
		Function：findAllNeighbors
		Description: 在给定的maxDistance之内找出point所有的临近点
		Input:
		-point                 输入点，以输入点为起始点搜索临近点, 可为任意点，一般为kdtree内的点。
		-maxDistance           搜索距离, 范围[0, 2000000]，超出范围返回错误码
		-maxNumNeighbors       需要找的点临近点个数，尽可能大于所有的临近点数，否则可能返回的结果数不全,限定范围[1, 50000000]，超出范围返回错误码 
		Output:
		-numNeighbors          搜索到的目标点个数
		-neighborPosition      搜索到的目标点数组
		-neighborIndex         对应目标点的索引数组
		-neighborDistance      对应目标点到输入点的距离数组
		Return:
		成功则返回0，其他返回值见错误码。
		********************************************************/
		long FindAllNeighbors(const SciVector3d& point, double maxDistance, int maxNumNeighbors, int *numNeighbors,
			SciVector3dArray *neighborPosition = NULL, Sci3DIntArray *neighborIndex = NULL, Sci3DDoubleArray *neighborDistance = NULL);

		/*******************************************************
		Function：FindAllPointsInROI
		Description：查找包含在给定ROI中的所有点并返回找到的点数。 
		Input：
		-ROI                     目前只支持正box, 球
		-bufferSize              搜索临近点最大个数，如果缓冲区大小不够，则不会返回所有临近点.推荐范围[1, 500000000] ，缓存区不要太大，不然会内存不够
		Output：
		-numNeighbors            搜索到的目标点个数
		-neighborPosition        搜索到的目标点数组
		-neighborIndex           对应目标点的索引数组
		Return:
		成功则返回0，其他返回值见错误码。
		********************************************************/
		long FindAllPointsInROI(Sci3DROI &ROI, int bufferSize, int *numNeighbors,
			SciVector3dArray* neighborPosition = NULL, Sci3DIntArray* neighborIndex = NULL);

		
		void clear();
		
		
	private:
		void *pVar;
	};
}

