#pragma once
//#include "Export.h"
#include <osg/Geometry>
#include <vector>

#pragma once


#ifdef __linux__
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#elif _WIN32
#define SCI_DLL_EXPORTS __declspec(dllexport)
#elif _WIN64
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif


using namespace osg;
using namespace std;


typedef std::vector<unsigned int> Face;
typedef std::vector<Face> FaceSet;
typedef std::vector<float> PointsArray;

class SCI_DLL_EXPORTS SciTrimeshFromLines
{

public:
	SciTrimeshFromLines(osg::ref_ptr<osg::Vec3Array>& ptrVertices, osg::ref_ptr<osg::UIntArray>& ptrLines);
	~SciTrimeshFromLines();

	long initialize();
	bool getTrimesh(osg::ref_ptr<osg::UIntArray>& ptrTrimesh);
	void getTriangleFace(FaceSet& faceTri) { faceTri = _faceTri; };
	void getPolygonFace(FaceSet& facePoly) { facePoly = _facePoly; }; // edgeNum > 3, vertexNum > 3 
	


private:
	long enumFace(osg::ref_ptr<osg::Vec3Array>& ptrVertices, const osg::ref_ptr<osg::UIntArray>& ptrLines, FaceSet& facePoly, FaceSet& faceTri);
	long trimeshing(const FaceSet& polyFaces, const FaceSet& triFaces, const osg::ref_ptr<osg::Vec3Array>& ptrVertices, osg::ref_ptr<osg::UIntArray>& ptrTrimesh);




private:
	osg::ref_ptr<osg::Vec3Array> _ptrVertices;
	osg::ref_ptr<osg::UIntArray> _ptrLines;
	osg::ref_ptr<osg::UIntArray> _ptrTrimesh;
	FaceSet _facePoly;
	FaceSet _faceTri;

	int _isReady = false;
};
























//#include <osg/Array>
//#include <vector>
//
//#include "EnumChordlessCycle.h"

//using namespace std;
//using namespace osg;
