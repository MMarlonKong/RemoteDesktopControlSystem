#pragma once

#include <WinSock2.h>
#include <cstdint>

class CServerSocket
{
public:
    // 获取唯一的服务器对象
    static CServerSocket& GetInstance();

    // 禁止复制和赋值
    CServerSocket(const CServerSocket&) = delete;
    CServerSocket& operator=(const CServerSocket&) = delete;

    bool InitSocket(std::uint16_t port = 9527);
    bool AcceptClient();

    int DealCommand();
    bool Send(const char* data, int length);
    void CloseClient();

private:
    // 构造和析构私有化，外部不能创建对象
    CServerSocket();
    ~CServerSocket();

private:
    bool m_wsaStarted = false;

    // 负责监听端口
    SOCKET m_serverSocket = INVALID_SOCKET;

    // 负责与已经连接的控制端通信
    SOCKET m_clientSocket = INVALID_SOCKET;
};


