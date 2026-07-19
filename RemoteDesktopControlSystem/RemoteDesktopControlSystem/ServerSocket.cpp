#include "pch.h"
#include "ServerSocket.h"

#pragma comment(lib, "Ws2_32.lib")

CServerSocket& CServerSocket::GetInstance()
{
    static CServerSocket instance;
    return instance;
}

CServerSocket::CServerSocket()
{
    WSADATA wsaData{};

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0)
    {
        m_wsaStarted = true;
    }
}

CServerSocket::~CServerSocket()
{
    CloseClient();

    if (m_serverSocket != INVALID_SOCKET)
    {
        closesocket(m_serverSocket);
        m_serverSocket = INVALID_SOCKET;
    }

    if (m_wsaStarted)
    {
        WSACleanup();
        m_wsaStarted = false;
    }
}

bool CServerSocket::InitSocket(std::uint16_t port)
{
    if (!m_wsaStarted)
    {
        return false;
    }

    m_serverSocket = socket(
        AF_INET,
        SOCK_STREAM,
        IPPROTO_TCP
    );

    if (m_serverSocket == INVALID_SOCKET)
    {
        return false;
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);

    // 学习阶段先只允许本机连接
    serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(
        m_serverSocket,
        reinterpret_cast<sockaddr*>(&serverAddress),
        sizeof(serverAddress)
    ) == SOCKET_ERROR)
    {
        closesocket(m_serverSocket);
        m_serverSocket = INVALID_SOCKET;
        return false;
    }

    if (listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR)
    {
        closesocket(m_serverSocket);
        m_serverSocket = INVALID_SOCKET;
        return false;
    }

    return true;
}

//程序执行到 accept()
//↓
//没有客户端连接
//↓
//停在这里等待
//↓
//客户端连接 127.0.0.1:9527
//↓
//accept() 返回 m_clientSocket

bool CServerSocket::AcceptClient()
{
    if (m_serverSocket == INVALID_SOCKET)
    {
        return false;
    }

    sockaddr_in clientAddress{};
    int clientAddressLength = sizeof(clientAddress);

    m_clientSocket = accept(
        m_serverSocket,
        reinterpret_cast<sockaddr*>(&clientAddress),
        &clientAddressLength
    );

    if (m_clientSocket == INVALID_SOCKET)
    {
        return false;
    }

    return true;
}



bool CServerSocket::Send(const char* data, int length)
{
    if (m_clientSocket == INVALID_SOCKET)
    {
        return false;
    }

    if (data == nullptr || length <= 0)
    {
        return false;
    }

    int totalSent = 0;

    // send() 不保证一次发送完全部数据，因此需要循环
    while (totalSent < length)
    {
        int sent = send(
            m_clientSocket,
            data + totalSent,
            length - totalSent,
            0
        );

        if (sent == SOCKET_ERROR || sent == 0)
        {
            return false;
        }

        totalSent += sent;
    }

    return true;
}

int CServerSocket::DealCommand()
{
    if (m_clientSocket == INVALID_SOCKET)
    {
        return -1;
    }

    char buffer[1024]{};

    int received = recv(
        m_clientSocket,
        buffer,
        sizeof(buffer),
        0
    );

    if (received == 0)
    {
        // 客户端正常断开
        return 0;
    }

    if (received == SOCKET_ERROR)
    {
        // 网络错误
        return -1;
    }

    printf(
        "Received %d bytes: %.*s\n",
        received,
        received,
        buffer
    );

    fflush(stdout);

    // 暂时把收到的数据原样发回，用于验证双向通信
    if (!Send(buffer, received))
    {
        return -1;
    }

    return received;
}

void CServerSocket::CloseClient()
{
    if (m_clientSocket != INVALID_SOCKET)
    {
        shutdown(m_clientSocket, SD_BOTH);
        closesocket(m_clientSocket);
        m_clientSocket = INVALID_SOCKET;
    }
}