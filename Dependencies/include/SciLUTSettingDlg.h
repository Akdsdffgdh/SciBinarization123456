#pragma once
#include "SciData.h"
#include "Sci3DData.h"
enum  SciLUTCodeType
{
	SCI_ENCODE_GRAYLEVEL = 0,
	SCI_ENCODE_RAINBOW,
	SCI_ENCODE_HOTMETAL,
	SCI_ENCODE_DIVERGE_BWR,
	SCI_ENCODE_ISOLUMINANT_BGO_70,
	SCI_ENCODE_RGB,
	SCI_ENCODE_JET
};

#ifdef __linux__
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#elif _WIN32
#define SCI_DLL_EXPORTS __declspec(dllexport)
#elif _WIN64
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif


namespace SCIMV
{

	class SCI_DLL_EXPORTS SciLUTSettingDlg
	{

	public:
		SciLUTSettingDlg();
		~SciLUTSettingDlg();
	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示操作图像像素界面
		Input:
		image    输入要处理的图片。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &srcImage);


		/**********************************************************************************************
		Function: SetParam
		Description: 设置颜色查找表参数
		Input:
		method   颜色查找表的类型，0表示灰度级，1表示彩虹编码，2表示热金属编码，3表示红蓝双色差分编码， 4表示等亮度编码, 5表示RGB编码，6表示Jet编码。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(int method);


		/**********************************************************************************************
		Function: GetParam
		Description: 获取操作图像像素界面参数
		Output:
		method   颜色查找表的类型，0表示灰度级，1表示彩虹编码，2表示热金属编码，3表示红蓝双色差分编码， 4表示等亮度编码, 5表示RGB编码，6表示Jet编码。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(int *method);


		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		srcImage    输入要处理的图片。
		Output:
		dstImage    输出颜色查找表变换后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);


	private:
		void *pVar;
	};



	class SCI_DLL_EXPORTS SciLUTSetting
	{
	public:
		SciLUTSetting(void);
		~SciLUTSetting(void);


	public:

		/**********************************************************************************************
		Function: SetColorLUT(非线性)
		Description: 源图像颜色查找表
		Input:
		srcImage	输入源图像。
		method		输入颜色查找表类型，0表示灰度编码，1表示彩虹编码，2表示热金属编码， 3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码
		Output:
		dstImage    输出颜色查找表变换后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetColorLUT(SciImage &srcImage, SciImage *dstImage, int method);

		/**********************************************************************************************
		Function: LinearSetColorLUT(线性)
		Description: 源图像颜色查找表
		Input:
		srcImage	输入源图像。
		method		输入颜色查找表类型，0表示灰度编码，1表示彩虹编码，2表示热金属编码， 3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码
		Output:
		dstImage    输出颜色查找表变换后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long LinearSetColorLUT(SciImage &srcImage, SciImage *dstImage, int method);

		/**********************************************************************************************
		Function: SetColorLUT
		Description: 源图像颜色查找表
		Input:
		srcImage	输入源图像。
		method		输入颜色查找表类型，0表示灰度编码，1表示彩虹编码，2表示热金属编码， 3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码
		graymin     灰度值范围最大值
		graymax     灰度值范围最小值
		colormin    色阶范围左值（取值范围0~255）
		colormax    色阶范围右值（取值范围0~255）
		excolorL    灰度值范围以外的颜色(左)
		excolorR    灰度值范围以外的颜色(右)
		Output:
		dstImage    输出颜色查找表变换后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetColorLUT(SciImage &srcImage, SciImage *dstImage, int method, int graymin, int graymax, int colormin, int colormax, SciColor excolorL, SciColor excolorR);

		/**********************************************************************************************
		Function: SetColorLUT（非线性）
		Description: 3D 相关数组颜色查找表
		Input:
		srcValues   3D 相关数组,如 曲率、梯度等（无效值为 SCI_3D_INFINITY）
		minValue    输入最小值
		maxValue    输入最大值
		method		输入颜色查找表类型，0表示灰度编码，1表示彩虹编码，2表示热金属编码， 3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码
		Output:
		dstColors	输出对应各个深度值的颜色
		Return:		成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetColorLUT(Sci3DDoubleArray &srcValues, double minValue, double maxValue, int method, SciColorArray *dstColors);


		/**********************************************************************************************
		Function: LinearSetColorLUT(线性)
		Description: 3D 相关数组颜色查找表
		Input:
		srcValues   3D 相关数组,如 曲率、梯度等（无效值为 SCI_3D_INFINITY）
		minValue    输入最小值
		maxValue    输入最大值
		method		输入颜色查找表类型，0表示灰度编码，1表示彩虹编码，2表示热金属编码， 3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码
		Output:
		dstColors	输出对应各个深度值的颜色
		Return:		成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long LinearSetColorLUT(Sci3DDoubleArray &srcValues, double minValue, double maxValue, int method, SciColorArray *dstColors);


		/**********************************************************************************************
		Function: GetColor
		Description: 源图像颜色查找表
		Input:
		value		输入深度比值，范围[0, 1]
		flag		伪参数，不影响运行，ture/false 都行
		method		输入颜色查找表类型，0表示灰度编码，1表示彩虹编码，2表示热金属编码， 3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码
		Output:
		dstColors    输出对应各个深度值的颜色
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetColor(double value, int method, SciColor *dstColor);

		/**********************************************************************************************************
		Function: ColorMapLUT 深度图颜色查找表(非线性)
		Description:
		Input:
		srcImage			输入深度图
		method				转换方法,0表示灰度编码，1表示彩虹编码，2表示热金属编码， 3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码。
		Output:
		dstColors		    结果颜色数组
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long ColorMapLUT(SciRangeImage &srcImage, int method, SciColorArray *dstColors);

		/**********************************************************************************************************
		Function: LinearColorMapLUT 深度图颜色查找表(线性)
		Description:
		Input:
		srcImage			输入深度图
		method				转换方法,0表示灰度编码，1表示彩虹编码，2表示热金属编码， 3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码。
		Output:
		dstColors		    结果颜色数组
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long LinearColorMapLUT(SciRangeImage &srcImage, int method, SciColorArray *dstColors);

		/**********************************************************************************************************
        Function: 深度图指定区域，颜色查找表(非标)
        Description:
        Input:
        srcImage            输入深度图， 适用RGB编码
        regionArr           指定区域渲染
        value				regionArr内, RGB通道指定值value， 外根据高度设定RGB
        Output:
        dstColorImg         结果颜色图像，为三通道
        Return:             正确返回0，其他返回参见错误码
        **********************************************************************************************************/
		long ColorMapLUT(SciRangeImage &srcImage, SciRegionArray &regionArr, int value, SciImage *dstColorImg);

		/**********************************************************************************************************
		Function: ColorMapLUT 深度图颜色查找表(非线性)
		Description:
		Input:
		srcImage			输入深度图
		method				转换方法, 0表示灰度编码，1表示彩虹编码，2表示热金属编码，3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码。
		min					深度图高度最小值(实际测量空间)
		max					深度图高度最大值
		Output:
		dstColors		    结果颜色数组
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long ColorMapLUT(SciRangeImage &srcImage, int method, double min, double max, SciColorArray *dstColors);

		/**********************************************************************************************************
		Function: LinearColorMapLUT 深度图颜色查找表(线性)
		Description:
		Input:
		srcImage			输入深度图
		method				转换方法, 0表示灰度编码，1表示彩虹编码，2表示热金属编码，3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码。
		min					深度图高度最小值(实际测量空间)
		max					深度图高度最大值
		Output:
		dstColors		    结果颜色数组
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long LinearColorMapLUT(SciRangeImage &srcImage, int method, double min, double max, SciColorArray *dstColors);

		/**********************************************************************************************************
		Function: 深度图颜色查找表
		Description:
		Input:
		srcImage			输入深度图
		method				转换方法, 0表示灰度编码，1表示彩虹编码，2表示热金属编码，3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码。
		min					深度图高度范围最小值(实际测量空间)
		max					深度图高度范围最大值
		colormin            色阶范围左值（取值范围0~255）
		colormax            色阶范围右值（取值范围0~255）
		excolorL            高度值范围以外的颜色(左)
		excolorR            高度值范围以外的颜色(右)

		Output:
		dstColors		    结果颜色数组
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long ColorMapLUT(SciRangeImage &srcImage, int method, double minValue, double maxValue, int colormin, int colormax, SciColor excolorL, SciColor excolorR, SciColorArray *dstColors);

		/**********************************************************************************************************
		Function: 深度图颜色查找表
		Description:
		Input:
		srcImage			输入深度图
		method				转换方法, 0表示灰度编码，1表示彩虹编码，2表示热金属编码，3表示双色差分编码，4表示等亮度编码, 5表示RGB编码，6表示Jet编码。
		min					深度图高度范围最小值(实际测量空间)
		max					深度图高度范围最大值
		colormin            色阶范围左值（取值范围0~255）
		colormax            色阶范围右值（取值范围0~255）
		excolorL            高度值范围以外的颜色(左)
		excolorR            高度值范围以外的颜色(右)

		Output:
		dstColors		    结果颜色数组
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long LinearColorMapLUT(SciRangeImage &srcImage, int method, double min, double max, int colormin, int colormax, SciColor excolorL, SciColor excolorR, SciColorArray *dstColors);

		/**********************************************************************************************************
		Function: ColorMapLUT
		Description:
		Input:
		lutIndex            输入序号数组
		method              转换方法,0表示灰度编码，1表示彩虹编码，2表示热金属编码， 3表示双色差分编码，4表示等亮度编码, 5表示RGB编码。
		Output:
		dstColors           结果颜色数组
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long ColorMapLUT(Sci3DIntArray &lutIndex, int method, int min, int max, SciColorArray *dstColors);

		/**********************************************************************************************************
		Function: 颜色融合 (颜色1和颜色2融合)
		Description:        融合两个颜色数组，融合方程: dstColor[i] = dCoe1*color1[i] + dCoe2*color2[i].
		Input:
		color1				 输入颜色数组1（长度与 color2相同）
		color2				 输入颜色数组2 
		ratio:			 	 color1 占的比例，[0, 1.0]，color1 与 color2 各自占的比例之和为 1
		Output:
		dstColor		     结果颜色
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long ColorBlend(SciColorArray &colors1, SciColorArray &colors2, double ratio, SciColorArray *dstColors);


		/**********************************************************************************************************
		Function: COLORIZE_NORMALMAP
		Description:
		Input:
		normals				输入深度图的法向（normalx/normaly/normalz 无效值为 SCI_3D_INFINITY）
		Output:
		dstColors		    结果颜色数组
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long SetColorNormalMap(SciVector3dArray &normals, SciColorArray *dstColors);


	private:
		void *pVar;
	};


}; // namespace SCIMV

