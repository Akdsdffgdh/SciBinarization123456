#pragma once
#include "SciData.h"
//#include "qstring.h"
#include "qcolor.h"
#include "qvector.h"
#include"Sci3DData.h"
//using namespace cv;
using namespace std;

#define SCI_DLL_EXPORTS __declspec(dllexport)
namespace SCIMV
{

/**********************************************************************************************
Function:    SciAlbertSemanticDlg
Description: 缺陷检测与分类，基于语义
OutPut: mask,灰度值表示类别，0为背景
***********************************************************************************************/
class SCI_DLL_EXPORTS SciAlbertSemanticDlg
{
public:
	SciAlbertSemanticDlg();
	~SciAlbertSemanticDlg();
public:
	/**********************************************************************************************
	Function: SetParam
	Description: 设置对话框界面参数。
	Input:
	ROI                  感兴趣的区域，除：点、线,MASK以外的所有类型ROI
	modelPath            模型路径
	modelInfoPath        模型相关的其他类别信息的文件路径
	minScore             分类的最低阈值，范围[0,100]
	minArea				 面积筛选的最小值，范围[-1,~),<=maxArea,-1表示不筛选
	maxArea				 面积筛选的最小值，范围[-1,~),>=minArea,-1表示不筛选
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long SetParam(SciROI &ROI,SciVar &modelPath, SciVar &modelInfoPath,int minScore,int minArea,int maxArea);
	/**********************************************************************************************
	Function: GetParam
	Description: 获取对话框界面参数。
	Output:
	ROI                  感兴趣的区域，除：点、线、MASK以外的所有类型ROI
	modelPath            模型路径
	modelInfoPath        模型相关的其他类别信息的文件路径
	minScore             分类的最低阈值，范围[0,100]
	minArea				 面积筛选的最小值，范围[-1,~),<=maxArea,-1表示不筛选
	maxArea				 面积筛选的最小值，范围[-1,~),>=minArea,-1表示不筛选
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetParam(SciROI *ROI, SciVar *modelPath, SciVar* modelInfoPath, int *minScore,int *minArea,int* maxArea);
	/**********************************************************************************************
	Function: ShowDialog
	Description: 显示对话框界面。
	Input:
	srcImage	 		  输入的源图像
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long ShowDialog(SciImage &srcImage);
	/**********************************************************************************************
	Function: Execute
	Description: 对输入的图像进行分割分类
	Input:
	srcImage		      输入的源图像
	Output:
	objectCenterArray      当前图片中对应类别的所有目标的外接矩形中心坐标
	objectWidthArray		   当前图片中对应类别的所有目标的外接矩形宽
	objectHeightArray      当前图片中对应类别的所有目标的外接矩形高
	objectAngleArray	   当前图片中对应类别的所有目标的外接矩形的角度
	objectClassName		   当前图片中所有目标对应的类别名称
	objectRegionArray      当前图片中所有目标对应的区域，一类目标一个region
	objectAreaArray        当前图片中所有目标对应的面积
	resultImage            结果二值图，所有目标255，背景0
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long Execute(SciImage &srcImage, SciPointArray *objectCenterArray, SciVarArray *objectWidthArray, SciVarArray *objectHeightArray, SciVarArray *objectAngleArray, 
		SciVarArray *objectClassName = NULL, SciRegionArray *objectRegionArray = NULL,SciVarArray *objectAreaArray=NULL, SciImage *resultImage = NULL);

	/**********************************************************************************************
	Function: GetObjectClassNum
	Description: 执行函数之后，获取当前图片有多少类目标
	
	Output:
	num        	  当前图像检测出的类别总数
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectClassNum(int *num);
	/**********************************************************************************************
	Function: GetObjectClassName
	Description: 执行函数之后，获取当前图片的类别名称，数组长度=GetObejectClassNum的Num

	Output:
	objectClassName        	  当前图像检测出的类别名称
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectClassName(SciVarArray *objectClassName);

	/**********************************************************************************************
	Function: GetObjectLocation
	Description: 执行函数之后，获取当前图片中对应类别的所有目标的二值图
	Input：
	className    目标的类名
	Output:
	objectLocation        当前图片中对应类别的所有目标的二值图	  
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectLocation(SciImage *objectLocation, SciVar className);

	/**********************************************************************************************
	Function: GetObjectLocation
	Description: 执行函数之后，获取当前图片中对应类别的所有目标的外接矩形信息
	Input：
	className    目标的类名
	Output:
	centerArray        当前图片中对应类别的所有目标的外接矩形中心坐标
	widthArray		   当前图片中对应类别的所有目标的外接矩形宽
	heightArray        当前图片中对应类别的所有目标的外接矩形高
	angleArray		   当前图片中对应类别的所有目标的外接矩形的角度
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectLocation(SciVar className,SciPointArray *centerArray,SciVarArray *widthArray,SciVarArray *heightArray,SciVarArray *angleArray);

	/**********************************************************************************************
	Function: GetObjectLocation
	Description: 执行函数之后，获取当前图片中对应类别的所有目标的二值图及其对应信息
	Output:
	classNameArray        当前图片检测出的类别信息
	LocationImageArray	  当前图片检测出的类别对应的二值图
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectLocation(SciVarArray *classNameArray,SciImageArray *LocationImageArray);
	
public:
	void* pVar;
};

class SCI_DLL_EXPORTS SciAlbert3DSemantic
{
public:
	SciAlbert3DSemantic();
	~SciAlbert3DSemantic();
public:
	/**********************************************************************************************
	Function: Load3DModel
	Description: 加载模型，初始化环境
	Input:
	modelPath	         模型文件全路径
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long Load3DModel(SciVar &modelPath);
	long Load3DModel(SciVar &modelPath, SciVar &modelInfoPath,
		SciVarArray *allClassNameArray, SciVarArray *redColorArray, SciVarArray *greenColorArray, SciVarArray *blueColorArray, SciVarArray *minStrengthArray, SciVarArray* maxStrengthArray);
	/**********************************************************************************************
	Function: Semantic
	Description: 对输入图像进行定位和分类，语义像素精度
	Input:
	srcImage				 输入的源图像
	minArea				 面积筛选的最小值，范围[-1,~),<=maxArea,-1表示不筛选
	maxArea				 面积筛选的最小值，范围[-1,~),>=minArea,-1表示不筛选
	segPoint			  采样点
	segNum			     采样点倍数
	Output:
	objectCenterArray      当前图片中对应类别的所有目标的外接矩形中心坐标
	objectWidthArray		   当前图片中对应类别的所有目标的外接矩形宽
	objectHeightArray      当前图片中对应类别的所有目标的外接矩形高
	objectAngleArray	   当前图片中对应类别的所有目标的外接矩形的角度
	objectClassName		   当前图片中所有目标对应的类别名称
	objectRegionArray      当前图片中所有目标对应的区域，一类目标一个region
	objectAreaArray        当前图片中所有目标对应的面积
	resultImage            结果二值图，所有目标255，背景0

	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long Execute3DSemantic(SciRangeImage &srcImage, SciROI &ROI, int segPoint, int minArea, int maxArea, SciPointArray *objectCenterArray, SciVarArray *objectWidthArray, SciVarArray *objectHeightArray, SciVarArray *objectAngleArray,
		SciVarArray *objectClassName = NULL, SciRegionArray *objectRegionArray = NULL, SciVarArray* objectAreaArray = NULL, SciImage *resultImage = NULL);
public:
	void* pVar;
};

class SCI_DLL_EXPORTS SciAlbertSemantic
{
public:
	SciAlbertSemantic();
	~SciAlbertSemantic();
public:
	/**********************************************************************************************
	Function: LoadModel
	Description: 加载模型，初始化环境
	Input:
	modelPath	         模型文件全路径
	modelInfoPath        模型配置信息全路径
	Output:
	allClassNameArray    当前项目训练时的所有类别名
	redColorArray        当前项目训练时的类别对应的颜色，红色分量，长度等于类别名总数
	greenColorArray      当前项目训练时的类别对应的颜色，绿色分量，长度等于类别名总数
	blueColorArray       当前项目训练时的类别对应的颜色，蓝色分量，长度等于类别名总数
	minStrengthArray     当前项目训练时的类别对应的最小灰度强度值数组，长度等于类别名总数
	maxStrengthArray     当前项目训练时的类别对应的最大灰度强度值数组，长度等于类别名总数
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long LoadModel(SciVar &modelPath, SciVar &modelInfoPath,
		SciVarArray *allClassNameArray,SciVarArray *redColorArray,SciVarArray *greenColorArray,SciVarArray *blueColorArray,SciVarArray *minStrengthArray,SciVarArray* maxStrengthArray);

	/**********************************************************************************************
	Function: Semantic
	Description: 对输入图像进行定位和分类，语义像素精度
	Input:
	srcImage		    输入的源图像
	ROI					感兴趣的区域，除：点、线、MASK以外的所有类型ROI
	minScore			分类的最低阈值，范围[0,100]
	minArea				 面积筛选的最小值，范围[-1,~),<=maxArea,-1表示不筛选
	maxArea				 面积筛选的最小值，范围[-1,~),>=minArea,-1表示不筛选
	Output:
	objectCenterArray      当前图片中对应类别的所有目标的外接矩形中心坐标
	objectWidthArray		   当前图片中对应类别的所有目标的外接矩形宽
	objectHeightArray      当前图片中对应类别的所有目标的外接矩形高
	objectAngleArray	   当前图片中对应类别的所有目标的外接矩形的角度
	objectClassName		   当前图片中所有目标对应的类别名称
	objectRegionArray      当前图片中所有目标对应的区域，一类目标一个region
	objectAreaArray        当前图片中所有目标对应的面积
	resultImage            结果二值图，所有目标255，背景0
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long ExecuteSemantic(SciImage &srcImage, SciROI &ROI, int minScore, int minArea, int maxArea, SciPointArray *objectCenterArray, SciVarArray *objectWidthArray, SciVarArray *objectHeightArray, SciVarArray *objectAngleArray,
		SciVarArray *objectClassName = NULL, SciRegionArray *objectRegionArray = NULL,SciVarArray* objectAreaArray= NULL, SciImage *resultImage = NULL);

	/**********************************************************************************************
	Function: GetObjectClassNum
	Description: 执行函数之后，获取当前图片有多少类目标

	Output:
	num        	  当前图像检测出的类别总数
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectClassNum(int *num);
	/**********************************************************************************************
	Function: GetObjectClassName
	Description: 执行函数之后，获取当前图片的类别名称，数组长度=GetObejectClassNum的Num

	Output:
	objectClassName        	  当前图像检测出的类别名称
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectClassName(SciVarArray *objectClassName);

	/**********************************************************************************************
	Function: GetObjectLocation
	Description: 执行函数之后，获取当前图片中对应类别的所有目标的二值图
	Input：
	className    目标的类名
	Output:
	objectLocation        当前图片中对应类别的所有目标的二值图
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectLocation(SciImage *objectLocation, SciVar className);

	/**********************************************************************************************
	Function: GetObjectLocation
	Description: 执行函数之后，获取当前图片中对应类别的所有目标的外接矩形信息
	Input：
	className    目标的类名
	Output:
	centerArray        当前图片中对应类别的所有目标的外接矩形中心坐标
	widthArray		   当前图片中对应类别的所有目标的外接矩形宽
	heightArray        当前图片中对应类别的所有目标的外接矩形高
	angleArray		   当前图片中对应类别的所有目标的外接矩形的角度
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectLocation(SciVar className, SciPointArray *centerArray, SciVarArray *widthArray, SciVarArray *heightArray, SciVarArray *angleArray);

	/**********************************************************************************************
	Function: GetObjectLocation
	Description: 执行函数之后，获取当前图片中对应类别的所有目标的二值图及其对应信息
	Output:
	classNameArray        当前图片检测出的类别信息
	LocationImageArray	  当前图片检测出的类别对应的二值图
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetObjectLocation(SciVarArray *classNameArray, SciImageArray *LocationImageArray);
public:
	void* pVar;
};


/*********************************************************************************************************************************************************************************************
Function:   SciAlbertClassifierDlg
Description: 图像分类
OutPut: 类名
***************************************************************************************************************************************************************************************************/
class SCI_DLL_EXPORTS SciAlbertClassifierDlg
{
public:
	SciAlbertClassifierDlg();
	~SciAlbertClassifierDlg();
public:
	/**********************************************************************************************
	Function: SetParam
	Description: 设置对话框界面参数。
	Input:       
	ROI                 感兴趣的区域，除：点、线,MASK以外的所有类型ROI
	modelPath           模型路径
	modelInfoPath       模型相关的其他类别信息的文件路径
	minScore            分类的最低阈值，范围[0,100]
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long SetParam(SciROI& ROI,SciVar &modelPath, SciVar &modelInfoPath, int minScore);
	/**********************************************************************************************
	Function: GetParam
	Description: 获取对话框界面参数。
	Output:
	ROI                 感兴趣的区域
	modelPath           模型路径
	modelInfoPath       模型相关的其他类别信息的文件路径
	minScore            分类的最低阈值，范围[0,100]

	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetParam(SciROI* ROI, SciVar *modelPath, SciVar* modelInfoPath, int *minScore);
	/**********************************************************************************************
	Function: ShowDialog
	Description: 显示对话框界面。
	Input:
	srcImage	 		输入的源图像
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long ShowDialog(SciImage &srcImage);
	/**********************************************************************************************
	Function: Execute
	Description: 对输入的图像进行分类
	Input:       
	srcImage		   	 输入的源图像
	Output:
	result        	   	 分类结果
	score              	 分数
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long Execute(SciImage &srcImage, SciVar* result,float* score);


	

public:
	void* pVar;
};


class SCI_DLL_EXPORTS SciAlbertClassifier
{
public:
	SciAlbertClassifier();
	~SciAlbertClassifier();
	
public:
	/**********************************************************************************************
	Function: LoadModel
	Description: 加载模型，初始化环境
	Input:
	modelPath	        模型文件全路径
	modelInfoPath       模型配置信息全路径
	Output:
	allClassNameArray   当前项目训练时的所有类别名
	redColorArray       当前项目训练时的类别对应的颜色，红色分量，长度等于类别名总数
	greenColorArray     当前项目训练时的类别对应的颜色，绿色分量，长度等于类别名总数
	blueColorArray      当前项目训练时的类别对应的颜色，蓝色分量，长度等于类别名总数
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long LoadModel(SciVar &modelPath, SciVar &modelInfoPath,
		SciVarArray *allClassNameArray, SciVarArray *redColorArray, SciVarArray *greenColorArray, SciVarArray *blueColorArray);
	/**********************************************************************************************
	Function: Classifier
	Description: 对输入图像进行定位和分类，语义像素精度
	Input:
	srcImage		    输入的源图像
	ROI                 感兴趣的区域，除：点、线、MASK以外的所有类型ROI
	minScore            分类的最低阈值，范围[0,100]
	Output:
	result        		分类结果
	score         		分数
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long ExecuteClassifier(SciImage &srcImage, SciROI &ROI, int minScore, SciVar* result, float* score);
public:
	void* pVar;
	
};

class SCI_DLL_EXPORTS SciAlbertObjectDetectionDlg
{
public:
	SciAlbertObjectDetectionDlg();
	~SciAlbertObjectDetectionDlg();
public:
	/**********************************************************************************************
	Function: SetParam
	Description: 设置对话框界面参数。
	Input:
	ROI                 感兴趣的区域，除：点、线、MASK以外的所有类型ROI
	modelPath           模型路径
	modelInfoPath       模型相关的其他类别信息的文件路径
	minScore            分类的最低阈值，范围[0,100]

	Return: 成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long SetParam(SciROI& ROI, SciVar &modelPath, SciVar &modelInfoPath, int minScore);
	/**********************************************************************************************
	Function: GetParam
	Description: 获取对话框界面参数。
	Output:
	ROI                 感兴趣的区域，除：点、线、MASK以外的所有类型ROI
	modelPath           模型路径
	modelInfoPath       模型相关的其他类别信息的文件路径
	minScore            分类的最低阈值，范围[0,100]

	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetParam(SciROI* ROI, SciVar *modelPath, SciVar* modelInfoPath, int *minScore);
	/**********************************************************************************************
	Function: ShowDialog
	Description: 显示对话框界面。
	Input:
	srcImage	 		 输入的源图像
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long ShowDialog(SciImage &srcImage);
	/**********************************************************************************************
	Function: Execute
	Description: 对输入的图像进行目标检测
	Input:
	srcImage		     输入的源图像
	Output:
	resultName        	 目标名称
	resultScore       	 目标分数
	resultCenter	  	 目标外接矩形中心点      
	resultAngle       	 目标角度
	resultWidth       	 目标外接矩形宽
	resultHeight      	 目标外接矩形高

	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long Execute(SciImage &srcImage, SciVarArray* resultName, SciVarArray *resultScore,SciPointArray* resultCenter, SciVarArray* resultAngle, SciVarArray* resultWidth, SciVarArray* resultHeight );

public:
	void* pVar;
};

class SCI_DLL_EXPORTS SciAlbertObjectDetection
{
public:
	SciAlbertObjectDetection();
	~SciAlbertObjectDetection();

public:
	/**********************************************************************************************
	Function: LoadModel
	Description: 加载模型，初始化环境
	Input:
	modelPath	        模型文件全路径
	modelInfoPath       模型配置信息全路径
	Output:
	allClassNameArray   当前项目训练时的所有类别名
	redColorArray       当前项目训练时的类别对应的颜色，红色分量，长度等于类别名总数
	greenColorArray     当前项目训练时的类别对应的颜色，绿色分量，长度等于类别名总数
	blueColorArray      当前项目训练时的类别对应的颜色，蓝色分量，长度等于类别名总数
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long LoadModel(SciVar &modelPath, SciVar &modelInfoPath,
		SciVarArray *allClassNameArray, SciVarArray *redColorArray, SciVarArray *greenColorArray, SciVarArray *blueColorArray);
	/**********************************************************************************************
	Function: ObjectDetection
	Description: 对输入图像进行目标定位和分类
	Input:
	srcImage		    输入的源图像
	ROI                 感兴趣的区域，除：点、线、MASK以外的所有类型ROI
	minScore            分类的最低阈值，范围[0,100]
	Output:
	resultName        	目标名称
	resultScore       	目标分数
	resultCenter	  	目标外接矩形中心点      
	resultAngle       	目标角度
	resultWidth      	目标外接矩形宽
	resultHeight     	目标外接矩形高
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long ExecuteObjectDetection(SciImage &srcImage, SciROI &ROI, int minScore,
		SciVarArray* resultName, SciVarArray *resultScore, SciPointArray* resultCenter, SciVarArray* resultAngle, SciVarArray* resultWidth, SciVarArray* resultHeight);
public:
	void* pVar;

};

class SCI_DLL_EXPORTS SciAlbertOCRDlg
{
public:
	SciAlbertOCRDlg();
	~SciAlbertOCRDlg();
public:
	/**********************************************************************************************
	Function: SetParam
	Description: 设置对话框界面参数。
	Input:
	ROI                 感兴趣的区域，除：点、线、MASK以外的所有类型ROI
	modelPath           模型路径
	modelInfoPath       模型相关的其他类别信息的文件路径
	minScore            分类的最低阈值，范围[0,100]

	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long SetParam(SciROI& ROI, SciVar &modelPath, SciVar &modelInfoPath, int minScore);
	/**********************************************************************************************
	Function: GetParam
	Description: 获取对话框界面参数。
	Output:
	ROI                 感兴趣的区域，除：点、线、MASK以外的所有类型ROI
	modelPath           模型路径
	modelInfoPath       模型相关的其他类别信息的文件路径
	minScore            分类的最低阈值，范围[0,100]

	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long GetParam(SciROI* ROI, SciVar *modelPath, SciVar* modelInfoPath, int *minScore);
	/**********************************************************************************************
	Function: ShowDialog
	Description: 显示对话框界面。
	Input:
	srcImage	 		输入的源图像
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long ShowDialog(SciImage &srcImage);
	/**********************************************************************************************
	Function: Execute
	Description: 对输入的图像进行目标检测
	Input:
	srcImage		    输入的源图像
	Output:
	resultName        	目标名称
	resultScore       	目标分数
	resultCenter	  	目标外接矩形中心点      
	resultAngle       	目标角度
	resultWidth       	目标外接矩形宽
	resultHeight      	目标外接矩形高
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long Execute(SciImage &srcImage, SciVarArray* resultName, SciVarArray *resultScore, SciPointArray* resultCenter, SciVarArray* resultAngle, SciVarArray* resultWidth, SciVarArray* resultHeight);

public:
	void* pVar;
};

class SCI_DLL_EXPORTS SciAlbertOCR
{
public:
	SciAlbertOCR();
	~SciAlbertOCR();

public:
	/**********************************************************************************************
	Function: LoadModel
	Description: 加载模型，初始化环境
	Input:
	modelPath	         模型文件全路径
	modelInfoPath        模型配置信息全路径
	Output:
	allClassNameArray    当前项目训练时的所有类别名
	redColorArray        当前项目训练时的类别对应的颜色，红色分量，长度等于类别名总数
	greenColorArray      当前项目训练时的类别对应的颜色，绿色分量，长度等于类别名总数
	blueColorArray       当前项目训练时的类别对应的颜色，蓝色分量，长度等于类别名总数
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long LoadModel(SciVar &modelPath, SciVar &modelInfoPath,
		SciVarArray *allClassNameArray, SciVarArray *redColorArray, SciVarArray *greenColorArray, SciVarArray *blueColorArray);
	/**********************************************************************************************
	Function: OCR
	Description: 对输入图像进行目标定位和分类
	Input:
	srcImage		     输入的源图像
	ROI					 感兴趣区域，除：点、线、MASK以外的所有类型ROI
	minScore			 分类的最低阈值，范围[0,100]
	Output:
	resultName        	 目标名称
	resultScore       	 目标分数
	resultCenter	  	 目标外接矩形中心点      
	resultAngle       	 目标角度
	resultWidth       	 目标外接矩形宽
	resultHeight      	 目标外接矩形高
	
	Return:成功返回0，其他返回参见错误码。
	***********************************************************************************************/
	long ExecuteOCR(SciImage &srcImage, SciROI &ROI, int minScore,
		SciVarArray* resultName, SciVarArray *resultScore, SciPointArray* resultCenter, SciVarArray* resultAngle, SciVarArray* resultWidth, SciVarArray* resultHeight);
public:
	void* pVar;

};
}