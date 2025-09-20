/*************************************************
Copyright (C), 2016 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:  v2.1.1605.0
Date: 2016.4.19
Description: 导出标定对话框类和标定算法类，实际调用SciCalibrationDlg类或者SciCalibration类。调用SciCalibrationDlg类的ShowDialog方法，
会弹出一个已经设计好的标定对话框，用户按照标定的流程就可以得到标定的结果文件，节省开发时间，适用于初级用户，然后调用相应的接口函数可以读取并使用标定结果,
本模块依赖的其他模块有SciData、SciImageWnd、SciCamera、SciGreyMatchDlg、SciCounterMatchDlg、SciFeatureMatchDlg、SciBlobAnalysisDlg、SciFindCircleDlg；
SciCalibration类是关于标定的算法类，通过调用其中的函数可以实现自己的标定流程和界面，适用于专业用户。
History:
Hui Jiang 2016/04/19  v2.1.1605.0  build this moudle
*************************************************/
#pragma once
#include "SciData.h"
#include "SciCamera.h"
#include "SciTcpIp.h"
#include "SciSerialPort.h"
#include "Sci3DData.h"

using namespace SCIMV;
#define SCI_OK						0


#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif



namespace SCIMV
{

	enum SciGridType
	{
		SCI_CLIB_CHESSBOARD = 0,
		SCI_CLIB_CIRCLESBOARD
	};

	class SCI_DLL_EXPORTS SciCalibrationDlg
	{

	public:
		SciCalibrationDlg();
		~SciCalibrationDlg();
		/**************************************************************************************************************
		函数名：ShowDialog
		功能：显示标定界面
		参数：
		无
		返回值：无返回值
		**************************************************************************************************************/

		/**************************************************************************************************************
		函数名：ShowDialog
		功能：打开工程
		参数：
		name			打开工程名路径，如果name为空，则不加载文件

		返回值：无返回值
		**************************************************************************************************************/

		long ShowDialog(SciVar &name);

		/**************************************************************************************************************
		函数名：SetParam
		功能：设置外部输入点
		参数：
		Image			显示图像
		PointsName		输入点名称
		Points			输入点

		返回值：无返回值
		**************************************************************************************************************/
		long SetParam(SciImage &Image, SciVarArray &PointsName, SciPointArray &Points);


		/**************************************************************************************************************
		函数名：SetParam
		功能：设置相机、通信序列
		参数：
		Cameras			相机序列
		CameraNames		相机名称
		Serials			串口序列
		TCPIPs			TCP/IP序列

		返回值：无返回值
		**************************************************************************************************************/

		long SetParam(SciCameraArray &Cameras, SciVarArray &CameraNames, SciSerialPortArray &Serials, SciTCPIPArray &TCPIPs);

		/**************************************************************************************************************
		函数名：Execute
		功能：设置相机、通信序列
		参数：
		name			工程路径
		返回值：成功为0，,错误参照错误码
		**************************************************************************************************************/

		long Execute(SciVar &name);

		/**************************************************************************************************************
		函数名：GetFileInfo
		功能：设置相机、通信序列
		参数：
		name			工程路径
		type				标定类型
		time				标定时间
		state				是否成功
		resultNames			标定结果名称
		返回值：成功为0，,错误参照错误码
		**************************************************************************************************************/
		long GetFileInfo(SciVar &name, int *type, SciVar *time, int *state, SciVarArray *resultNames);

		/**************************************************************************************************************
		函数名：SetWindowID
		功能：
		参数：
		ImageWind		图像控件句柄
		isDisplay		是否显示，显示为true，不显示为false
		返回值：无返回值
		**************************************************************************************************************/
		long SetWindowID(long long  ImageWind, bool isDisplay);

		/**************************************************************************************************************
		函数名：SetParam
		功能：使得标定在执行函数运行过程中，停止函数
		参数：
		isStop   停止为true，否则为false

		返回值：无返回值
		**************************************************************************************************************/
		void isStop();


	private:
		void * pVar;
	};



	class SCI_DLL_EXPORTS SciCalibration
	{
	public:
		SciCalibration(void);
		~SciCalibration(void);

		/**************************************************************************************************************
		函数名：GetMatrix
		功能：获取标定结果
		参数：
		[input]
		calibrationFilePath			标定结果ini的路径
		[output]
		type				标定类型：1表示九点标定，3表示畸变校正
		Matrix				标定结果
		state				是否成功
		返回值：成功为0，,错误参照错误码
		**************************************************************************************************************/

		long GetMatrix(SciVar &calibrationFilePath, int *type, SciMatrix *Matrix);

		/**************************************************************************************************************
		函数名：PointCalibrate
		功能：多点标定
		参数：
		[input]
		imagePoint	N(N>=4)个图片中的像素点坐标数组
		worldPoint	N(N>=4)个世界坐标点的数组
		type		标定类型，0表示平面标定，1表示倾斜标定,2表示纯刚性变换
		[output]
		projectParam		结果矩阵
		scaleX		X方向的缩放因子,每个像素代表多少毫米
		scaleY      Y方向的缩放因子,每个像素代表多少毫米
		返回值：返回0表示成功，其他详见错误码
		其他：注意四个点不能共线。
		**************************************************************************************************************/
		long PointCalibrate(SciPointArray &imagePoint, SciPointArray &worldPoint, int type, SciMatrix *projectParam, double *scaleX, double *scaleY);


		/**************************************************************************************************************
		函数名：PointProject
		功能：多点标定映射,求图像中某一点的坐标的世界坐标或者机械坐标
		参数：
		[input]
		imagePoint	图片坐标
		projectParam		结果矩阵
		[output]
		worldPoint	世界坐标
		返回值：返回0表示成功，其他详见错误码
		**************************************************************************************************************/
		long PointProject(SciPoint &imagePoint, SciMatrix &projectParam, SciPoint *worldPoint);


		/**************************************************************************************************************
		函数名：FindMatrixCodeImageCorners
		功能：用于相机内参标定，查找单张QR标定板图像中的棋盘格坐标
		参数：
		[input]
		image				棋盘图像
		gridgridImageSize	棋盘格的角点间距（像素距离），大于0
		[output]
		imageCorners    棋盘点图像坐标数组
		objectPoints	棋盘点实际坐标数组
		返回值：返回0表示成功，其他详见错误码
		**************************************************************************************************************/
		long FindMatrixCodeImageCorners(SciImage &image, int gridImageSize, SciPointArray *imageCorners, SciPointArray *objectPoints);

		/**************************************************************************************************************
		函数名：FindImageCorners
		功能：用于相机内参标定，查找单张图像中的棋盘格坐标
		参数：
		[input]
		image			棋盘图像
		gridType		棋盘样式，范围：0-1，0表示棋盘格，1表示圆形
		gridSpaceSize	棋盘格的角点间距，大于0
		[output]
		imageCorners    棋盘点图像坐标数组
		objectPoints	棋盘点实际坐标数组
		返回值：返回0表示成功，其他详见错误码
		**************************************************************************************************************/
		long FindImageCorners(SciImage &image, int gridType, double gridSpaceSize, SciPointArray *imageCorners, SciPointArray *objectPoints);

		/**************************************************************************************************************
		函数名：CameraCalibrate
		功能：	函数用于相机标定，计算的相机的内参数
		参数：
		[input]
		objectPoints 所有(N>=12)棋盘格图像的坐标点数组，由单张图片按顺序添加所有N张棋盘格图像
		imageCorners 所有(N>=12)棋盘格图像的坐标点数组，由单张图片按顺序添加所有N张棋盘格图像
		PointsIndex  所有棋盘格图像点或棋盘格世界坐标点的点数的数组
		imageWidth   图像宽度，大于等于50
		imageHeight  图像高度，大于等于50
		[output]
		cameraParam   标定结果矩阵
		返回值：返回0表示成功，其他详见错误码
		**************************************************************************************************************/
		long CameraCalibrate(SciPointArray &objectPoints, SciPointArray &imageCorners, SciVarArray &PointsIndex, int imageWidth, int imageHeight, SciMatrix *cameraParam);

		/**************************************************************************************************************
		函数名：DistortionCalibrate
		功能：标定畸变的标定板图像，获得标定参数，包括相机内参、畸变参数及透视畸变参数
		参数：
		[input]
		imageCorners    棋盘点图像坐标数组
		objectPoints	棋盘点实际坐标数组
		imageWidth      标定图像宽度
		imageWidth      标定图像高度
		calibType       标定类型（径向畸变0、透视畸变1和径向+透视2）
		[output]
		calibMatrix		标定矩阵（6*6大小）
		返回值：返回0表示成功，其他详见错误码
		**************************************************************************************************************/
		long DistortionCalibrate(SciPointArray &imageCorners, SciPointArray &objectPoints, int imageWidth, int imageHeight, int calibType, SciMatrix *calibMatrix);
		
		/**************************************************************************************************************
		函数名：DistortionCorrection

		功能：校正畸变的图像
		参数：
		[input]
		srcImage		畸变的图像
		correctType     校正类型（径向畸变0、透视畸变1和径向+透视2）
		calibMatrix		标定矩阵（6*6大小）
		[output]
		dstImage		校正后的目标图像
		返回值：返回0表示成功，其他详见错误码
		**************************************************************************************************************/
		long DistortionCorrection(SciImage &srcImage, SciImage *dstImage, SciMatrix &calibMatrix);

		/**************************************************************************************************************
		函数名：TwoCameraCalibrate
		功能：定长两点标定两个相机之间的关系（相机2到相机1的关系）
		参数：
		[input]
		imagePoint1 N(N=3)相机1中图片中的像素点坐标数组
		imagePoint2 N(N=3)相机2中图片中的像素点坐标数组
		projectMatix1 相机1图像坐标到世界坐标之间的关系矩阵
		projectMatix2 相机2图像坐标到世界坐标之间的关系矩阵
		lenth 两个mark点之间的长度 >0
		[output]
		projectParam		两个相机之间的关系矩阵
		scale		缩放因子,每个像素代表多少毫米
		返回值：返回0表示成功，其他详见错误码
		其他：注意四个点不能共线。
		**************************************************************************************************************/
		long TwoCameraCalibrate(SciPointArray &imagePoint1, SciPointArray &imagePoint2, SciMatrix &projectMatix1, SciMatrix &projectMatix2,
			double lenth, SciMatrix *projectParam);

		/**************************************************************************************************************
		函数名：CorrectPoint
		功能：获取校正点。
		参数：
		[input]
		srcImage		输入点
		cameraParam		相机的内参矩阵
		[output]
		srcPoints		校正之前的点
		dstPoints		校正之后的点
		errorPoints		误差
		返回值：返回0表示成功，其他详见错误码
		**************************************************************************************************************/
		long CorrectPoint(SciImage &srcImage, SciMatrix &cameraParam, SciPointArray *srcPoints, SciPointArray *dstPoints, SciPointArray *errorPoints);

		/**************************************************************************************************************
		函数名：FitCircleMidPoints
		功能：三点中垂线拟合圆。
		参数：
		[input]
		Points			输入点
		[output]
		centerPoint		中心
		Radius			半径
		返回值：返回0表示成功，其他详见错误码
		**************************************************************************************************************/
		long  FitCircleMidPoints(SciPointArray &Points, SciPoint *centerPoint, double *Radius);

		/**************************************************************************************************************
		函数名：FitCircleAngle
		功能：两点加角度拟合圆,相邻点优先拟合。
		参数：
		[input]
		Points		输入点
		Angles		角度
		[output]
		centerPoint		中心
		Radius			半径
		返回值：返回0表示成功，其他详见错误码
		**************************************************************************************************************/
		long  FitCircleAngle(SciPointArray &Points, SciVarArray &Angles, SciPoint *centerPoint, double *Radius);


	private:
		void * pVar;
	};
}
