// SciDataStorage.h : main header file for the SciDataStorage DLL
//

#pragma once
#include "SciData.h"
using namespace std;

#include<sstream>
#include <iostream>  
using namespace std;



#ifdef __linux__
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#elif _WIN32
#define SCI_DLL_EXPORTS __declspec(dllexport)
#elif _WIN64
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif



#define  SCI_ERR_ROI_TYPE                          			11000002         	 //Wrong type of ROI. 
#define  SCI_ERR_OVERLAY_TYPE                			    11000022          	 //Wrong type of Overlay. 表示输入的Overlay类型错误，不支持当前类型
#define  SCI_ERR_VAR_TYPE                			        11000023          	 //Wrong type of var. 表示输入的Var类型错误，不支持当前类型
//SciDataStorage
#define  SCI_ERR_NOT_FINDDATA      			       			11405001		    	 //No data found, data lost
#define  SCI_ERR_FILEPATH             			   			11405002		    	 //The input path cannot be empty  
#define  SCI_ERR_SECTIONNAME             		   			11405003		    	 //The input name cannot contain spaces and cannot be empty 
#define  SCI_ERR_OVERLAY_IMAGESIZE_TOOBIG                   11405004

namespace SCIMV
{

	class SCI_DLL_EXPORTS SciXMLStorage  
	{
	public:
		SciXMLStorage();
		~SciXMLStorage();

		/**********************************************************************************************
		Function: LoadFile
		Description: 通过输入的路径FilePath，加载对应的XML文件
		Input: 
		     filePath	XML文件路径
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long LoadFile(SciVar filePath);
		/**********************************************************************************************
		Function: SaveFile
		Description: 根据输入的路径FilePath，保存XML文件至相应的位置。
		Input: 
		     filePath	XML文件路径
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SaveFile(SciVar filePath);

		/**********************************************************************************************
		Function: AddROI
		Description: 添加Roi。
		Input: 
		     ROI	         待添加的Roi
			 sectionName     待添加Roi的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型数据时，输入的参数sectionName要保证唯一性，否则保存的数据会被覆盖。
		**********************************************************************************************/
		long AddROI(SciROI &ROI,SciVar sectionName);
		/**********************************************************************************************
		Function: SelectROI
		Description: 查找Roi。
		Input: 
			 sectionName     被查找Roi的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      ROI	         被查找的Roi
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectROI(SciROI *ROI, SciVar sectionName);
		/**********************************************************************************************
		Function: AddROIArray
		Description: 添加RoiArray。
		Input: 
		     ROIArray	     待添加的RoiArray
			 sectionName     待添加RoiArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型数据时，输入的参数sectionName要保证唯一性，否则保存的数据会被覆盖。
		**********************************************************************************************/
		long AddROIArray(SciROIArray &ROIArray, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectROIArray
		Description: 查找RoiArray。
		Input: 
			 sectionName     被查找RoiArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      ROIArray	         被查找的RoiArray
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectROIArray(SciROIArray *ROIArray, SciVar sectionName);

		/**********************************************************************************************
		Function: AddOverlay
		Description: 添加Overlay。
		Input: 
		     overlay	         待添加的Overlay
			 sectionName     待添加Overlay的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型数据时，输入的参数sectionName要保证唯一性，否则保存的数据会被覆盖。
		**********************************************************************************************/
		long AddOverlay(SciOverlay &overlay, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectOverlay
		Description: 查找Overlay。
		Input: 
			 sectionName     被查找Overlay的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      overlay	         被查找的Overlay
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectOverlay(SciOverlay *overlay, SciVar sectionName);
		/**********************************************************************************************
		Function: AddOverlayPath
		Description: 添加OverlayPath。
		Input: 
		     overlayPath	         待添加的OverlayPath
			 sectionName     待添加OverlayPath的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型数据时，输入的参数sectionName要保证唯一性，否则保存的数据会被覆盖。
		**********************************************************************************************/
		long AddOverlayPath(SciOverlayPath &overlayPath, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectOverlayPath
		Description: 查找OverlayPath。
		Input: 
			 sectionName     被查找OverlayPath的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      overlayPath	         被查找的OverlayPath
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectOverlayPath(SciOverlayPath *overlayPath, SciVar sectionName);

		/**********************************************************************************************
		Function: AddVar
		Description: 添加Var。
		Input: 
		     var	         待添加的Var,只接受int型，double型，const char*型的SciVar。
			 sectionName     待添加Var的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型数据时，输入的参数sectionName要保证唯一性，否则保存的数据会被覆盖。
		**********************************************************************************************/
		long AddVar(SciVar &var, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectVar
		Description: 查找Var。
		Input: 
			 sectionName     被查找Var的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      var	         被查找的Var
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectVar(SciVar *var, SciVar sectionName);
		/**********************************************************************************************
		Function: AddVarArray
		Description: 添加VarArray。
		Input: 
		     varArray	         待添加的VarArray
			 sectionName     待添加VarArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型数据时，输入的参数sectionName要保证唯一性，否则保存的数据会被覆盖。
		**********************************************************************************************/
		long AddVarArray(SciVarArray &varArray, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectVarArray
		Description: 查找VarArray。
		Input: 
			 sectionName     被查找VarArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      varArray	         被查找的VarArray
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectVarArray(SciVarArray *varArray, SciVar sectionName);

		/**********************************************************************************************
		Function: AddPoint
		Description: 添加Point。
		Input: 
		     point	         待添加的Point
			 sectionName     待添加Point的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型数据时，输入的参数sectionName要保证唯一性，否则保存的数据会被覆盖。
		**********************************************************************************************/
		long AddPoint(SciPoint &point, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectPoint
		Description: 查找Point。
		Input: 
			 sectionName     被查找Point的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      point	         被查找的Point
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectPoint(SciPoint *point, SciVar sectionName);
		/**********************************************************************************************
		Function: AddPointArray
		Description: 添加PointArray。
		Input: 
		     pointArray	     待添加的PointArray
			 sectionName     待添加PointArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型数据时，输入的参数sectionName要保证唯一性，否则保存的数据会被覆盖。
		**********************************************************************************************/
		long AddPointArray(SciPointArray &pointArray, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectPointArray
		Description: 查找PointArray。
		Input: 
			 sectionName     被查找PointArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      pointArray	         被查找的PointArray
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectPointArray(SciPointArray *pointArray, SciVar sectionName);

		/**********************************************************************************************
		Function: AddContourArray
		Description: 添加ContourArray。
		Input: 
		     contourArray	     待添加的ContourArray
			 sectionName     待添加ContourArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型数据时，输入的参数sectionName要保证唯一性，否则保存的数据会被覆盖。
		**********************************************************************************************/
		long  AddContourArray(SciContourArray &contourArray, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectContourArray
		Description: 查找ContourArray。
		Input: 
			 sectionName     被查找ContourArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      contourArray	         被查找的ContourArray
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectContourArray(SciContourArray *contourArray, SciVar sectionName);

	private:
		void *pVar;

	};


	class SCI_DLL_EXPORTS SciINIStorage   
	{
	public:

		SciINIStorage();
		~SciINIStorage();

		/**********************************************************************************************
		Function: LoadFile
		Description: 通过输入的路径FilePath，加载对应的INI文件
		Input: 
		     filePath	INI文件路径
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long LoadFile(SciVar filePath);

		/**********************************************************************************************
		Function: AddROI
		Description: 添加Roi。
		Input: 
		     ROI	         待添加的Roi
			 sectionName     待添加Roi的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型或者多种类型的数据时，输入的参数sectionName要保证唯一性，
				否则保存的数据会被覆盖或者错乱，导致在使用对应select接口进行数据获取时会出现数据获取失败。
		**********************************************************************************************/
		long AddROI(SciROI &ROI, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectROI
		Description: 查找Roi。
		Input: 
			 sectionName     被查找Roi的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      ROI	         被查找的Roi
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectROI(SciROI *ROI, SciVar sectionName);
		/**********************************************************************************************
		Function: addRoiArray
		Description: 添加RoiArray。
		Input: 
		     RoiArray	     待添加的RoiArray
			 SectionName     待添加RoiArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型或者多种类型的数据时，输入的参数sectionName要保证唯一性，
				否则保存的数据会被覆盖或者错乱，导致在使用对应select接口进行数据获取时会出现数据获取失败。
		**********************************************************************************************/
		long AddROIArray(SciROIArray &ROIArray, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectROIArray
		Description: 查找RoiArray。
		Input: 
			 sectionName     被查找RoiArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      ROIArray	         被查找的RoiArray
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectROIArray(SciROIArray *ROIArray, SciVar sectionName);

		/**********************************************************************************************
		Function: addOverlay
		Description: 添加Overlay。
		Input: 
		     Overlay	         待添加的Overlay
			 SectionName     待添加Overlay的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		备注：不支持保存TextOverlay里的SciFont。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型或者多种类型的数据时，输入的参数sectionName要保证唯一性，
				否则保存的数据会被覆盖或者错乱，导致在使用对应select接口进行数据获取时会出现数据获取失败。
		**********************************************************************************************/
		long AddOverlay(SciOverlay &overlay, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectOverlay
		Description: 查找Overlay。
		Input: 
			 sectionName     被查找Overlay的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      overlay	         被查找的Overlay
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectOverlay(SciOverlay *overlay, SciVar sectionName);
		/**********************************************************************************************
		Function: AddOverlayPath
		Description: 添加OverlayPath。
		Input: 
		     overlayPath	         待添加的OverlayPath
			 sectionName     待添加OverlayPath的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型或者多种类型的数据时，输入的参数sectionName要保证唯一性，
				否则保存的数据会被覆盖或者错乱，导致在使用对应select接口进行数据获取时会出现数据获取失败。
		**********************************************************************************************/
		long  AddOverlayPath(SciOverlayPath &overlayPath, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectOverlayPath
		Description: 查找OverlayPath。
		Input: 
			 sectionName     被查找OverlayPath的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      overlayPath	         被查找的OverlayPath
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectOverlayPath(SciOverlayPath *overlayPath, SciVar sectionName);

		/**********************************************************************************************
		Function: AddVar
		Description: 添加Var。
		Input: 
		     var	         待添加的Var
			 sectionName     待添加Var的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型或者多种类型的数据时，输入的参数sectionName要保证唯一性，
				否则保存的数据会被覆盖或者错乱，导致在使用对应select接口进行数据获取时会出现数据获取失败。
		**********************************************************************************************/
		long AddVar(SciVar &var, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectVar
		Description: 查找Var。
		Input: 
			 sectionName     被查找Var的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      var	         被查找的Var
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectVar(SciVar *var, SciVar sectionName);
		/**********************************************************************************************
		Function: AddVarArray
		Description: 添加VarArray。
		Input: 
		     varArray	         待添加的VarArray
			 sectionName     待添加VarArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型或者多种类型的数据时，输入的参数sectionName要保证唯一性，
				否则保存的数据会被覆盖或者错乱，导致在使用对应select接口进行数据获取时会出现数据获取失败。
		**********************************************************************************************/
		long  AddVarArray(SciVarArray &varArray, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectVarArray
		Description: 查找VarArray。
		Input: 
			 sectionName     被查找VarArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      varArray	         被查找的VarArray
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectVarArray(SciVarArray *varArray, SciVar sectionName);

		/**********************************************************************************************
		Function: AddPoint
		Description: 添加Point。
		Input: 
		     point	         待添加的Point
			 sectionName     待添加Point的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型或者多种类型的数据时，输入的参数sectionName要保证唯一性，
				否则保存的数据会被覆盖或者错乱，导致在使用对应select接口进行数据获取时会出现数据获取失败。
		**********************************************************************************************/
		long AddPoint(SciPoint &point, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectPoint
		Description: 查找Point。
		Input: 
			 sectionName     被查找Point的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      point	         被查找的Point
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectPoint(SciPoint *point, SciVar sectionName);
		/**********************************************************************************************
		Function: AddPointArray
		Description: 添加PointArray。
		Input: 
		     pointArray	     待添加的PointArray
			 sectionName     待添加PointArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型或者多种类型的数据时，输入的参数sectionName要保证唯一性，
			否则保存的数据会被覆盖或者错乱，导致在使用对应select接口进行数据获取时会出现数据获取失败。
		**********************************************************************************************/
		long  AddPointArray(SciPointArray &pointArray, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectPointArray
		Description: 查找PointArray。
		Input: 
			 sectionName     被查找PointArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      pointArray	         被查找的PointArray
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectPointArray(SciPointArray *pointArray, SciVar sectionName);

		/**********************************************************************************************
		Function: AddContourArray
		Description: 添加ContourArray。
		Input: 
		     contourArray	     待添加的ContourArray
			 sectionName     待添加ContourArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中要想同时添加存储多个同类型或者多种类型的数据时，输入的参数sectionName要保证唯一性，
				否则保存的数据会被覆盖或者错乱，导致在使用对应select接口进行数据获取时会出现数据获取失败。
		**********************************************************************************************/
		long AddContourArray(SciContourArray &contourArray, SciVar sectionName);
		/**********************************************************************************************
		Function: SelectContourArray
		Description: 查找ContourArray。
		Input: 
			 sectionName     被查找ContourArray的名字，只允许输入字母、数字和下划线（_），输入其他符号则返回错误码。
	    Output:
		      contourArray	         被查找的ContourArray
		Return: 成功返回0，其他返回值见错误码。
		Other:在一个文件中进行数据查找时输入的sectionName要保证唯一性且要与相应的add接口中的sectionName保持一致。
		**********************************************************************************************/
		long SelectContourArray(SciContourArray *contourArray, SciVar sectionName);

		//long addMat(SciMat mat ,const char* SectionName);
		//long selectMat(SciMat *mat ,const char* SectionName);         //后续支持

	private:
		void *pVar;

	};
}
