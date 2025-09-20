#pragma once
#include "SciData.h"

#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif


#ifdef __linux__
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#elif _WIN32
#define SCI_DLL_EXPORTS __declspec(dllexport)
#elif _WIN64
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif



#define SCI_3D_INFINITY 3.402823466e+38F
#define SCI_PI 3.14159265358979323846



enum Sci3DROIType
{
	SCI_3DROI_UNDEF=0,
	SCI_3DROI_POINT,
	SCI_3DROI_LINE,
	SCI_3DROI_LINESEGMENT,
	SCI_3DROI_CIRCLE,
	SCI_3DROI_PLANE,
	SCI_3DROI_BOX,
	SCI_3DROI_SPHERE,
	SCI_3DROI_CYLINDER,
	SCI_3DROI_TRIANGLE,
	SCI_3DROI_POLYGON,
	SCI_3DROI_ELLIPSE,
	SCI_3DROI_ELLIPSOID,
	SCI_3DROI_RECT,
	SCI_3DROI_TORUS,
	SCI_3DROI_TUBE,
	SCI_3DROI_ARC,
	SCI_3DROI_IRREGULAR,
	SCI_3DROI_CONE,
	SCI_3DROI_ELLIPTICCYLINDER
};
enum Sci3DShapeType
{
	SCI_3DSHAPE_UNDEF = 0,
	SCI_3DSHAPE_POINT,
	SCI_3DSHAPE_LINE,
	SCI_3DSHAPE_LINESEGMENT,
	SCI_3DSHAPE_CIRCLE,
	SCI_3DSHAPE_PLANE,
	SCI_3DSHAPE_BOX,
	SCI_3DSHAPE_SPHERE,
	SCI_3DSHAPE_CYLINDER,
	SCI_3DSHAPE_TRIANGLE,
	SCI_3DSHAPE_POLYGON,
	SCI_3DSHAPE_ELLIPSE,
	SCI_3DSHAPE_ELLIPSOID,
	SCI_3DSHAPE_RECT,
	SCI_3DSHAPE_TORUS,
	SCI_3DSHAPE_TUBE,
	SCI_3DSHAPE_ARC,
	SCI_3DSHAPE_ANYSHAPE,
	SCI_3DSHAPE_CONE,
	SCI_3DSHAPE_ELLIPTICCYLINDER
};
enum Sci3DTorusType
{
	SCI_3DTORUS_PLANE=0,
	SCI_3DTORUS_STEREO

};
enum Sci3DLineType
{
	SCI_3DLINE_LINE = 0,
	SCI_3DLINE_LINESEGMENT,
	SCI_3DLINE_RAY_FORWARD,//p12
	SCI_3DLINE_RAY_BACKWARD//p21
};


class SCI_DLL_EXPORTS SciVector3d
{
public:
	SciVector3d();
	SciVector3d(double _x,double _y,double _z);
	SciVector3d(const SciVector3d &rhs);
	~SciVector3d();

public:
	void operator = (const SciVector3d &rhs);
	SciVector3d operator + (const SciVector3d &rhs) const;
	SciVector3d operator - (const SciVector3d &rhs) const;
	SciVector3d operator*(double value)const;
	SciVector3d operator/(double value)const;
	bool operator == (const SciVector3d &rhs);

public:
	SciVector3d Minimum(const SciVector3d& rhs);
	SciVector3d Maximum( const SciVector3d& rhs);
	SciVector3d Abs();
	bool Equals(const SciVector3d& rhs, double tolerance);

	double Norm() const;//模值
	double Dot(const SciVector3d &rhs);
	SciVector3d Cross(const SciVector3d &rhs);
	SciVector3d Normalized();//归一化
	void InValidate();
	bool IsNormalized() const;
	bool IsValid();

public:
	double x;
	double y;
	double z;

};



class SCI_DLL_EXPORTS SciVector3dArray
{
public:
	SciVector3dArray();
	SciVector3dArray(const SciVector3dArray &rhs);
	SciVector3dArray(double *data,int size,double inValidValue=SCI_3D_INFINITY);
	~SciVector3dArray();
public:
	void Append(const SciVector3d& rhs);
	void Append(const SciVector3dArray& rhs);

	void Remove(int index);
	void Replace(int index, SciVector3d& rhs);
	void Select(int index, SciVector3d* rhs);
	void Insert(int index, SciVector3d& rhs);
	void Swap(int i,int j);
	int Length() const;
	int NumValidPoints()const;
	void Clear();
	double* Data()const;
	void SetSize(int size);


	SciVector3d operator [] (int index) const;
	SciVector3d &operator [] (int index);
	SciVector3dArray &operator = (const SciVector3dArray &rhs);
public:
	void *pData;
};


class SCI_DLL_EXPORTS Sci3DDoubleArray
{
public:
	Sci3DDoubleArray();
	Sci3DDoubleArray(const Sci3DDoubleArray &doubleArray);
	Sci3DDoubleArray(double *data,int size,double inValidValue=SCI_3D_INFINITY);
	~Sci3DDoubleArray();

public:
	void Append(const double& d);
	void Append(const Sci3DDoubleArray& doubleArray);
	int Length() const;
	void Remove(int index);
	void Select(int index,double *d) const;
	void Insert(int index, double d);
	void Replace(int index,double d);
	bool IsValid(int index);
	void Clear();
	Sci3DDoubleArray DeepCopy();
	double* Data()const;
	void SetSize(int size);

	double operator [] (int index) const;
	double &operator [] (int index);
	
	Sci3DDoubleArray& operator = (const Sci3DDoubleArray &varArray);
	
public:
	void *pData;
};


class SCI_DLL_EXPORTS Sci3DIntArray
{
public:
	Sci3DIntArray();
	Sci3DIntArray(const Sci3DIntArray &vaArray);
	Sci3DIntArray(int *data, int size);
	~Sci3DIntArray();

public:
	void Append(const int& d);
	void Append(const Sci3DIntArray& vaArray);
	int Length() const;
	void Remove(int index);
	void Select(int index, int *d);
	void Insert(int index, int d);
	void Replace(int index, int d);
	void Swap(int i,int j);
	bool IsValid(int index);
	void Clear();
	Sci3DIntArray DeepCopy();
	int* Data() const;
	void SetSize(int size);

	int operator [] (int index) const;
	int &operator [] (int index);
	Sci3DIntArray &operator = (const Sci3DIntArray &varArray);
	
	
public:
	void *pData;
};



class SCI_DLL_EXPORTS SciColor
{
public:
	SciColor();
	SciColor(int _red, int _green, int _blue, int _alpha = 255);
	~SciColor();
    SciColor& operator= (const SciColor &_color);
public:
	int red;
	int green;
	int blue;
	int alpha;	
};
class SCI_DLL_EXPORTS SciColorArray
{
public:
	SciColorArray();
	~SciColorArray();
	SciColorArray(const SciColorArray &colorArray);
	SciColorArray(void* data,int size,int channel);
	SciColorArray(void* data,int width,int height,int channel);
public:
	void SetSize(int width,int height,int channel);
	bool SetValue(void*data, int channel,int startRow,int endRow);
	void SetColor(int value);
	int Width()const;
	int Height()const;

	int Length() const;
	void Append(const SciColorArray &colorArray);//DeepCopy
	void Replace(int index, SciColor& rhs);	
	void Select(int index,SciColor *color) const;
	void Clear();
	int Channel() const;
	unsigned char *Data() const;
	void Create(int colorNum,int channel);
	SciColorArray DeepCopy();
	bool CreateColorArray(void *data, int width, int height, int channel);
public:
	SciColor operator [] (int index) const;
	SciColorArray& operator=(const SciColorArray &colorArray);


public:
	void *pData;
};



class SCI_DLL_EXPORTS Sci3DColorMap
{
public:
	Sci3DColorMap();
	~Sci3DColorMap();
	Sci3DColorMap(const Sci3DColorMap& colorMap);
	Sci3DColorMap(const Sci3DDoubleArray& doubleArray,const SciColorArray& colorArray);

public:
	double MinValue()const;
	double MaxValue()const;

	void operator = (const Sci3DColorMap &colorMap);

public:
	Sci3DDoubleArray m_doubleArray;
	SciColorArray  m_colorArray;
};



class  SCI_DLL_EXPORTS SciRangeImage
{
public:
	SciRangeImage();
	SciRangeImage(const SciRangeImage& rangeImage);
	SciRangeImage(void *data, int width, int height, int step, int dataType, double minValue, double maxValue,
			double _resolutionZ = 1, double _offsetZ = 0,double _resolutionX = 1, double _offsetX = 0, double _resolutionY = 1, double _offsetY = 0);///该函数构造深度图，type 默认为0
	SciRangeImage(void *data, int width, int height, int step, int dataType, double minValue, double maxValue, const SciVarArray &paraArray);///该函数构造深度图，type 默认为1
	~SciRangeImage();

public:
	void SetSize(int width,int height,int dataType);
	void SetColorSize(int width,int height,int channel);
	void SetInfo(double _resolutionZ = 1, double _offsetZ = 0,
		double _resolutionX = 1, double _offsetX = 0, double _resolutionY = 1, double _offsetY = 0);
	void SetInfo(SciVarArray &paraArray);//设置type = 1 时的参数，顺序依次是Cx， Cy， inv_fx, inv_fy, resolutionZ, offsetZ
	void SetType(int _type);///现有两种成像模式，得到深度图结构不一样，需设定type。type0:远心（弱透视）模型 和 type1:透视模型

	bool SetValue(void *valueData,int dataType,double minValue,double maxValue,int startRow,int endRow);
	bool SetColorValue(void *colorData, int dataType, int channel, int startRow, int endRow);
	


	void Clear();
	unsigned char *Data() const;
	unsigned char *ColorData()const;
	SciDataType DataType()const;	
	int Type() const; //获取深度图成像模式
	int Width() const;
	int Height() const;
	double MinValue()const;//minValue>=0, if minValue==0 meas null,invalid
	double MaxValue()const;//maxValue>=0, if maxValue==0 meas null,invalid
	double ResolutionX() const;
	double OffsetX()const;
	double ResolutionY() const;
	double OffsetY()const;
	double ResolutionZ()const;
	double OffsetZ()const;
	SciVar GetParaValue(int index)const; //SciVar对应double类型数据，获取参数数组内对应index的值
	SciColor GetColor(int row,int col)const;
	double GetValue(int row, int col)const;

	bool IsValidColor() const;

	SciImage DeepCopyValues() const;
	SciColorArray DeepCopyColors()const;
	SciVarArray DeepCopyParas()const; // 深拷贝参数数组内的值

	SciRangeImage DeepCopy();
	SciRangeImage& operator=(const SciRangeImage &rangeImage);//shallow copy

	bool CreateRangeImage(void* data, int width, int height, int step, int dataType,double minValue,double maxValue, double _resolutionZ = 1, double _offsetZ = 0,
		double _resolutionX = 1, double _offsetX = 0, double _resolutionY = 1, double _offsetY = 0);///该函数构造深度图，type 默认为0
	bool CreateRangeImage(void* data, int width, int height, int step, int dataType, double minValue, double maxValue, const SciVarArray &paraArray);///该函数构造深度图，type 默认为1


	//后缀支持png，bmp，jpg等以及后续自定义的格式,png是ushort
	bool Load(const char* filePath,  double resolutionZ,double offsetZ);
	bool Load(const wchar_t* filePath, double resolutionZ,double offsetZ);
	bool Save(const char* filePath);
	bool Save(const wchar_t* filePath);

	//srt自定义文件后缀MRI、CSV
	bool Load(const char* filePath, bool color);
	bool Load(const wchar_t* filePath, bool color);
	bool Save(const char* filePath, bool color);
	bool Save(const wchar_t* filePath, bool color);


public:
	void* pData;
	
};




class SCI_DLL_EXPORTS SciPointCloud
{
public:
	SciPointCloud();
	SciPointCloud(const SciPointCloud& pointCloud);
	SciPointCloud(const SciVector3dArray& points,const SciColorArray& colors,const SciVector3dArray& normals);
	SciPointCloud(void* data, int size, int dataType, double inValidValue=SCI_3D_INFINITY);
	~SciPointCloud();
public:
	
	void Append(const SciPointCloud& pointCloud);

	void SetPoints(const SciVector3dArray& points);
	void SetColors(const SciColorArray& colors);
	void SetNormals(const SciVector3dArray& normals);


	void InvalidatePoint(int index);//将索引位置的点变为无效
	int  NumValidPoints()const;
	int Length()const;
	bool IsValidColor()const;
	bool IsValidNormal() const;

	void Clear();
	SciVector3dArray DeepCopyPoints();
	SciColorArray DeepCopyColors();
	SciVector3dArray DeepCopyNormals();
	double *PointData();
	double *NormalData();
	unsigned char* ColorData();

	SciVector3d Point(int index) const;
	SciColor Color(int index) const;
	SciVector3d Normal(int index)const;
	
	SciPointCloud DeepCopy();
	SciPointCloud& operator = (const SciPointCloud &pointCloud);
    SciVector3d& operator[](int index);
	SciVector3d operator[](int index) const;

	bool Load(const char* filePath, bool normal, bool color);
	bool Load(const wchar_t* filePath, bool normal, bool color);
	bool Save(const char* filePath, bool normal, bool color);
	bool Save(const wchar_t* filePath,bool normal,bool color);


private:
	 SciVector3dArray m_points;
	 SciColorArray m_colors;
	 SciVector3dArray m_normals;
};

class  SCI_DLL_EXPORTS SciMatrix3
{
public:
	SciMatrix3();
	SciMatrix3(const SciMatrix3& matrix);
	SciMatrix3(double m00, double m01, double m02, double m10, double m11, double m12, double m20, double m21, double m22);
	~SciMatrix3();


public:
	double Norm() const;
	double Determinant() const;
	SciMatrix3 Transposed() const;
	SciMatrix3 Inverse() const;
	const double* Data() const;

	double Value(int row, int col)const;
	void Replace(int row, int col, double var);

	SciVector3d operator*(const SciVector3d &point);
	SciMatrix3  operator* (const SciMatrix3 &matrix);
	SciMatrix3  operator+ (const SciMatrix3 &matrix);
	SciMatrix3  operator- (const SciMatrix3 &matrix);
	SciMatrix3  operator*(double var);
	SciMatrix3 operator/(double var);
	SciMatrix3 operator+(double var);
	SciMatrix3 operator-(double var);

	SciMatrix3 operator=(const SciMatrix3 &matrix);
	bool operator ==(const SciMatrix3 &matrix);
public:
	void *pData;
};





class SCI_DLL_EXPORTS SciMatrix4
{
public:
	SciMatrix4();
	SciMatrix4(const SciMatrix4&);
	SciMatrix4(double m00, double m01, double m02,  double m03,
				double m10, double m11, double m12, double m13,
				double m20, double m21, double m22, double m23,
				double m30, double m31, double m32, double m33);
	~SciMatrix4();


public:
	double Norm() const;
	double Determinant() const;
	SciMatrix4 Inverse() const;
	SciMatrix4 Transposed() const;
	const double* Data() const;
	double Value(int row, int col) const;
	void Replace(int row, int col, double var);


	SciMatrix4  operator* (const SciMatrix4 &matrix);
	SciMatrix4  operator+ (const SciMatrix4 &matrix);
	SciMatrix4  operator- (const SciMatrix4 &matrix);
	SciMatrix4  operator*(double var);
	SciMatrix4 operator/(double var);
	SciMatrix4 operator+(double var);
	SciMatrix4 operator-(double var);
	SciMatrix4 operator=(const SciMatrix4 &matrix);
	bool operator ==(const SciMatrix4 &matrix);
public:
	void* pData;
};


class SCI_DLL_EXPORTS SciQuaternion
{
public:
	SciQuaternion();
	SciQuaternion(double _w, SciVector3d &_v);
	SciQuaternion(const SciQuaternion &m_quaternion);
	~SciQuaternion();
public:
	void GenQuaternion(SciVector3d &axis, double angle);//旋转轴 +旋转角度
	void GenQuaternion(SciVector3d &srcVector, SciVector3d &dstVector);//起始姿态
	void GenQuaternion(const SciMatrix3 &dstMatrix);
	void GetAxisAngle(SciVector3d *axis, double *angle);
	void TransformDirection(SciVector3d &srcDirection, SciVector3d *dstDirection);
	void GetTransMatrix(SciMatrix3 *dstMatrix);
	bool Equals(const SciQuaternion &srcQuaternion, double tolerance);
	void SLERP(SciQuaternion &q, double theta, SciQuaternion *dstQ);
	void LERP(SciQuaternion &q, double theta, SciQuaternion *dstQ);

	void FormatQuaterion();
	bool IsValid();
	SciQuaternion Conjugate();
	SciQuaternion Inverse();
	double Norm() const;
	double Dot(SciQuaternion &q);
	SciQuaternion Normalized();


	void operator = (const SciQuaternion &srcQuaterion);
	SciQuaternion operator +(SciQuaternion &srcQuaternion);
	SciQuaternion operator -(SciQuaternion &srcQuaternion);
	SciQuaternion operator *(SciQuaternion &srcQuaternion);
	SciQuaternion operator /(SciQuaternion &srcQuaternion);
	SciQuaternion operator *(double value);
	SciQuaternion operator /(double value);



public:
	double w;//实部
	SciVector3d v;//对应三个虚部的系数
};

class SCI_DLL_EXPORTS SciDualQuaternion
{
public:
	SciDualQuaternion();
	SciDualQuaternion(const SciQuaternion &real,const SciQuaternion &dual);
	SciDualQuaternion(const SciDualQuaternion &m_quaternion);
	~SciDualQuaternion();
public:

	SciDualQuaternion Conjugate();
	double Norm()const;
	SciDualQuaternion Normalized();
	double Dot(SciDualQuaternion &dq);
	void SLERP(SciDualQuaternion &q, double theta, SciDualQuaternion *dstQ);
	void LERP(SciDualQuaternion &q, double theta, SciDualQuaternion *dstQ);
	void GenDualQuaternion(SciVector3d &axis, double angle,  SciVector3d &axisMoment, double trans);
	void GenDualQuaternion(SciQuaternion &r,   SciVector3d &t);

	void GenDualQuaternion(const SciMatrix4 &pose);
	void GetTransformMatrix(SciMatrix4 *dstPose);
	void GetRotateTrans(SciQuaternion *q, SciVector3d *t);
	void GetScrew(SciVector3d *axis, double *angle, SciVector3d *axisMoment, double *trans);
	void TransformPoint(SciVector3d &srcPoint, SciVector3d *dstPoint);
	bool IsValid();
	
	void operator =(const SciDualQuaternion &srcDualQuaternion);
	SciDualQuaternion operator +(SciDualQuaternion &srcDualQuaternion);
	SciDualQuaternion operator -(SciDualQuaternion &srcDualQuaternion);
	SciDualQuaternion operator *(SciDualQuaternion &srcDualQuaternion);

	SciDualQuaternion operator *(double value);
	SciDualQuaternion operator /(double value);

public:
	SciQuaternion real;
	SciQuaternion dual;
};

class SCI_DLL_EXPORTS Sci3DRect
{
public:
	Sci3DRect();
	Sci3DRect(const Sci3DRect &_rect);
	Sci3DRect(const SciVector3d& _center, const SciVector3d& _angle, double width, double height);
	~Sci3DRect();

	double Width()const;
	double Height()const;
	SciVector3d Center();
	SciVector3d Angle();
	bool IsValid();
	Sci3DRect& operator= (const Sci3DRect &_rect);

public:
	double m_width;
	double m_height;
	SciVector3d m_center;
	SciVector3d m_angle;
};

class SCI_DLL_EXPORTS Sci3DBox
{
public:
	Sci3DBox();
	Sci3DBox(const Sci3DBox &_box);
	Sci3DBox(const SciVector3d& _size, const SciMatrix4& _attitudeMatrix); //长宽高+姿态矩阵
	Sci3DBox(const SciVector3d& _center, const SciVector3d& _angle, const SciVector3d& _size); //中心+长宽高+旋转角度
	~Sci3DBox();
public:
	void FromCorner(const SciVector3d& _minCorner, const SciVector3d& _maxCorner);//根据两个点生成正box
	bool IsValid();
	SciVector3d Size();
	SciVector3d Center();
	SciVector3d Angle();
	SciMatrix4 GetAttributeMatrix();
	long SetAttributeMatrix(const SciMatrix4& _pose);
	SciVector3d DirectionX();
	SciVector3d DirectionY();
	SciVector3d DirectionZ();
	SciVector3d MinCorner();
	SciVector3d MaxCorner();
	double Volume()const;

	void operator =(const Sci3DBox&_box);
	bool operator==(const Sci3DBox& box) const;
public:
	SciVector3d m_center; //中心
	SciVector3d m_size; //长宽高
	SciVector3d m_angle; //绕x轴y轴和z轴旋转的角度
};

class SCI_DLL_EXPORTS Sci3DSphere
{
public:
	Sci3DSphere();
	Sci3DSphere(const Sci3DSphere &_sphere);
	Sci3DSphere(const SciVector3d& _center, double _radius);
	~Sci3DSphere();
public:
	bool IsValid();
	SciVector3d Center();
	double Radius()const;
	double Volumn()const;
	void operator= (const Sci3DSphere &);
	bool operator== (const Sci3DSphere &_sphere) const ;
public:
	SciVector3d m_center;
	double m_radius;
};
class SCI_DLL_EXPORTS Sci3DTube
{
public:
	Sci3DTube();
	Sci3DTube(const Sci3DTube &_tube);
	Sci3DTube(const SciVector3d& _center, const SciVector3d& _direction, double _innerRadius, double _outerRadius, double _startAngle,double _spanAngle,double _height);
	~Sci3DTube();
public:
	SciVector3d Center();
	SciVector3d Direction();
	double OuterRadius()const;
	double InnerRadius()const;
	double StartAngle()const;
	double SpanAngle()const;
	double Height()const;
	bool IsValid();
	Sci3DTube& operator= (const Sci3DTube &_tube);
public:
	SciVector3d m_center;
	SciVector3d m_direction;
	double m_innerRadius;
	double m_outerRadius;
	double m_startAngle;
	double m_spanAngle;
	double m_height;
};
class SCI_DLL_EXPORTS Sci3DCone
{
public:
	Sci3DCone();
	Sci3DCone(const Sci3DCone&_cylinder);
	Sci3DCone(const SciVector3d& _center, const SciVector3d& _direction, double _radius, double _height, double _startAngle, double _spanAngle);
	~Sci3DCone();
public:
	SciVector3d Center();
	SciVector3d Direction();
	double Radius()const;
	double Height()const;
	double StartAngle()const;
	double SpanAngle()const;
	bool IsValid();
	void operator= (const Sci3DCone&_cone);
public:
	SciVector3d m_center;
	SciVector3d m_direction;
	double m_radius;
	double m_height;
	double m_startAngle;
	double m_spanAngle;
};
class SCI_DLL_EXPORTS Sci3DEllipticCylinder
{
public:
	Sci3DEllipticCylinder();
	Sci3DEllipticCylinder(const Sci3DEllipticCylinder &_ellipticCylinder);
	Sci3DEllipticCylinder(const SciVector3d& _center, const SciVector3d& _angle, double _ra, double _rb, double _height);
	~Sci3DEllipticCylinder();
public:
	SciVector3d Center();
	SciVector3d Angle();
	double RadiusA()const;
	double RadiusB()const;
	double Height()const;
	bool IsValid();
	void operator= (const Sci3DEllipticCylinder&_ellipticCylinder);
public:
	SciVector3d m_center;
	SciVector3d m_angle;
	double m_radiusA;
	double m_radiusB;
	double m_height;
};
class SCI_DLL_EXPORTS Sci3DTorus
{
public:
	Sci3DTorus();
	Sci3DTorus(const Sci3DTorus &_torus);
	Sci3DTorus(const SciVector3d& _center, const SciVector3d &_angle, double innerRadius, double outerRadius, double startAngle, double spanAngle, Sci3DTorusType type);
	~Sci3DTorus();

	double InnerRadius()const;
	double OuterRadius()const;
	double StartAngle()const;
	double SpanAngle()const;
	Sci3DTorusType Type()const;
	SciVector3d Center();
	SciVector3d Angle();
	bool IsValid();
	void operator= (const Sci3DTorus &_torus);

public:
	double m_innerRadius;
	double m_outerRadius;
	double m_startAngle;
	double m_spanAngle;
	Sci3DTorusType m_type;
	SciVector3d m_center;
	SciVector3d m_angle;
};
class SCI_DLL_EXPORTS Sci3DArc
{
public:
	Sci3DArc();
	Sci3DArc(const Sci3DArc &_arc);
	Sci3DArc(const SciVector3d &_center,const SciVector3d &_angle,double _radius,double startAngle,double spanAngle);
	~Sci3DArc();

	SciVector3d Center();
	SciVector3d Angle();
	double Radius()const;
	double StartAngle()const;
	double SpanAngle()const;
	bool IsValid();
	void operator= (const Sci3DArc &_arc);

public:
	double m_radius;
	double m_startAngle;
	double m_spanAngle;
	SciVector3d m_center;
	SciVector3d m_angle;

};

class SCI_DLL_EXPORTS Sci3DCylinder
{
public:
	Sci3DCylinder();
	Sci3DCylinder(const Sci3DCylinder &_cylinder);
	Sci3DCylinder(const SciVector3d& _center, const SciVector3d& _direction, double _radius, double _height);
	~Sci3DCylinder();
public:
	SciVector3d Center();
	SciVector3d Direction();
	double Radius()const;
	double Height()const;
	bool IsValid();
	void operator= (const Sci3DCylinder &_cylinder);
public:
	SciVector3d m_center;
	SciVector3d m_direction;
	double m_radius;
	double m_height;
};


class SCI_DLL_EXPORTS Sci3DPlane
{
public:
	Sci3DPlane();
	Sci3DPlane(const Sci3DPlane &_plane);
	Sci3DPlane(const SciVector3d& _point1, const SciVector3d& _point2, const SciVector3d& _point3);
	Sci3DPlane(const SciVector3d& _point, const SciVector3d& _normVector);
	~Sci3DPlane();
	bool IsValid();
	SciVector3d NormalVector();
	void operator= (const Sci3DPlane &_plane);

public:
	SciVector3d m_point;
	SciVector3d m_normVector;
};



class SCI_DLL_EXPORTS Sci3DLine
{
public:
	Sci3DLine();
	Sci3DLine(const Sci3DLine &_line);
	Sci3DLine(const SciVector3d &_point1, const SciVector3d &_point2, Sci3DLineType _type);
	
	~Sci3DLine();

public:
	bool IsValid();
	void operator = (const Sci3DLine& _line);
public:
	SciVector3d m_point1;
	SciVector3d m_point2;
	Sci3DLineType m_type;
};





class SCI_DLL_EXPORTS Sci3DLineSet
{
public:
	Sci3DLineSet();
	~Sci3DLineSet();
	Sci3DLineSet(const Sci3DLineSet& _lineSet);
	Sci3DLineSet(const SciVector3dArray& _vertex, const Sci3DIntArray& _line);
	Sci3DLineSet(double *VertexData, int VertexSize,int* lineData,int lineSize);

    void SetVertex(const SciVector3dArray& _vertex);
	void SetLine(const Sci3DIntArray& _line);
	void AppendVertex(const Sci3DLine& rhs);
	void AppendVertex(const SciVector3d &v1,const SciVector3d &v2);
	void AppendVertex(const SciVector3d &v);
	void AppendVertex(const double& x,const double& y,const double& z);
	void AppendLine(int v0,int v1);


	void ReplaceVetex(int index, SciVector3d& v);
	void ReplaceLine(int index,int v0,int v1);
	void Select(int index, Sci3DLine* rhs);
	void RemoveLine(int index);
	void Insert(int index, int v0,int v1);
	void SwapLine(int i, int j);
	int NumLine() const;
	int NumVertex() const;
	void Clear();
	Sci3DLineSet DeepCopy();
	double* VertexData();
	int* LineData();

	Sci3DLine operator [] (int index) const;
	Sci3DLine operator [] (int index);
	Sci3DLineSet &operator = (const Sci3DLineSet &rhs);

public:
	void *pData;
};

class SCI_DLL_EXPORTS Sci3DRegion
{
public:
	Sci3DRegion();
	Sci3DRegion(const Sci3DRegion& region);
	~Sci3DRegion();

public:
	void Append(const Sci3DLineSet& lineSet);
	int Length() const;
	Sci3DLineSet operator [] (int index) const;
	Sci3DLineSet& operator [] (int index);
	Sci3DRegion& operator = (const Sci3DRegion& region);
	
public:
	void* pData;
};


class SCI_DLL_EXPORTS Sci3DContour
{
public:
	Sci3DContour(void);
	Sci3DContour(const Sci3DContour &contour);
	~Sci3DContour(void);

public:
	Sci3DContour& operator = (const Sci3DContour &contour);
	int   Length() const;
	SciVector3dArray ToPointArray();
	void FromPointArray(const SciVector3dArray &pointArray);
	Sci3DContour DeepCopy();

public:
	void *pData;
};
class SCI_DLL_EXPORTS Sci3DContourArray
{
public:
	Sci3DContourArray(void);
	Sci3DContourArray(const Sci3DContourArray &Sci3DContourArray);
	~Sci3DContourArray(void);

public:
	int Length() const;
	void Append(Sci3DContour &contour);
	void Append(Sci3DContourArray &contourArray);
	void Remove(int index);
	void Select(int index, Sci3DContour *contour) const;
	void Replace(int index, Sci3DContour &contour);
	void Insert(int index, Sci3DContour &contour);
	void Clear();
	void Swap(int i, int j);

public:
	Sci3DContour operator [] (int index) const;
	Sci3DContourArray& operator = (const Sci3DContourArray &contour);

	

public:
	void *pData;
};

class SCI_DLL_EXPORTS Sci3DCircle
{
public:
	Sci3DCircle();
	Sci3DCircle(const Sci3DCircle &_circle);
	Sci3DCircle(const SciVector3d &center, const SciVector3d& normalVector, double radius);
	~Sci3DCircle();
public:
	bool IsValid();
	SciVector3d Center();
	SciVector3d NormalVector();
	double Radius()const;
	void operator= (const Sci3DCircle &_circle);
public:
	SciVector3d m_center;
	SciVector3d m_normalVector;
	double m_radius;
};
class SCI_DLL_EXPORTS Sci3DEllipse
{
public:
	Sci3DEllipse(); 
	Sci3DEllipse(const Sci3DEllipse& _ellipse);
	Sci3DEllipse(const SciVector3d& _center, const SciVector3d& _angle, double ra, double rb);
	~Sci3DEllipse();

	double RadiusA()const;
	double RadiusB()const;
	SciVector3d Center();
	SciVector3d Angle();
	bool IsValid();
	Sci3DEllipse& operator= (const Sci3DEllipse& _ellipse);

public:
	double m_radiusA;
	double m_radiusB;
	SciVector3d m_center;
	SciVector3d m_angle;

};
class SCI_DLL_EXPORTS Sci3DEllipsoid
{
public:
	Sci3DEllipsoid();
	Sci3DEllipsoid(const Sci3DEllipsoid &_ellipsoid);
	Sci3DEllipsoid(const SciVector3d& _size, const SciMatrix4& _attitudeMatrix); 
	Sci3DEllipsoid(const SciVector3d& _center, const SciVector3d& _angle, const SciVector3d& _size); 
	~Sci3DEllipsoid();
public:
	bool IsValid();
	SciVector3d Size();
	SciVector3d Center();
	SciVector3d Angle();
	SciMatrix4 GetAttributeMatrix();
	bool SetAttributeMatrix(const SciMatrix4& _pose);
	SciVector3d DirectionX();
	SciVector3d DirectionY();
	SciVector3d DirectionZ();
	
	Sci3DEllipsoid& operator =(const Sci3DEllipsoid &_ellipsoid);
	
public:
	SciVector3d m_center; 
	SciVector3d m_size; 
	SciVector3d m_angle; 
};

class SCI_DLL_EXPORTS Sci3DTriangle
{
public:
	Sci3DTriangle();
	Sci3DTriangle(const Sci3DTriangle &_triangle);
	Sci3DTriangle(const SciVector3d &p1, const SciVector3d &p2, const SciVector3d &p3);
	~Sci3DTriangle();

	bool IsValid();

	void operator = (const Sci3DTriangle& _triangle);

public:
	SciVector3d m_p1;
	SciVector3d m_p2;
	SciVector3d m_p3;
};


class SCI_DLL_EXPORTS Sci3DROI
{
public:
	Sci3DROI();
	Sci3DROI(const Sci3DROI &ROI);
	~Sci3DROI();
	//void From3DShape(const Sci3DShape &shape);
public:
	void Gen3DPoint(SciVector3d &point);
	void Gen3DLine(SciVector3d &_point1, SciVector3d &_point2,Sci3DLineType _type);
	void Gen3DCircle(SciVector3d &center, SciVector3d &normalVector, double radius);
	void Gen3DPlane(SciVector3d &point, SciVector3d &normVector);
	void Gen3DEllipse(SciVector3d& _center, SciVector3d& _angle, double ra, double rb);
	void Gen3DRect(SciVector3d& _center, SciVector3d& _angle, double width, double height);
	void Gen3DTorus(SciVector3d& _center, SciVector3d& _angle, double innerRadius, double outerRadius, double startAngle, double spanAngle, Sci3DTorusType type);
	void Gen3DArc(SciVector3d& _center, SciVector3d& _angle, double radius, double startAngle, double spanAngle);
	void Gen3DTriangle(SciVector3d &p1, SciVector3d &p2, SciVector3d &p3);
	void Gen3DPolygon(SciVector3dArray &points);
	void Gen3DBox(SciVector3d &center, SciVector3d &angle, SciVector3d &size);
	void Gen3DSphere(SciVector3d &center, double radius);
	void Gen3DCylinder(SciVector3d &center, SciVector3d &direction, double radius, double height);
	void Gen3DEllipsoid(SciVector3d &center, SciVector3d &angle, SciVector3d &size);
	void Gen3DTube(SciVector3d& _center, SciVector3d& _direction, double _innerRadius, double _outerRadius, double _startAngle, double _spanAngle, double _height);
	void Gen3DIrregular(Sci3DLineSet& _lineSet);
	void Gen3DCone(SciVector3d& _center, SciVector3d& _direction, double _radius, double _height, double _startAngle, double _spanAngle);
	void Gen3DEllipticCylinder(SciVector3d& _center, SciVector3d& _angle, double _ra, double _rb, double _height);

	bool Get3DPoint(SciVector3d *point);
	bool Get3DLine(SciVector3d *_point1, SciVector3d *_point2, Sci3DLineType* _type);
	//bool Get3DLineSegment(SciVector3d *startPoint, SciVector3d *endPoint);
	bool Get3DCircle(SciVector3d *center, SciVector3d *normalVector, double *radius);
	bool Get3DPlane(SciVector3d *point, SciVector3d *normVector);
	bool Get3DEllipse(SciVector3d *_center, SciVector3d* _angle, double* ra, double* rb);
	bool Get3DRect(SciVector3d *_center, SciVector3d* _angle, double* width, double* height);
	bool Get3DTorus(SciVector3d *_center, SciVector3d *_angle, double *innerRadius, double *outerRadius, double *startAngle, double *spanAngle, Sci3DTorusType *type);
	bool Get3DArc(SciVector3d *_center, SciVector3d *_angle, double *radius, double *startAngle, double *spanAngle);
	bool Get3DTriangle(SciVector3d *p1, SciVector3d *p2, SciVector3d *p3);
	bool Get3DPolygon(SciVector3dArray *points);
	bool Get3DBox(SciVector3d *center, SciVector3d *angle, SciVector3d *size);
	bool Get3DSphere(SciVector3d *center, double *radius);
	bool Get3DCylinder(SciVector3d *center, SciVector3d *direction, double *radius, double *height);
	bool Get3DEllipsoid(SciVector3d *center, SciVector3d *angle, SciVector3d *size);
	bool Get3DTube(SciVector3d* _center, SciVector3d* _direction, double* _innerRadius, double* _outerRadius, double* _startAngle, double* _spanAngle, double* _height);
	bool Get3DCone(SciVector3d* _center, SciVector3d* _direction, double* _radius, double* _height, double* _startAngle, double* _spanAngle);
	bool Get3DEllipticCylinder(SciVector3d* _center, SciVector3d* _angle, double* _ra, double* _rb, double* _height);
	bool Get3DIrregular(Sci3DLineSet* _lineSet);


	Sci3DROIType ROIType3D() const;
	Sci3DROI &operator = (const Sci3DROI &ROI);
public:
	void *pData;
};



class SCI_DLL_EXPORTS Sci3DShape
{
public:
	Sci3DShape();
	Sci3DShape(const Sci3DShape &Shape);
	~Sci3DShape();
	void From3DROI(const Sci3DROI& roi);
	void To3DROI(Sci3DROI* roi);
public:
	void Gen3DPoint(SciVector3d &point);
	void Gen3DLine(SciVector3d &_point1, SciVector3d &_point2,Sci3DLineType _type);
	void Gen3DCircle(SciVector3d &center, SciVector3d &normalVector, double radius);
	void Gen3DPlane(SciVector3d &point, SciVector3d &normVector);
	void Gen3DEllipse(SciVector3d& _center, SciVector3d& _angle, double ra, double rb);
	void Gen3DRect(SciVector3d& _center, SciVector3d& _angle, double width, double height);
	void Gen3DTorus(SciVector3d& _center, SciVector3d& _angle, double innerRadius, double outerRadius, double starAngle, double spanAngle,Sci3DTorusType type);
	void Gen3DArc(SciVector3d& _center, SciVector3d& _angle, double radius, double startAngle, double spanAngle);
	void Gen3DTriangle(SciVector3d &p1, SciVector3d &p2, SciVector3d &p3);
	void Gen3DPolygon(SciVector3dArray &points);
	void Gen3DBox(SciVector3d &center, SciVector3d &angle, SciVector3d &size);
	void Gen3DSphere(SciVector3d &center, double radius);
	void Gen3DCylinder(SciVector3d &center, SciVector3d &direction, double radius, double height);
	void Gen3DEllipsoid(SciVector3d &center, SciVector3d &angle, SciVector3d &size);
	void Gen3DTube(SciVector3d& _center, SciVector3d& _direction, double _innerRadius, double _outerRadius,double _startAngle,double _spanAngle, double _height);
	void Gen3DCone(SciVector3d& _center, SciVector3d& _direction, double _radius, double _height, double _startAngle, double _spanAngle);
	void Gen3DEllipticCylinder(SciVector3d& _center, SciVector3d& _angle, double _ra, double _rb, double _height);
	void Gen3DAnyShape(Sci3DLineSet& _lineSet);

	bool Get3DPoint(SciVector3d *point);
	bool Get3DLine(SciVector3d *_point1, SciVector3d *_point2, Sci3DLineType* _type);
	bool Get3DCircle(SciVector3d *center, SciVector3d *normalVector, double *radius);
	bool Get3DPlane(SciVector3d *point, SciVector3d *normVector);
	bool Get3DEllipse(SciVector3d *_center, SciVector3d* _angle, double* ra, double* rb);
	bool Get3DRect(SciVector3d *_center, SciVector3d* _angle, double* width, double* height);
	bool Get3DTorus(SciVector3d *_center, SciVector3d *_angle, double *innerRadius, double *outerRadius, double *startAngle, double *spanAngle, Sci3DTorusType *type);
	bool Get3DArc(SciVector3d *_center, SciVector3d *_angle, double *radius, double *startAngle, double *spanAngle);
	bool Get3DTriangle(SciVector3d *p1, SciVector3d *p2, SciVector3d *p3);
	bool Get3DPolygon(SciVector3dArray *points);
	bool Get3DBox(SciVector3d *center, SciVector3d *angle, SciVector3d *size);
	bool Get3DSphere(SciVector3d *center, double *radius);
	bool Get3DCylinder(SciVector3d *center, SciVector3d *direction, double *radius, double *height);
	bool Get3DEllipsoid(SciVector3d *center, SciVector3d *angle, SciVector3d *size);
	bool Get3DTube(SciVector3d* _center, SciVector3d* _direction, double* _innerRadius, double* _outerRadius, double* _startAngle, double* _spanAngle, double* _height);
	bool Get3DCone(SciVector3d* _center, SciVector3d* _direction, double* _radius, double* _height, double* _startAngle, double* _spanAngle);
	bool Get3DEllipticCylinder(SciVector3d* _center, SciVector3d* _angle, double* _ra, double* _rb, double* _height);
	bool Get3DAnyShape(Sci3DLineSet* _lineSet);
	Sci3DShapeType ShapeType3D() const;
	Sci3DShape &operator = (const Sci3DShape &shape);

public:
	void *pData;
};

class SCI_DLL_EXPORTS Sci3DShapeArray
{
public:
	Sci3DShapeArray();
	Sci3DShapeArray(const Sci3DShapeArray& shapeArray);
	~Sci3DShapeArray();

public:
	void Add3DPoint(SciVector3d &point);
	void Add3DLine(SciVector3d &_point1, SciVector3d &_point2,Sci3DLineType _type);
	void Add3DCircle(SciVector3d &center, SciVector3d &normalVector, double radius);
	void Add3DPlane(SciVector3d &point, SciVector3d &normVector);
	void Add3DEllipse(SciVector3d& _center, SciVector3d& _angle, double ra, double rb);
	void Add3DRect(SciVector3d& _center, SciVector3d& _angle, double width, double height);
	void Add3DTorus(SciVector3d& _center, SciVector3d& _angle, double innerRadius, double outerRadius, double starAngle, double spanAngle, Sci3DTorusType type);
	void Add3DArc(SciVector3d& _center, SciVector3d& _angle, double radius, double startAngle, double spanAngle);
	void Add3DTriangle(SciVector3d &p1, SciVector3d &p2, SciVector3d &p3);
	void Add3DPolygon(SciVector3dArray &points);
	void Add3DBox(SciVector3d &center, SciVector3d &angle, SciVector3d &size);
	void Add3DSphere(SciVector3d &center, double radius);
	void Add3DCylinder(SciVector3d &center, SciVector3d &direction, double radius, double height);
	void Add3DEllipsoid(SciVector3d &center, SciVector3d &angle, SciVector3d &size);
	void Add3DTube(SciVector3d& _center, SciVector3d& _direction, double _innerRadius, double _outerRadius, double _startAngle, double _spanAngle, double _height);
	void Add3DCone(SciVector3d& _center, SciVector3d& _direction, double _radius, double _height, double _startAngle, double _spanAngle);
	void Add3DEllipticCylinder(SciVector3d& _center, SciVector3d& _angle, double _ra, double _rb, double _height);
	void Add3DAnyShape(Sci3DLineSet& _lineSet);

	void Insert(int index, const Sci3DShape& shape);
	void Remove(int index);
	void Replace(int index, const Sci3DShape& shape);
	int   Length() const;
	Sci3DShape operator [] (int index) const;
	Sci3DShape &operator [] (int index);
	Sci3DShapeArray operator = (const Sci3DShapeArray &shapeArray);
	void Clear();

public:
	void* pData;
};
class SCI_DLL_EXPORTS SciRangeImageArray
{
public:
	SciRangeImageArray();
	SciRangeImageArray(const SciRangeImageArray &rhs);
	~SciRangeImageArray();

public:
	void Append(const SciRangeImage& rhs);
	void Append(const SciRangeImageArray& rhs);
	void Remove(int index);
	void Replace(int index,SciRangeImage& rhs);
	void Select(int index,SciRangeImage* rhs);
	void Insert(int index,SciRangeImage& rhs);
	void Swap(int i, int j);
	int Length() const;
	void Clear();

	SciRangeImage operator [] (int index) const;
	SciRangeImage &operator [] (int index);
	SciRangeImageArray operator = (const SciRangeImageArray &rhs);
	
public:
	void *pData;
};

class SCI_DLL_EXPORTS SciPointCloudArray
{
public:
	SciPointCloudArray();
	SciPointCloudArray(const SciPointCloudArray &rhs);
	~SciPointCloudArray();

public:
	void Append(const SciPointCloud& rhs);
	void Append(const SciPointCloudArray& rhs);
	void Remove(int index);
	void Replace(int index, SciPointCloud& rhs);
	void Select(int index, SciPointCloud* rhs);
	void Insert(int index, SciPointCloud& rhs);
	void Swap(int i, int j);
	int Length() const;
	void Clear();

	SciPointCloud operator [] (int index) const;
	SciPointCloud &operator [] (int index);
	SciPointCloudArray operator = (const SciPointCloudArray &rhs);
	

public:
	void *pData;
};

class SCI_DLL_EXPORTS  SciTriangleMesh
{
public:
	SciTriangleMesh();
	SciTriangleMesh(const SciVector3dArray& vert , const Sci3DIntArray& face);

	SciTriangleMesh(const SciVector3dArray& vert, const Sci3DIntArray& face,
		const SciColorArray& vertColor, const SciColorArray& faceColor);

	SciTriangleMesh(const SciVector3dArray& vert, const Sci3DIntArray& face,
		const SciColorArray& vertColor, const SciColorArray& faceColor,
		const SciVector3dArray& vNormals, const SciVector3dArray& faceNormals);
	
	SciTriangleMesh(const SciTriangleMesh& rhs);
	~SciTriangleMesh();


	void SetVertices(const SciVector3dArray &vertices);
	void SetTriangles(const Sci3DIntArray &triangles);
	void SetVertexColors(const SciColorArray &colors);
	void SetTriangleColors(const SciColorArray &colors);

	void ReplaceVertex(int i, const SciVector3d& vertex);  ////set the i-th vertex
	void ReplaceTriangle(int triangleIndex, int vertexIndex0, int vertexIndex1, int vertexIndex2); ///set the i-th triangle index
	void ReplaceVertexColor(int i, SciColor& color);  ///set the i-th index
	void ReplaceTriangleColor(int i, SciColor& color);

	void Clear();
	void ClearVertices();
	void ClearTriangles();
	void ClearVertexColors();
	void ClearTriangleColors();
	void ClearVertexNormal();
	void ClearTriangleNormal();

	void SelectVertex(int i, SciVector3d* vertex);
	void SelectVertexNormal(int i, SciVector3d* normal);
	void SelectVertexColor(int i, SciColor* color);
	void SelectTriangle(int i, Sci3DTriangle* triangle);
	void SelectTriangle(int i, int* index1,int* index2,int* index3);
	void SelectTriangleNormal(int i, SciVector3d* normal);
	void SelectTriangleColor(int i, SciColor*color);
	
	
	
	int NumVertices() const;
	int NumTriangles() const;
	bool IsValidVertexColor() const;
	bool IsValidVertexNormal() const;
	bool IsValidTriangleColor() const;
	bool IsValidTriangleNormal() const;
	
	
	int NumValidVertices() const;
	int NumValidTriangles() const;


	bool IsValidTriangle(int i) const;
	bool IsValidVertex(int i) const;

	bool Append(const SciTriangleMesh& rhs); ////texture can not be merged
	SciTriangleMesh& operator = (const SciTriangleMesh& mesh);
	SciTriangleMesh DeepCopy();
	SciVector3dArray DeepCopyVertex();
	SciVector3dArray DeepCopyVertexNormal();
	SciColorArray DeepCopyVertexColor();
	Sci3DIntArray DeepCopyTriangle();
	SciVector3dArray DeepCopyTriangleNormal();
	SciColorArray DeepCopyTriangleColor();
	
	double* VertexData();
	double* VertexNormalData();
	unsigned char* VertexColorData();
	int* TriangleData();
	double* TriangleNormData();
	unsigned char* TriangleColorData();

	// 文件读写
	bool Load(const char* filePath, bool normal, bool color);
	bool Load(const wchar_t* filePath, bool normal, bool color);
	bool Save(const char* filePath, bool normal, bool color)const;
	bool Save(const wchar_t* filePath, bool normal, bool color)const;

	
private:
	////vertex information
	SciVector3dArray m_vertices; ////stored all the vertices
	SciVector3dArray m_vertexNormals; ////vertex normal cooresponding to vi
	SciColorArray m_vertexColors; ////vertex color cooresponding to vi
	
	////face information
	Sci3DIntArray m_indices;   ////stored the face information, f1 - v1, v2, v3; f2 - v4, v5, v6;...
	SciVector3dArray m_triangleNormals; /////face normals cooresponding to fi ==faceNum
	SciColorArray m_triangleColor; ////face color             
};

