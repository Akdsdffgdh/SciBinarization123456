#ifndef SCI3DGRAPHICS_H
#define SCI3DGRAPHICS_H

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
#define VERSION2010


#define		SCI_3D_BTN_ALL                       0x00000001L
#define		SCI_3D_BTN_IMPORT                    0x80000000L
#define		SCI_3D_BTN_DRAWPOINTS				 0x20000000L
#define		SCI_3D_BTN_DRAWEDGES				 0x10000000L
#define		SCI_3D_BTN_DRAWFACES				 0x08000000L
#define		SCI_3D_BTN_ADJUSTSIZE				 0x04000000L
#define		SCI_3D_BTN_DRAWAXIS 				 0x02000000L
#define		SCI_3D_BTN_CHANGEBGCOLOR			 0x00800000L
#define		SCI_3D_BTN_TOGGLELIGHT				 0x00040000L
#define     SCI_3D_BTN_TOGGLEMOVELIGHT           0x00020000L
#define		SCI_3D_BTN_CHANGEPERSPECTIVE		 0x00010000L
#define		SCI_3D_BTN_CLEAR					 0x00008000L
#define     SCI_3D_BTN_SCREENSHOT                0x00004000L
#define     SCI_3D_BTN_COLORBAR                  0x00002000L
#define     SCI_3D_BTN_BBOX		                 0x00001000L
#define     SCI_3D_BTN_ZOOMFIT                   0x00000800L
#define     SCI_3D_BTN_OBLIQUEVIEW               0x00000010L
#define     SCI_3D_BTN_TOPVIEW                   0x00000020L
#define     SCI_3D_BTN_BOTTOMVIEW                0x00000040L
#define     SCI_3D_BTN_LEFTVIEW                  0x00000080L
#define     SCI_3D_BTN_RIGHTVIEW                 0x00000100L
#define     SCI_3D_BTN_FRONTVIEW                 0x00000200L
#define     SCI_3D_BTN_BACKVIEW                  0x00000400L


enum Sci3DGraphicsDataType
{
    SCI_3D_GRAPHICS_VERTEX = 0,
    SCI_3D_GRAPHICS_EDGE,
    SCI_3D_GRAPHICS_FACE
};

enum Sci3DGraphicsShapeMode
{
    SCI_3D_GRAPHICS_SHAPE_EDGE = 0,
    SCI_3D_GRAPHICS_SHAPE_FACE
};

enum Sci3DColorMode
{
    SCI_3D_GRAPHICS_ZMAP_RGB = 0,
    SCI_3D_GRAPHICS_TRUE_COLOR,
    SCI_3D_GRAPHICS_USER_DEFINED,
    SCI_3D_GRAPHICS_SOLID_COLOR
};

enum Sci3DPerspective
{
    SCI_3D_GRAPHICS_TOPVIEW = 0,
    SCI_3D_GRAPHICS_BOTTOMVIEW,
    SCI_3D_GRAPHICS_FRONTVIEW,
    SCI_3D_GRAPHICS_BACKVIEW,
    SCI_3D_GRAPHICS_LEFTVIEW,
    SCI_3D_GRAPHICS_RIGHTVIEW,
    SCI_3D_GRAPHICS_OBLIQUEVIEW,
};

enum Sci3DPointRenderMode
{
    SCI_3D_GRAPHICS_SQUARE = 0,
    SCI_3D_GRAPHICS_SPHERE
};

namespace SCIMV
{

	/*****************************************************************************************************************
	Function: SciCreate3DWnd
	Description：创建3D图像控件。该控件可以完成显示功能：深度图像显示、点云显示、网格显示、ROI显示、Shape显示。
	Input：
	-parent              父窗口(输入句柄)
	-left				窗口左上角的X坐标
	-top					窗口左上角的Y坐标
	-right				窗口右下角的X坐标
	-bottom				窗口右下角的Y坐标
	Output:
	-wnd                 返回创建的新窗口句柄
	Return: 返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
	SCI_DLL_EXPORTS long SciCreate3DWnd(long long parent, int left, int top, int right, int bottom, long long *wnd);

	/*****************************************************************************************************************
	Function: SciCreate3DWnd
	Description：创建默认大小的3D图像控件。
	Input：
	-parent              父窗口(输入句柄)
	Output:
	-wnd                 返回创建的新窗口句柄
	Return: 返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
	SCI_DLL_EXPORTS long SciCreate3DWnd(long long parent, long long *wnd);
    SCI_DLL_EXPORTS long SciCreate3DWnd(void *parent, long long *wnd);


	/*****************************************************************************************************************
	Function: SciMove3DWnd
	Description：移动图像控件。
	Input：
	-wnd              	窗口句柄
	-left				移动后窗口左上角的X坐标
	-top					移动后窗口左上角的Y坐标
	-right				移动后窗口右下角的X坐标
	-bottom				移动后窗口右下角的Y坐标
	Return: 返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
	SCI_DLL_EXPORTS long SciMove3DWnd(long long wnd, int left, int top, int right, int bottom);

	/*****************************************************************************************************************
	Function: SciDestory3DWnd
	Description：销毁3D图像控件。
	Input：
	-wnd              窗口句柄
	Return: 返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
	SCI_DLL_EXPORTS long SciDestory3DWnd(long long wnd);



	/*****************************************************************************************************************
    Function: SciGetCamera
    Description：获取相机观察位置
	Input：
	-wnd              窗口句柄
    -eye              相机位置坐标(观察者坐标)
    -ceneter          镜头看向的中心点坐标(观察到的点的位置坐标)
    -up               垂直于相机视线向上的方向向量(观察者头顶的方向)
	Return: 返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciGetCamera(long long wnd, SciVector3d *eye, SciVector3d *ceneter, SciVector3d *up);


	/*****************************************************************************************************************
    Function: SciSetCamera
    Description：设置相机观察位置
	Input：
	-wnd              窗口句柄
    -eye              相机位置坐标(观察者坐标)
    -ceneter          镜头看向的中心点坐标(观察到的点的位置坐标)
    -up               垂直于相机视线向上的方向向量(观察者头顶的方向)
	Return: 返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSetCamera(long long wnd, SciVector3d &eye, SciVector3d &ceneter, SciVector3d &up);

    /****************************************************************************************************************************************
	Function: SciDisplayRangeImage
	Description: 显示深度图像。
	Input:
	-wnd              窗口句柄
	-image	 		 深度图像
	Return: 返回值是当前深度图像对应的ID，没有显示成功返回负数（-1）。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciDisplayRangeImage(long long wnd, SciRangeImage &rangeImage);



	////////////////////////////逐帧采集： 四个函数SciInitialRangeImage，SciAppendDataStream，SciFinishDataStream，SciClearDataStream
	/****************************************************************************************************************************************
	Function: SciInitialRangeImage
	Description: 初始化需要逐行渲染的深度图，在内部分配内存
	Input:
    -wnd              窗口句柄
    -dataType		  待采集深度图数据类型   (目前仅支持SCI_DATA_USHORT和SCI_DATA_INT)
	-width			  待采集深度图宽度
	-height			  待采集深度图高度
	-xyzRes           待采集深度图X/Y/Z方向的分辨率
	-xyzOffset        待采集深度图X/Y/Z方向的偏移量
    -minValue	      待采集深度图量程范围最小值 低于该值数据将设为无效值
    -maxValue         待采集深度图量程范围最大值 高于该值数据将设为无效值
    -colorChannel     待采集深度图亮度（颜色）信息的的通道数；1：灰度；3:RGB; 4:RGBA
	Return: 返回值是当前深度图像对应的ID，没有显示成功返回负数（-1）。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciInitialRangeImage(long long wnd, 		
		int dataType, int width, int height, 
		double xRes, double xOffset, double yRes, double yOffset, double zRes, double zOffset,
        double minValue, double maxValue, int colorChannel);

    /****************************************************************************************************************************************
    Function: SciSetSamplingRatio
    Description: 设置深度图下采样率
    Input:
    wnd              窗口句柄
    samplingRatio	 采样率，大于0的整数，推荐2，3
    Return:			 返回0表示成功，其他返回值见错误码
    *****************************************************************************************************************************************/
    SCI_DLL_EXPORTS	long SciSetSamplingRatio(long long wnd, int samplingRatio);

	/****************************************************************************************************************************************
	Function: SciAppendDataStream
	Description: 追加数据传递给深度图，进行渲染
	Input:
	-wnd              窗口句柄
	-id		 		 深度图像id
	-data			 追加的数据
	-colorData       追加的颜色数据
	-dataType		 深度图和数据的类型
	-startRow		 起始行号, 从第0行开始
	-endRow			 结束行号
	Return:		     返回0表示成功，其他返回值见错误码
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS	long SciAppendDataStream(long long wnd, long id, void *data, void *colorData,
		int dataType, int startRow, int endRow);



	/****************************************************************************************************************************************
	Function: SciFinishDataStream
    Description: 完成深度图Stream数据，表示一帧图像采集完成，此时可以用SciFinishDataStream来获取
	Input:
    -wnd                窗口句柄
    -id                 深度图像id
    -img                生成的深度图
    Return:             返回0表示成功，其他返回值见错误码
	*****************************************************************************************************************************************/
    SCI_DLL_EXPORTS	long SciFinishDataStream(long long wnd, long id, SciRangeImage *img = nullptr);

//	/****************************************************************************************************************************************
//	Function: SciClearDataStream
//	Description: 清除深度图Stream数据
//	Input:
//	-wnd              窗口句柄
//	-id		 		 深度图像id
//	Return:			 返回0表示成功，其他返回值见错误码
//	*****************************************************************************************************************************************/
//	SCI_DLL_EXPORTS	long SciClearDataStream(long long wnd, long id);


	/****************************************************************************************************************************************
	Function: DisplayPointCloud
	Description: 显示3D点云
	Input:
	-wnd              窗口句柄
	-pointCloud    	 点云
	Return: 返回值是当前点云对应的ID，没有显示成功返回负数（-1）。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciDisplayPointCloud(long long wnd, SciPointCloud &pointCloud);

	/****************************************************************************************************************************************
	Function: DisplayTriangleMesh
	Description: 显示三角网格
	Input:
	-wnd                窗口句柄
	-triangleMesh   		网格数据
	Return: 返回值是当前网格对应的ID，没有显示成功返回负数（-1）。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciDisplayTriangleMesh(long long wnd, SciTriangleMesh &triangleMesh);

	///////////////////////////////////////////////////////////多目标渲染接口////////////////////////////////////////////////////////////////

	/****************************************************************************************************************************************
	Function: SciAdd3DRenderObject
	Description: 添加渲染目标
	Input:
	-wnd                窗口句柄
	-rangeImage   		深度图像
	Return: 返回值是当前深度图对应的ID，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciAdd3DRenderObject(long long wnd, SciRangeImage &rangeImage);

	/****************************************************************************************************************************************
	Function: SciAdd3DRenderObject
	Description: 添加渲染目标
	Input:
	-wnd                窗口句柄
	-pointCloud   		点云
	Return: 返回值是当前点云对应的ID，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciAdd3DRenderObject(long long wnd, SciPointCloud &pointCloud);

	/****************************************************************************************************************************************
    Function: SciAdd3DRenderObject
	Description: 添加渲染目标
	Input:
	-wnd                窗口句柄
	-triangleMesh   		网格数据
	Return: 返回值是当前网格对应的ID，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciAdd3DRenderObject(long long wnd, SciTriangleMesh &triangleMesh);

	/****************************************************************************************************************************************
    Function: SciClearRenderObject
	Description: 清除指定渲染目标
	Input:
	-wnd                窗口句柄
	-objectID           指定目标ID
	Return: 成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciClearRenderObject(long long wnd, long objectID);


	/****************************************************************************************************************************************
	Function: SciClearAllRangeImage
	Description: 清除所有深度图
	Input:
	-wnd                  窗口句柄
	Return:成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciClearAllRangeImage(long long wnd);

	/****************************************************************************************************************************************
	Function: SciClearAllPointCloud
	Description: 清除所有点云
	Input:
	-wnd                  窗口句柄
	Return:成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciClearAllPointCloud(long long wnd);

	/****************************************************************************************************************************************
	Function: SciClearAllTriangleMesh
	Description: 清除所有三角网格
	Input:
	-wnd                  窗口句柄
	Return:成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciClearAllTriangleMesh(long long wnd);

	/****************************************************************************************************************************************
	Function: SciShow3DShape
	Description: 画3D形状
	Input:
	-wnd                  窗口句柄
	-shape    			 形状
	Return:返回值是当前画的shapeID，没有成功则返回负数（-1）。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciShow3DShape(long long wnd, Sci3DShape &shape);

    /****************************************************************************************************************************************
    Function: SciSet3DShapeMode
    Description: 设置shape渲染模式
    Input:
    -wnd                    窗口句柄
    -id                     shape的ID号
    -mode                   设置shape渲染模式，有线渲染和面渲染
    Return:成功返回0，其他返回参见错误码。
    *****************************************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSet3DShapeMode(long long wnd, int id, Sci3DGraphicsShapeMode mode);

    /****************************************************************************************************************************************
    Function: SciSet3DShapeColor
    Description: 设置指定Shape的颜色
    Input:
    -wnd                    窗口句柄
    -id                     shape的ID号
    -color                  颜色
    Return:成功返回0，其他返回参见错误码。
    *****************************************************************************************************************************************/
    //SCI_DLL_EXPORTS long SciSet3DShapeColor(long long wnd, int id, SciColor& color);

    //    /****************************************************************************************************************************************
//	Function: SciShow3DROI
//	Description: 显示3DROI
//	Input:
//	-wnd                窗口句柄
//	-ROI                3DROI
//	Return:返回值是当前画的ROIID，没有成功则返回负数（-1）。
//	*****************************************************************************************************************************************/
//	SCI_DLL_EXPORTS long SciShow3DROI(long long wnd, Sci3DROI &ROI);

//	/****************************************************************************************************************************************
//	Function: SciDraw3DROI
//	Description: 画3DROI
//	Input:
//	-wnd                窗口句柄
//	-ROI                3DROI
//	Return:返回值是当前画的ROIID，没有成功则返回负数（-1）。
//	*****************************************************************************************************************************************/
//	SCI_DLL_EXPORTS long SciDraw3DROI(long long wnd);

	/****************************************************************************************************************************************
	Function: SciGet3DShape
	Description: 获取指定Shape
	Input:
	-wnd                窗口句柄
	-shapeID            指定Shape对应的ID号
	Output:
	-shape              获取到的shape
	Return:成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
//	SCI_DLL_EXPORTS long SciGet3DShape(long long wnd, long shapeID, Sci3DShape *shape);

	/****************************************************************************************************************************************
	Function: SciGet3DROI
	Description: 获取指定3DROI
	Input:
	-wnd                窗口句柄
	-ROIID            指定3DROI对应的ID号
	Output:
	-shape              获取到的3DROI
	Return:成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
//	SCI_DLL_EXPORTS long SciGet3DROI(long long wnd, long ROIID, Sci3DROI *ROI);

	/****************************************************************************************************************************************
    Function: SciClearAll3DShape
	Description: 清除所有的3DShape
	Input:
	-wnd                窗口句柄
	Return:成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciClearAll3DShape(long long wnd);

	/****************************************************************************************************************************************
	Function: SciClear3DShape
	Description: 清除指定的3DShape
	Input:
	-wnd                窗口句柄
	-shapeID            指定Shape对应的ID号
	Return:成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciClear3DShape(long long wnd, long shapeID);

//	/****************************************************************************************************************************************
//	Function: SciClearAll3DROI
//	Description: 清除所有的3DROI
//	Input:
//	-wnd                窗口句柄
//	Return:成功返回0，其他返回参见错误码。
//	*****************************************************************************************************************************************/
//	SCI_DLL_EXPORTS long SciClearAll3DROI(long long wnd);

//	/****************************************************************************************************************************************
//	Function: SciClear3DROI
//	Description: 清除指定的3DROI
//	Input:
//	-wnd                窗口句柄
//	-ROIID             指定3DROI对应的ID号
//	Return:成功返回0，其他返回参见错误码。
//	*****************************************************************************************************************************************/
//	SCI_DLL_EXPORTS long SciClear3DROI(long long wnd, long ROIID);

	/****************************************************************************************************************************************
	Function: Sci3DZoom
	Description: 以指定位置为中心进行缩放
	Input:
	-wnd                窗口句柄
    -pos				指定位置
    -scaleValue			缩放值，范围：(0, +∞)
	Return:成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long Sci3DZoom(long long wnd, SciVector3d &pos, float scaleValue);

	/*********************************************************************************************************************
	Function: SciZoomFit3DWnd
	Description: 在当前数据上适应窗口大小
	Input:
	wndHandle			窗口句柄
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
    SCI_DLL_EXPORTS long Sci3DZoomFitWnd(long long wndHandle);

	/****************************************************************************************************************************************
	Function: DisplayImage
	Description : 显示SciImage图像。
	Input :
	-wnd                窗口句柄
	-Image              需要显示的2D图像
    Return : 成功返回图像对应的ID，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciDisplay2DImage(long long wnd, SciImage &Image);

	/****************************************************************************************************************************************
    Function: SciDrawMessageText
	Description : 在默认的位置显示文字信息。
	Input :
	-wnd                窗口句柄
	-text				待显示的文字信息
	Return : 成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
    SCI_DLL_EXPORTS long SciDrawMessageText(long long wnd, SciVar &text);

	/****************************************************************************************************************************************
    Function: SciDrawMessageText
	Description : 在指定位置显示指定颜色文字信息。
	Input :
	-wnd                窗口句柄
	-text			   待显示的文字信息
	-pos 				指定位置
	Return : 成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
    SCI_DLL_EXPORTS long SciDrawMessageText(long long wnd, SciVar &text, SciPoint &pos);

	/******************************************************************************************************************
	Function：SciSet3DToolbarVisible
	Description：设置工具栏可见性
	Input：
	-wnd					操作的窗口
	-visable				true-工具栏可见，false--工具栏不可见
	Return: 返回0表示成功，其他返回值见错误码
	Others: 该函数针对控件上方显示的工具栏
	******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSet3DToolbarVisible(long long wnd, bool visible);

	/******************************************************************************************************************
	Function：SciSet3DToolbarVisible
	Description：对指定按钮设置可见性
	Input：
	-wnd					操作的窗口
	-indexButton			对“SCI_BTN_”按钮设置可见性。	比如，对所有按钮隐藏(或显示)，则该参数为SCI_BTN_ALL
	-visable				true-按钮可见，false--按钮不可见
	Return: 返回0表示成功，其他返回值见错误码
	Others: 该函数针对控件上方显示的按钮部分
	******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSet3DToolbarVisible(long long wnd, long indexButton, bool visible);

    /******************************************************************************************************************
    Function：SciSet3DStatusbarVisible
    Description：对状态栏设置可见性
    Input：
    -wnd					操作的窗口
    -visable				true-状态栏可见，false--状态栏不可见
    Return: 返回0表示成功，其他返回值见错误码
    ******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSet3DStatusbarVisible(long long wnd, bool visible);

    /******************************************************************************************************************
    Function：SciSet3DStatusbarLogLevel
    Description：设置状态栏输出信息等级
    Input：
    -wnd					操作的窗口
    -level                  0--developer level 1--user level，默认为user level
    Return: 返回0表示成功，其他返回值见错误码
    ******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSet3DStatusbarLogLevel(long long wnd, int level);

	/******************************************************************************************************************
    Function：SciSet3DTextPen
    Description：设置通过SciDrawMessageText显示的字体颜色
	Input :
	-wnd                窗口句柄
    -color              颜色
    -size               字体大小，范围：>0
	Return: 返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSet3DTextPen(long long wnd, SciColor &color, long size);
    /******************************************************************************************************************
    Function：SciGet3DTextPen
    Description：获取通过SciDrawMessageText显示的字体颜色
	Input :
	-wnd                窗口句柄
	Output:
    -color              颜色
    -size               字体大小，范围：>0
	Return: 返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciGet3DTextPen(long long wnd, SciColor *color, long *size);

    /******************************************************************************************************************
    Function : SciClear3DScene
	Description : 清除全部数据
	Input:
	Return :  返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
	SCI_DLL_EXPORTS long SciClear3DScene(long long wnd);

	/******************************************************************************************************************
    Function : SciSet3DElementSize
	Description : 设置渲染的元素内容，大小
	Input:
	-wnd                窗口句柄
	-objectID           指定目标对应的ID号
    -size      			范围为1-10， 渲染状态为点的时候，表示点的大小；渲染状态为边的时候，表示边的宽度
	Return :  返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSet3DElementSize(long long wnd, long objectID, int size);

	/******************************************************************************************************************
	Function : SciSet3DElementState
	Description : 设置对应id的深度图或三角网格渲染的状态
	Input:
    -wnd                窗口句柄
	-objectID			指定目标对应的ID号
    -elementType   		0,1,2 对应点、边、面
	Return :  返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSet3DElementState(long long wnd, long objectID, Sci3DGraphicsDataType elementType);

	/******************************************************************************************************************
	Function : SciSet3DElementState
	Description : 设置所有深度图或三角网格的渲染状态
	Input:
	-wnd                窗口句柄
	-elementType   		0,1,2 对应点、边、面
	Return :  返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
	SCI_DLL_EXPORTS long SciSet3DElementState(long long wnd, Sci3DGraphicsDataType elementType);

    /****************************************************************************************************************************************
    Function: SciSetPointRenderMode
    Description: 设置对应id的点云的渲染模式，再次修改需要重新设置
    Input:
    -wnd                窗口句柄
    -id                 对应的点云id
    -mode               渲染模式，0:点渲染，1:球渲染，默认为点渲染模式
    Return: 成功返回0，没有显示成功返回相应错误码。
    *****************************************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSetPointRenderMode(long long wnd, int id, Sci3DPointRenderMode mode);
	/******************************************************************************************************************
    Function : SciSetRenderColor
    Description : 根据颜色数组渲染顶点
	Input:
    -wnd                窗口句柄
    -objectID           指定渲染物体id
    -colors             数组长度与渲染对象顶点的长度一致，一个颜色值对应一个点
                        或者输入一个颜色设置所有顶点为同一个颜色, 支持3通道或4通道颜色
	Return :  返回0表示成功，其他返回值见错误码
	******************************************************************************************************************/
    //SCI_DLL_EXPORTS long SciSet3DVertexRenderColor(long long wnd, long objectID, SciColorArray &colors);
    SCI_DLL_EXPORTS long SciSetRenderColor(long long wnd, long objectID, SciColorArray &colors);

    /******************************************************************************************************************
    Function : SciSetRenderLineWidth
    Description : 设置物体的线宽
    Input:
    -wnd                窗口句柄
    -objectID           指定渲染物体id
    -width              线宽，范围:(0, 10]
    Return :  返回0表示成功，其他返回值见错误码
    ******************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSetRenderLineWidth(long long wnd, long objectID, float width);

	/******************************************************************************************************************
	Function : SciSet3DBackgroundColor
	Description : 设置背景颜色
	Input:
	wnd                 窗口句柄
	color               背景颜色
	Return :  返回0表示成功，其他返回值见错误码
	*******************************************************************************************************************/
	SCI_DLL_EXPORTS long SciSet3DBackgroundColor(long long wnd, SciColor &color);

	/******************************************************************************************************************
	Function : SciSetProjection
	Description : 设置投影方式
	Input:
	-wnd                 窗口句柄
	-orthographic        true-正交投影，false--透视投影
	Return :  返回0表示成功，其他返回值见错误码
	*******************************************************************************************************************/
	SCI_DLL_EXPORTS long SciSetProjection(long long wnd, bool orthographic);

	/******************************************************************************************************************
	Function : SciSetPerspective
	Description : 设置视图
	Input:
	-wnd                 窗口句柄
	-perspective         标准视图枚举
	Return :  返回0表示成功，其他返回值见错误码
	*******************************************************************************************************************/
	SCI_DLL_EXPORTS long SciSetPerspective(long long wnd, Sci3DPerspective perspective);

	/******************************************************************************************************************
	Function : Sci3DScreenShot
	Description : 截屏
	Input:
	-wnd                 窗口句柄
	-image				 输出截屏后的图像
	Return :  返回0表示成功，其他返回值见错误码
	*******************************************************************************************************************/
    SCI_DLL_EXPORTS long Sci3DScreenShot(long long wnd, SciImage *image);

    /****************************************************************************************************************************************
    Function: SciDraw3DTextOverlay
    Description : 在指定位置显示文字信息。
    Input :
    -wnd                窗口句柄
    -text				待显示的文字信息
    -pos                文字坐标
    -size               字体大小
    -color              字体颜色
    Return : 成功返回3DTextOverlay对应ID号，其他返回值见错误码。
    *****************************************************************************************************************************************/
    SCI_DLL_EXPORTS long SciDraw3DTextOverlay(long long wnd, SciVar &text, SciVector3d &pos, float size, SciColor &color);

    /****************************************************************************************************************************************
    Function: SciClearAll3DTextOverlay
    Description: 清除所有的3D文字
    Input:
    -wnd                窗口句柄
    Return:成功返回0，其他返回参见错误码。
    *****************************************************************************************************************************************/
    SCI_DLL_EXPORTS long SciClearAll3DTextOverlay(long long wnd);

    /****************************************************************************************************************************************
    Function: SciClear3DTextOverlay
    Description: 清除指定的3D文字
    Input:
    -wnd                窗口句柄
    -shapeID            指定Shape对应的ID号
    Return:成功返回0，其他返回参见错误码。
    *****************************************************************************************************************************************/
    SCI_DLL_EXPORTS long SciClear3DTextOverlay(long long wnd, long textID);

    /****************************************************************************************************************************************
    Function: SciSet3DWndNumber
    Description: 设置左上角的编号
    Input:
    -wnd                窗口句柄
    -number            大于0的数字, 范围(0, 100000)
    -visible           编号可见性
    Return:成功返回0，其他返回参见错误码。
    *****************************************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSet3DWndNumber(long long wnd, int number);

    /****************************************************************************************************************************************
    Function: SciSetLightParameter
    Description: 设置光照属性
    Input:
    -wnd                窗口句柄
    -intensity          光照强度，范围(0, 10]，初始值为1.0
    -direction          光照方向，初始值为(0, 0, -1)
    Return:成功返回0，其他返回参见错误码。
    *****************************************************************************************************************************************/
    SCI_DLL_EXPORTS long SciSetLightParameter(long long wnd, float intensity, SciVector3d &direction);

	/****************************************************************************************************************************************
	Function: SciSetLightState
	Description: 设置光照状态
	Input:
	-wnd                窗口句柄
	-state              光照状态，true--打开光照，false--关闭光照
	Return:成功返回0，其他返回参见错误码。
	*****************************************************************************************************************************************/
	SCI_DLL_EXPORTS long SciSetLightState(long long wnd, bool state);
}
#endif // SCI3DGRAPHICS_H
