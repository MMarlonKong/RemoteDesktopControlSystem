#pragma once

#include <WinSock2.h>
#include <cstdint>

class CServerSocket
{
public:
    CServerSocket();
    ~CServerSocket();

    bool InitSocket(std::uint16_t port = 9527);
    bool AcceptClient();

    int DealCommand();
    bool Send(const char* data, int length);
    void CloseClient();

private:
    bool m_wsaStarted = false;

    // 负责监听端口
    SOCKET m_serverSocket = INVALID_SOCKET;

    // 负责与已经连接的控制端通信
    SOCKET m_clientSocket = INVALID_SOCKET;
};

extern CServerSocket server;

