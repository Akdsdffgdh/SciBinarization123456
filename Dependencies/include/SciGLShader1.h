#pragma once
#include <windows.h>
#include <osg/StateSet>
#include <osg/Program>
#include <osg/Uniform>
#include <osg/GL>
#include <vector>
#include <string>

#ifdef __linux__
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#elif _WIN32
#define SCI_DLL_EXPORTS __declspec(dllexport)
#elif _WIN64
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif

using namespace osg;
using namespace std;


enum ShaderType
{
	Vert = 0,
	Frag,
	Geom
};

struct ShaderPara
{
	osg::ref_ptr<osg::Program> _program;
	std::vector<osg::ref_ptr<osg::Uniform>> _uniform;
};


class SCI_DLL_EXPORTS ShaderFile
{
public:	
	ShaderFile();
	~ShaderFile();
	std::map<std::string, std::vector<std::string>> _nameFileMap;
	std::map<std::string, std::map<std::string, std::vector<float>>> _nameUniformMap;

private:
	void initialze();

private:
	//std::string _glassvert;
	//std::string _glassfrag;
	//std::string _xrayvert;
	//std::string _xrayfrag;
	//std::string _phongvert;
	//std::string _phongfrag;
	//std::string _pointSpritevert;
	//std::string _pointSpritefrag;
};

class SCI_DLL_EXPORTS SciGLShaderAlg
{

public:
	SciGLShaderAlg(osg::ref_ptr<osg::StateSet>& stateSet, std::string& shaderName);
	~SciGLShaderAlg();


	long setStateSet(osg::ref_ptr<osg::StateSet>& stateSet, std::string& shaderName);
	void getStateSet(osg::ref_ptr<osg::StateSet>& stateSet) { stateSet = _stateSet; };
	void getShaderName(std::string& shaderName) { shaderName = _shaderName; };
	long changeUniformValue(std::string& name, std::vector<float>& value);
	bool isReady() { return _isReady; };

private:
	long update();


private:		
	osg::ref_ptr<osg::StateSet> _stateSet;
	std::map<std::string, ShaderPara> _shaderParasMap;
	std::string _shaderName = "";
	bool _isReady = false;
};



//ShaderFile _shaderFile; // depracate : occupy cache