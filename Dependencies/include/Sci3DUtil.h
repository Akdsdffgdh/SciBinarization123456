#pragma once
#include "Sci3DData.h"

#include <cmath>
#include <math.h>
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <Eigen/Dense>
#include <Eigen/SVD>
#include <cassert>

//#include "tinyply.h"

/**********************************************************************************************************
说明：这个头文件包含了SCI3DVISION开发包各种实用工具Util is short for Utillity
***********************************************************************************************************
Copyright (C) 2018 - 2021. Wei Pan
All rights reserved.
Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.
3. The names of its contributors may not be used to endorse or promote
products derived from this software without specific prior written
permission.
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR
CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
***********************************************************************************************************
当前版本：2021-04-07
**********************************************************************************************************/
//#ifndef SCIDATATYPE
//enum SciDataType
//{
//	0 = 0,//8U
//	1,    //8S
//	2,  //16U
//	3,   //16S
//	4,     //32S
//	5,   //32F
//	6  //64F
//};
//#endif

#ifdef SCI_DLL_EXPORTS
#undef SCI_DLL_EXPORTS
#endif


#ifdef __linux__
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#elif _WIN32
#define SCI_DLL_EXPORTS __declspec(dllexport)
#elif _WIN64
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif



/**********************************************************************************************************
(Out-dated)
说明：这个头文件包含了SCI3DVISION开发包的内部工具包中的功能

e.g.
Sci3DUtil utility;
utility.Abs(pt);

-DegToRad RadToDeg  //角度弧度互换
-CheckinBox  //检测点是否在BOX roi内
-Invalidate  //将该点置为无效点：将该点x分量置为无穷大
-Inverse  //求该点以原点为中心的中心对称点(-x,-y,-z)
-Abs  //求点各分量的绝对值
-Minimum  //返回两个点所有分量的最大、小值
-Maximum
-DivideByScalar  //向量与标量除法运算
-ScalarTimesVector  //向量SciVector3d与标量乘法运算，运算符重载
-Distance    //求两点之间的距离，点到平面的距离
-SquaredDistance  //求两点之间的距离的平方（各分量的平方和）
-SchurProduct   //求两向量的schurProduct（x1*x2,y1*y2,z1*z2)
-MidPoint   //求两点的中点
-Area   //求三点围成的面积
-Angle3Points  //求三点组成的两个向量pt1 <- pt2 -> pt3之间围成的角度[0, PI]
-Angle2Vectors  // 求两个向量之间围成的角度
-NormalVector  // 求三点组成的平面的法向量-

//点云相关（SciPointCloud）
-NumOfPoints   //求点云的点的数目
-HasNormals   // 判断点云是否存储了法向量/颜色数据
-HasColors
-BoundingBox  // MBB: 最简单的最小包围盒算法, 直接计算给定点云的最小最大值，生成包围盒

//矩阵相关（Matrix3&4）
-Equals operator==  //判断是否相等
-applyTransformation  //对点云所有点 执行刚体变换
-transformNormals   //对法向进行旋转平移操作
-Determinant        //求矩阵行列式

//深度图相关
-LengthToRowCol
-RowColToLength    //深度图存储数组数据位置与图像行列位置的转换
-ImagePoint   //深度图中某位置的点（col,row,value）即点的图像坐标系坐标
-Slope   // 深度图中某位置的梯度值：梯度值定义为delta-z/delta-x (or delta-y)，
-Transpose //深度图的转置
-CalcMeanValue //深度图的所有值的均值
-IsValidQuad  //深度图某一位置（左下）与周边三个点（上，右，右上）是否构成有效的块Quad
-NumValidQuads  //求深度图中有效块的数量
-Centroid    //深度图的质心点（世界坐标系）
-FlipRows    //深度图从上到下翻转
-FlipColumns  //深度图从左到右翻转
-BoundingBox  //深度图转换到世界坐标后的包围盒
-GetLocalNormals  //深度图求每一个点的局部法向（非世界坐标系），通过邻域像素点一起组成的块求得，不需要相机位姿矩阵
-GetWorldNormals  //深度图求每一个点的世界坐标系法向，需要相机位姿矩阵


-//其它数据类型
-setPosition  //给Sci3DPlane指定空间位置
-PlanePointDistance  //点到Sci3DPlane的距离

当前版本：2019-07-19
**********************************************************************************************************/

using Eigen::MatrixXd;
using Eigen::Matrix3d;
using Eigen::Matrix4d;
using Eigen::Vector3d;
using Eigen::VectorXd;
using namespace std;
//
namespace SCIMV
{


	SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, SciVector3d&);
	SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const SciVector3d&);
	SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, SciMatrix4&);
	SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const SciMatrix4&);
	SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, SciMatrix3&);
	SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const SciMatrix3&);

	SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, Sci3DBox&);
	SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const Sci3DBox&);
	SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, Sci3DLine&);
	SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const Sci3DLine&);
	//SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, Sci3DLineSegment&);
	//SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const Sci3DLineSegment&);
	SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, Sci3DCircle&);
	SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const Sci3DCircle&);
	SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, Sci3DSphere&);
	SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const Sci3DSphere&);
	SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, Sci3DCylinder&);
	SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const Sci3DCylinder&);
	//std::wostream& operator << (std::wostream& stream, const Sci3DCone&);
	//std::wistream& operator >> (std::wistream& stream, Sci3DCone&);
	SCI_DLL_EXPORTS  std::wistream& operator >> (std::wistream& stream, Sci3DPlane&);
	SCI_DLL_EXPORTS  std::wostream& operator << (std::wostream& stream, const Sci3DPlane&);


	SCI_DLL_EXPORTS bool  isValid(const SciVector3d& p);
	SCI_DLL_EXPORTS bool  isValid(const Sci3DBox &box);
	SCI_DLL_EXPORTS bool  isValid(const Sci3DCircle& circle);
	SCI_DLL_EXPORTS bool  isValid(const Sci3DCylinder& cylinder);
	SCI_DLL_EXPORTS bool  isValid(const Sci3DLine& line);
	//SCI_DLL_EXPORTS bool  isValid(const Sci3DLineSegment& lineSegment);
	SCI_DLL_EXPORTS bool  isValid(const Sci3DPlane& plane);
	SCI_DLL_EXPORTS bool  isValid(const Sci3DSphere& sphere);




#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif
#define DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

#ifndef SCIPreDefinition

#define SCIPreDefinition
	const SciVector3d Zero(0, 0, 0);
	const SciVector3d XUnit(1, 0, 0);
	const SciVector3d YUnit(0, 1, 0);
	const SciVector3d ZUnit(0, 0, 1);
	const SciVector3d SCI3DInfinity(SCI_3D_INFINITY, SCI_3D_INFINITY, SCI_3D_INFINITY);

	const  SciMatrix3 Mat3Zero(
		0, 0, 0,
		0, 0, 0,
		0, 0, 0);

	const SciMatrix3 Mat3Identity(
		1, 0, 0,
		0, 1, 0,
		0, 0, 1);

	const  SciMatrix4 Mat4Zero(
		0, 0, 0, 0,
		0, 0, 0, 0,
		0, 0, 0, 0,
		0, 0, 0, 0);

	const SciMatrix4 Mat4Identity(
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0,
		0, 0, 0, 1);



	const double RAD_TO_DEG(180.0 / SCI_PI);
	const double DEG_TO_RAD(SCI_PI / 180.0);


#define SCI_3D_INFINITY 3.402823466e+38F
#define ISVALIDMAX 1e+37
#define SCI_PI 3.14159265358979323846

#define SCI_MAX(a,b) (((a) > (b)) ? (a) : (b))
#define SCI_MIN(a,b) (((a) < (b)) ? (a) : (b))

#define SCI_MAX3(a,b,c) (((a) > (b)) ? (((a) > (c)) ? (a) : (c)) : (((c) > (b)) ? (c) : (b)))
#define SCI_MIN3(a,b,c) (((a) < (b)) ? (((a) < (c)) ? (a) : (c)) : (((c) < (b)) ? (c) : (b)))
#define SCI_MID3(a,b,c) (((a) > (b)) ? (((a) > (c)) ? (a) : (c)) : (((c) > (b)) ? (b) : (c)))
#endif // !1

#if defined _WIN32 && defined _MSC_VER
#  define SCI_INLINE __forceinline
#else
#  define SCI_INLINE inline
#endif

	//SciColor Transparent(0, 0, 0, 0);
	//
	//////https://stackoverflow.com/questions/2328339/how-to-generate-n-different-colors-for-any-natural-number-n
	//	int indexcolors[128] = {
	//		0xEEEEEE, 0xFFFF00, 0x1CE6FF, 0xFF34FF, 0xFF4A46, 0x008941, 0x006FA6, 0xA30059,
	//		0xFFDBE5, 0x7A4900, 0x0000A6, 0x63FFAC, 0xB79762, 0x004D43, 0x8FB0FF, 0x997D87,
	//		0x5A0007, 0x809693, 0xFEFFE6, 0x1B4400, 0x4FC601, 0x3B5DFF, 0x4A3B53, 0xFF2F80,
	//		0x61615A, 0xBA0900, 0x6B7900, 0x00C2A0, 0xFFAA92, 0xFF90C9, 0xB903AA, 0xD16100,
	//		0xDDEFFF, 0x000035, 0x7B4F4B, 0xA1C299, 0x300018, 0x0AA6D8, 0x013349, 0x00846F,
	//		0x372101, 0xFFB500, 0xC2FFED, 0xA079BF, 0xCC0744, 0xC0B9B2, 0xC2FF99, 0x001E09,
	//		0x00489C, 0x6F0062, 0x0CBD66, 0xEEC3FF, 0x456D75, 0xB77B68, 0x7A87A1, 0x788D66,
	//		0x885578, 0xFAD09F, 0xFF8A9A, 0xD157A0, 0xBEC459, 0x456648, 0x0086ED, 0x886F4C,
	//
	//		0x34362D, 0xB4A8BD, 0x00A6AA, 0x452C2C, 0x636375, 0xA3C8C9, 0xFF913F, 0x938A81,
	//		0x575329, 0x00FECF, 0xB05B6F, 0x8CD0FF, 0x3B9700, 0x04F757, 0xC8A1A1, 0x1E6E00,
	//		0x7900D7, 0xA77500, 0x6367A9, 0xA05837, 0x6B002C, 0x772600, 0xD790FF, 0x9B9700,
	//		0x549E79, 0xFFF69F, 0x201625, 0x72418F, 0xBC23FF, 0x99ADC0, 0x3A2465, 0x922329,
	//		0x5B4534, 0xFDE8DC, 0x404E55, 0x0089A3, 0xCB7E98, 0xA4E804, 0x324E72, 0x6A3A4C,
	//		0x83AB58, 0x001C1E, 0xD1F7CE, 0x004B28, 0xC8D0F6, 0xA3A489, 0x806C66, 0x222800,
	//		0xBF5650, 0xE83000, 0x66796D, 0xDA007C, 0xFF1A59, 0x8ADBB4, 0x1E0200, 0x5B4E51,
	//		0xC895C5, 0x320033, 0xFF6832, 0x66E1D3, 0xCFCDAC, 0xD0AC94, 0x7ED379, 0x012C58
	//	};


	inline bool operator == (SciColor c1, SciColor c2)
	{
		return c1.alpha == c2.alpha &&c1.red == c2.red &&c1.green == c2.green&&c1.blue == c2.blue;
	}

	inline bool operator != (SciColor c1, SciColor c2)
	{
		return !(c1 == c2);
	}

	inline SciColor operator + (SciColor c1, SciColor c2)
	{
		SciColor res;
		res.alpha = (c1.alpha + c2.alpha) / 2;
		res.red = (c1.red + c2.red) / 2;
		res.green = (c1.green + c2.green) / 2;
		res.blue = (c1.blue + c2.blue) / 2;
		return res;
	}
	/*

		void setIdenttity(SciMatrix4 &m)
		{

		for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
		if (i == j)
		m.Replace(i, j, 1.0);
		else
		m.Replace(i, j, 0.0);

		}

		void setColumn(SciMatrix4 &m, int idx, const float col[4])
		{
		m.Replace(idx, 0, col[0]);
		m.Replace(idx, 1, col[1]);
		m.Replace(idx, 2, col[2]);
		m.Replace(idx, 3, col[3]);
		}
		*/


	/// The colormap maps values to colors. Every value in the map corresponds to a color.
	/// The colormap can get interpolated colors for values that are in the value range.
	/// Use the static methods to create colormaps, or create your own colormaps using \ref set().
	/// 
	///     SciColormap colormap = SciColormap::Rainbow(1.0);
	///     SciColor green = colormap.color(0.0);
	///


	class SCI_DLL_EXPORTS RangeImagePtr
	{
	public:
		RangeImagePtr(const SciRangeImage &img);
		~RangeImagePtr();

		void* GetValuePointer(int row, int col);
		void* GetValuePointer(int index);
		double GetValue(int index);
		double GetValue(int row, int col);
		void ReplaceValue(int row, int col, double val);
		void ReplaceValue(int index, double val);
		bool isValid(int index);
		bool isValid(int row, int col);
		void inValidate(int index);
		void inValidate(int row, int col);

	private:
		unsigned char *start;
		unsigned char *pointer;
		int type;
		int element_size;
		int imgW;
	};


	class SCI_DLL_EXPORTS SciColormap
	{
	public:

		/// create a colormap with 5 colors (red, yellow, green, lightBlue, blue) for the given value range.
		/// if minValue is not set, it will be set to -maxValue.
		/// the max value corresponds to red, the min value corresponds to blue and green will in the middle.
		SciColormap Rainbow(double maxValue, double minValue = SCI_3D_INFINITY);

		/// create a rainbow colormap (see \ref Rainbow) that is extended on both ends until infinity (+/-).
		/// a value smaller than the given minValue will be blue, a value larger than the given maxValue will be red.
		/// if minValue is not set, it will be set to -maxValue.
		SciColormap RainbowToInfinity(double maxValue, double minValue = SCI_3D_INFINITY);

		/// create a colormap with 3 colors (red, green, blue) for the given value range.
		/// if minValue is not set, it will be set to -maxValue.
		/// the max value corresponds to red, the min value corresponds to blue and green will in the middle.
		SciColormap Rgb(double maxValue, double minValue = SCI_3D_INFINITY);

		/// create a colormap with 3 given colors for the given value range.
		SciColormap ThreeColors(double maxValue, double minValue, SciColor& maxColor, SciColor& midColor, SciColor& minColor);

		SciColormap();
		SciColormap(const SciColormap&);

		int size() const; ///< returns the number of values and colors

		const double* values() const;
		const unsigned char* colors() const;

		void set(const double* values, SciColor* colors, int size); ///< use this method to create your own colormaps

		bool contains(double value) const; ///< check if the given value is between minValue() and maxValue().

		/// returns an color that is interpolated according to its location in the values and colors.
		/// if the given value is outside the range, SciColor::Black is returned.
		SciColor color(double value) const;

		//unsigned char colorLUTR(double value) const;
		//unsigned char colorLUTG(double value) const;
		//unsigned char colorLUTB(double value) const;

		double minValue() const; ///< returns the minimum value that limits the value range
		double maxValue() const; ///< returns the maximum value that limits the value range
		double min;
		double max;

	private:
		Sci3DDoubleArray m_values;
		SciColorArray m_colors;
	};

	/******************************************************************************************************************
	Function: input/output stream
	Description: 方便数据输入输出
	用法示例：
	SciVector3d v(1, 2, 3);
	wcout << v << endl;
	******************************************************************************************************************/

	class SCI_DLL_EXPORTS Sci3DUtil
	{
	public:
		//void *pVar;

	public:
		Sci3DUtil();
		~Sci3DUtil();

		//class SciTriangleMesh;




		class Perlin
		{
		public:

			/// 3D Perlin noise
			/// return a value in the -1..1 range with period 255
			static double Noise(double x, double y, double z)
			{
				int X = (int)floor(x) & 255,                  // FIND UNIT CUBE THAT
					Y = (int)floor(y) & 255,                  // CONTAINS POINT.
					Z = (int)floor(z) & 255;
				x -= floor(x);                                // FIND RELATIVE X,Y,Z
				y -= floor(y);                                // OF POINT IN CUBE.
				z -= floor(z);
				double u = fade(x),                                // COMPUTE FADE CURVES
					v = fade(y),                                // FOR EACH OF X,Y,Z.
					w = fade(z);
				int A = P(X) + Y, AA = P(A) + Z, AB = P(A + 1) + Z,      // HASH COORDINATES OF
					B = P(X + 1) + Y, BA = P(B) + Z, BB = P(B + 1) + Z;      // THE 8 CUBE CORNERS,

				return lerp(w, lerp(v, lerp(u, grad(P(AA), x, y, z),  // AND ADD
					grad(P(BA), x - 1, y, z)), // BLENDED
					lerp(u, grad(P(AB), x, y - 1, z),  // RESULTS
					grad(P(BB), x - 1, y - 1, z))),// FROM  8
					lerp(v, lerp(u, grad(P(AA + 1), x, y, z - 1),  // CORNERS
					grad(P(BA + 1), x - 1, y, z - 1)), // OF CUBE
					lerp(u, grad(P(AB + 1), x, y - 1, z - 1),
					grad(P(BB + 1), x - 1, y - 1, z - 1))));
			}
			static double fade(double t) { return t * t * t * (t * (t * 6 - 15) + 10); }
			static double lerp(double t, double a, double b) { return a + t * (b - a); }
			static double grad(int hash, double x, double y, double z) {
				int h = hash & 15;                      // CONVERT LO 4 BITS OF HASH CODE
				double u = h < 8 ? x : y,                 // INTO 12 GRADIENT DIRECTIONS.
					v = h < 4 ? y : h == 12 || h == 14 ? x : z;
				return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
			}
			static int P(int i)
			{
				static int p[512] = { 151, 160, 137, 91, 90, 15,
					131, 13, 201, 95, 96, 53, 194, 233, 7, 225, 140, 36, 103, 30, 69, 142, 8, 99, 37, 240, 21, 10, 23,
					190, 6, 148, 247, 120, 234, 75, 0, 26, 197, 62, 94, 252, 219, 203, 117, 35, 11, 32, 57, 177, 33,
					88, 237, 149, 56, 87, 174, 20, 125, 136, 171, 168, 68, 175, 74, 165, 71, 134, 139, 48, 27, 166,
					77, 146, 158, 231, 83, 111, 229, 122, 60, 211, 133, 230, 220, 105, 92, 41, 55, 46, 245, 40, 244,
					102, 143, 54, 65, 25, 63, 161, 1, 216, 80, 73, 209, 76, 132, 187, 208, 89, 18, 169, 200, 196,
					135, 130, 116, 188, 159, 86, 164, 100, 109, 198, 173, 186, 3, 64, 52, 217, 226, 250, 124, 123,
					5, 202, 38, 147, 118, 126, 255, 82, 85, 212, 207, 206, 59, 227, 47, 16, 58, 17, 182, 189, 28, 42,
					223, 183, 170, 213, 119, 248, 152, 2, 44, 154, 163, 70, 221, 153, 101, 155, 167, 43, 172, 9,
					129, 22, 39, 253, 19, 98, 108, 110, 79, 113, 224, 232, 178, 185, 112, 104, 218, 246, 97, 228,
					251, 34, 242, 193, 238, 210, 144, 12, 191, 179, 162, 241, 81, 51, 145, 235, 249, 14, 239, 107,
					49, 192, 214, 31, 181, 199, 106, 157, 184, 84, 204, 176, 115, 121, 50, 45, 127, 4, 150, 254,
					138, 236, 205, 93, 222, 114, 67, 29, 24, 72, 243, 141, 128, 195, 78, 66, 215, 61, 156, 180,
					151, 160, 137, 91, 90, 15,
					131, 13, 201, 95, 96, 53, 194, 233, 7, 225, 140, 36, 103, 30, 69, 142, 8, 99, 37, 240, 21, 10, 23,
					190, 6, 148, 247, 120, 234, 75, 0, 26, 197, 62, 94, 252, 219, 203, 117, 35, 11, 32, 57, 177, 33,
					88, 237, 149, 56, 87, 174, 20, 125, 136, 171, 168, 68, 175, 74, 165, 71, 134, 139, 48, 27, 166,
					77, 146, 158, 231, 83, 111, 229, 122, 60, 211, 133, 230, 220, 105, 92, 41, 55, 46, 245, 40, 244,
					102, 143, 54, 65, 25, 63, 161, 1, 216, 80, 73, 209, 76, 132, 187, 208, 89, 18, 169, 200, 196,
					135, 130, 116, 188, 159, 86, 164, 100, 109, 198, 173, 186, 3, 64, 52, 217, 226, 250, 124, 123,
					5, 202, 38, 147, 118, 126, 255, 82, 85, 212, 207, 206, 59, 227, 47, 16, 58, 17, 182, 189, 28, 42,
					223, 183, 170, 213, 119, 248, 152, 2, 44, 154, 163, 70, 221, 153, 101, 155, 167, 43, 172, 9,
					129, 22, 39, 253, 19, 98, 108, 110, 79, 113, 224, 232, 178, 185, 112, 104, 218, 246, 97, 228,
					251, 34, 242, 193, 238, 210, 144, 12, 191, 179, 162, 241, 81, 51, 145, 235, 249, 14, 239, 107,
					49, 192, 214, 31, 181, 199, 106, 157, 184, 84, 204, 176, 115, 121, 50, 45, 127, 4, 150, 254,
					138, 236, 205, 93, 222, 114, 67, 29, 24, 72, 243, 141, 128, 195, 78, 66, 215, 61, 156, 180
				};
				return p[i];
			}
		};

		template<class T>
		bool FileSave(const wchar_t* filename, const T& t)
		{
			std::wofstream file(filename);
			if (!file.good())
				return false;
			file << t;
			return true;
		}

		template<class T>
		bool FileLoad(const wchar_t* filename, T& t)
		{
			std::wifstream file(filename);
			if (!file.good())
				return false;
			file >> t;
			return true;
		}



		static std::wstring toUnicode(const char* text)
		{
			size_t length = strlen(text);
			std::wstring unicode;
			unicode.resize(length);
			std::mbstowcs(&unicode[0], text, length);
			return unicode;
		}

		////IO

		Vector3d ToEigen(const SciVector3d& v)
		{
			return Vector3d(v.x, v.y, v.z);
		}

		SciVector3d FromEigen(const Vector3d& v)
		{
			return SciVector3d(v.x(), v.y(), v.z());
		}
		SciVector3d FromEigen(Vector3d& v)
		{
			return SciVector3d(v.x(), v.y(), v.z());
		}
		Matrix3d ToEigen(const SciMatrix3& m)
		{
			Matrix3d e;
			for (int row = 0; row < 3; row++)
				for (int col = 0; col < 3; col++)
					e(row, col) = m.Value(row, col);
			return e;
		}

		SciMatrix3 FromEigen(const Matrix3d& e)
		{
			SciMatrix3 m;
			for (int row = 0; row < 3; row++)
				for (int col = 0; col < 3; col++)
					m.Replace(row, col, e(row, col));
			return m;
		}

		Matrix4d ToEigen(const SciMatrix4& m)
		{
			Matrix4d e;
			for (int row = 0; row < 4; row++)
				for (int col = 0; col < 4; col++)
					e(row, col) = m.Value(row, col);
			return e;
		}

		SciMatrix4 FromEigen(const Matrix4d& e)
		{
			SciMatrix4 m;
			for (int row = 0; row < 4; row++)
				for (int col = 0; col < 4; col++)
					m.Replace(row, col, e(row, col));
			return m;
		}

		SciMatrix4 FromEigen(const Eigen::Matrix4f& e)
		{
			SciMatrix4 m;
			for (int row = 0; row < 4; row++)
				for (int col = 0; col < 4; col++)
					m.Replace(row, col, e(row, col));
			return m;
		}

		SciMatrix4 FromEigen(Eigen::Matrix<double, 4, 4>& e)
		{
			SciMatrix4 m;
			for (int row = 0; row < 4; row++)
				for (int col = 0; col < 4; col++)
					m.Replace(row, col, e(row, col));
			return m;
		}



		double   DegToRad(double deg);
		double   RadToDeg(double rad);


		/**********************************************************************************************************
		***********************************************************************************************************
		Section 2
		Math Algorithms for SciVector3d （point)
		有关点和向量(x,y,z)的数学计算函数
		***********************************************************************************************************
		**********************************************************************************************************/


		bool   CheckInBox(const SciVector3d& pt, double xStart, double yStart, double zStart,
			double xLength, double yLength, double zLength);

		/**********************************************************************************************************
		Function: Mathematics
		Description:        将该点（向量）置为无效点：将该点x分量置为无穷大
		Input:
		-pt				    需要处理的点
		Return:             无
		History:			PW20190615
		**********************************************************************************************************/
		void   Invalidate(SciVector3d& pt);


		/**********************************************************************************************************
		Function: Mathematics
		Description:        求该点（向量）以原点为中心的中心对称点(-x,-y,-z)
		Input:
		-pt				    需要处理的点
		Return:             反转结果
		History:			PW20190619
		**********************************************************************************************************/
		SciVector3d   Inverse(const SciVector3d& pt);


		/**********************************************************************************************************
		Function: Mathematics
		Description:        求点各分量的绝对值
		Input:
		-pt				    需要处理的点
		Return:             以该点各分量的绝对值作为分量的点
		History:			PW20190615
		**********************************************************************************************************/
		SciVector3d   Abs(const SciVector3d& pt);




		/**********************************************************************************************************
		Function: Mathematics
		Description:        返回两个向量所有分量的最小值
		Input:
		-lhs,rhs            需要计算的两个向量
		Return:             返回由所有最小值分量组成的向量
		History:			PW20190613
		**********************************************************************************************************/
		SciVector3d   Minimum(const SciVector3d& lhs, const SciVector3d& rhs);


		/**********************************************************************************************************
		Function: Mathematics
		Description:        返回两个向量所有分量的最大值
		Input:
		-lhs,rhs            需要计算的两个向量
		Return:             返回由所有最大值分量组成的向量
		History:			PW20190613
		**********************************************************************************************************/
		SciVector3d   Maximum(const SciVector3d& lhs, const  SciVector3d& rhs);



		/**********************************************************************************************************
		Function: Mathematics
		Description:        向量与标量除法运算
		Input:
		-vec				需要处理的向量
		-scalar             除数标量
		Return:             运算结果
		History:			PW20190615
		**********************************************************************************************************/
		SciVector3d   DivideByScalar(const SciVector3d& vec, double scalar);



		/**********************************************************************************************************
		Function: Mathematics
		Description:        向量与标量乘法运算
		Input:
		-vec				需要处理的向量
		-scalar             标量
		Return:             运算结果
		History:			PW20190624
		**********************************************************************************************************/
		SciVector3d   ScalarTimesVector(const SciVector3d& vec, double scalar);


		/**********************************************************************************************************
		Function: Mathematics
		Description:        求两点之间的距离（向量相减后的模)
		Input:
		-pt1                第一个点（向量）
		-pt2				第二个点（向量）
		Return:             返回两点之间的距离
		History:			PW20190614
		**********************************************************************************************************/
		double   Distance(const SciVector3d& pt1, const SciVector3d& pt2);

		double Distance(const SciVector3d& pt1, const Sci3DPlane& pl1);


		/**********************************************************************************************************
		Function: Mathematics
		Description:        求两点之间的距离的平方（各分量的平方和）
		Input:
		-pt1                第一个点（向量）
		-pt2				第二个点（向量）
		Return:             返回两点之间的距离的平方
		History:			PW20190614
		**********************************************************************************************************/
		double   SquaredDistance(const SciVector3d& pt1, const SciVector3d& pt2);


		/**********************************************************************************************************
		Function: Mathematics
		Description:        求两向量的schurProduct（x1*x2,y1*y2,z1*z2)
		Input:
		-pt1                第一个点（向量）
		-pt2				第二个点（向量）
		Return:             返回两向量的schurProduct
		History:			PW20190620
		**********************************************************************************************************/
		SciVector3d   SchurProduct(const SciVector3d& pt1, const SciVector3d& pt2);



		/****************************************************************************
		Function: Mathematics
		Description:        求两点的中点（各分量的平方和）
		Input:
		-pt1                第一个点（向量）
		-pt2				第二个点（向量）
		Return:             返两点的中点（向量）
		History:			PW20190615
		****************************************************************************/
		SciVector3d   MidPoint(const SciVector3d& pt1, const SciVector3d& pt2);


		/****************************************************************************
		Function: Mathematics
		Description:        求三点围成的面积
		Input:
		-pt1                第一个点（向量）
		-pt2				第二个点（向量）
		-pt3                第三个点（向量）
		Return:             返回三点围成的面积
		History:			PW20190615
		****************************************************************************/
		double   Area(const SciVector3d& pt1, const SciVector3d& pt2, const SciVector3d& pt3);




		/****************************************************************************
		Function: Mathematics
		Description:        求三点组成的两个向量pt1 <- pt2 -> pt3之间围成的角度∈[0, PI]
		Input:
		-pt1                第一个点
		-pt2				第二个点
		-pt3                第三个点
		Return:             角度（rad)∈[0, PI]
		History:			PW20190615
		****************************************************************************/
		double   Angle3Points(const SciVector3d& pt1, const SciVector3d& pt2, const SciVector3d& pt3);


		double   Angle2Vectors(const SciVector3d& vec1, const SciVector3d& vec2);


		/////左后下000->001->010->011->100->101->110->111右前上
		bool BoxEightVertices(const Sci3DBox &box, vector<SciVector3d> *Vertices);



		/****************************************************************************
		Function: Mathematics
		Description:        求三点组成的平面的法向量
		Input:
		-pt1                第一个点（向量）
		-pt2				第二个点（向量）
		-pt3                第三个点（向量）
		Return:             平面的法向量，如果三点共线，返回值为(0,0,0)
		History:			PW20190615
		****************************************************************************/
		SciVector3d   NormalVector(const SciVector3d& pt1, const SciVector3d& pt2, const SciVector3d& pt3);







		/**********************************************************************************************************
		***********************************************************************************************************
		Section 3
		Math Algorithms for SciPointCloud
		点云处理的数学计算函数
		***********************************************************************************************************
		**********************************************************************************************************/


		///**********************************************************************************************************
		//Function: Registration - PointCloud
		//Description:         求刚体变换矩阵 - 点云配准：点对点匹配，使得总距离最小，需要两个点云点数相同且点数大于3，否则返回0矩阵
		//Input:
		//-pointCloud          点云
		//-target              目标点云
		//Return:              刚体变换矩阵
		//History:             PW20190711
		//**********************************************************************************************************/
		//SciMatrix4 ComputePointPairAlignment(const SciPointCloud& pointCloud, const SciPointCloud& target);
		//SciMatrix4 PointPairAlignment(SciVector3d* x, SciVector3d* y, int num, double* residual = nullptr);


		/**********************************************************************************************************
		Function: Mathematics
		Description:        求点云的点的数目，这是一个很无奈的得借助向量数组才能解决的问题
		Input:
		-pointCloud         需要计算的点云数据
		Return:             返回点云里的点的数目
		History:			PW20190615
		**********************************************************************************************************/
		int   NumOfPoints(const SciPointCloud& pointCloud);



		/**********************************************************************************************************
		Function: Mathematics
		Description:        判断点云是否存储了法向量/颜色数据
		Input:
		-pointCloud         需要判断的点云数据
		Return:             返回是，如果法向量/颜色的长度大于零且和点云长度相同，否则返回否
		History:			PW20190618
		**********************************************************************************************************/
		bool   HasNormals(const SciPointCloud& pointCloud);


		bool   HasColors(const SciPointCloud& pointCloud);



		/**********************************************************************************************************
		Function: Mathematics
		Description:        MBB: 最简单的最小包围盒算法, 直接计算给定点云的最小最大值，生成包围盒
		Input:
		-pointCloud         需要计算的点云数据
		Return:             返回最小包围盒，请参考数据结构Sci3DBox
		History:			PW20190614
		**********************************************************************************************************/
		Sci3DBox   BoundingBox(const SciPointCloud& pointCloud);
		Sci3DBox   BoundingBox(const SciVector3dArray& pointCloud);



		/**********************************************************************************************************
		Function: Mathematics
		Description:        计算点云的中心点，即所有有效点的平均值
		Input:
		-pointCloud         需要计算的点云数据
		Return:             如果不存在有效点，返回无穷值，否则返回点云中心
		History:			PW20190614
		**********************************************************************************************************/
		SciVector3d   Centroid(const SciVector3dArray& pointCloud);



		/**********************************************************************************************************
		Function: Standard  
		Description:          计算整个点云的平均点距离，通过KdTree的最近邻搜索功能实现(使用前记得移除无效点）
		Input:
		-pointCloud           需要计算的点云数据
		-maxNumPointsToCheck  计算遍历点的最大值，值越小，速度越快，精度越低
		Return:               返回平均点距离
		History:		   	  PW20190615
		**********************************************************************************************************/
		double   AveragePointDistance(SciPointCloud& pointCloud, int maxNumPointsToCheck = 1000);

		/**********************************************************************************************************
		Function: Standard
		Description:          计算整个点云的平均点距离，通过KdTree的最近邻搜索功能实现(使用前记得移除无效点）
		Input:
		-pointCloud           需要计算的点云数据
		-k                    k近邻搜索的k，建议5-10
		Return:               返回平均点距离
		History:		   	  PW20200312
		**********************************************************************************************************/
		double AveragePointDistance_(SciPointCloud &pointCloud, int k = 15);

		/**********************************************************************************************************
		Function: Standard
		Description:          计算整个点云的密度，通过KdTree的最近邻搜索功能实现
		Input:
		-pointCloud           需要计算的点云数据
		-densities	          密度数组，每个点有一个值与之对应
		-neighborhood		  计算遍历点的最大值，值越小，速度越快，精度越低
		Return:               返回平均点距离
		History:		   	  PW20190618
		**********************************************************************************************************/
		void   ComputePointDensities(SciPointCloud& pointCloud, double* densities, double neighborhood);



		/**********************************************************************************************************
		Function: Standard
		Description:          计算点云中每个点在指定范围内的邻居点数目
		Input:
		-pointCloud           需要计算的点云数据
		-numNeighbors         整形数组，储存了当前序号对应的点的邻居点数
		-neighborRange        指定搜索范围
		Return:
		History:		   	  PW20190615
		**********************************************************************************************************/
		void   GetNumNeighborsKd(SciPointCloud& pointCloud, std::vector<int> &numNeighbors, double neighborRange);
		void  getNumNeighbors(SciPointCloud& pointCloud, int* numNeighbors, double neighborhood);

		SciVector3d Normalized(const SciVector3d& v);


		/**********************************************************************************************************
		***********************************************************************************************************
		Section 4
		Math Algorithms for Matrix
		矩阵计算功能函数
		***********************************************************************************************************
		**********************************************************************************************************/


		////////绕X轴逆时针旋转angle角度（非弧度）
		SciMatrix4   XRotation(const double& angle);

		////////绕Y轴逆时针旋转angle角度（非弧度）
		SciMatrix4   YRotation(const double& angle);

		////////绕Z轴旋转angle角度（非弧度）
		SciMatrix4   ZRotation(const double& angle);

		SciMatrix3 M3AxisAngleRotation(const SciVector3d& axis, double angle);



		SciMatrix3 M3VectorIntoVectorRotation(const SciVector3d& from, const SciVector3d& to, bool bothAreNormalized);

		SciMatrix3 M3VectorIntoZRotation(const SciVector3d& vector, bool vectorIsNormalized);

		SciMatrix4 M4AxisAngleRotation(const SciVector3d& axis, double angle);

		SciMatrix4 M4VectorIntoVectorRotation(const SciVector3d& from, const SciVector3d& to, bool bothAreNormalized);

		SciMatrix4 M4VectorIntoZRotation(const SciVector3d& vector, bool vectorIsNormalized);
		SciMatrix4 M4VectorIntoZRotation(const SciVector3d& vector);

		Eigen::Vector4d Vector4(SciVector3d &v);
		/**********************************************************************************************************
		Function: Matrix
		Description:          坐标系转换，将当前点坐标系转换为世界坐标系
		Input:
		-x                    x分量
		-y                    y分量
		-z                    z分量
		-origin               原点
		Return:               运算结果，也是个三维向量
		History:		   	  PW20190625
		**********************************************************************************************************/
		SciMatrix4   Matrix4Pose(const SciVector3d& x, const SciVector3d& y, const SciVector3d& z, const SciVector3d& origin);



		/**********************************************************************************************************
		Function: Matrix
		Description:          刚体变换
		Input:
		-point                变换作用的点(x,y,z)
		-trans                变换矩阵(4*4)
		Return:
		History:		   	  PW20190625
		**********************************************************************************************************/
		void   Transform(SciVector3d& point, const SciMatrix4 &trans);






		/**********************************************************************************************************
		Function: Matrix
		Description:          刚体变换 - 平移
		Input:
		-point                变换作用的点(x,y,z)
		-trans                变换矩阵(4*4)
		Return:
		History:		   	  PW20190625
		**********************************************************************************************************/
		void   Translate(SciVector3d& point, const SciMatrix4 &trans);
		void   Translate(SciVector3d& point, const SciVector3d &v);
		void  Translate(SciPointCloud &pc, const SciVector3d &v);


		/**********************************************************************************************************
		Function: Matrix
		Description:          刚体变换 -
		Input:
		-mat                  变换矩阵
		Return:
		History:		   	  PW20190628
		**********************************************************************************************************/
		SciMatrix4   FromMatrix3(const SciMatrix3& matrix3);
		SciMatrix4   RigidInverse(const SciMatrix4& mat);

		SciVector3d getTranslation(const SciMatrix4& mat);
		SciMatrix3   subMatrix3(const SciMatrix4& mat);
		SciMatrix3   subMatrix3Transpose(const SciMatrix4& mat);
		void   setSubMatrix3(SciMatrix4& mat, const  SciMatrix3& rhs);
		void   setTranslation(SciMatrix4& mat, const SciVector3d& t);
		bool   equals(const SciMatrix4& lhs, const SciMatrix4& rhs, double tolerance = 10e-10);
		SciMatrix4   MatTranslation(const SciVector3d& t);
		SciMatrix4   MatTranslation(double x, double y, double z);

		void   transformNormals(SciVector3dArray &normals, const SciMatrix3& matrix);
		void transformPoints(SciVector3dArray &points, const SciMatrix4 &matrix);
		void   applyTransformation(SciPointCloud &pointCloud, const SciMatrix4& matrix);
		//void applyTransformation(SciRangeImage &image, SciMatrix4& matrix, SciMatrix4 &pose);


		SciMatrix4 ScalingMatrix(double s);
		SciMatrix4 ScalingMatrix(double sX, double sY, double sZ);


		/**********************************************************************************************************
		Function: Matrix
		Description:          刚体变换 - 旋转缩放
		Input:
		-vector               变换作用的向量(x,y,z)
		-trans                变换矩阵(4*4)
		Return:
		History:		   	  PW20190626
		**********************************************************************************************************/
		void   RotateAndScale(SciVector3d& vector, const SciMatrix4& trans);  ///< only applies the 3x3 submatrix


		/**********************************************************************************************************
		Function: Matrix
		Description:          求矩阵的行列式
		Input:
		-mat               变换作用的向量(x,y,z)
		-trans                变换矩阵(4*4)
		Return:
		History:		   	  PW20190626
		**********************************************************************************************************/
		double    Determinant(const SciMatrix4& mat); ///< returns the determinant of the matrix



		/**********************************************************************************************************
		***********************************************************************************************************
		Section 5
		Math Algorithms for Range Image (Depth Image)
		深度图处理的数学计算函数
		***********************************************************************************************************
		**********************************************************************************************************/




		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图的取ROI
		Input:
		-image                深度图
		-rowStart             ROI的水平开始坐标
		-colStart             ROI的竖直开始坐标
		-height               ROI的高
		-width                ROI的宽
		Return:               取ROI后的结果
		History:		   	  PW20190622
		**********************************************************************************************************/
		SciRangeImage  Roi(const SciRangeImage& image, int rowStart, int colStart, int width, int height);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          用ROI覆盖原图对应位置
		Input:
		-roi                  ROI深度图
		-image                深度图
		-rowStart             ROI的水平开始坐标
		-colStart             ROI的竖直开始坐标
		Return:               正确返回0，其他返回参见错误码
		History:		   	  PW20190627
		**********************************************************************************************************/
		long ReplaceByRoi(const SciRangeImage& roi, SciRangeImage &image, int rowStart, int colStart);

		/**********************************************************************************************************
		Function: Cleanning-PointCloud
		Description:         点云ROI操作（Box)
		Input:
		-pointCloud          需要处理的点云数据
		-xStart              x坐标起点
		-yStart              y坐标起点
		-zStart              z坐标起点
		-xLength             x范围
		-yLength             y范围
		-zLength             z范围
		Return:              返回ROI范围内的点云数据
		History:			 PW20190627
		**********************************************************************************************************/
		//SciPointCloud Roi(const SciPointCloud& pointCloud, double xStart, double yStart, double zStart, double xLength, double yLength, double zLength);
		//SciPointCloud RoiRemove(const SciPointCloud &pointCloud, double xStart, double yStart, double zStart,
		//	double xLength, double yLength, double zLength, SciPointCloud *clearedPoints = nullptr);
		////1910.7 修正
		long roi(const SciPointCloud& pointCloud, double xStart, double yStart, double zStart, double xLength, double yLength, double zLength, SciPointCloud *dstPointCloud);
		long roiRemove(const SciPointCloud &pointCloud, double xStart, double yStart, double zStart,
			double xLength, double yLength, double zLength, SciPointCloud *dstPointCloud, SciPointCloud *clearedPoints = nullptr);

		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图存储数组数据位置与图像行列位置的转换
		Input:
		-image                深度图
		-index                所在一维数组的位置
		-row                  所在图像的行
		-col		          所在图像的列
		Return:               无
		History:		   	  PW20190619
		**********************************************************************************************************/
		void   LengthToRowCol(const SciRangeImage& image, int index, int &row, int &col);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图存储数组数据位置与图像行列位置的转换
		Input:
		-image                深度图
		-row                  所在图像的行
		-col		          所在图像的列
		Return:               所在一维数组的位置
		History:		   	  PW20190619
		**********************************************************************************************************/
		int   RowColToLength(const SciRangeImage& image, int row, int col);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图中某位置的点向量（col,row,value）
		Input:
		-image                深度图
		-row                  所在图像的行
		-col		          所在图像的列
		-index                所在一维数组的位置
		Return:               点向量
		History:		   	  PW20190619
		**********************************************************************************************************/
		SciVector3d   ImagePoint(const SciRangeImage& image, int row, int col);
		SciVector3d   ImagePoint(const SciRangeImage& image, int index);



		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图中某位置的梯度值：梯度值定义为delta-z/delta-xy，对应为扫描角度，梯度为0意味着
		表面平行于xy平面，为1则意味着在z方向的增量和像素大小相等。
		Input:
		-image                深度图
		-row                  所在图像的行
		-col		          所在图像的列
		-index                所在一维数组的位置
		Return:               梯度值
		History:		   	  PW20190619
		**********************************************************************************************************/
		double   Slope(const SciRangeImage& image, int index/*, double pixelSizeRow = 1.0, double pixelSizeCol = 1.0*/);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图的转置
		Input:
		-image                深度图
		Return:               转置后的结果
		History:		   	  PW20190619
		**********************************************************************************************************/
		SciRangeImage   Transpose(const SciRangeImage&image);








		/**********************************************************************************************************
		Section 4: Data Preprocessing
		数值分析预处理
		**********************************************************************************************************/
		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图ROI数值计算：最大最小值
		Input:
		-srcImage             深度图
		-minValue             像素最小值
		-maxValue             像素最大值
		Return:               正确返回0，其他返回参见错误码
		History:		   	  PW20190627
		**********************************************************************************************************/
		long CalcMinMaxValue(const SciRangeImage &srcImage, double *minValue, double *maxValue);

		long CalcMinMaxValue(const SciPointCloud &srcPoint, int coord, double *minValue, double *maxValue);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图ROI数值计算:平均值 使用递推计算
		Input:
		-srcImage             深度图
		Output:
		-meanValue            像素平均值
		Return:               正确返回0，其他返回参见错误码
		History:		   	  PW20190627
		**********************************************************************************************************/
		long CalcMeanValue(const SciRangeImage &srcImage, double *meanValue);
		long CalcSum(const SciRangeImage &srcImage, double *Sum);
		long CalcAbsSum(const SciRangeImage &srcImage, double *absSum);
		long CalcL2Sum(const SciRangeImage &srcImage, double *L2Sum);
		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图ROI数值计算:平均值和方差  使用递推计算
		Input:
		-srcImage             深度图
		Output:
		-meanValue            像素平均值
		-variance             像素方差
		Return:               正确返回0，其他返回参见错误码
		History:		   	  PW20190816
		**********************************************************************************************************/
		long CalcMeanVar(const SciRangeImage &srcImage, double *meanValue, double *var);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图ROI数值计算：N个像素点最大值
		Input:
		-srcImage             深度图
		-num                  像素个数N
		-dstMean              像素最大平均值
		Return:               正确返回0，其他返回参见错误码
		History:		   	  PW20190627
		**********************************************************************************************************/
		long CalcMaxNValues(const SciRangeImage &srcImage, int num, double *dstMean);



		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图ROI数值计算：N个点最小值
		Input:
		-srcImage             深度图
		-num                  像素个数N
		-dstMean              像素最大平均值
		Return:               正确返回0，其他返回参见错误码
		History:		   	  PW20190627
		**********************************************************************************************************/
		long CalcMinNValues(const SciRangeImage &srcImage, int num, double *dstMean);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图某一位置（左下）与周边四个点是否构成有效的块Quad，如果与周边邻域像素梯度大于设定值，则为无效块
		Input:
		-image                深度图
		-row                  像素位置row
		-col                  像素位置col
		-subsampling          阶跃值
		-MaxZSlope            梯度最大值
		Return:               返回是或否
		History:		   	  PW20190620
		**********************************************************************************************************/
		bool   IsValidQuad(const SciRangeImage& image, int row, int col, int subsampling = 1, double MaxZSlope = 3.0 
			/*,double pixelSizeRows = 1.0, double pixelSizeCols = 1.0*/);



		/**********************************************************************************************************
		Function: RangeImage
		Description:          求深度图中有效块的数量
		Input:
		-image                深度图
		Return:               返回深度图中有效块的数量
		History:		   	  PW20190620
		**********************************************************************************************************/
		int   NumValidQuads(const SciRangeImage&image);

		void RemoveDuplicateVertices(SciVector3d* vertices, int size, int* indexMap, int& newSize, double tolerance);

		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图的质心点
		Input:
		-image                深度图
		-imageToWorldMatrix   图像到世界坐标系的转换矩阵
		Return:               质心点
		History:		   	  PW20190619
		**********************************************************************************************************/
		SciVector3d   Centroid(const SciRangeImage &image, SciMatrix4 imageToWorldMatrix);



		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图从上到下翻转
		Input:
		-image                深度图
		Return:
		History:		   	  PW20190619
		**********************************************************************************************************/
		void   FlipRows(const SciRangeImage&image);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图从左到右翻转
		Input:
		-image                深度图
		Return:
		History:		   	  PW20190619
		**********************************************************************************************************/
		void   FlipColumns(SciRangeImage&image);



		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图转换到世界坐标后的包围盒
		Input:
		-image                深度图
		-xyzMin               包围盒的min坐标
		-xyzMax               包围盒的max坐标
		-imageToWorldMatrix   图像到世界坐标系的转换矩阵
		Return:
		History:		   	  PW20190619
		**********************************************************************************************************/
		void   BoundingBox(const SciRangeImage &image, SciVector3d& xyzMin, SciVector3d& xyzMax, const SciMatrix4 &imageToWorldMatrix);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图转换到世界坐标后的包围盒
		Input:
		-image                深度图
		-imageToWorldMatrix   图像到世界坐标系的转换矩阵
		Return:               Box格式的包围盒
		History:		   	  PW20190619
		**********************************************************************************************************/
		Sci3DBox   BoundingBox(const SciRangeImage& image, const SciMatrix4& imageToWorldMatrix);



		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图求每一个点的局部法向（非世界坐标系），通过邻域像素点一起组成的块求得，不需要相机位姿矩阵
		Input:
		-image                深度图
		-normals              法向数组，尺寸必须大于或等于image
		-subsampling          控制块的大小(大于0的整数）
		Return:
		History:		   	  PW20190620
		**********************************************************************************************************/
		void   GetLocalNormals(const SciRangeImage& image, SciVector3d* normals, double pixelSizeRows = 1.0,
			double pixelSizeCols = 1.0, int subsampling = 2);


		/**********************************************************************************************************
		Function: RangeImage
		Description:          深度图求每一个点的世界坐标系法向，需要相机位姿矩阵
		Input:
		-image                深度图
		-normals              法向数组，尺寸必须大于或等于image
		-pose                 相机位姿矩阵
		-subsampling          控制块的大小(大于0的整数）
		Return:
		History:		   	  PW20190620
		**********************************************************************************************************/
		void   GetWorldNormals(const SciRangeImage& image, SciVector3d* normals, const SciMatrix4 &pose,
			double ScaleX = 1.0, double ScaleY = 1.0, int subsampling = 2);


		///// generates the local points and returns them in the given buffer.
		///// local means that the pose has not yet been applied.
		///// the given array must have at least the size of the range image.
		//void   GetLocalPoints(SciRangeImage image, SciVector3d*  points);

		///// generates the world points and returns them in the given buffer.
		///// the given array must have at least the size of the range image.
		//void    GetWorldPoints(SciRangeImage image, SciVector3d* points);




		////其它

		void    setPosition(Sci3DPlane &plane, const SciVector3d& position);


		void RemoveInvalidTriangles(SciTriangleMesh &mesh);
		void RemoveInvalidVertices(SciTriangleMesh &mesh);
		void RemoveUnusedVertices(SciTriangleMesh &mesh);
		void RemoveDuplicateTriangles(SciTriangleMesh &mesh);
		void GroupTriangleColors(SciTriangleMesh &mesh);

		long removeDuplicateVertices(SciTriangleMesh &mesh, double tolerance, SciTriangleMesh *newMesh);
		void  removeDuplicateVertices(SciVector3d* vertices, int size, int* indexMap, int& newSize, double tolerance);
		double    PlanePointDistance(const Sci3DPlane &plane, const  SciVector3d& point);





		//void sampleMeshSurface(const SciTriangleMesh&, double step, bool normals, SciPointCloud& result, std::vector<int>* indices);

		bool    initRasterization(SciRangeImage &image, const SciPointCloud& points,/* double &pixelSizeRows, double &pixelSizeCols,*/
			const SciMatrix3& poseOrientation, SciVector3dArray* imagePoints);
		bool    initRasterization(SciRangeImage &image, const SciPointCloud& points, /*double &pixelSizeRows, double &pixelSizeCols,*/
			Sci3DBox& box, SciVector3dArray* imagePoints);
		bool initRasterization(SciRangeImage &image, const SciPointCloud& points, int width, int height,
			Sci3DBox& box, SciVector3dArray* imagePoints);
		bool    initRasterization(SciRangeImage &image, const SciPointCloud& points, int width, int height,
			const SciMatrix3& poseOrientation, SciVector3dArray* imagePoints);


		void  GetWorldImageMatrix(const SciMatrix4 &poseMatrix, SciMatrix4 &WorldToImage,
			SciMatrix4 &ImageToWorld, double pixelSizeRows = 1, double pixelSizeCols = 1);


		////////////////Near Neighbors：
		bool PointNNQueryRange(SciPointCloud& pointCloud, SciVector3d &point, double range,
			vector<int> *Neighbors, vector<double> *SquareDis);
		bool PointNNQueryK(SciPointCloud& pointCloud, SciVector3d &point, int k,
			vector<int> *Neighbors, vector<double> *SquareDis);

		/**********************************************************************************************************
		求点云里每个点的KNN和range最近邻：接口可能不稳定，但是简单
		注意：Neighbor, Dis不需要初始化
		e.g.
		**********************************************************************************************************/
		bool GetRangeNeighbors(SciPointCloud& pointCloud, double range, bool ignoreSelf,
			vector<vector<int>> *Neighbors, vector<vector<double>> *SquareDis);
		bool GetKNNNeighbors(SciPointCloud &pointCloud, int k, bool ignoreSelf,
			vector<vector<int>> *Neighbors, vector<vector<double>> *SquareDis);
		/**********************************************************************************************************
		 求点云里每个点的KNN，
		 -k ：最近邻个数
		 -ignoreSelf   忽略自己
		 -Neighbor    邻点在点云数组中的索引：第i个点的第j个最近邻为i*k+j  ( i,j =0,1,....)
		 -Dis         到邻点的距离
		 注意：Neighbor, Dis需要在调用前初始化，大小为size*k，
		 e.g.
		 Sci3DUtil util;
		 vector<int> ind(pc.Length() * 5);
		 vector<double> dis(pc.Length() * 5);
		 util.GetKNNeighbors(pc, 5, true, ind.data(), dis.data());
		 **********************************************************************************************************/
		bool GetKNNeighbors(const SciPointCloud& pointCloud, int k, bool ignoreSelf, int *Neighbors, double *SquareDis);

		//bool  GetKNearestNeighbors(const SciPointCloud& pointCloud, int i, int K, vector<int> *ind, vector<double > *dis);

		/////////////////Point Features
		void ComputeCurvature(SciPointCloud&pointcloud, double range, double* curvatures);
		void ComputeDensity(SciPointCloud&pointcloud, double range, double* density);

		void ComputeGlobalPlanarity(SciPointCloud&pointcloud, double *planarity, Sci3DPlane *desPlane = nullptr);

		///对每个点取邻域最多50个点进行平面度测量
		void ComputePlanarity(SciPointCloud&pointcloud, double range, double* planarity);

		//void ConvexHull(SciPointCloud &pointcloud, SciTriangleMesh *dstMesh);


		/////////////////Normal Computation
		void ComputeNormals(SciPointCloud&pointCloud, double range = -1);
		//void ComputeNormals_(SciPointCloud& pointCloud, int K = 10, SciVector3dArray *Normal = nullptr);

		//void ComputeMeshNormals(SciTriangleMesh &mesh,
		//	SciVector3dArray *faceNormals, SciVector3dArray *vertexNormals);
		void ComputeMeshNormals(SciVector3dArray &srcPointSet, Sci3DIntArray &indices,
			SciVector3dArray *faceNormals, SciVector3dArray *vertexNormals);
		void ComputeMeshNormals(SciTriangleMesh &srcMesh,
			SciVector3dArray *faceNormals, SciVector3dArray *vertexNormals);

		//
		//void ComputeNormalsMST(SciPointCloud& pointCloud, int nNeighbor, double fillRadius,
		//	vector< SciVector3d>*Normal, vector<double>*span);

		void ComputeCenterNormal(SciPointCloud &pointCloud, int nNeighbor, double fillRadius,
			SciVector3dArray*Center, SciVector3dArray*Normal, vector<double>*span);
		void ComputeAPcaNormals(SciPointCloud& pc, int numNeighbors, double searchRadius, double sigma, bool correct);


		void ComputeDifferenceOfNormals(SciPointCloud& pointCloud, double rangeS, double rangeL, double *DoN);



		////////////////////Segmentation

		//Sci3DRegions normalSegmentation(const SciPointCloud& pointCloud, int max, int minSegmentSize = 1, double maxAngle = 10 / 180.0*SCI_PI);
		long  NormalSegmentation(SciPointCloud &srcPointCloud, int maxNumPtc, int minSegmentSize, double maxAngle,
			SciPointCloudArray *res = NULL);


		////////////////////color map
		long DoubleToColorsRGB(const Sci3DDoubleArray &val, SciColorArray *colors, double *min = nullptr, double *max = nullptr);
		long DoubleToColorsRGB(vector<double> &val, SciColorArray *colors, double *min = nullptr, double *max = nullptr);
		long IntToColorsRGB(vector<int> &val, SciColorArray *colors, double *min = nullptr, double *max = nullptr);

		long DoubleToColorsRGB(const Sci3DDoubleArray &val, vector<SciColor> *colors, double *min = nullptr, double *max = nullptr);
		long DoubleToColorsRGB(vector<double> &val, vector<SciColor> *colors, double *min = nullptr, double *max = nullptr);
		long IntToColorsRGB(vector<int> &val, vector<SciColor> *colors, double *min = nullptr, double *max = nullptr);

		long DoubleToColors(const Sci3DDoubleArray &val, SciColor &minColor, SciColor &midColor, SciColor &maxColor, SciColorArray *colors);


		/**********************************************************************************************************
		Function: Matrix
		Description:          运算符重载：四阶变形矩阵和三维向量相乘（double）
		Input:
		-m                    需要计算的4×4矩阵
		-v                    需要计算的三维向量
		Return:               运算结果，也是个三维向量
		History:		   	  PW20190619
		**********************************************************************************************************/
		SciVector3d   Mat4TimesVec3(const SciMatrix4 &m, const SciVector3d& v);
		SciVector3d   Mat3TimesVec3(const SciMatrix3 &m, const SciVector3d& v);
		Eigen::Vector4d Mat4TimesVec4(const SciMatrix4 &m, const Eigen::Vector4d& v);


		double ObjectPointDistance(const SciVector3d &vector, const SciVector3d &point);
		double ObjectPointDistance(const Sci3DPlane &plane, const SciVector3d &point);
		double ObjectPointDistance(const Sci3DBox &box, const SciVector3d &point);
		double ObjectPointDistance(const Sci3DSphere &sphere, const SciVector3d &point);
		double ObjectPointDistance(const Sci3DCylinder &cylinder, const SciVector3d &point);
		double ObjectPointDistance(const Sci3DLine &line, const SciVector3d &point);
		//double ObjectPointDistance(const Sci3DLineSegment &lineSegment, const SciVector3d &point);
		double ObjectPointDistance(const Sci3DCircle &circle, const SciVector3d &point);
		double ObjectPointDistance(const SciPointCloud &pointcloud, const SciVector3d &point);

		double RangeImageDistance(const SciRangeImage &image, const SciVector3d &point, SciMatrix4 worldToImageMatrix);


		SciVector3d ObjectPointProjection(const Sci3DLine &line, const SciVector3d& point, double* tOut = nullptr);
		//SciVector3d ObjectPointProjection(const Sci3DLineSegment &lineSegment, const SciVector3d& point, double* tOut = nullptr);
		SciVector3d ObjectPointProjection(const Sci3DCylinder &cylinder, const SciVector3d& point);
		SciVector3d ObjectPointProjection(const Sci3DBox &box, const SciVector3d& point);
		SciVector3d ObjectPointProjection(const Sci3DCircle &circle, const SciVector3d& point);
		SciVector3d ObjectPointProjection(const Sci3DSphere &sphere, const SciVector3d& point);
		SciVector3d ObjectPointProjection(const Sci3DPlane &plane, const SciVector3d& point);

		SciVector3d ImagePointProjection(const SciRangeImage &image, const SciVector3d& Worldpoint, const SciMatrix4 &toImageMatrix, double *dis);

		double ZDistance(const SciRangeImage &image, const SciVector3d &point, const SciMatrix4 &toImageMatrix, SciVector3d *pointInImageOut);


		template<class T>
		void sortIndices(const std::vector<T>& values, std::vector<int>& indices, bool sortOrder)
		{
			indices.resize(0);
			indices.reserve(values.size());

			typedef std::pair<T, int> TIntPair;
			std::vector<TIntPair> pairs;

			int index = 0;
			for (int i = 0; i < (int)values.size(); i++)
				pairs.push_back(TIntPair(values[i], index++));

			if (sortOrder)
				std::sort(pairs.begin(), pairs.end(), [](TIntPair& a, TIntPair& b) { return a.first > b.first; });
			else
				std::sort(pairs.begin(), pairs.end(), [](TIntPair& a, TIntPair& b) { return a.first < b.first; });

			for (int i = 0; i < (int)pairs.size(); i++)
				indices.push_back(pairs[i].second);
		}

		//long Normalization()

		long Normalization(const SciRangeImage &srcImage, double min, double max, int type, SciRangeImage *target);
		long Normalization(const SciVector3dArray &srcPointCloud, double min = -1, double max = 1, int type = 0, SciVector3dArray *dstPointCloud = nullptr);



		long RangeImageChangeDataType(SciRangeImage &srcImage, SciRangeImage *dstImage, int type);
		long Normalization(const SciPointCloud &srcPointCloud, double min = -1, double max = 1, int type = 0, SciPointCloud *dstPointCloud = nullptr);

		double gaussian_kernel(double distance, double kernel_bandwidth);
		double euclidean_distance(const SciPointCloud &pointCloudA, const SciPointCloud &pointCloudB);

		/****************************************************************************
		FUNCTION NAME:	Gauss   ( gauss function exp(-x*x/(2*dSigma*dSigma)) )
		FUNCTION NAME:	GaussDx ( gauss derivative function )

		HISTORY:		20190822
		****************************************************************************/
		double Gauss(double x, double dSigma)
		{
			//ASSERT(dSigma != 0);
			return exp(-x*x / (2 * dSigma*dSigma));
		}

		double GaussDx(double x, double dSigma)
		{
			//ASSERT(dSigma != 0);
			return -x*exp(-x*x / (2 * dSigma*dSigma)) / (dSigma*dSigma);
		}



		/****************************************************************************
		FUNCTION NAME:	RootsQuadraticEqu (find real roots of a quadratic equation)
		FUNCTION NAME:	RootsCubicEqu     (find real roots of a cubic     equation)

		DESCRIPTION:	Quadratic equation:          x^2 + dB*x + dC = 0
		Cubic     equation: x^3 + dB*x^2 + dC*x + dD = 0

		PARAMETERS:		dB, dC, dD: coefficients as shown in the equations
		pvRoot:     store real roots if found

		RETURN:			the number of real roots (also the size of vRoot)

		HISTORY:
		****************************************************************************/
		int RootsQuadraticEqu(double dB, double dC, std::vector<double> *pvRoot);
		int RootsCubicEqu(double dB, double dC, double dD, std::vector<double> *pvRoot);


		long RangeImageToPointCloud(SciRangeImage& srcImage, SciPointCloud *target);

		////
		void RangeImageToTriangle(SciRangeImage &img, SciTriangleMesh *mesh);

		int RemoveInvalidPoints(SciVector3dArray& pointCloud);
		int RemoveInvalidPoints(SciPointCloud& pointCloud);





		void ColorizePointSet(const SciVector3dArray &ptc, const SciColormap& colormap,
			SciColor& colorForPointsOutsideRange, vector<SciColor> *Colors);



		void ColorizeRangeImage(SciRangeImage &img, const SciColormap& colormap, SciColor& colorForPointsOutsideRange);

		void colorizeRangeImage(SciRangeImage &img, const double* values, const SciColormap& colormap, SciColor& colorForPointsOutsideRange);


	};
}