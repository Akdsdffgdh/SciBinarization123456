#ifndef SCIMULTILANGUAGE_H
#define SCIMULTILANGUAGE_H
#include <string>


namespace SCIMV{
	class __declspec(dllexport) SciMultiLanguage
	{
	public:
		SciMultiLanguage(void);
		virtual ~SciMultiLanguage(void);

		/**********************************************************************************************
		Function: SelectLanguage
		Description : 选择语言，并找到Language目录下对应语言的配置文件，保存路径
		Input:
		LanguageType	所切换的语种		LanguageType = 1033，表示英文，LanguageType = 2052，表示中文。
		Return		: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long SelectLanguage(int LanguageType);


		/**********************************************************************************************
		Function: DynamicLoadString
		Description : 动态加载字符串
		Parameters:
		Input:
		stringID		要加载的字符串ID，主要用于加载控件的item及弹出警告框等
		sectionName		语言资源文件中对应的段落名
		Output:
		stringValue		需返回的字符串
		Return		: 成功返回SCI_OK，其他返回值见错误码。
		**********************************************************************************************/
		long DynamicLoadString(const char *stringID, const char *sectionName, std::wstring *stringValue);
		long DynamicLoadString(const char* StringID, const char* LibraryName, wchar_t *StringValue);
	private:
		void *pData;
	};

}

#endif // SCIMULTILANGUAGE_H
