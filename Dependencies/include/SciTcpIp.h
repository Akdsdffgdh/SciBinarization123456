// SciTcpIp.h : main header file for the SciTcpIp DLL
//

#pragma once
#ifndef __AFXWIN_H__
	#error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols


// CSciTcpIpApp
// See SciTcpIp.cpp for the implementation of this class
//

// class CSciTcpIpApp : public CWinApp
// {
// public:
// 	CSciTcpIpApp();
// 
// // Overrides
// public:
// 	virtual BOOL InitInstance();
// 
// 	DECLARE_MESSAGE_MAP()
// };


#ifndef __SCITCPIP_H__
#define __SCITCPIP_H__

#include <string>

class ISciTcpIpClient;
class ISciTcpIpServer;
class SciImage;


using namespace std;

#define  COM_EVENT_CONNECT	    1
#define  COM_EVENT_DISCONNECT	    2

namespace SCIMV{

class  SciTcpIpCom;

class ISciComLinstener
{
public:
    virtual void OnComEvent(SciTcpIpCom *pConn, int id, void* pData, int len) = 0;
};

class __declspec(dllexport) SciTcpIpCom
{
public:
		SciTcpIpCom(void);
		~SciTcpIpCom(void);

public:
		/************************************************************************
		Function：CreateConnection
		Description：创建TCPIP连接
		Input：
		isServer 
		是否作为服务端创建连接. ---true，作为服务端连接，---false，作为客户端连接
		comNumber
		连接的端口号。Socket端口号
		IPAddress
		连接端的ip地址。如本机地址作为服务器，该服务器ip地址可以是127.0.0.1
		Return： 返回true表示成功，false表示失败
		Others:	  创建连接过程中，先创建好服务端，然后创建客户端并连接服务端
		************************************************************************/
		bool CreateConnection(bool isServer, int comNumber, const char *IPAddress, int timeout=50);

		/************************************************************************
		Function：SendData
		Description：发送数据
		Input：
		data 
		发送的数据
		len
		数据长度
		Return： 返回发送有效数据的长度
		Others:	  可以发送含‘0’的数据
		************************************************************************/
		int	SendData(const char *data, int len);

		/************************************************************************
		Function：GetData
		Description：获取数据
		Input：
		data 
		获取的数据
		len
		数据长度
		Return： 返回获取有效数据的长度
		Others:	  可以发送含‘0’的数据
		************************************************************************/
		int	GetData(char *data, int len);

		/************************************************************************
		Function：SendImage
		Description：发送指定路径的图像
		Input：
		data 
		文件路径
		Return： false表示失败，否者表示成功
		Others:	  可以发送含‘0’的数据
		************************************************************************/
		bool SendImage(const char *filePath);

		/************************************************************************
		Function：GetImage
		Description：获取图像，另存一指定路径下
		Input：
		filePath 
		文件路径
		Return： false表示失败，否者表示成功
		Others:	  可以发送含‘0’的数据
		************************************************************************/
		bool GetImage(const char *filePath);

		/************************************************************************
		Function：SendImage
		Description：发送SciImage图像数据
		Input：
		image 
		发送的SciImage图像数据
		Return： false表示失败，否者表示成功
		Others:	 
		************************************************************************/
		bool SendImage(SciImage &image);

		/************************************************************************
		Function：GetImage
		Description：获取SciImage图像数据
		Input：
		image 
		获取的SciImage图像数据
		Return： false表示失败，否者表示成功
		Others:	  
		************************************************************************/
		bool GetImage(SciImage *image);

		/************************************************************************
		Function：SetRecvTimeout
		Description：设置接收数据的延迟时间
		Input：
		milliseconds 
		接收数据的延迟时间，单位毫秒
		Return： 返回true表示成功，false表示失败
		Others:	 该延迟必须在创建连接完成之后调用
		************************************************************************/
		bool SetRecvTimeout(int milliseconds);

		/************************************************************************
		Function：SetSendTimeout
		Description：设置发送数据的延迟时间
		Input：
		milliseconds 
		发送数据的延迟时间，单位毫秒
		Return：返回true表示成功，false表示失败
		Others:	 该延迟必须在创建连接完成之后调用
		************************************************************************/
		bool SetSendTimeout(int milliseconds);

		/************************************************************************
		Function：Disconnect
		Description：断开连接
		Input：
		Return： 返回true表示成功，false表示失败
		Others:	  可以发送含‘0’的数据
		************************************************************************/
		bool Disconnect(void);

		/************************************************************************
		Function：IsConnected
		Description：判断创建连接之后，是否有客户端和服务端已经连接
		Input：
		Return： 返回true表示已经有服务端和客户端连接，否则还没有配对连接
		Others:	  
		************************************************************************/
		bool IsConnected()const;

		bool ClearRecvBuffer();

		void EnableTimeoutBlock(bool bState);

		bool GetInfo(string& hostip, long& hostport, string& remoteip, long& remoteport);

		void RegisterListener(ISciComLinstener* pListener);

public:
	bool m_IsServer;
	ISciComLinstener * m_pListener;

private:
	void* m_pTcp;

	//本地IP和端口
	string m_hostIP;
	long   m_hostPort;
	//远端IP和端口
	string m_remoteIP;
	long   m_remotePort;

};


////////////////////////////////////////////////////////////////////////////////////////////ZP0927
class _declspec(dllexport) SciTCPIPArray
{
public:
		SciTCPIPArray(void);
		SciTCPIPArray(const SciTCPIPArray& TCPArray);
		~SciTCPIPArray(void);

public:
		int Length() const;
		void Append(SciTcpIpCom& tcp);
		void Append(SciTCPIPArray& TCPArray);
		void Remove(int index);
		void Select(int index, SciTcpIpCom** tcp) const;
		void Replace(int index, SciTcpIpCom& tcp);
		void Insert(int index, SciTcpIpCom& tcp);
		void Clear();
		void Swap(int i, int j);

public:
		SciTcpIpCom* operator [] (int index) const;
		SciTCPIPArray& operator = (const SciTCPIPArray& TCPArray);

public:
		void*  m_pData;
};

extern "C" __declspec(dllexport) void SciTcpIpInitLib();
extern "C" __declspec(dllexport) void SciTcpIpUnInitLib();
}




#endif // __SCITCPIP_H__