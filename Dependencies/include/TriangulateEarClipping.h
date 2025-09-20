#pragma once
// 图形 划分多边形威三角形
#ifdef __linux__
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#elif _WIN32
#define SCI_DLL_EXPORTS __declspec(dllexport)
#elif _WIN64
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif

//#include <limits>
#include <math.h>
#include <vector>

using namespace std;

class Point;
class EarClipping;
class Triangle;

typedef std::vector<Point> PolygonVerticeArray; // cycle path 
typedef std::vector<Triangle> TriangleSet; 

class SimplePolygon;
class EarClipping;
class PolygonSort;


class SCI_DLL_EXPORTS SimplePolygon
{
public:
	SimplePolygon() {};
	SimplePolygon(PolygonVerticeArray& polygonVtxs);
	~SimplePolygon();


	long initialize();
	bool getPolygonVertices(PolygonVerticeArray& polygonVtxs);
	bool isReady() { return _isReady; };
	void setPolygonVertices(PolygonVerticeArray& polygonVtxs);
	void setReadyFlag(bool flag);

private:
	// checking whether the Polygon is a Simple Polygon
	long checkPolygon(PolygonVerticeArray& polygonVtxs);



private:
	PolygonVerticeArray _polygonVtxs;
	int _isReady = false;
};


class SCI_DLL_EXPORTS EarClipping
{
public:
	EarClipping(SimplePolygon& polygon);
	~EarClipping();

	long initialize();
	bool getTriangles(TriangleSet& triangles);


private:
	long triangulateEC(const PolygonVerticeArray& polygonVtxs, TriangleSet& triangles);


private:
	SimplePolygon _polygon;
	PolygonVerticeArray _polygonVtxs;
	TriangleSet _triangles;

	bool _isPolygonReady = false;
	int _isReady = false;
};


class SCI_DLL_EXPORTS PolygonSort
{
public:
	PolygonSort(PolygonVerticeArray& polygonVtxs);
	~PolygonSort();


	long initialize();
	bool getSimplePolygons(std::vector<SimplePolygon>& simplePolygons);
	bool isReady() { return _isReady; };

private:	
	long polygonSort(PolygonVerticeArray& polygonVtxs, std::vector<SimplePolygon> simplePolygons);

private:
	PolygonVerticeArray _polygonVtxs;
	std::vector<SimplePolygon> _simplePolygons;
	int _isReady = false;
};


class Point
{
public:
	Point() { _v[0] = 0.0; _v[1] = 0.0; _v[2] = 0.0; };
	Point(double x, double y, double z) { _v[0] = x; _v[1] = y; _v[2] = z; }
	~Point() {}

	typedef double value_type;
	enum { num_components = 3 };
	double _v[3];
	

	inline void operator = (const Point& v) { _v[0] = v._v[0]; _v[1] = v._v[1]; _v[2] = v._v[2]; }
	inline bool operator == (const Point& v) const { return (std::abs(_v[0] - v._v[0]) < limits_epsilon) && (std::abs(_v[1] - v._v[1]) < limits_epsilon) && (std::abs(_v[2] - v._v[2]) < limits_epsilon); }
	inline bool operator != (const Point& v) const { return (std::abs(_v[0] - v._v[0]) >= limits_epsilon) || (std::abs(_v[1] - v._v[1]) >= limits_epsilon) || (std::abs(_v[2] - v._v[2]) >= limits_epsilon); }
	inline value_type* ptr() { return _v; }

	inline value_type& operator [] (int i) { return _v[i]; }
	inline value_type operator [] (int i) const { return _v[i]; }


private:
	const float limits_epsilon = 1e-5;

};


class Vec3d
{
public:
	Vec3d() { _v[0] = 0.0; _v[1] = 0.0; _v[2] = 0.0; };
	Vec3d(double x, double y, double z) { _v[0] = x; _v[1] = y; _v[2] = z; }
	~Vec3d() {}

	typedef double value_type;
	enum { num_components = 3 };
	double _v[3];

	inline void operator = (const Vec3d& v) { _v[0] = v._v[0]; _v[1] = v._v[1]; _v[2] = v._v[2]; }
	inline value_type* ptr() { return _v; }
	inline value_type& operator [] (int i) { return _v[i]; }
	inline value_type operator [] (int i) const { return _v[i]; }
	inline double length() { return sqrt(_v[0] * _v[0] + _v[1] * _v[1] + _v[2] * _v[2]); };
	inline const Vec3d operator ^ (const Vec3d& rhs) const // cross dot
	{
		return Vec3d(_v[1] * rhs._v[2] - _v[2] * rhs._v[1],
			_v[2] * rhs._v[0] - _v[0] * rhs._v[2],
			_v[0] * rhs._v[1] - _v[1] * rhs._v[0]);
	}
	inline value_type normalize()
	{
		value_type norm = Vec3d::length();
		if (norm>0.0)
		{
			value_type inv = 1.0 / norm;
			_v[0] *= inv;
			_v[1] *= inv;
			_v[2] *= inv;
		}
		return(norm);
	}
	inline value_type operator * (const Vec3d& rhs) const
	{
		return _v[0] * rhs._v[0] + _v[1] * rhs._v[1] + _v[2] * rhs._v[2];
	}
	inline const Vec3d operator + (const Vec3d& rhs) const
	{
		return Vec3d(_v[0] + rhs._v[0], _v[1] + rhs._v[1], _v[2] + rhs._v[2]);
	}
};


class Triangle
{
public:
	Triangle() { _v[0] = 0; _v[1] = 0; _v[2] = 0; };
	Triangle(unsigned int p0, unsigned int p1, unsigned int p2) { _v[0] = p0; _v[1] = p1; _v[2] = p2; }
	~Triangle() {}

	typedef unsigned int value_type;
	enum { num_components = 3 };
	value_type _v[3];

	inline void operator = (const Triangle& v) { _v[0] = v._v[0]; _v[1] = v._v[1]; _v[2] = v._v[2]; }
	inline bool operator == (const Triangle& v) const { return _v[0] == v._v[0] && _v[1] == v._v[1] && _v[2] == v._v[2]; }
	inline bool operator != (const Triangle& v) const { return _v[0] != v._v[0] || _v[1] != v._v[1] || _v[2] != v._v[2]; }
	inline value_type* ptr() { return _v; }

	inline value_type& operator [] (int i) { return _v[i]; }
	inline value_type operator [] (int i) const { return _v[i]; }

};


