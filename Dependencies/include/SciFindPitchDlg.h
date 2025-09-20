/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v2.2.1605.0
Date:			2016.05.13
Description: 
				This DLL is mainly used for finding pitches in the region of interest.
				There is a dialog interface-ShowDialog in it.

History: 
				1.	Xiangru Zhou	2014/07/29		0.1.0			build this moudle. 
				2.	Xiangru Zhou	2014/08/08		0.2.1			add functions on annulus ROI and add a output parameter - PitchInterval
				3.	Xiangru Zhou	2014/09/29		0.2.2			let three kind of distances show respectively
				4.	Xiangru Zhou	2014/10/21		0.2.3			fix some bugs on the blur part format the error code
				5.	Ling Cao	    2016/05/13		v2.2.1605.0		change the interface and fix some bugs
********************************************************************************/

#pragma once
#include "SciData.h" // 包含SciData头文件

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
	class SCI_DLL_EXPORTS SciFindPitchDlg
	{
	public:
		SciFindPitchDlg();
		~SciFindPitchDlg();

	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示对话框界面，若没有事先调用SetParam()函数设置参数，则采用默认参数值
		Input: 源图像(image)
		Return: 成功返回0，其他返回参见错误码
		***********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:           SetParam
		Description:        设置对话框界面参数。

		Input:
		ROI                 感兴趣区域；
		searchDirection     搜索方向；   0：从上到下1：从下到上，2：从左到右，3：从右到左。
		edgePolarity        边缘极性；   0：由黑到白，1：由白到黑， 2：全部，。
		edgeStrength        边缘强度；   输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount     搜索线数量； [2，1000]
		maxEdgeLineInterval 边缘线间隙； [1，1000]
		weedOutRatio        去除干扰线的淘汰率；[0，100]
		edgeLineCount       搜索的前N条边缘线； [2，1000]
		edgeWidth           边缘宽度；  [1，50] 

		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam(SciROI &ROI, int searchDirection, int edgePolarity, int edgeStrength, int searchLineCount, int maxEdgeLineInterval, int weedOutRatio, int edgeLineCount, int edgeWidth);
		
		/**********************************************************************************************
		Function:           GetParam
		Description:        获取对话框界面参数。		

		Output:
		ROI                 感兴趣区域；
		searchDirection     搜索方向；   0：从上到下1：从下到上，2：从左到右，3：从右到左。
		edgePolarity        边缘极性；   0：全部，1：由黑到白，2：由白到黑。
		edgeStrength        边缘强度；  输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount     搜索线数量； [2，1000]
		maxEdgeLineInterval    边缘线间隙； [1，1000]
		weedOutRatio        去除干扰线的淘汰率；[0，100]
		edgeLineCount       搜索的前N条边缘线； [2，1000]
		edgeWidth           边缘宽度；  [1，50] 

		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetParam(SciROI *ROI, int *searchDirection, int *edgePolarity, int *edgeStrength, int *searchLineCount, int *maxEdgeLineInterval, int *weedOutRatio, int *edgeLineCount, int *edgeWidth);
		

		/**********************************************************************************************
		Function:    SetMask
		Description: 设置屏蔽区域，黑色为有效区域，白色为无效区域
		Output:
		Region		 屏蔽区域
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetMask(SciRegion &Region);

		/**********************************************************************************************
		Function:           Execute
		Description:        执行算法函数。
		Input:				srcImage			源图像；
		Output:				pitch               节距；
							width				宽度；
							pitchInterval       节间间距；
		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &srcImage, SciVarArray *pitch, SciVarArray *width, SciVarArray *pitchInterval);

		/**********************************************************************************************
		Function:          GetResult
		Description:       获取相关结果。
		Input:			   resultType		    获取结果的类型；0：表示获取每条直线所对应的端点
																1：表示获取每条圆弧对应的点数据、起始角度、覆盖角度
		Output:			   pointArray           点数组：        resultType==0;表示直线对应的端点
		                                                        resultType==1;表示圆弧对应的中心点																
						    varyArray1           变量数组1：    resultType==0;为空
																resultType==1;表示圆弧对应的半径																														
						    varArray2            变量数组2：    resultType==0;为空
																resultType==1;表示圆弧对应起始角度														        
						    varyArray3           变量数组3：    resultType==0;为空
																resultType==1;表示圆弧对应的覆盖角度	

		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetResult(int resultType,SciPointArray *pointArray,SciVarArray *varArray1,SciVarArray *varArray2,SciVarArray *varArray3);

	private:
		void *pVar;
	};

	/**************************************************************************************/

	class SCI_DLL_EXPORTS SciFindPitch
	{
	public:
		SciFindPitch();                                 
		~SciFindPitch();
	public:
		/**********************************************************************************************
		Function:           FindPitch
		Description:        在输入的图像ROI中搜索符合要求的边缘线，并计算节距和中心距。

		Input:
		srcImage	        源图像
		ROI                 感兴趣区域；
		region				屏蔽区域，黑色为有效区域，白色为无效区域
		searchDirection     搜索方向；   0：从上到下1：从下到上，2：从左到右，3：从右到左。
		edgePolarity        边缘极性；   0：全部，1：由黑到白，2：由白到黑。
		edgeStrength        边缘强度；   输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount     搜索线数量； [2，100000]
		maxEdgeLineInterval    边缘线间隙； [1，1000]
		weedOutRatio        去除干扰线的淘汰率；[0，100]
		edgeLineCount       搜索的前N条边缘线； [2，1000]
		edgeWidth           边缘宽度；  [1，50] 

		Output:
		pitch               节距；
		width				宽度；
		pitchInterval       节间间距；


		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FindPitch(SciImage &srcImage, SciROI &ROI,SciRegion &region, int searchDirection, int edgePolarity, int edgeStrength, int searchLineCount, 
			int maxEdgeLineInterval, int weedOutRatio, int edgeLineCount, int edgeWidth, SciVarArray *pitch, SciVarArray *width, 
			SciVarArray *pitchInterval);

	
		/**********************************************************************************************
		Function:          GetResult
		Description:       获取相关结果。
		Input:			   resultType		    获取结果的类型；0：表示获取每条直线所对应的端点
																1：表示获取每条圆弧对应的点数据、起始角度、覆盖角度
		Output:			   pointArray           点数组：        resultType==0;表示直线对应的端点
		                                                        resultType==1;表示圆弧对应的中心点															
						   varArray1           变量数组1：    resultType==0;为空
															  resultType==1;表示圆弧对应的半径
						   varArray2            变量数组2：    resultType==0;为空
															  resultType==1;表示圆弧对应起始角度
						   varArray3           变量数组3：    resultType==0;为空
															  resultType==1;表示圆弧对应的覆盖角度

		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetResult(int resultType,SciPointArray *pointArray,SciVarArray *varArray1,SciVarArray *varArray2,SciVarArray *varArray3);


	private:
		void *pVar;
	};

#undef SCI_DLL_EXPORTS // 为避免在其它地方产生宏重定义，这里将其undef掉
}
