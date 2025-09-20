
// SciImageWnd.h : main header file for the SciImageWnd DLL
//
#pragma once

/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视软件有限公司
Version:        v2.1.1605.0
Date:           2016.04.20
Description:    导出图像显示控件函数接口
History:
v2.1.1605.0
1.添加任意线ROI
2.添加圆形overlay
3.添加弧形overlay
4.将接口的SciDraw**overlayModel 改为 SciDraw**overlay

ShengPing Wang 2013/06/03  1.0.0         build this model.
Ling  Cao      2016/04/20  v2.1.1605.0   revise this model.
*************************************************/
#ifndef __SCIGRAPHICWND_H__
#define __SCIGRAPHICWND_H__

class SciImage;
class SciROI;
class SciOverlay;
class SciOverlayPath;
class SciOverlayPath;
class SciRangeImage;

namespace SCIMV
{
#ifdef DLL_EXPORT
#define DLL_EXPORT_FUNC  __declspec(dllexport)
#else
#define DLL_EXPORT_FUNC __declspec(dllimport)
#endif


	/************************************************************************/
	/*                   导出数据类型                                                                   */
	/************************************************************************/


#ifndef	    WM_RESIZE_ROI
#define     WM_RESIZE_ROI
#define     WM_SIZE_CHANGED_SHAPE		(WM_USER+100)
#define     WM_HIT_SHAPE				(WM_USER+106)
#define     WM_MOUSEMOVE_POSITION		(WM_USER+107)
#define		WM_MOUSEDOWN_POSITION		(WM_USER+108)
#define     WM_MOUSEPRESS_POSITION		(WM_USER+109)
#define		WM_RMOUSEDOWN_POSITION		(WM_USER+110)
#define		WM_RMOUSEPRESS_POSITION		(WM_USER+111)
#define		WM_LMOUSEDBLCLK_POSITION	(WM_USER+112)
#define		WM_NOT_HIT_SHAPE			(WM_USER+113)
#endif

#define		SCI_BTN_ALL					0x00000001L
#define		SCI_BTN_LOADIMG				0x80000000L
#define		SCI_BTN_ZOOMINIMG			0x40000000L
#define		SCI_BTN_ZOOMOUTIMG			0x20000000L
#define		SCI_BTN_FITIMG				0x10000000L
#define		SCI_BTN_ORIGINIMG			0x08000000L
#define		SCI_BTN_DRAWRECT			0x04000000L
#define		SCI_BTN_DRAWRECT2			0x00040000L
#define		SCI_BTN_DRAWANNULAR			0x02000000L
#define		SCI_BTN_DRAWELLIPSE			0x01000000L
#define		SCI_BTN_DRAWCIRCLE			0x00020000L
#define		SCI_BTN_DRAWLINE			0x00800000L
#define		SCI_BTN_DRAWPOLYGON			0x00400000L
#define		SCI_BTN_DRAWANYLINE			0x00200000L
#define		SCI_BTN_DRAWPOINT			0x00100000L



	/************************************************************************/
	/*									图像控件操作部分                                              */
	/************************************************************************/

	/************************************************************************
	Function：SciCreateImageWnd
	Description：创建图像控件。该控件可以完成显示功能：图像显示、ROI显示、Overlay显示。
	Calls : 如果要销毁该控件，调用函数SciDestoryImageWnd
	Input：
	parentWndHandle		父窗口句柄.
	left				窗口左上角的X坐标
	top					窗口左上角的Y坐标
	right				窗口右下角的X坐标
	bottom				窗口右下角的Y坐标
	Output:
	wndHandle			返回创建的新窗口句柄
	Return: 返回0表示成功，其他返回值见错误码
	Others:	该控件有特殊操作(如绘制ROI)时会向其父窗口发送消息。在窗口(窗口句柄为parentWndHandle)程序中，如果要接受来自控件的消息，
	第一个参数必须保证是父窗口句柄，即parentWndHandle。
	************************************************************************/
	DLL_EXPORT_FUNC  long SciCreateImageWnd(long parentWndHandle,
		int left,
		int top,
		int right,
		int bottom,
		long long *wndHandle);

	/************************************************************************
	Function：SciCreateImageWnd
	Description：创建图像控件。该控件可以完成显示功能：图像显示、ROI显示、Overlay显示。
	Calls : 如果要销毁该控件，调用函数SciDestoryImageWnd
	Input：
	parentWndHandle		父窗口句柄.
	Output:
	wndHandle				返回创建的新窗口句柄
	Return: 返回0表示成功，其他返回值见错误码
	Others: 父窗口(parentWndHandle)大小为创建图像控件的大小
	************************************************************************/
	DLL_EXPORT_FUNC long SciCreateImageWnd(long parentWndHandle, long long* wndHandle);

	DLL_EXPORT_FUNC long SciSetParentWnd(long parentWndHandle, long long wndHandle);

	/************************************************************************
	Function：SciDestoryImageWnd
	Description：销毁指定图像控件窗口
	Calls: 一般在创建控件(SciCreateImageWnd)之后，程序结束必须销毁，否则会造成资源泄露
	Input：
	wndHandle			销毁的图像控件窗口句柄.
	Return: 返回0表示成功，其他返回值见错误码
	Others: 对创建的窗口，必须调用该函数，对该窗口中的资源正确释放
	************************************************************************/
	DLL_EXPORT_FUNC long SciDestoryImageWnd(long long wndHandle);

	/************************************************************************
	Function：SciMoveWindow
	Description：移动图像控件。
	Input：
	wndHandle			窗口句柄.
	left				窗口左上角的X坐标
	top					窗口左上角的Y坐标
	right				窗口右下角的X坐标
	bottom				窗口右下角的Y坐标
	Return： 返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciMoveWindow(long long wndHandle,
		int left,
		int top,
		int	right,
		int	bottom);

	/************************************************************************
	Function：SciSetToobarVisable
	Description：对指定按钮设置可见性
	Input：
	wndHandle			操作的窗口
	indexButton			对“SCI_BTN_”按钮设置可见性。
	比如，对所有按钮隐藏(或显示)，则该参数为SCI_BTN_ALL
	visable				true-按钮可见，false--按钮不可见
	Return: 返回0表示成功，其他返回值见错误码
	Others: 该函数针对控件上方显示的按钮部分
	************************************************************************/
	DLL_EXPORT_FUNC long SciSetToolbarVisible(long long wndHandle, long indexButton, bool visable);

	/************************************************************************
	Function：SciSetStatusbarVisible
	Description：对状态栏设置可见性
	Input：
	wndHandle			操作的窗口
	visable				true-按钮可见，false--按钮不可见
	Return:	返回0表示成功，其他返回值见错误码
	Others: 该函数针对控件上方显示的按钮部分
	************************************************************************/
	DLL_EXPORT_FUNC long SciSetStatusbarVisible(long long wndHandle, bool visable);

	/************************************************************************
	Function：SciSetScrollbarVisible
	Description：对滚动条设置可见性
	Input：
	wndHandle			操作的窗口
	visable				true-按钮可见，false--按钮不可见
	Return:	返回0表示成功，其他返回值见错误码
	Others: 该函数针对控件上方显示的按钮部分
	************************************************************************/
	DLL_EXPORT_FUNC long SciSetScrollbarVisible(long long wndHandle, bool visable);

	/************************************************************************
	Function：SciSetBrush
	Description：填充颜色。一般对Shape、Overlay设置颜色
	Input：
	wndHandle			操作的窗口
	alpha				填充颜色的透明度
	blue				RGB的蓝色分量
	green				GB的绿色分量
	red					RGB的红色分量
	Return： 返回0表示成功，其他返回值见错误码
	Others :  在显示Shape、Overlay对象之前调用该函数。
	************************************************************************/
	DLL_EXPORT_FUNC long SciSetBrush(long long wndHandle,
		long red,
		long green,
		long blue,
		long alph);

	/************************************************************************
	Function：SciGetBrush
	Description：获取填充颜色。一般对Shape、Overlay设置颜色
	Input：
	wndHandle			操作的窗口
	alpha				填充颜色的透明度
	blue				RGB的蓝色分量
	green				RGB的绿色分量
	red					RGB的红色分量
	Return： 返回0表示成功，其他返回值见错误码
	Others :  在显示Shape、Overlay对象之前调用该函数。
	************************************************************************/
	DLL_EXPORT_FUNC long SciGetBrush(long long wndHandle,
		long* red,
		long* green,
		long* blue,
		long* alpha);

	/************************************************************************
	Function：SciSetPen
	Description：设置边框颜色。一般对Shape、Overlay、搜索线设置边框色
	Input：
	wndHandle			操作的窗口
	blue				RGB的蓝色分量
	green				RGB的绿色分量
	red					RGB的红色分量
	lineWidht			线条的宽度
	Return： 返回0表示成功，其他返回值见错误码
	Others : 在显示Shape、Overlay对象之前调用该函数。
	************************************************************************/
	DLL_EXPORT_FUNC long SciSetPen(long long wndHandle,
		long red,
		long green,
		long blue,
		long lineWidth);

	/************************************************************************
	Function：SciGetPen
	Description：获取边框颜色。
	Input：
	wndHandle			操作的窗口
	Output :
	blue				RGB的蓝色分量
	green				RGB的绿色分量
	red					RGB的红色分量
	lineWidht			线条的宽度
	Return： 返回0表示成功，其他返回值见错误码
	Others	: 在显示Shape、Overlay对象之前调用该函数。
	************************************************************************/
	DLL_EXPORT_FUNC long SciGetPen(long long wndHandle,
		long* red,
		long* green,
		long* blue,
		long* lineWidth);

	/************************************************************************
	Function：SciGetScaleValue
	Description：获取当前窗口的缩放比例系数
	Input：
	wndHandle			操作的窗口句柄
	Output :
	scaleValue			缩放比例系数
	Return：   返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciGetScaleValue(long long wndHandle, double* scaleValue);

	/************************************************************************
	Function：SciZoom
	Description：在当前图像上继续放大
	Input：
	wndHandle			操作的窗口句柄
	scaleValue			放大的系数
	Return：   返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciZoom(long long wndHandle, double scaleValue);

	/************************************************************************
	Function：SciZoomFit
	Description：在当前图像上适应窗口大小
	Input：
	wndHandle			操作的窗口句柄
	Return：   返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciZoomFitWnd(long long wndHandle);

	/************************************************************************
	Function：SciZoomReset
	Description：在当前图像上恢复原始图像大小
	Input：
	wndHandle			操作的窗口句柄
	Return：   返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciZoomReset(long long wndHandle);

	/************************************************************************
	Function：SciZoomIn
	Description：在当前图像上放大
	Input：
	wndHandle			操作的窗口句柄
	Return：   返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciZoomIn(long long wndHandle);

	/************************************************************************
	Function：SciZoomOut
	Description：在当前图像上缩小
	Input：
	wndHandle			操作的窗口句柄
	Return：   返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciZoomOut(long long wndHandle);

	/************************************************************************
	Function：SciEnableMoveROI
	Description：控制是否移动ROI
	Input：
	wndHandle			操作的窗口句柄
	enable				ture,可以移动Shape；否则不能移动ROI
	Return：   返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciEnableMoveROI(long long wndHandle, bool enable);

	/************************************************************************
	Function：SciEnableMoveOverlay
	Description：控制是否移动Overlay
	Input：
	wndHandle			操作的窗口句柄
	enable				ture,可以移动Overlay；否则不能移动Overlay
	Return： 返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciEnableMoveOverlay(long long wndHandle, bool enable);

	/************************************************************************
	Function：SciRefresh
	Description：用于刷新指定窗口
	Input：
	wndHandle			操作的窗口句柄
	Return： 返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciRefresh(long long wndHandle);

	/************************************************************************
	Function：SciDisplayImage
	Description：显示图片。根据传入的SciImage结构，在指定窗口上显示图片对象。
	Input：
	wndHandle			显示图片的窗口句柄.
	image				待显示的图片数据结构。
	Return：   返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciDisplayImage(long long wndHandle, SciImage &image);
	DLL_EXPORT_FUNC long SciDisplayImage(long long wndHandle, SciRangeImage &image);

	/************************************************************************
	Function：SciGetCurrentImage
	Description：获取当前窗口显示的图片。
	Input：
	wndHandle			显示图片的窗口句柄.
	Output :
	image				获取到的图片对象。该图片为源图像
	Return：   返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciGetCurrentImage(long long wndHandle, SciImage *image);
	DLL_EXPORT_FUNC long SciGetCurrentImage(long long wndHandle, SciRangeImage* image);

	/************************************************************************
	Function：SciScreenshot
	Description：保存当前窗口显示的图片(截屏效果)。
	Input：
	wndHandle			显示图片的窗口句柄.
	filePath			保存图片的目标文件。该图片为源图像
	Return： 返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciScreenshot(long long wndHandle, const char *filePath);
	DLL_EXPORT_FUNC long SciScreenshot(long long wndHandle, const wchar_t *filePath);
	DLL_EXPORT_FUNC long SciScreenshot(long long wndHandle, SciImage *image);

	/************************************************************************
	Function：SciClearAllROI
	Description：清除指定窗口上显示的所有ROI对象
	Input：
	wndHandle			操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciClearAllROI(long long wndHandle);

	/************************************************************************
	Function：SciDrawROI
	Description：绘制ROI
	Input：
	wndHandle			操作的窗口句柄
	ROI					绘制的ROI对象
	Return：返回ROI的ID
	Others：在绘制ROI之前，可以判断ROI的绘制对象类型是否正确。
	比如，ShapeParam的类型为SCI_ROI_UNDEF,则无法绘制出图形
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawROI(long long wndHandle, SciROI &ROI);

	DLL_EXPORT_FUNC long SciAllowMultiROI(long long wndHandle, bool enable = false);

	/************************************************************************
	Function：SciGetROI
	Description：获取ROI对象
	Input：
	wndHandle			操作的窗口句柄
	ROIID				要获取ROI的ID
	Output:
	ROI					输出ROI对象
	Return： 返回0表示成功，其他返回值见错误码
	Others： 该函数中ROI的ID可以SciDrawROI的返回值获得，或者控件绘制消息的参数中获得
	************************************************************************/
	DLL_EXPORT_FUNC long SciGetROI(long long wndHandle, long ROIID, SciROI *ROI);

	/************************************************************************
	Function：SciClearOverlay
	Description：清除指定窗口上ID为overlayID的Overlay
	Input：
	wndHandle			操作的窗口句柄
	overlayID			Overlay对象的ID
	Return： 返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciClearOverlay(long long wndHandle, long overlayID);

	/************************************************************************
	Function：SciClearAllOverlay
	Description：清除指定窗口上显示的常规图层中所有Overlay对象
	Input：
	wndHandle				操作的窗口句柄
	Return：  返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciClearAllOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawOverlay
	Description：绘制Overlay
	Input：
	wndHandle				操作的窗口句柄
	overlay					绘制的overlay对象
	Return：   返回绘制overlay的ID
	Others：在绘制Overlay之前，可以判断Overlay的绘制对象类型是否正确。
	比如，overlay的类型为SCI_OVERLAYE_UNDEF,则无法绘制出图形
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawOverlay(long long wndHandle, SciOverlay &overlay);

	/************************************************************************
	Function：SciDrawOverlayPath
	Description：一次绘制Overlay
	Input：
	wndHandle				操作的窗口句柄
	overlayPath				绘制的overlayPath对象
	Return：返回SciOverlayPath的第一个Overlay的ID
	Others：在绘制overlayPath时,如果已知overlayPath含有overlay对象个数,
	可以使用SciOverlayPath::Reserve,提高绘制OverlayPath速度
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawOverlayPath(long long wndHandle, SciOverlayPath &overlayPath);

	/************************************************************************
	Function：SciGetOverlay
	Description：获取指定ID的Overlay对象
	Input：
	wndHandle				操作的窗口句柄
	overlayID				overlay对象的ID
	Output:
	overlay					输出overlay对象
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciGetOverlay(long long wndHandle, long overlayID, SciOverlay *overlay);

	/************************************************************************
	Function：SciDrawPointOverlay
	Description：绘制点类型的Overlay。
	调用该函数之后，可以在控件中绘制点类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawPointOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawLineOverlay
	Description：绘制直线类型的Overlay。
	调用该函数之后，可以在控件中绘制直线类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawLineOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawRectOverlay
	Description：绘制矩形类型的Overlay。
	调用该函数之后，可以在控件中绘制矩形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawRectOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawRect2Overlay
	Description：绘制矩形类型的Overlay。
	调用该函数之后，可以在控件中绘制矩形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawRect2Overlay(long long wndHandle);


	/************************************************************************
	Function：SciDrawCircleOverlay
	Description：绘制圆类型的Overlay。
	调用该函数之后，可以在控件中绘制椭圆类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawCircleOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawEllipseOverlay
	Description：绘制椭圆类型的Overlay。
	调用该函数之后，可以在控件中绘制椭圆类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawEllipseOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawPolygonOverlay
	Description：绘制多边形类型的Overlay。
	调用该函数之后，可以在控件中绘制多边形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawPolygonOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawPolylineOverlay
	Description：绘制折线类型的Overlay。
	调用该函数之后，可以在控件中绘制多边形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawPolylineOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawIrregularOverlay
	Description：绘制任意曲线类型的Overlay。
	调用该函数之后，可以在控件中绘制任意曲线类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawIrregularOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawTorusOverlay
	Description：绘制环形类型的Overlay。
	调用该函数之后，可以在控件中绘制环形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawTorusOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawArcOverlay
	Description：绘制弧形类型的Overlay。
	调用该函数之后，可以在控件中绘制环形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawArcOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawTextOverlay
	Description：绘制文字类型的Overlay。
	调用该函数之后，可以在控件中绘制文字类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawTextOverlay(long long wndHandle, const char *text);
	DLL_EXPORT_FUNC long SciDrawTextOverlay(long long wndHandle, const wchar_t *text);

	/************************************************************************
	Function：SciGetResHandle
	Description：鼠标左键点击时，得到所在窗口的句柄
	Input：
	wndHandle				操作的窗口句柄
	handle					得到的窗口句柄标识。
	输入的窗口句柄与点击的窗口对应时，得到的窗口句柄标识大于0；
	输入的窗口句柄与点击的窗口没对应时，得到的窗口句柄标识小于或等于0,。
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciGetWindowHandle(long long wndHandle, long* handle);

	/************************************************************************
	Function：SciDrawStaticOverlay
	Description：在静态图层上绘制Overlay
	Input：
	wndHandle				操作的窗口句柄
	overlay					绘制的OverlayParam对象
	Return：   返回绘制overlay的ID
	Others：在绘制Overlay之前，可以判断Overlay的绘制对象类型是否正确。
	比如，overlay的类型为SCI_OVERLAYE_UNDEF,则无法绘制出图形
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticOverlay(long long wndHandle, SciOverlay& overlay);

	/************************************************************************
	Function：SciDrawStaticOverlayPath
	Description：在静态图层上一次绘制Overlay
	Input：
	wndHandle				操作的窗口句柄
	overlayPath				绘制的overlayPath对象
	Return：返回SciOverlayPath的第一个Overlay的ID
	Others：在绘制overlayPath时,如果已知overlayPath含有overlay对象个数,
	可以使用SciOverlayPath::Reserve,提高绘制OverlayPath速度
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticOverlayPath(long long wndHandle, SciOverlayPath &overlayPath);

	/************************************************************************
	Function：SciClearAllStaticOverlay
	Description：清除指定窗口上显示的所有静态图层上的Overlay对象
	Input：
	wndHandle				操作的窗口句柄
	Return： 返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciClearAllStaticOverlay(long long wndHandle);

	/************************************************************************
	Function：SciEnableMoveStaticOverlay
	Description：控制是否移动StaticOverlay
	Input：
	wndHandle				操作的窗口句柄
	enable					ture,可以移动Overlay；否则不能移动Overlay
	Return： 返回0表示成功，其他返回值见错误码
	************************************************************************/
	DLL_EXPORT_FUNC long SciEnableMoveStaticOverlay(long long wndHandle, bool enable);

	/************************************************************************
	Function：SciDrawStaticPointOverlay
	Description：在静态图层上绘制点类型的Overlay。
	调用该函数之后，可以在控件中绘制点类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticPointOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticLineOverlay
	Description：在静态图层上绘制直线类型的Overlay。
	调用该函数之后，可以在控件中绘制直线类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticLineOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticRectOverlay
	Description：在静态图层上绘制矩形类型的Overlay。
	调用该函数之后，可以在控件中绘制矩形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticRectOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticRect2Overlay
	Description：在静态图层上绘制矩形类型的Overlay。
	调用该函数之后，可以在控件中绘制矩形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticRect2Overlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticCircleOverlay
	Description：在静态图层上绘制圆类型的Overlay。
	调用该函数之后，可以在控件中绘制椭圆类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticCircleOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticEllipseOverlay
	Description：在静态图层上绘制椭圆类型的Overlay。
	调用该函数之后，可以在控件中绘制椭圆类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticEllipseOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticPolygonOverlay
	Description：在静态图层上绘制多边形类型的Overlay。
	调用该函数之后，可以在控件中绘制多边形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticPolygonOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticPolylineOverlay
	Description：在静态图层上绘制折线类型的Overlay。
	调用该函数之后，可以在控件中绘制多边形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticPolylineOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticIrregularOverlay
	Description：在静态图层上绘制任意曲线类型的Overlay。
	调用该函数之后，可以在控件中绘制任意曲线类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticIrregularOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticTorusOverlay
	Description：在静态图层上绘制环形类型的Overlay。
	调用该函数之后，可以在控件中绘制环形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticTorusOverlay(long long wndHandle);

	/************************************************************************
	Function：SciDrawStaticArcOverlay
	Description：在静态图层上绘制弧形类型的Overlay。
	调用该函数之后，可以在控件中绘制环形类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	DLL_EXPORT_FUNC long SciDrawStaticArcOverlay(long long wndHandle);

	DLL_EXPORT_FUNC long SciSelectOverlay(long long wndHandle, long overlayID);

	/************************************************************************
	Function：SciDrawStaticTextOverlay
	Description：在静态图层上绘制文字类型的Overlay。
	调用该函数之后，可以在控件中绘制文字类型Overlay
	Input：
	wndHandle				操作的窗口句柄
	Return：返回0表示成功，其他返回值见错误码
	Others：
	************************************************************************/
	//DLL_EXPORT_FUNC long SciDrawStaticTextOverlay(long wndHandle, const char *text);

	DLL_EXPORT_FUNC long SciGetWid(long long hWnd, HWND* hw);

}  // 命名空间作用域结束

#endif 


