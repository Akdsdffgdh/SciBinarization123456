#pragma once
#include "SciData.h"
#include "Sci3DData.h"
#include <vector>
#include <osg/Geometry>
#include <osg/PrimitiveSet>
#include <opencv2/opencv.hpp>
#include "Export.h"

using namespace osg;
using namespace std;
using namespace cv;


class SCI_DLL_EXPORTS Sci3DGraphicsIO
{
public:
	Sci3DGraphicsIO();
	~Sci3DGraphicsIO();

	// 测试shader，时读取深度图，进行采样
	long downSample(SciRangeImage& srcRangeImage, SciRangeImage& dstRangeImages, cv::Mat& dstRangeImagesX, cv::Mat& dstRangeImagesY, unsigned int interval, unsigned int* downSampValidTotal, cv::Mat& downSampMask);
	long downSample(SciRangeImage& rangeImage, SciColorArray& srcColorArray, unsigned int interval, SciColorArray& dstColorArrays);
	long rangeImage2VertexArray(SciRangeImage& rangeImageZ, cv::Mat& rangeImageX, cv::Mat& rangeImageY, unsigned int validTotal, osg::ref_ptr<osg::Vec3Array>& dstVertexArray);
	long sciColorArray2osgColorArray(SciRangeImage& rangeImage, SciColorArray& srcColorArray, unsigned int validTotal, osg::ref_ptr<osg::Vec4Array>& dstColorArray);
	long rangeImage2TriMesh(SciRangeImage& rangeImage, cv::Mat& mask, osg::ref_ptr<osg::DrawElementsUInt>& trimesh);
	long sciVector3dArray2osgVec3Array(SciRangeImage& rangeImage, SciVector3dArray& sciVecd3, unsigned int validTotal, osg::ref_ptr<osg::Vec3Array>& osgVec3);
public:
	
	/**********************************************************************************************************
	函数功能：给定一个点集合、一个多边形及多边形的拉伸方向，获取在多边形沿该方向双向拉伸到无限远形成的区域内的点。
	return:
		成功返回 0，其他返回错误码
	input：
		-ptArr				:点集合
		-Polygon			:逆序闭合多边形，[p0, p1, ...,pn], p0 = pn。
		-direct				:多边形的拉伸方向
	output：
		-InPtArr			:输出在区域内的点集合
		-InPtsIdx			:输出在区域内的点集合索引
	**********************************************************************************************************/
	long GetPointsInScreenPolygon(SciVector3dArray& ptArr, SciVector3dArray& Polygon, SciVector3d& direct, SciVector3dArray* InPtArr, Sci3DIntArray* InPtsIdx);

	/**********************************************************************************************************
	函数功能：获取ROI内的点
	return:
		成功返回 0，其他返回错误码
	input：
		-ptArr				:点集合
		-ROI				:3dROI, 目前只支持正Box,圆
	output：
		-InPtArr			:输出ROI内的点集合
		-neighborIndex		:输出ROI内的点集合的索引
	**********************************************************************************************************/
	long GetPointsInROI(SciVector3dArray& ptArr, Sci3DROI& ROI, SciVector3dArray* InPtArr, Sci3DIntArray* neighborIndex = NULL);
};


class SCI_DLL_EXPORTS SciCubeAxis3d
{
public:
	SciCubeAxis3d(osg::ref_ptr<osg::Camera> camera, 
				double xmin = 0.0, double xmax = 3.0, 
				double ymin = 0.0, double ymax = 3.0, 
				double zmin = 0.0, double zmax = 3.0);//创建坐标轴
	~SciCubeAxis3d();
public:
	osg::ref_ptr<osg::Group> getCubeAxis();		// 获取包围盒坐标轴对象
	void HideAxisName(bool hide);				// 轴名称是否隐藏
	void SetAxisNameOff(float len);				// 设置轴名称偏移
	void SetAxisNameColor(osg::Vec4 color);		// 设置轴名称颜色
	void SetAxisNameSize(float size);			//设置轴名称大小
	void SetLabelOff(float len);				// 设置标片偏移
	void SetLabelColor(osg::Vec4 color);		// 设置标签颜色
	void HideAxisTitle(bool hide);				// 设置隐藏轴标题
	void SetTitleOff(float len);				// 设置轴标题偏移
	void SetXTitleColor(osg::Vec4 color);		// 设置X轴标题颜色
	void SetYTitleColor(osg::Vec4 color);		// 设置Y轴标题颜色
	void SetZTitleColor(osg::Vec4 color);		// 设置Y轴标题颜色
	void SetTitleSize(float size);				// 设置轴标题大小
	void SetGridLineColor(osg::Vec4 color);		// 设置网格线颜色
	void SetGridLineWidth(float wid);			// 设置网格线宽度
	void SetXAxisLineColor(osg::Vec4 color);	// 设置X轴线颜色
	void SetYAxisLineColor(osg::Vec4 color);	// 设置Y轴线颜色
	void SetZAxisLineColor(osg::Vec4 color);	// 设置Z轴线颜色
	void SetXAxisLineWidth(float wid);			// 设置X轴线宽度
	void SetYAxisLineWidth(float wid);			// 设置Y轴线宽度
	void SetZAxisLineWidth(float wid);			// 设置Z轴线宽度
	void AutoHideAxisLine();					// 自动隐藏轴线、网格线和标签
	void resize(double xmin, double xmax,		
				double ymin, double ymax, 
				double zmin, double zmax);		// 重设置包围盒坐标轴大小

private:
	void* pData;
};